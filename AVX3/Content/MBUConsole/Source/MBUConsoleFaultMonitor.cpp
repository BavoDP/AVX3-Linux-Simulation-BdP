/// MBUConsole specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "MBUmainPowerMonitor.h"
#include "AxisMonitor.h"
#include "ControlLamp.h"
#include "MBUConsole.h"
#include "MBUModelManager.h"
#include "AVX3MemoryStructures/MBUmainEnvironmentHardwareTable.h"
#include "AVX3Population/MBUmainPopulation.h"
#include "AVX3Calibration/MBUmainCalibration.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJIdentity/NodeIdentity.h"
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
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::MBUConsoleFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::MBUConsoleFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::MBUConsoleFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::MBUConsoleFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::MBUConsoleFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::MBUConsoleFaultFlagID::UnitMaturity:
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
            // Not passing any arguments to the PowerXXXOK functions will mean it DOESN'T force a
            // read if the variable is invalid for faults that support this, as doing so for
            // all non-critical faults is too slow.
            case AVX3Types::MBUConsoleFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = MBUmainPowerMonitor::Power48VOK();
                return ( ( power48VOK == HJTypes::Discrete::Off ) || ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = MBUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::PowerInternal5VHandle:
            {
                HJTypes::Discrete power5VHandleOK = MBUmainPowerMonitor::Power5VHandleOK();
                return ( ( power5VHandleOK == HJTypes::Discrete::Off ) || ( power5VHandleOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::PowerInternal5VSensor:
            {
                HJTypes::Discrete power5VSensorOK = MBUmainPowerMonitor::Power5VSensorOK();
                return ( ( power5VSensorOK == HJTypes::Discrete::Off ) || ( power5VSensorOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::PowerInternal5VBase:
            {
                HJTypes::Discrete power5VBaseOK = MBUmainPowerMonitor::Power5VBaseOK();
                return ( ( power5VBaseOK == HJTypes::Discrete::Off ) || ( power5VBaseOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = MBUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::PowerMonitorCalibration:
            {
                return ( MBUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::MBUConsoleFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::MBUConsoleFaultFlagID::CANBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::Cross );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::MBUConsoleFaultFlagID::MBUConsolePeerLink:
            {
                false;
            }
            case AVX3Types::MBUConsoleFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &MBUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &MBUmainEnvironmentHardwareTable::Get()->Header, MBUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::MBUConsoleFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::MBUConsoleFaultFlagID::NodeRecordVersion:
            {
                return MBUConsole::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::MBUConsoleFaultFlagID::NodeRecordContent:
            {
                return MBUConsole::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::MBUConsoleFaultFlagID::Axis0:
            {
                return ( !AxisMonitor::AxisIsOK( 0 ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::Axis1:
            {
                return ( !AxisMonitor::AxisIsOK( 1 ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::Axis2:
            {
                return ( !AxisMonitor::AxisIsOK( 2 ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::TakeControlButton:
            {
                return ( !MBUConsole::ButtonIsOk( Button::Function::TakeControl ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::VirtualAnchorButton:
            {
                return ( !MBUConsole::ButtonIsOk( Button::Function::VirtualAnchorToggle ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::StationKeepingButton:
            {
                return ( !MBUConsole::ButtonIsOk( Button::Function::StationKeepingToggle ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::HoldButton:
            {
                return ( !MBUConsole::ButtonIsOk( Button::Function::MouseboatHoldToggle ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::GainMinusButton:
            {
                return ( !MBUConsole::ButtonIsOk( Button::Function::MouseboatGainDecrement ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::GainPlusButton:
            {
                return ( !MBUConsole::ButtonIsOk( Button::Function::MouseboatGainIncrement ) );
            }
            case AVX3Types::MBUConsoleFaultFlagID::HandleLEDI2CBus:
            {
                bool hasFault = false;
                PWMDriver* ppwm = HAL::PWMPort( HWMap::PWMPort::HDL_Indication );
                if (( ppwm != nullptr ) && ( ppwm->Status() != ErrorOK ))
                {
                    hasFault = true;
                }

                ppwm = HAL::PWMPort( HWMap::PWMPort::HDL_Warning );
                if (( ppwm != nullptr ) && ( ppwm->Status() != ErrorOK ))
                {
                    hasFault = true;
                }

                GPIODriver* pgpio = HAL::GPIOPort( HWMap::GPIOPort::HDL_Indication );
                if (( pgpio != nullptr ) && ( pgpio->Status() != ErrorOK ))
                {
                    hasFault = true;
                }

                // GPIOPort::HDL_Warning has no GPIO Inputs - don't bother checking...
                return hasFault;
            }
            // The MBUConsole is a Single Network Node so has no SourceRedundancy Fault
            case AVX3Types::MBUConsoleFaultFlagID::SourceFunctionality:
            {
                return MBUModelManager::GetInstance()->LostFunctionality();
            }
            case HamJet::Types::AVX3Types::MBUConsoleFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( MBUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( MBUmainCalibration::Status == ErrorInvalid ) || ( MBUmainCalibration::Status == ErrorVersion ) );
                }
                if ( MBUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( MBUmainPopulation::Status == ErrorInvalid ) || ( MBUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::MBUConsoleFaultFlagID::SystemConstraintsExceeded:
            {
                return MBUConsole::SystemConstraintsExceeded();
            }
            case AVX3Types::MBUConsoleFaultFlagID::NetworkIntegrity:
            {
                return NodeTracker::NetworkFaultDetected();
            }
            case AVX3Types::MBUConsoleFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::MBUConsoleFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::MBUConsoleFaultFlagID::Number:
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
