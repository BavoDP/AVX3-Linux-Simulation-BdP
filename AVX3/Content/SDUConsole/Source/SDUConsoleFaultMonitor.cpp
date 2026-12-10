/// SDUConsole specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "SDUConsole.h"
#include "ConsoleModelManager.h"
#include "ConsoleNotificationManager.h"
#include "AVX3MemoryStructures/SDUmainEnvironmentHardwareTable.h"
#include "AVX3Population/SDUmainPopulation.h"
#include "AVX3Calibration/SDUmainCalibration.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJIdentity/NodeIdentity.h"
#include "SDUmainPowerMonitor.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "Generated/HWMap.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using HamJet::SystemAccess::AVX3::NodeTracker;


namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::SDUConsoleFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::SDUConsoleFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::SDUConsoleFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::SDUConsoleFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::SDUConsoleFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::SDUConsoleFaultFlagID::UnitMaturity:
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
            case AVX3Types::SDUConsoleFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = SDUmainPowerMonitor::Power48VOK();
                return ( ( power48VOK == HJTypes::Discrete::Off ) || ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = SDUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::PowerInternal5VS:
            {
                HJTypes::Discrete power5VSOK = SDUmainPowerMonitor::Power5VSOK();
                return ( ( power5VSOK == HJTypes::Discrete::Off ) || ( power5VSOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = SDUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::PowerMonitorCalibration:
            {
                return ( SDUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::SDUConsoleFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::SDUConsoleFaultFlagID::CANBus:
            {
                HamJet::Drivers::CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Cross );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::SDUConsoleFaultFlagID::SDUAPILink:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::APIMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::SDUConsoleFaultFlagID::SDUCOMLink:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::COMMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }
            case AVX3Types::SDUConsoleFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &SDUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &SDUmainEnvironmentHardwareTable::Get()->Header, SDUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::SDUConsoleFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::SDUConsoleFaultFlagID::NodeRecordVersion:
            {
                return SDUConsole::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::SDUConsoleFaultFlagID::NodeRecordContent:
            {
                return SDUConsole::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::SDUConsoleFaultFlagID::SoftButton0:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::SoftButton0 ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::SoftButton1:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::SoftButton1 ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::SoftButton2:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::SoftButton2 ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::SoftButton3:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::SoftButton3 ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::SoftButton4:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::SoftButton4 ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::UpButton:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::UpButton ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::SelectButton:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::SelectButton ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::DownButton:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::DownButton ) );
            }
            case AVX3Types::SDUConsoleFaultFlagID::AlarmAckOrSilenceButton:
            {
                return ( !SDUConsole::ButtonIsOk( SDUConsoleInputMap::SDUButton::AlarmAckOrSilenceButton ) );
            }
            // The SDUConsole is a Single Network Node so has no SourceRedundancy Fault
            case AVX3Types::SDUConsoleFaultFlagID::SourceFunctionality:
            {
                return ConsoleModelManager::GetInstance()->LostFunctionality();
            }
            case AVX3Types::SDUConsoleFaultFlagID::DisplayLost:
            {
                // The NotificationManager is the only thing in the whole system that cares if the Display
                // goes missing (except for the user). So let it handle triggering this fault.
                return ConsoleNotificationManager::DisplayIsMissing();
            }
            case HamJet::Types::AVX3Types::SDUConsoleFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( SDUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( SDUmainCalibration::Status == ErrorInvalid ) || ( SDUmainCalibration::Status == ErrorVersion ) );
                }
                if ( SDUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( SDUmainPopulation::Status == ErrorInvalid ) || ( SDUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::SDUConsoleFaultFlagID::SystemConstraintsExceeded:
            {
                return SDUConsole::SystemConstraintsExceeded();
            }
            case AVX3Types::SDUConsoleFaultFlagID::NetworkIntegrity:
            {
                return NodeTracker::NetworkFaultDetected();
            }
            case AVX3Types::SDUConsoleFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::SDUConsoleFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::SDUConsoleFaultFlagID::Number:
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
