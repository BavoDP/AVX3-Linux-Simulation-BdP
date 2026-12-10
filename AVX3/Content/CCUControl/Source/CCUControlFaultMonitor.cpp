/// CCUControl specific fault monitor.
///

// Includes
#include "FaultMonitor.h"
#include "CCUControl.h"
#include "CCUControlParameters.h"
#include "CCUmainPowerMonitor.h"
#include "CCUControlUnitMonitor.h"
#include "Generated/HWMap.h"

#include "ThrottleManager.h"
#include "ThrottleBiasManager.h"
#include "GearboxManager.h"
#include "LeadershipManager.h"
#include "JetAxesManager.h"
#include "JetShaftSpeedMonitor.h"
#include "JetOilMonitor.h"
#include "Transfer.h"
#include "VesselStatusReporter.h"
#include "FeedbackManager.h"
#include "EngineStateManager.h"
#include "JetModelManager.h"

#include "AVX3Types/Types.h"
#include "AVX3MemoryStructures/CCUmainEnvironmentHardwareTable.h"
#include "AVX3Population/CCUmainPopulation.h"
#include "AVX3Calibration/CCUmainCalibration.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJHAL/CANDriver.h"
#include "HJHAL/ADCDriver.h"
#include "HJFileSystem/FileSystemManager.h"
#include "HJThrustModels/VesselModel.h"
#include "Context.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE;
using namespace HamJet::Structures::AVX3MemoryStructures;
using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;


namespace AVX3
{
    constexpr auto FaultIDCount = HamJet::Data::Utilities::Enum::Value( CCUControlFaultFlagID::Number );
    static_assert( FaultIDCount <= FaultMonitor::MaximumFaultCount, "Too many Faults" );
    const uint8_t FaultMonitor::_TotalNumberOfFaults = FaultIDCount;


    bool FaultMonitor::FaultIsCritical( uint_fast8_t flagID )
    {
        switch ( (CCUControlFaultFlagID)flagID )
        {
            // PENDING: Systems or Hardware to define any more Critical Faults!!! See Ticket #7682...
            // Infrastructure
            case CCUControlFaultFlagID::NonVolatileFileSystem:
                return true;
            default:
                return false;
        }
    }

    bool FaultMonitor::CheckFault( uint_fast8_t flagID )
    {
        // NOTE: ALL cases MUST `return` a value - and there is deliberately NO default!
        switch ( (CCUControlFaultFlagID)flagID )
        {
            // ===== Critical Faults =====

            // Infrastructure
            case CCUControlFaultFlagID::NonVolatileFileSystem:
            {
                HamJet::DataAccess::FileSystem* pfileSystem = HamJet::DataAccess::FileSystemManager::NVFileSystem();
                _DEBUG_ASSERT_( pfileSystem != nullptr );

                bool fault = ( pfileSystem == nullptr ) ||
                             ( pfileSystem->Status() != ErrorNo::ErrorOK );
                return fault;
            }

            // ===== Non-Critical Faults =====

        // PENDING: NCF: Not providing any hysteresis or 'leaky buckets'

            case CCUControlFaultFlagID::PowerOutputPosition:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerPositionOK();
                bool fault = ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
                SetMuxSwitchingFault( flagID, fault );
                return fault;
            }
            case CCUControlFaultFlagID::PowerInternal5V:
            {
                Discrete power5VOK = CCUmainPowerMonitor::Power5VOK();
                bool fault = ( ( power5VOK == Discrete::Off ) || ( power5VOK == Discrete::Error ) );
                SetMuxSwitchingFault( flagID, fault );
                return fault;
            }
            case CCUControlFaultFlagID::PowerInternal13V2:
            {
                // NOTE that the Jet Oil Monitor does not get its Power Enabled until after the Node Record is loaded
                // (which happens during Application Initialisation - see `MainTask::InitialiseNodeApp()`).
                Discrete power13V2OK = CCUmainPowerMonitor::Power13V2OK();
                bool fault =  ( JetOilMonitor::PowerIsEnabled() &&
                                 ( ( power13V2OK == Discrete::Off ) || ( power13V2OK == Discrete::Error ) ) );
                SetMuxSwitchingFault( flagID, fault );
                return fault;
            }
            // Standard
            case CCUControlFaultFlagID::UnitMaturity:
            {
                if ( ( NodeIdentity::PackageVersion().Stage == VersionStage::ReleaseCandidate ) ||
                     ( NodeIdentity::PackageVersion().Stage == VersionStage::Release ) )
                {
                    return ( NodeIdentity::UnitMaturity() != UnitMaturity::FieldReady );
                }
                else
                {
                    return false;
                }
            }
            case CCUControlFaultFlagID::ApplicationEnvironment:
            {
                return ( !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidData( &CCUmainEnvironmentHardwareTable::Get()->Header ) ||
                         !HamJet::Structures::HJMemoryStructures::EnvironmentHardwareTable::IsValidFormat( &CCUmainEnvironmentHardwareTable::Get()->Header,
                                                                   CCUmainEnvironmentHardwareTable::FormatMajor ) ||
                         !NodeIdentity::EnvironmentIdentityTableIsValid() );
            }
            case CCUControlFaultFlagID::LoadedApplication:
            {
                return ( !NodeIdentity::BootHeaderIsValid() ||
                         !NodeIdentity::AppHeaderIsValid() ||
                         !NodeIdentity::PackageRecordIsValid() );
            }
            case CCUControlFaultFlagID::InvalidHardwareTable:
            {
                bool invalidHWTable = false;

                // Only check for the fault if the Calibration and Population have initialised
                if ( CCUmainCalibration::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ((CCUmainCalibration::Status == ErrorInvalid) || (CCUmainCalibration::Status == ErrorVersion));
                }
                if ( CCUmainPopulation::Status != ErrorNotInitialised )
                {
                    invalidHWTable |= ((CCUmainPopulation::Status == ErrorInvalid) || (CCUmainPopulation::Status == ErrorVersion));
                }

                return invalidHWTable;
            }
            case CCUControlFaultFlagID::SystemConstraintsExceeded:
            {
                return CCUControl::SystemConstraintsExceeded();
            }
            // Power Monitoring
            // Not passing any arguments to the PowerXXXOK functions will mean it DOESN'T force a
            // read if the variable is invalid for faults that support this, as doing so for
            // all non-critical faults is too slow.
            case CCUControlFaultFlagID::PowerInputAV:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerInAVOK();
                return ( (isOK == Discrete::Off ) || (isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerInputBV:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerInBVOK();
                return ((isOK == Discrete::Off) || (isOK == Discrete::Error));
            }
            case CCUControlFaultFlagID::PowerInternal24V:
            {
                Discrete power24VOK = CCUmainPowerMonitor::Power24VOK();
                return ( ( power24VOK == Discrete::Off ) || ( power24VOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerInternal5VJ:
            {
                Discrete power5VJOK = CCUmainPowerMonitor::Power5VJOK();
                return ( ( power5VJOK == Discrete::Off ) || ( power5VJOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerInternal3V3:
            {
                Discrete power3V3OK = CCUmainPowerMonitor::Power3V3OK();
                return ( ( power3V3OK == Discrete::Off ) || ( power3V3OK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerInternal3V3EG:
            {
                Discrete power3V3EGOK = CCUmainPowerMonitor::Power3V3EGOK();
                return ( ( power3V3EGOK == Discrete::Off ) || ( power3V3EGOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerInternal3V3J:
            {
                Discrete power3V3JOK = CCUmainPowerMonitor::Power3V3JOK();
                return ( ( power3V3JOK == Discrete::Off ) || ( power3V3JOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerStationA48V:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerStationA48VOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerStationB48V:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerStationB48VOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerOutputSteering9V:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerSteering9VOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerOutputReverse9V:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerReverse9VOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerOutputSensorA:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerSensorAOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerOutputSensorB:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerSensorBOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerOutputSensorC:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerSensorCOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerOutputSensorD:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerSensorDOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PrimaryThrottleRef:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerPrimaryThrottleRefOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::SecondaryThrottleRef:
            {
                Discrete isOK = CCUmainPowerMonitor::PowerSecondaryThrottleRefOK();
                return ( ( isOK == Discrete::Off ) || ( isOK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerMonitorCalibration:
            {
                return ( CCUmainPowerMonitor::Status == ErrorNo::ErrorInvalid );
            }
            // Comms
            case CCUControlFaultFlagID::CANRingCrossBus:
            {
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::CrossBus );
                return (pcanDriver != nullptr) ? pcanDriver->HasFault() : false;
            }
            case CCUControlFaultFlagID::CANStationBusEnd:
            {
                ///TODO: report CAN2 error counters ??
                CANDriver* pcanDriver = HAL::CANPort( HWMap::CANPort::CrossBus );
                return (pcanDriver != nullptr) ? pcanDriver->HasPowerFault() : false;
            }
            case CCUControlFaultFlagID::PeerLink:
            {
                CANDriver* pdriverA = HAL::CANPort( HWMap::CANPort::PeerMicroLinkTunnelA );
                CANDriver* pdriverB = HAL::CANPort( HWMap::CANPort::PeerMicroLinkTunnelB );
                return ( (pdriverA == nullptr) || pdriverA->HasFault() ||
                         (pdriverB == nullptr) || pdriverB->HasFault());
            }
            case CCUControlFaultFlagID::RemoteControllerPeer:
            {
                // Fault is 'true' if we expect a Peer RemoteController, AND it is NOT OK
                return (SystemModelManager::Instance().PeerRemoteController() != nullptr) && !LeadershipManager::PeerIsOK();
            }
            case CCUControlFaultFlagID::PropulsionControllerPeer:
            {
                return !LeadershipManager::LocalPeerIsOK();
            }
            // Node Record
            case CCUControlFaultFlagID::NodeRecordVersion:
            {
                return CCUControl::NodeRecordVersionFaultIsPresent();
            }
            case CCUControlFaultFlagID::NodeRecordContent:
            {
                return CCUControl::NodeRecordContentFaultIsPresent();
            }
            // System Model
            case CCUControlFaultFlagID::SourceRedundancy:
            {
                return CombinedControlModelManager::Exists() && CombinedControlModelManager::GetInstance()->LostRedundancy();
            }
            case CCUControlFaultFlagID::SourceFunctionality:
            {
                return CombinedControlModelManager::Exists() && CombinedControlModelManager::GetInstance()->LostFunctionality();
            }

            // Functionality
            case CCUControlFaultFlagID::SteeringAxisMeasurements:
            {
                bool fault = !JetAxesManager::Steering.ConfigurationIsOk();
                SetMuxSwitchingFault( flagID, fault );
                return fault;
            }
            case CCUControlFaultFlagID::ReverseAxisMeasurements:
            {
                bool fault = !JetAxesManager::Reverse.ConfigurationIsOk();
                SetMuxSwitchingFault( flagID, fault );
                return fault;
            }
            case CCUControlFaultFlagID::CurrentController:
            {
                return JetAxesManager::CurrentControllerErrorFlag;
            }
            case CCUControlFaultFlagID::SteeringPositionController:
            {
                SetMuxSwitchingFault( flagID, JetAxesManager::Steering.HasSensorFault() );
                return JetAxesManager::Steering.HasFault();
            }
            case CCUControlFaultFlagID::ReversePositionController:
            {
                SetMuxSwitchingFault( flagID, JetAxesManager::Reverse.HasSensorFault() );
                return JetAxesManager::Reverse.HasFault();
            }
            case CCUControlFaultFlagID::ShaftSpeedSensor:
            {
                return !JetShaftSpeedMonitor::SensorIsOK();
            }
            case CCUControlFaultFlagID::ExpectedNodeMissing:
            {
                return CCUControlUnitMonitor::ExpectedCrossBusUnitsMissing() ||
                       CCUControlUnitMonitor::ExpectedCrossBusNodesMissing() ||
                       CCUControlUnitMonitor::ExpectedCrossBusNodesNotOperational();
            }
            case CCUControlFaultFlagID::UnexpectedUnitSeen:
            {
                return CCUControlUnitMonitor::UnexpectedCrossBusUnitsSeen();
            }
            case CCUControlFaultFlagID::NoRemoteControlSetInControl:
            {
                return ( Transfer::ControlSetInControl() == nullptr );
            }
            case CCUControlFaultFlagID::ThrustVectorControl:
            {
                return DEPRECATEDVesselControlParameters::ThrustVectorControlMethodIsEnabled() &&
                            // Equivalent check as VCUControl
                          ( ( HamJet::Models::Control::VesselModel::Status != ErrorNo::ErrorOK ) ||
                            // Equivalent check as PCUPropulsionLine
                            !JetModelManager::ThrustVectorControlMethodIsAvailable() );
            }
            case CCUControlFaultFlagID::RegistrationRequired:
            {
                return VesselStatusReporter::RegistrationIsRequired();
            }
            case CCUControlFaultFlagID::JetPositionSwitchMismatch:
            {
                if ( !CCUControl::NodeRecordExists() )
                {
                    // Unbound - Always OK
                    return false;
                }
                // else - Bound - Raise a Fault if these don't match!!!
                bool singleJetMismatch = ( Context::PropulsionLineCount() == 1 ) && ( !CCUControl::PositionSwitchIsSetToSingleJet() );

                bool multiJetMismatch = ( ( Context::PropulsionLineCount() > 1 ) && ( CCUControl::PositionSwitchIsSetToSingleJet() ) ||
                                          ( CCUControl::LocationFromPositionSwitch() != Context::PropulsionLineLocation() ) );

                return ( singleJetMismatch || multiJetMismatch );
            }
            case CCUControlFaultFlagID::PrimaryThrottleActuator:
            {
                return ThrottleManager::PrimaryThrottleActuatorHasFault();
            }
            case CCUControlFaultFlagID::SecondaryThrottleActuator:
            {
                return ThrottleManager::SecondaryThrottleActuatorHasFault();
            }
            case CCUControlFaultFlagID::ThrottleControl:
            {
                return ThrottleManager::ThrottleControlFaultIsPresent();
            }
            case CCUControlFaultFlagID::GearboxActuator:
            {
                return GearboxManager::AnyOutputHasFault();
            }
            case CCUControlFaultFlagID::HydraulicOilPumpTemperatureSensor:
            {
                return !JetOilMonitor::HydraulicOilTemperatureSensorIsOK();
            }
            case CCUControlFaultFlagID::HydraulicOilPumpLevelSensor:
            {
                return !JetOilMonitor::HydraulicOilLevelSensorIsOK();
            }
            case CCUControlFaultFlagID::HydraulicOilPumpTemperature:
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
            case CCUControlFaultFlagID::HydraulicOilPumpLevel:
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
            case CCUControlFaultFlagID::HydraulicOilPumpPressureSensor:
            {
                return !JetOilMonitor::HydraulicOilPressureSensorIsOK();
            }
            case CCUControlFaultFlagID::HydraulicOilPumpPressureLow:
            {
                if ( JetOilMonitor::HydraulicOilPressureSensorIsOK() &&
                     JetAxesManager::HydraulicPowerIsPresent() )
                {
                    // PENDING - Currently the JetOilMonitor applies a de-bounce of 1 s to clearing faults
                    // This means that HydraulicPressureIsTooLow will return true for 1 s after hydraulic
                    // pressure rising following the gearbox being engaged. The HydraulicPowerTimeThreshold
                    // parameter used in JetAxesManager to determine how long to wait before deciding
                    // hydraulic power is present after the jet shaft spinning up needs to be long enough
                    // to cover the rise in pressure **and** the 1 s de-bounce. This is a bit ugly - would be
                    // better if the software could automatically take the de-bounce into account.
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
            case CCUControlFaultFlagID::HydraulicOilPumpPressureHigh:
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
            case CCUControlFaultFlagID::BearingOilTemperatureSensor:
            {
                return !JetOilMonitor::BearingOilTemperatureSensorIsOK();
            }
            case CCUControlFaultFlagID::BearingOilLevelSensor:
            {
                return !JetOilMonitor::BearingOilLevelSensorIsOK();
            }
            case CCUControlFaultFlagID::BearingOilTemperature:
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
            case CCUControlFaultFlagID::BearingOilLevel:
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
            case CCUControlFaultFlagID::BearingOilPressureSensor:
            {
                return !JetOilMonitor::BearingOilPressureSensorIsOK();
            }
            case CCUControlFaultFlagID::BearingOilPressureCritical:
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
            case CCUControlFaultFlagID::ShaftNotRotating:
            {
                // This Fault is raised if the Jet Shaft is stopped and the Gearbox State suggests we should expect rotation.
                // When the Gearbox is NotFitted or Unknown, this fault is not raised as we can't reliably expect shaft rotation.
                return FeedbackManager::JetShaftIsUnexpectedlyStopped();
            }
            case CCUControlFaultFlagID::EngineStartInhibit:
            {
                return EngineStateManager::EngineStartInhibitedFaultIsPresent();
            }

            case CCUControlFaultFlagID::PowerGearboxInputDrive3V8:
            {
                Discrete powerGIDrive3V8OK = CCUmainPowerMonitor::PowerGearboxInputDrive3V8OK();
                return ( ( powerGIDrive3V8OK == Discrete::Off ) || ( powerGIDrive3V8OK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerGearboxInputNeutral3V8:
            {
                Discrete powerGINeutral3V8OK = CCUmainPowerMonitor::PowerGearboxInputNeutral3V8OK();
                return ( ( powerGINeutral3V8OK == Discrete::Off ) || ( powerGINeutral3V8OK == Discrete::Error ) );
            }
            case CCUControlFaultFlagID::PowerGearboxInputBackflush3V8:
            {
                Discrete powerGIBackflush3V8OK = CCUmainPowerMonitor::PowerGearboxInputBackflush3V8OK();
                return ( ( powerGIBackflush3V8OK == Discrete::Off ) || ( powerGIBackflush3V8OK == Discrete::Error ) );
            }

            case CCUControlFaultFlagID::PrimaryThrottleBias:
            {
                // PENDING:(WLF:) DOES NOT WORK!!! See #7868
                // return !ThrottleBiasManager::PrimaryBiasSetSuccessfully();
                return false;
            }

            case CCUControlFaultFlagID::SecondaryThrottleBias:
            {
                // PENDING:(WLF:) DOES NOT WORK!!! See #7868
                // return !ThrottleBiasManager::SecondaryBiasSetSuccessfully();
                return false;
            }

            case CCUControlFaultFlagID::ParameterKey:
            {
                // PENDING: CAP
                return false;
            }

            case CCUControlFaultFlagID::NonVolatileStorageDevice:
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
            case CCUControlFaultFlagID::Number:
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
