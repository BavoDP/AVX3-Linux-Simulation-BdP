/// XCIUBusGuardian specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "XCIUBusGuardian.h"
#include "AVX3MemoryStructures/EIUmainEnvironmentHardwareTable.h"
#include "AVX3Population/EIUmainPopulation.h"
#include "AVX3Calibration/EIUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "EIUmainPowerMonitor.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::XCIUBusGuardianFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::XCIUBusGuardianFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::XCIUBusGuardianFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::XCIUBusGuardianFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::XCIUBusGuardianFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::XCIUBusGuardianFaultFlagID::UnitMaturity:
            {
                if ((NodeIdentity::PackageVersion().Stage == VersionStage::ReleaseCandidate) ||
                    (NodeIdentity::PackageVersion().Stage == VersionStage::Release))
                {
                    return (NodeIdentity::UnitMaturity() != HJTypes::UnitMaturity::FieldReady);
                }
                else
                {
                    return false;
                }
            }
            // Not passing any arguments to the PowerXXXOK functions will mean it DOESN'T force a
            // read if the variable is invalid for faults that support this, as doing so for
            // all non-critical faults is too slow.
            case AVX3Types::XCIUBusGuardianFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = EIUmainPowerMonitor::Power48VOK();
                return ((power48VOK == HJTypes::Discrete::Off) || (power48VOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = EIUmainPowerMonitor::Power5VOK();
                return ((power5VOK == HJTypes::Discrete::Off) || (power5VOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = EIUmainPowerMonitor::Power3V3OK();
                return ((power3V3OK == HJTypes::Discrete::Off) || (power3V3OK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::PowerInternal3V3E:
            {
                HJTypes::Discrete power3V3EOK = EIUmainPowerMonitor::Power3V3EOK();
                return ((power3V3EOK == HJTypes::Discrete::Off) || (power3V3EOK == HJTypes::Discrete::Error));
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::PowerMonitorCalibration:
            {
                return (EIUmainPowerMonitor::Status == ErrorNo::ErrorInvalid);
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::CANBus:
            {
                CANDriver* pcanDriver = HAL::CANPort(HWMap::CANPort::Cross);
                if (pcanDriver != nullptr)
                {
                    return pcanDriver->HasFault();
                }
                else
                {
                    return false;
                }

            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::XCIUControlInterfaceLink:
            {
                    CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::EthMicroLink );
                    return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::ApplicationEnvironment:
            {
                return (!HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData(&EIUmainEnvironmentHardwareTable::Get()->Header) ||
                    !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat(&EIUmainEnvironmentHardwareTable::Get()->Header, EIUmainEnvironmentHardwareTable::FormatMajor) ||
                    !NodeIdentity::EnvironmentIdentityTableIsValid());
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::LoadedApplication:
            {
                return (!NodeIdentity::BootHeaderIsValid() ||
                    !NodeIdentity::AppHeaderIsValid() ||
                    !NodeIdentity::PackageRecordIsValid());
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::NodeRecordVersion:
            {
                return XCIUBusGuardian::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::NodeRecordContent:
            {
                return XCIUBusGuardian::NodeRecordContentFaultIsPresent();
            }
            case HamJet::Types::AVX3Types::XCIUBusGuardianFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( EIUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( EIUmainCalibration::Status == ErrorInvalid ) || ( EIUmainCalibration::Status == ErrorVersion ) );
                }
                if ( EIUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( EIUmainPopulation::Status == ErrorInvalid ) || ( EIUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::SystemConstraintsExceeded:
            {
                return XCIUBusGuardian::SystemConstraintsExceeded();
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::XCIUBusGuardianFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::XCIUBusGuardianFaultFlagID::Number:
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
