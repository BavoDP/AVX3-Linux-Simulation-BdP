/// CIUConsole specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "CIUmainPowerMonitor.h"
#include "CIUModelManager.h"
#include "AxisMonitor.h"
#include "ControlLamp.h"
#include "CIUConsole.h"
#include "AVX3MemoryStructures/CIUmainEnvironmentHardwareTable.h"
#include "AVX3Population/CIUmainPopulation.h"
#include "AVX3Calibration/CIUmainCalibration.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"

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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::CIUConsoleFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::CIUConsoleFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::CIUConsoleFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::CIUConsoleFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::CIUConsoleFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::CIUConsoleFaultFlagID::UnitMaturity:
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
            case AVX3Types::CIUConsoleFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = CIUmainPowerMonitor::Power48VOK();
                return ( ( power48VOK == HJTypes::Discrete::Off ) || ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::CIUConsoleFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = CIUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::CIUConsoleFaultFlagID::PowerInternal5VS:
            {
                HJTypes::Discrete power5VSOK = CIUmainPowerMonitor::Power5VSOK();
                return ( ( power5VSOK == HJTypes::Discrete::Off ) || ( power5VSOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::CIUConsoleFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = CIUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::CIUConsoleFaultFlagID::PowerMonitorCalibration:
            {
                return ( CIUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::CIUConsoleFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::CIUConsoleFaultFlagID::CANBus:
            {
                // PENDING: Include GuardedBusPort faults as a reason for CANBus to be faulty
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Cross );
                return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::CIUConsoleFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &CIUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &CIUmainEnvironmentHardwareTable::Get()->Header, CIUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::CIUConsoleFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::CIUConsoleFaultFlagID::NodeRecordVersion:
            {
                return CIUConsole::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::CIUConsoleFaultFlagID::NodeRecordContent:
            {
                return CIUConsole::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::CIUConsoleFaultFlagID::Axis0:
            {
                return ( !AxisMonitor::AxisIsOK( 0 ) );
            }
            case AVX3Types::CIUConsoleFaultFlagID::Axis1:
            {
                return ( !AxisMonitor::AxisIsOK( 1 ) );
            }
            case AVX3Types::CIUConsoleFaultFlagID::Axis2:
            {
                return false;
            }
            case AVX3Types::CIUConsoleFaultFlagID::TakeControlButton:
            {
                return ( !CIUConsole::ButtonIsOk( CIUConsoleInputMap::CIUButton::TakeControlButton ) );
            }
            // The CIUConsole is a Single Network Node so has no SourceRedundancy Fault
            case AVX3Types::CIUConsoleFaultFlagID::SourceFunctionality:
            {
                return CIUModelManager::GetInstance()->LostFunctionality();
            }
            case HamJet::Types::AVX3Types::CIUConsoleFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( CIUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( CIUmainCalibration::Status == ErrorInvalid ) || ( CIUmainCalibration::Status == ErrorVersion ) );
                }
                if ( CIUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( CIUmainPopulation::Status == ErrorInvalid ) || ( CIUmainPopulation::Status == ErrorVersion ) );
                }
                return invalidHWTable;
            }
            case AVX3Types::CIUConsoleFaultFlagID::SystemConstraintsExceeded:
            {
                return CIUConsole::SystemConstraintsExceeded();
            }
            case AVX3Types::CIUConsoleFaultFlagID::NetworkIntegrity:
            {
                return NodeTracker::NetworkFaultDetected();
            }
            case AVX3Types::CIUConsoleFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::CIUConsoleFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::CIUConsoleFaultFlagID::Number:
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
