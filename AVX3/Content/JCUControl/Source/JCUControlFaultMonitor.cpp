/// JCUControl specific fault monitor.
///
///

// Includes
#include "FaultMonitor.h"
#include "JCUmainPowerMonitor.h"
#include "JetOilMonitor.h"
#include "JCUControl.h"
#include "SystemModelManager.h"
#include "Generated/HWMap.h"
#include "JetAxesManager.h"
#include "JetShaftSpeedMonitor.h"
#include "AVX3MemoryStructures/JCUmainEnvironmentHardwareTable.h"
#include "AVX3Population/JCUmainPopulation.h"
#include "AVX3Calibration/JCUmainCalibration.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJHAL/CANDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HJTypes;
using namespace HamJet::RTE;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using HamJet::SystemAccess::AVX3::NodeTracker;


namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( AVX3Types::JCUControlFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;

    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (AVX3Types::JCUControlFaultFlagID) flagID )
        {
            case AVX3Types::JCUControlFaultFlagID::PowerInput48V:
            case AVX3Types::JCUControlFaultFlagID::PowerOutputPosition5V:
            case AVX3Types::JCUControlFaultFlagID::PowerInternal5V:
            case AVX3Types::JCUControlFaultFlagID::PowerInternal13V6:
            // Infrastructure
            case AVX3Types::JCUControlFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (AVX3Types::JCUControlFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            // Pass true to the PowerXXXVOK functions to force a read
            // if the variable is invalid for faults that support this
            case AVX3Types::JCUControlFaultFlagID::PowerInput48V:
            {
                HJTypes::Discrete power48VOK = JCUmainPowerMonitor::Power48VOK( true );
                return ( ( power48VOK == HJTypes::Discrete::Off ) || ( power48VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerOutputPosition5V:
            {
                HJTypes::Discrete powerPosition5VOK = JCUmainPowerMonitor::PowerPosition5VOK( true );
                return ( ( powerPosition5VOK == HJTypes::Discrete::Off ) || ( powerPosition5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerInternal5V:
            {
                HJTypes::Discrete power5VOK = JCUmainPowerMonitor::Power5VOK( true );
                return ( ( power5VOK == HJTypes::Discrete::Off ) || ( power5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerInternal13V6:
            {
                HJTypes::Discrete power13V6OK = JCUmainPowerMonitor::Power13V6OK( true );
                return ( ( power13V6OK == HJTypes::Discrete::Off ) || ( power13V6OK == HJTypes::Discrete::Error ) );
            }
            // Infrastructure
            case AVX3Types::JCUControlFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

            // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case AVX3Types::JCUControlFaultFlagID::UnitMaturity:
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
            case AVX3Types::JCUControlFaultFlagID::PowerOutputSensor5V:
            {
                HJTypes::Discrete powerSensor5VOK = JCUmainPowerMonitor::PowerSensor5VOK();
                return ( ( powerSensor5VOK == HJTypes::Discrete::Off ) || ( powerSensor5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerOutputJHPU5V:
            {
                HJTypes::Discrete powerJHPU5VOK = JCUmainPowerMonitor::PowerJHPU5VOK();
                return ( ( powerJHPU5VOK == HJTypes::Discrete::Off ) || ( powerJHPU5VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerOutputFlex12V:
            {
                HJTypes::Discrete powerFlex12VOK = JCUmainPowerMonitor::PowerFlex12VOK();
                return ( ( powerFlex12VOK == HJTypes::Discrete::Off ) || ( powerFlex12VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerOutputRPM12V:
            {
                HJTypes::Discrete powerRPM12VOK = JCUmainPowerMonitor::PowerRPM12VOK();
                return ( ( powerRPM12VOK == HJTypes::Discrete::Off ) || ( powerRPM12VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerInternal12V:
            {
                HJTypes::Discrete power12VOK = JCUmainPowerMonitor::Power12VOK();
                return ( ( power12VOK == HJTypes::Discrete::Off ) || ( power12VOK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerInternal3V3:
            {
                HJTypes::Discrete power3V3OK = JCUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == HJTypes::Discrete::Off ) || ( power3V3OK == HJTypes::Discrete::Error ) );
            }
            case AVX3Types::JCUControlFaultFlagID::PowerMonitorCalibration:
            {
                return ( JCUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            case AVX3Types::JCUControlFaultFlagID::LeaderCommunication:
            {
                return FaultMonitor::LeaderIsMissing();
            }
            case AVX3Types::JCUControlFaultFlagID::CANPropulsionLineBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::PropulsionLine );
                return ( pcanDriver != nullptr ) ? pcanDriver->HasFault() : false;
            }
            case AVX3Types::JCUControlFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &JCUmainEnvironmentHardwareTable::Get()->Header ) ||
                    !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &JCUmainEnvironmentHardwareTable::Get()->Header,
                        JCUmainEnvironmentHardwareTable::FormatMajor ) ||
                    !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case AVX3Types::JCUControlFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                    !NodeIdentity::AppHeaderIsValid() ||
                    !NodeIdentity::PackageRecordIsValid() );
            }
            case AVX3Types::JCUControlFaultFlagID::NodeRecordVersion:
            {
                return JCUControl::NodeRecordVersionFaultIsPresent();
            }
            case AVX3Types::JCUControlFaultFlagID::NodeRecordContent:
            {
                return JCUControl::NodeRecordContentFaultIsPresent();
            }
            case AVX3Types::JCUControlFaultFlagID::SteeringAxisMeasurements:
            {
                return !JetAxesManager::Steering.ConfigurationIsOk();
            }
            case AVX3Types::JCUControlFaultFlagID::ReverseAxisMeasurements:
            {
                return !JetAxesManager::Reverse.ConfigurationIsOk();
            }
            case AVX3Types::JCUControlFaultFlagID::CurrentController:
            {
                return JetAxesManager::CurrentControllerErrorFlag;
            }
            case AVX3Types::JCUControlFaultFlagID::SteeringPositionController:
            {
                return JetAxesManager::Steering.HasFault();
            }
            case AVX3Types::JCUControlFaultFlagID::ReversePositionController:
            {
                return JetAxesManager::Reverse.HasFault();
            }
            case AVX3Types::JCUControlFaultFlagID::ShaftSpeedSensor:
            {
                return !JetShaftSpeedMonitor::SensorIsOK();
            }
            case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpTemperatureSensor:
            {
                return !JetOilMonitor::HydraulicOilTemperatureSensorIsOK();
            }
            case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpLevelSensor:
            {
                return !JetOilMonitor::HydraulicOilLevelSensorIsOK();
            }
            case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpTemperature:
            {
                if ( JetOilMonitor::HydraulicOilTemperatureSensorIsOK() )
                {
                    return !JetOilMonitor::HydraulicOilTemperatureIsOK();
                }
                else
                {
                    // An error in the reading is reported as a sensor fault - NOT as a 'High Temperature'
                    // Return 'OK'
                    return false;
                }
            }
            case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpLevel:
            {
                if ( JetOilMonitor::HydraulicOilLevelSensorIsOK() )
                {
                    return !JetOilMonitor::HydraulicOilLevelIsOK();
                }
                else
                {
                    // An error in the reading is reported as a sensor fault - NOT as a 'Low Level'
                    // Return 'OK'
                    return false;
                }
            }
            // The JCUControl is a Single Network Node so has no SourceRedundancy Fault
            case AVX3Types::JCUControlFaultFlagID::SourceFunctionality:
            {
                return SystemModelManager::Instance().LostFunctionality();
            }
            case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpPressureSensor:
            {
                return !JetOilMonitor::HydraulicOilPressureSensorIsOK();
            }
            case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpPressureLow:
            {
                if ( JetOilMonitor::HydraulicOilPressureSensorIsOK() &&
                    JetAxesManager::HydraulicPowerIsPresent() )
                {
                    // PENDING - Currently the JetOilMonitor applies a debounce of 1 s to clearing faults
                    // This means that HydraulicPressureIsTooLow will return true for 1 s after hydraulic
                    // pressure rising following the gearbox being engaged. The HydraulicPowerTimeThreshold
                    // parameter used in JetAxesManager to determine how long to wait before deciding
                    // hydraulic power is present after the jet shaft spinning up needs to be long enough
                    // to cover the rise in pressure **and** the 1 s debounce. This is a bit ugly - would be
                    // better if the software could automatically take the debounce into account.
                    return JetOilMonitor::HydraulicOilPressureIsTooLow();
                }
                else
                {
                    // An error in the reading is reported as a sensor fault - NOT as a 'Low Pressure'
                    // If no Hydraulic Power is present, then don't raise a fault on low pressure...
                    // PENDING: It is intended to move this fault masking behaviour to an Error masking behaviour
                    // in the PCU once different HydraulicPowerDetectionMethods are supported.
                    // http://hamctl/trac/ticket/6364
                    // Return 'OK'
                    return false;
                }
            }
            case AVX3Types::JCUControlFaultFlagID::HydraulicOilPumpPressureHigh:
            {
                if ( JetOilMonitor::HydraulicOilPressureSensorIsOK() )
                {
                    return JetOilMonitor::HydraulicOilPressureIsTooHigh();
                }
                else
                {
                    // An error in the reading is reported as a sensor fault - NOT as a 'High Pressure'
                    // Return 'OK'
                    return false;
                }
            }
            case AVX3Types::JCUControlFaultFlagID::BearingOilTemperatureSensor:
            {
                return !JetOilMonitor::BearingOilTemperatureSensorIsOK();
            }
            case AVX3Types::JCUControlFaultFlagID::BearingOilLevelSensor:
            {
                return !JetOilMonitor::BearingOilLevelSensorIsOK();
            }
            case AVX3Types::JCUControlFaultFlagID::BearingOilTemperature:
            {
                if ( JetOilMonitor::BearingOilTemperatureSensorIsOK() )
                {
                    return !JetOilMonitor::BearingOilTemperatureIsOK();
                }
                else
                {
                    // An error in the reading is reported as a sensor fault - NOT as a 'High Temperature'
                    // Return 'OK'
                    return false;
                }
            }
            case AVX3Types::JCUControlFaultFlagID::BearingOilLevel:
            {
                if ( JetOilMonitor::BearingOilLevelSensorIsOK() )
                {
                    return !JetOilMonitor::BearingOilLevelIsOK();
                }
                else
                {
                    // An error in the reading is reported as a sensor fault - NOT as a 'Low Level'
                    // Return 'OK'
                    return false;
                }
            }
            case AVX3Types::JCUControlFaultFlagID::BearingOilPressureSensor:
            {
                return !JetOilMonitor::BearingOilPressureSensorIsOK();
            }
            case AVX3Types::JCUControlFaultFlagID::BearingOilPressureCritical:
            {
                // The Bearing Oil Pump is expected to be run off the Jet Shaft by some means (usually by the Hydraulic Oil Pump)
                // We should mask Bearing Oil Pressure Faults if the Jet Shaft is not running and we have no Hydraulic Power
                if ( JetOilMonitor::BearingOilPressureSensorIsOK() &&
                    JetAxesManager::HydraulicPowerIsPresent() )
                {
                    return !JetOilMonitor::BearingOilPressureIsOK();
                }
                else
                {
                    // An error in the reading is reported as a sensor fault - NOT as a 'Critical Pressure'
                    // Return 'OK'
                    return false;
                }
            }
            case AVX3Types::JCUControlFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( JCUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( JCUmainCalibration::Status == ErrorInvalid ) || ( JCUmainCalibration::Status == ErrorVersion ) );
                }
                if ( JCUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ( ( JCUmainPopulation::Status == ErrorInvalid ) || ( JCUmainPopulation::Status == ErrorVersion ) );
                }

                return invalidHWTable;
            }
            case AVX3Types::JCUControlFaultFlagID::SystemConstraintsExceeded:
            {
                return JCUControl::SystemConstraintsExceeded();
            }
            case AVX3Types::JCUControlFaultFlagID::NetworkIntegrity:
            {
                return NodeTracker::NetworkFaultDetected();
            }
            case AVX3Types::JCUControlFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }
            case AVX3Types::JCUControlFaultFlagID::NonVolatileStorageDevice:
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
            case AVX3Types::JCUControlFaultFlagID::Number:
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
