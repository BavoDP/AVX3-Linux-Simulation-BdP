/// XIUBusGuardian specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "XIUBusGuardian.h"
#include "AVX3MemoryStructures/XIUmainEnvironmentHardwareTable.h"
#include "AVX3Population/XIUmainPopulation.h"
#include "AVX3Calibration/XIUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "XIUmainPowerMonitor.h"
#include "AVX3Types/Types.h"
#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;

namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::XIUBusGuardianFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::XIUBusGuardianFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::XIUBusGuardianFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::XIUBusGuardianFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::XIUBusGuardianFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::XIUBusGuardianFaultFlagID::UnitMaturity:
            {
                if ( ( NodeIdentity::PackageVersion().Stage == VersionStage::ReleaseCandidate ) ||
                     ( NodeIdentity::PackageVersion().Stage == VersionStage::Release ) )
                {
                    return ( NodeIdentity::UnitMaturity() != HJTypes::UnitMaturity::FieldReady );
                }
                else
                {
                    return false;
                }
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = XIUmainPowerMonitor::Power48VOK();
                return ((power48VOK == HJTypes::Discrete::Off) || (power48VOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = XIUmainPowerMonitor::Power5VOK();
                return ((power5VOK == HJTypes::Discrete::Off) || (power5VOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::PowerInternal5VX:
            {
                HJTypes::Discrete power5VXOK = XIUmainPowerMonitor::Power5VXOK();
                return ((power5VXOK == HJTypes::Discrete::Off) || (power5VXOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = XIUmainPowerMonitor::Power3V3OK();
                return ((power3V3OK == HJTypes::Discrete::Off) || (power3V3OK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::PowerMonitorCalibration:
            {
                return ( XIUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::CANBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Cross );
                if (pcanDriver != nullptr)
                {
                    return pcanDriver->HasFault();
                }
                else
                {
                    return false;
                }

            }
            case AVX3Types::XIUBusGuardianFaultFlagID::XIUExternalInterfaceLink:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::XIMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &XIUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &XIUmainEnvironmentHardwareTable::Get()->Header, XIUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::NodeRecordVersion:
            {
                return XIUBusGuardian::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::NodeRecordContent:
            {
                return XIUBusGuardian::NodeRecordContentFaultIsPresent();
            }
            case HamJet::Types::AVX3Types::XIUBusGuardianFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( XIUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( XIUmainCalibration::Status == ErrorInvalid ) || ( XIUmainCalibration::Status == ErrorVersion ) );
                }
                if ( XIUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( XIUmainPopulation::Status == ErrorInvalid ) || ( XIUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::SystemConstraintsExceeded:
            {
                return XIUBusGuardian::SystemConstraintsExceeded();
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::XIUBusGuardianFaultFlagID::NonVolatileStorageDevice:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                // Don't raise this fault if the FileSystem is nullptr - we raise the NonVolatileFileSystem fault in that case
                return ( pfileSystem != nullptr ) ? pfileSystem->HasDeviceFault() : false;
            }
            // NOTE: There is NO default - this is to give compile-time warning of un-implemented Faults.
            // PENDING: For any Code-Gen enum types that have defined valid values from 0 to N, we can use `HamJet::Types::Count<T>()` to
            // find out the count, still at compile time, without needing to put extra values in the enum.
            // Removing `Number` from all Fault Flag IDs and using `Count<>()` instead would mean not needing this dummy case.
            // It would only require the Types changes; changes to Fault Monitor code; and the implementation of a `Count<>()` equivalent
            // in C# for use in `HamJet.Models.SystemModels.AVX3.Faults.FaultFlagIdCount`.
            case AVX3Types::XIUBusGuardianFaultFlagID::Number:
            {
                // Should never happen - but if it does, it's a Fault...
                return true;
            }
        }
        // If this is an actual fault then it's missing its implementation - which probably means someone has ignored the build Warning...
        // Consider that a Fault.
        return true;
    }

}
// namespace AVX3
