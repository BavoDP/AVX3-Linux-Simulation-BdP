/// LCULocalControl specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "LCUmainPowerMonitor.h"
#include "LinuxLCULocalControl.h"
//#include "LocalDisplayManager.h"
#include "Generated/HWMap.h"
#include "AVX3MemoryStructures/LCUmainEnvironmentHardwareTable.h"
#include "AVX3Population/LCUmainPopulation.h"
#include "AVX3Calibration/LCUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJHAL/CANDriver.h"
#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Drivers;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;

namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::LCULocalControlFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::LCULocalControlFaultFlagID)flagID )
        {
            // Infrastructure
            case AVX3Types::LCULocalControlFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::LCULocalControlFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case AVX3Types::LCULocalControlFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::LCULocalControlFaultFlagID::UnitMaturity:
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
            case AVX3Types::LCULocalControlFaultFlagID::PowerInput24V:
            {
                HJTypes::Discrete power24VOK = LCUmainPowerMonitor::Power24VOK();
                return ( ( power24VOK == HJTypes::Discrete::Off ) || ( power24VOK == HJTypes::Discrete::Error ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = LCUmainPowerMonitor::Power5VOK();
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::PowerBacklight20V:
            {
                HJTypes::Discrete powerBacklight20VOK = LCUmainPowerMonitor::PowerBacklight20VOK();
                return ( ( powerBacklight20VOK == HJTypes::Discrete::Off ) || ( powerBacklight20VOK == HJTypes::Discrete::Error ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = LCUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::PowerMonitorCalibration:
            {
                return ( LCUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }

            case AVX3Types::LCULocalControlFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }

            case AVX3Types::LCULocalControlFaultFlagID::PCUPropulsionLine0Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::PCUMainAMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }

            case AVX3Types::LCULocalControlFaultFlagID::PCUPropulsionLine1Link:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::PCUMainBMicroLink );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : true;
            }

            case AVX3Types::LCULocalControlFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &LCUmainEnvironmentHardwareTable::Get()->Header ) ||
                    !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &LCUmainEnvironmentHardwareTable::Get()->Header, LCUmainEnvironmentHardwareTable::FormatMajor ) ||
                    !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }

            case AVX3Types::LCULocalControlFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }

            case AVX3Types::LCULocalControlFaultFlagID::NodeRecordVersion:
            {
                return LCULocalControl::NodeRecordVersionFaultIsPresent();
            }

            case AVX3Types::LCULocalControlFaultFlagID::NodeRecordContent:
            {
                return LCULocalControl::NodeRecordContentFaultIsPresent();
            }

            case AVX3Types::LCULocalControlFaultFlagID::SourceRedundancy:
            {
                return LCULocalControlModelManager::GetInstance()->LostRedundancy();
            }

            case AVX3Types::LCULocalControlFaultFlagID::SourceFunctionality:
            {
                return LCULocalControlModelManager::GetInstance()->LostFunctionality();
            }

            case AVX3Types::LCULocalControlFaultFlagID::OnOffButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::LocalToggle ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::RPMPlusButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::RPMIncrement ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::RPMMinusButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::RPMDecrement ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::GearboxButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::LocalGearboxControl ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::SteeringPlusButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::SteeringIncrement ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::SteeringMinusButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::SteeringDecrement ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::ReversePlusButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::ReverseIncrement ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::ReverseMinusButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::ReverseDecrement ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::AlarmSilenceButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::AlarmAckOrSilence ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::UpButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::DisplayNavigateUp ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::DownButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::DisplayNavigateDown ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::EnterButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::DisplayNavigateSelect ) );
            }

            case AVX3Types::LCULocalControlFaultFlagID::EscButton:
            {
                return ( !LCULocalControl::ButtonIsOk( Button::Function::DisplayNavigateEscape ) );
            }

            //case AVX3Types::LCULocalControlFaultFlagID::DisplayControl:
            //{
            //    return ( LocalDisplayManager::DisplayControlFaultIsPresent() );
            //}

            case HamJet::Types::AVX3Types::LCULocalControlFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( LCUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( LCUmainCalibration::Status == ErrorInvalid ) || ( LCUmainCalibration::Status == ErrorVersion ) );
                }
                if ( LCUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( LCUmainPopulation::Status == ErrorInvalid ) || ( LCUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::LCULocalControlFaultFlagID::SystemConstraintsExceeded:
            {
                return LCULocalControl::SystemConstraintsExceeded();
            }
            case AVX3Types::LCULocalControlFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::LCULocalControlFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::LCULocalControlFaultFlagID::Number:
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
