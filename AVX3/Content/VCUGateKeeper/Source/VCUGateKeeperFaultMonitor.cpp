/// VCUGateKeeper specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "Generated/HWMap.h"
#include "VCUGateKeeper.h"
#include "AVX3MemoryStructures/VCUgateEnvironmentHardwareTable.h"
#include "AVX3Population/VCUgatePopulation.h"
#include "AVX3Calibration/VCUgateCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "VCUgatePowerMonitor.h"
#include "AVX3Types/Types.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::VCUGateKeeperFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::VCUGateKeeperFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::VCUGateKeeperFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::VCUGateKeeperFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::VCUGateKeeperFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::VCUGateKeeperFaultFlagID::UnitMaturity:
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
            case AVX3Types::VCUGateKeeperFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = VCUgatePowerMonitor::Power48VOK();
                return ( ( power48VOK == HJTypes::Discrete::Off ) || ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = VCUgatePowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = VCUgatePowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::PowerMonitorCalibration:
            {
                return ( VCUgatePowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::CANSystemRingBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::SystemRing);
                if ( pcanDriver != nullptr )
                {
                    return pcanDriver->HasFault();
                }
                else
                {
                    return false;
                }
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::VCUControlLink:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &VCUgateEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &VCUgateEnvironmentHardwareTable::Get()->Header, VCUgateEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::NodeRecordVersion:
            {
                return VCUGateKeeper::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::NodeRecordContent:
            {
                return VCUGateKeeper::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::SystemRingBusBroken:
            {
                RingDriver* pcanRingDriver = HAL::RingPort( HWMap::RingPort::SystemRing );
                if ( pcanRingDriver != nullptr )
                {
                    return ( pcanRingDriver->Status() == HamJet::Drivers::RingDriverDiagnostics::RingStatus::Broken );
                }
                else
                {
                    return false;
                }
            }
            case HamJet::Types::AVX3Types::VCUGateKeeperFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( VCUgateCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( VCUgateCalibration::Status == ErrorInvalid ) || ( VCUgateCalibration::Status == ErrorVersion ) );
                }
                if ( VCUgatePopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( VCUgatePopulation::Status == ErrorInvalid ) || ( VCUgatePopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::SystemConstraintsExceeded:
            {
                return VCUGateKeeper::SystemConstraintsExceeded();
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::VCUGateKeeperFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::VCUGateKeeperFaultFlagID::Number:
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
