/// SDUAPI specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "SDUapiPowerMonitor.h"
#include "SDUAPI.h"
#include "SDUAPIParameters.h"
#include "AVX3MemoryStructures/SDUapiEnvironmentHardwareTable.h"
#include "AVX3Population/SDUapiPopulation.h"
#include "AVX3Calibration/SDUapiCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "APIModelManager.h"
#include "AutopilotManager.h"
#include "OperatingConditionManager.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Protocols;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;

namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::SDUAPIFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;


    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::SDUAPIFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::SDUAPIFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::SDUAPIFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::SDUAPIFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::SDUAPIFaultFlagID::UnitMaturity:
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
            case AVX3Types::SDUAPIFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = SDUapiPowerMonitor::Power48VOK();
                return ( ( power48VOK == HJTypes::Discrete::Off ) || ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::SDUAPIFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = SDUapiPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::SDUAPIFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = SDUapiPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::SDUAPIFaultFlagID::PowerMonitorCalibration:
            {
                return ( SDUapiPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::SDUAPIFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::SDUAPIFaultFlagID::SDUConsole0Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainAMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::SDUAPIFaultFlagID::SDUConsole1Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::MainBMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::SDUAPIFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &SDUapiEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &SDUapiEnvironmentHardwareTable::Get()->Header, SDUapiEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::SDUAPIFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::SDUAPIFaultFlagID::NodeRecordVersion:
            {
                return SDUAPI::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::SDUAPIFaultFlagID::NodeRecordContent:
            {
                return SDUAPI::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::SDUAPIFaultFlagID::SourceRedundancy:
            {
                return APIModelManager::GetInstance()->LostRedundancy();
            }
            case AVX3Types::SDUAPIFaultFlagID::SourceFunctionality:
            {
                return APIModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::SDUAPIFaultFlagID::AutopilotInterface:
            {
                // The only way we can detect if an autopilot/external IO is connected is to monitor
                // one of the input signals to see if it is not at its default state
                if ( bool apOn;
                     HAL::ReadPin( HWMap::InputPin::InputAP_ON, apOn, true ) && apOn )
                {
                    // There is an autopilot connected that is requesting to engage, or some other external wiring.
                    // Check if that this node is configured to expect to see a voltage here, or if this could indicate
                    // a mis-wiring of the AP Interface.
                    if ( !SDUAPIParameters::AutopilotIsFitted() && !SDUAPIParameters::IsProvidingExtendedVesselIO() )
                    {
                        // Autopilot/IO Expander is not configured for this node but there is a voltage on the pin. Raise a fault.
                        return true;
                    }
                }

                // No fault
                return false;
            }
            case AVX3Types::SDUAPIFaultFlagID::AutopilotFeedbackOutput:
            {
                if ( SDUAPIParameters::AutopilotIsFitted() )
                {
                    return AutopilotManager::AutopilotFeedbackMonitorHasFault();
                }
                else
                {
                    // Not configured as autopilot, so the voltage feedback won't be initialised
                    return false;
                }
            }
            case HamJet::Types::AVX3Types::SDUAPIFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( SDUapiCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( SDUapiCalibration::Status == ErrorInvalid ) || ( SDUapiCalibration::Status == ErrorVersion ) );
                }
                if ( SDUapiPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( SDUapiPopulation::Status == ErrorInvalid ) || ( SDUapiPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::SDUAPIFaultFlagID::SystemConstraintsExceeded:
            {
                return SDUAPI::SystemConstraintsExceeded();
            }
            case AVX3Types::SDUAPIFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::SDUAPIFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::SDUAPIFaultFlagID::Number:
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
