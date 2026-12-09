/// CCUControl-specific HMI
///

// Includes
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"

#include "CCUControl.h"
#include "CCUmainPowerMonitor.h"
#include "CCUControlParameters.h"
#include "CCUControlMeasurements.h"
#include "CCUControlAdjustmentsOwner.h"

#include "IlluminationController.h"
#include "StatusLamp.h"
#include "FaultMonitor.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "PowerSupplyManager.h"
#include "AuxiliaryRelayManager.h"
#include "MuxManager.h"
#include "RecordedAddressesReporter.h"
#include "VesselIdentityValidator.h"
#include "Context.h"
#include "Utilities.h"
#include "JetAxesManager.h"
#include "JetShaftSpeedMonitor.h"
#include "JetSetupMaster.h"
#include "JetSetupSlave.h"
#include "AbsoluteSensorBuilder.h"
#include "JetOilMonitor.h"
#include "EmergencyDisengageMonitor.h"
#include "AutopilotController.h"
#include "ErrorController.h"
#include "RemoteErrorControllerData.h"
#include "CombinedPropulsionLineErrorControllerData.h"
#include "RemoteNotificationController.h"
#include "RemoteDemandController.h"
#include "Transfer.h"
#include "GearboxManager.h"
#include "ThrottleManager.h"
#include "EngineStateManager.h"
#include "PropulsionOutputController.h"
#include "PropulsionLineIOExpander.h"
#include "ThrottleBiasManager.h"
#include "RemoteBackupController.h"
#include "JetLocationLamp.h"
#include "MeasurementsBackupManager.h"
#include "HydraulicPowerManager.h"
#include "DIO.h"
#include "Utilities.h"
#include "MutuallyExclusiveGearboxOutputHardware.h"
#include "JetSetupShaftEngagementManager.h"

#include "AVX3Calibration/CCUmainCalibration.h"
#include "AVX3Population/CCUmainPopulation.h"

#include "AVX3SystemTracking/GroupMemberNodeTracker.h"

#include "HJFileSystem/FileSystemManager.h"
#include "HJTypes/Types.h"
#include "HJTypes/Convert.h"
#include "HJIdentity/NodeIdentity.h"
#include "HJNetworkComms/NetworkStack.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/Flags.h"
#include "HamRTime/Collections/Pair.h"
#include "HJDataUtilities/Enum.h"

using namespace HamJet::RTE::Diagnostics;

using namespace HamJet::Drivers;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::DataLink;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;
using HamJet::Characteristics::Identity::NodeIdentity;


namespace AVX3
{
    // Constant Data
    // NOTE: SOLENOID BINDING!!!
    // Get these wrong way round and the boat steering will be inverted!
    const JetAxisSupervisorSTM::HALInterface JetAxesManager::_SteeringHAL =
    {
        HWMap::ADCChannel::ADCSTR,
        HWMap::ADCChannel::ADCMON_POS_PWR,
        HWMap::OutputPin::OutputPOS_PWR_12V,
        HWMap::ConstantCurrentChannel::ConstantCurrentSTR_STBD,
        HWMap::ConstantCurrentChannel::ConstantCurrentSTR_PORT
    };

    // NOTE: SOLENOID BINDING!!!
    // Get these wrong way round and the boat reverse will be inverted!
    const JetAxisSupervisorSTM::HALInterface JetAxesManager::_ReverseHAL =
    {
        HWMap::ADCChannel::ADCREV,
        HWMap::ADCChannel::ADCMON_POS_PWR,
        HWMap::OutputPin::OutputPOS_PWR_12V,
        HWMap::ConstantCurrentChannel::ConstantCurrentREV_UP,
        HWMap::ConstantCurrentChannel::ConstantCurrentREV_DN
    };

    const Function<bool> CCUControl::_IsOverrideableFunction( &IsOverrideable );


    // Local Data
    PropulsionLineLocation CCUControl::_lastReadPosition = PropulsionLineLocation::Unknown;
    bool CCUControl::_positionSwitchIsSetToSingleJet = false;

    // Class Implementation

    CCUControl::CCUControl() :
        LeaderNode( AVX3Types::Group::Support, CCUControlNodeRecord::Version, true,
                    AVX3Types::Group::Vessel, AVX3Types::Group::PropulsionLine,
                    &_IsOverrideableFunction )
    {
        // Initialise the cached value...
        _lastReadPosition = ReadJetPositionSwitch();

        // -----------------------------------------------------------------------------
        // Initialise Adjustments
        // This must be done before the NodeRecord is loaded so that the last Illumination can be loaded before the Parameters are applied.
        CCUControlAdjustmentsOwner::Init();

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        CCUmainCalibration::Init();
        CCUmainPopulation::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ CCUmainCalibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Measurements (just initialises the *class* - doesn't load any Measurements)
        CCUControlMeasurements::Init();

        // PENDING CAP: Potentially temporary. We'll have another look at this soon.
        // Enabled for all CCUControl nodes
        MeasurementsBackupManager::Enable( true );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor & Emergency Disengage Monitor
        CCUmainPowerMonitor::Init();
        EmergencyDisengageMonitor::Init( (HWMap::InputPin)HWMap::ChannelNone, HWMap::InputENG_DISEN );

        // -----------------------------------------------------------------------------
        // Initialise RecordedAddresses request handler with our special function which
        // only responds to requests on our Network 0
        static RecordedAddressesReporter::GetRecordedAddressesFunction getRecordedAddresses( &GetRecordedAddresses );
        RecordedAddressesReporter::Init( HWMap::CANPortCount, &getRecordedAddresses );

        // -----------------------------------------------------------------------------
        // Initialise Indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

        JetLocationLamp::Init( HWMap::OutputOUTLED_BLUE, HWMap::OutputOUTLED_WHITE,
                               HWMap::OutputINLED_BLUE, HWMap::OutputINLED_WHITE );

        // -----------------------------------------------------------------------------
        // Initialise GroupMemberNodeTracker with application type
        GroupMemberNodeTracker::Init( AVX3Types::AppType::CCUControlNode );

        // -----------------------------------------------------------------------------
        // Initialise ...
        JetSetupMaster::Init( CombinedControlModelManager::Instance().SystemModel() );

        auto shouldSendVesselErrors = Function<bool>( [] () { return LeadershipManager::IsLeading( AVX3Types::Group::Vessel ); } );
        const auto makeRemoteFaultCache = []() {
            return RemoteFaultCache( HamJet::SystemAccess::AVX3::NodeTracker::Nodes() );
        };
        static RemoteErrorControllerData remoteErrorControllerData( shouldSendVesselErrors, makeRemoteFaultCache );

        auto shouldSendPropulsionLineErrors = Function<bool>( [] () { return LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ); } );
        const auto makePropulsionLineFaultCache = []() {
            return CombinedPropulsionLineFaultCache( HamJet::SystemAccess::AVX3::NodeTracker::Nodes(),
                                                     HamJet::Characteristics::Identity::NodeIdentity::UnitGUID() );
        };
        static CombinedPropulsionLineErrorControllerData propulsionLineErrorControllerData( shouldSendPropulsionLineErrors, makePropulsionLineFaultCache );

        ErrorController::DataVector errorControllerData( remoteErrorControllerData );
        errorControllerData.Add( propulsionLineErrorControllerData );
        ErrorController::Init( errorControllerData );

        static RemoteNotificationController remoteNotificationController;

        AutopilotController::Init();

        // -----------------------------------------------------------------------------
        // Initialise JetOilMonitor
        static AbsoluteSensorBuilder jhpuOilLevelSensorBuilder;
        static AbsoluteSensorBuilder jhpuOilTemperatureSensorBuilder;
        static AbsoluteSensorBuilder jhpuOilPressureSensorBuilder;
        static AbsoluteSensorBuilder bearingOilLevelSensorBuilder;
        static AbsoluteSensorBuilder bearingOilTemperatureSensorBuilder;
        static AbsoluteSensorBuilder bearingOilPressureSensorBuilder;
        JetOilMonitor::Init( CCUmainPopulation::Status, CCUmainCalibration::Status,
                             JetOilMonitor::JetOilSensorBuilders{ &jhpuOilLevelSensorBuilder, &jhpuOilTemperatureSensorBuilder, &jhpuOilPressureSensorBuilder,
                                                                  &bearingOilLevelSensorBuilder, &bearingOilTemperatureSensorBuilder, &bearingOilPressureSensorBuilder } );

        // Need to Init the Mux BEFORE FaultMonitor so that the PowerMonitor can read the ISLs.
        // NOTE that unlike MOST others, CCU uses a "MUX_IS_REQD" input instead of the more common "MUX_NOREQ" input (i.e. the meaning
        // of a 'Hi' level is opposite). This is the same as the PCU v2.
        // ALSO - we can't use the Micro UART Link as a way of communicating with the Peer about Mux requests as the UART is required for
        // actual Network traffic

        constexpr Flags nonMuxCriticalFaults(
        {
            AVX3Types::CCUControlFaultFlagID::UnitMaturity,
            AVX3Types::CCUControlFaultFlagID::LoadedApplication
        } );

        MuxManager::Init( NodeIdentity::NodeNumber(),
                          HWMap::OutputPin::OutputMUX_REQ, HWMap::InputPin::InputMUX_MON, HWMap::InputPin::InputMUX_IS_REQD,
                          HWMap::InputPin::InputNone, HWMap::OutputPin::OutputNone,
                          nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>(),
                          false );
        // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational' OR
        // entering 'Operational With Non-Critical Faults' with no Mux-Critical Faults present

        // We DO want to track "Mux-Switching" Faults for CCUControl...
        FaultMonitor::Init( true );

        // -----------------------------------------------------------------------------
        // Initialise Engine State Manager for managing the engine state
        EngineStateManager::Init( HWMap::InputPin::InputENG_RUN,
                                  HWMap::CaptureChannel::CaptureENG_RUN,
                                  HWMap::InputPin::InputENG_LOCAL );

        // -----------------------------------------------------------------------------
        // Initialise Throttle Bias Manager
        Voltage potentiometerMaxOutputVoltage = ( (Voltage)CCUmainCalibration::BiasVREF * (Resistance)CCUmainPopulation::BiasPotR ) /
                                                ( (Resistance)CCUmainPopulation::BiasRefRHigh + (Resistance)CCUmainPopulation::BiasPotR );
        CurrentUltraLow currentRange = (CurrentUltraLow)CCUmainPopulation::ThrottleCurrentModeMax - (CurrentUltraLow)CCUmainPopulation::ThrottleCurrentModeMin;
        CurrentUltraLow currentModeSettableMax = ( potentiometerMaxOutputVoltage * currentRange ) / (Voltage)CCUmainCalibration::ThrottleActuatorVREF;

        Voltage voltageModeSettableMax = ( potentiometerMaxOutputVoltage * (Voltage)CCUmainPopulation::ThrottleVoltageModeMax ) /
                                          (Voltage)CCUmainCalibration::ThrottleActuatorVREF;

        static ThrottleBiasActuator primaryThrottleBiasActuator( HWMap::PotentiometerChannel::PotentiometerT_P_BIAS_OUT,
                                                                 HWMap::PotentiometerChannel::PotentiometerT_P_BIAS_MODE,
                                                                 CCUmainPopulation::BiasPotInversion,
                                                                 voltageModeSettableMax,
                                                                 currentModeSettableMax,
                                                                 CCUmainPopulation::ThrottleActuatorVoltageModePotValue,
                                                                 CCUmainPopulation::ThrottleActuatorCurrentModePotValue,
                                                                 (CurrentUltraLow)CCUmainPopulation::ThrottleCurrentModeMin );

        static ThrottleBiasActuator secondaryThrottleBiasActuator( HWMap::PotentiometerChannel::PotentiometerT_S_BIAS_OUT,
                                                                   HWMap::PotentiometerChannel::PotentiometerT_S_BIAS_MODE,
                                                                   CCUmainPopulation::BiasPotInversion,
                                                                   voltageModeSettableMax,
                                                                   currentModeSettableMax,
                                                                   CCUmainPopulation::ThrottleActuatorVoltageModePotValue,
                                                                   CCUmainPopulation::ThrottleActuatorCurrentModePotValue,
                                                                   (CurrentUltraLow)CCUmainPopulation::ThrottleCurrentModeMin );

        ThrottleBiasManager::Init( primaryThrottleBiasActuator, secondaryThrottleBiasActuator );

        // -----------------------------------------------------------------------------
        // Initialise Throttle Manager for managing the engine throttle output
        // Must be done here as its HandleNewParametersLoaded function expects Init to have been called first.
        ThrottleOutputHardware primaryThrottleOutputHardware(
                HWMap::DACChannel::DACT_P_DAC1,
                HWMap::DACChannel::DACT_P_DAC2,
                HWMap::PotentiometerChannel::PotentiometerT_P_BIAS_MODE,
                HWMap::PWMChannel::PWMT_P_DAC_SW,
                HWMap::OutputPin::OutputT_P_BIAS_ON,
                CCUmainPopulation::ThrottleActuatorVoltageModePotValue, CCUmainPopulation::ThrottleActuatorCurrentModePotValue,
                CCUmainPopulation::ThrottleVoltageModeMax,
                CCUmainPopulation::ThrottleCurrentModeMin, CCUmainPopulation::ThrottleCurrentModeMax );

        // There is no Voltage-Divider on this channel - and there NEVER will be...
        ThrottleMonitorHardware primaryThrottleMonitorHardware(
                HWMap::ADCChannel::ADCT_P_MON_OUT_L,
                HWMap::ADCChannel::ADCT_P_MON_OUT_H,
                ResistanceHigh::Minimum,
                ResistanceHigh::Maximum,
                ResistanceHigh::Minimum,
                ResistanceHigh::Maximum,
                HWMap::PulseInChannel::PulseInT_P_MON_FREQ );

        static ThrottleActuatorBuilder primaryThrottleBuilder( primaryThrottleOutputHardware,
                                                               primaryThrottleMonitorHardware );

        ThrottleOutputHardware secondaryThrottleOutputHardware(
                HWMap::DACChannel::DACT_S_DAC1,
                HWMap::DACChannel::DACT_S_DAC2,
                HWMap::PotentiometerChannel::PotentiometerT_S_BIAS_MODE,
                HWMap::PWMChannel::PWMT_S_DAC_SW,
                HWMap::OutputPin::OutputT_S_BIAS_ON,
                CCUmainPopulation::ThrottleActuatorVoltageModePotValue, CCUmainPopulation::ThrottleActuatorCurrentModePotValue,
                CCUmainPopulation::ThrottleVoltageModeMax,
                CCUmainPopulation::ThrottleCurrentModeMin, CCUmainPopulation::ThrottleCurrentModeMax );

        // There is no Voltage-Divider on this channel - and there NEVER will be...
        ThrottleMonitorHardware secondaryThrottleMonitorHardware(
                HWMap::ADCChannel::ADCT_S_MON_OUT_L,
                HWMap::ADCChannel::ADCT_S_MON_OUT_H,
                ResistanceHigh::Minimum,
                ResistanceHigh::Maximum,
                ResistanceHigh::Minimum,
                ResistanceHigh::Maximum,
                HWMap::PulseInChannel::PulseInT_S_MON_FREQ );

        static ThrottleActuatorBuilder secondaryThrottleBuilder( secondaryThrottleOutputHardware,
                                                                 secondaryThrottleMonitorHardware );

        ThrottleManager::Init( HWMap::OutputPin::OutputT_P_PWR_EN, HWMap::OutputPin::OutputT_S_PWR_EN,
                               HWMap::OutputPin::OutputT_P_OUT_EN, HWMap::OutputPin::OutputT_S_OUT_EN,
                               HWMap::OutputPin::OutputT_P_ALT_EN, HWMap::OutputPin::OutputT_S_ALT_EN,
                               primaryThrottleBuilder, secondaryThrottleBuilder,
                               (ResistanceVeryLow)CCUmainPopulation::ThrottleMonitorRShunt );

        // -----------------------------------------------------------------------------
        // Initialise Gearbox Manager for managing the Gearbox commands from the PropulsionOutputController
        static Function engineRPMGetter{ &EngineStateManager::ECUBasedEngineRPM };

        OutputMonitorManager::Init( HWMap::ADCChannel::ADCEG_DRIVE_VSENSE,
                                    (ResistanceSuperLow) CCUmainPopulation::GBDRIVERShunt,
                                    HWMap::OutputPin::OutputGB_DRV,
                                    HWMap::ADCChannel::ADCEG_NEUTRAL_VSENSE,
                                    (ResistanceSuperLow) CCUmainPopulation::GBNEUTRALRShunt,
                                    HWMap::OutputPin::OutputGB_NEUT,
                                    HWMap::ADCChannel::ADCEG_BACKFLUSH_VSENSE,
                                    (ResistanceSuperLow) CCUmainPopulation::GBBACKFLUSHRShunt,
                                    HWMap::OutputPin::OutputGB_BACK );

        GearboxManager::Init( engineRPMGetter );

        static JetSetupShaftEngagementManager jetSetupShaftEngagementInstance {};

        // -----------------------------------------------------------------------------
        // Initialise PropulsionOutputController class to translate Demands to Outputs and Command messages
        // for the GearboxManager and EngineManager.
        PropulsionOutputController::Init();

        // -----------------------------------------------------------------------------
        // Initialise Jet Managers
        // If the Population Status is 'OK', then ALL of the values have been successfully read from the Table and none are defaulted - and
        // therefore MUST be OK for use.
        // If the Population Status is 'Truncated', then ALL of the values have either been successfully read from the Table OR have been
        // defaulted to the correct values for this hardware - and therefore MUST be OK for use.

        JetAxisSupervisorSTM::SensorInterface steering =
        {
            CCUmainPopulation::STRRHigh, CCUmainPopulation::STRRLow,
            // Reference is common to both Steering & Reverse
            CCUmainPopulation::MONPOSPWRRHigh, CCUmainPopulation::MONPOSPWRRLow,
            HWMap::OutputPin::OutputPOS_4TO20
        };
        JetAxisSupervisorSTM::SensorInterface reverse =
        {
            CCUmainPopulation::REVRHigh, CCUmainPopulation::REVRLow,
            // Reference is common to both Steering & Reverse
            CCUmainPopulation::MONPOSPWRRHigh, CCUmainPopulation::MONPOSPWRRLow,
            HWMap::OutputPin::OutputPOS_4TO20
        };

        JetAxesManager::Init( *HAL::ConstantCurrentDevice( HWMap::ConstantCurrentDevice::SOL ),
                              HWMap::OutputSPWR_STR_EN, HWMap::OutputSPWR_REV_EN,
                              CCUmainPopulation::Status, steering, reverse );

        // -----------------------------------------------------------------------------
        // Initialise JetShaftSpeedMonitor
        JetShaftSpeedMonitor::Init( HWMap::CaptureChannel::CaptureSNS_RPM, HWMap::OutputSNS_PWR_12V_RPM );

        static PowerSupplyManager powerSupplyManager( PowerSupplies<1>
        {
            PowerSupply{ PowerSupplyRole::RingCrossBus, HWMap::OutputPin::OutputPWR_EN, ActiveSense::Enable }
        } );
    }

    void CCUControl::NetworkStackDependentInit()
    {
        // Special CCUControl Initialisation:

        // Enable Node Tracker optimisation for this Node
        static AddressBook addressBook( NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ),
                                        NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
        NodeTracker::EnableAddressBookOptimisation( addressBook );

        // ONLY send on Network 0 to mimic JCU action - the other Node sends on Network 1 (its Network 0)
        JetAxesManager::Configure( NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) );
    }

    const CCUControlNodeRecord::BindingSection::PropulsionLineSection::PropulsionControllerData* CCUControl::FindPropulsionLine(
        const CCUControlNodeRecord::BindingSection& binding,
        PropulsionLineLocation location )
    {
        for ( uint_fast8_t i = 0; i < binding.PropulsionLineCount; i++ )
        {
            const auto& propulsionLine = binding.PropulsionLine[i].PropulsionController;
            if ( propulsionLine.Location == location )
            {
                return &( propulsionLine );
            }
        }

        // Not found
        return nullptr;
    }


    bool CCUControl::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumAdvancedControllerCount <= SystemConstraints::MaximumAdvancedControllers,
                       "Node record constraints exceed System Constraints" );

        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumVesselIOExpanderCount <= SystemConstraints::MaximumVesselIOExpanders,
                       "Node record constraints exceed System Constraints" );

        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumPropulsionLineCount <= SystemConstraints::MaximumPropulsionLines,
                       "Node record constraints exceed System Constraints" );

        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumPropulsionLineCount == CCUControlNodeRecord::ParametersSection::MaximumJetOffsetsCount,
                       "Node record maximum Propulsion Line counts mismatch" );

        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumAreaCount <= SystemConstraints::MaximumAreas,
                       "Node record constraints exceed System Constraints" );

        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumControlStationCount <= SystemConstraints::MaximumControlStations,
                       "Node record constraints exceed System Constraints" );

        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumOperatingPositionCount <= SystemConstraints::MaximumOperatingPositions,
                       "Node record constraints exceed System Constraints" );

        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumStandardControlSetCount <= SystemConstraints::MaximumStandardControlSets,
                       "Node record constraints exceed System Constraints" );

        static_assert( CCUControlNodeRecord::BindingSection::
                       MaximumThreeAxisControlSetCount <= SystemConstraints::MaximumThreeAxisControlSets,
                       "Node record constraints exceed System Constraints" );

        static_assert( CCUControlNodeRecord::BindingSection::OperatingPositionSection::OperatorHMISection::
                        MaximumGearboxInputCount <= SystemConstraints::MaximumGearboxInputsPerOperatingPosition,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Validate Identity
            PerformNodeRecordContentCheck( nodeRecordIsValid, VesselIdentityValidator::VesselKeyMatchesGUID( _nodeRecord.Vessel.Identity.VesselKey ),
                                           "Unsupported: Vessel Key doesn't match Vessel Identifier" );

            // Validate Binding
            PerformNodeRecordContentCheck( nodeRecordIsValid, RemoteModelIsValid( _nodeRecord.Binding ),
                                           "Unsupported: Remote Model" );

            // Validate Parameters
            // PENDING: Magic number:
            constexpr uint8_t maximumCurveID = 6;
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                          ( _nodeRecord.Parameters.StandardControl.HelmWheelCurveId <= maximumCurveID ),
                                          "Unsupported: HelmWheelCurveId > 6" );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                          ( _nodeRecord.Parameters.StandardControl.HelmJoystickCurveId <= maximumCurveID ),
                                          "Unsupported: HelmJoystickCurveId > 6" );
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                          ( _nodeRecord.Parameters.StandardControl.HelmTillerCurveId <= maximumCurveID ),
                                          "Unsupported: HelmTillerCurveId > 6" );

            // NOTE: FFS Interface is not currently supported on Hybrid or Electric vessels - but that's not currently supported for AVXexpress...

            if ( _nodeRecord.Parameters.HMI.NightVisionModeIsAllowed )
            {
                // Night Vision Mode currently only supported on Non-Hybrid Singles and Twin Jets
                // PENDING:-NVIS: This is likely to change in the future...
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                    _nodeRecord.Binding.PropulsionLineCount <= 2,
                    "Unsupported: NVIS Mode on more than Twin Jet Configuration" );

                // NOTE: NVIS Mode is not currently supported on Hybrid or Electric vessels - but that's not currently supported for AVXexpress...
            }

            // Validate JetAxisController Parameters
            {
                auto& jetAxisController = _nodeRecord.Parameters.PropulsionLine.JetAxisController;
                // PENDING:(WLF:) At this stage, we assume Steering & Reverse are ALWAYS fitted for CCU
                // May need to confirm with Systems...
                JetAxisPositionParameterData steering = { true };
                JetAxisPositionParameterData reverse = { true };

                steering.Kp = jetAxisController.SteeringPosition.Kp;
                steering.Kd = jetAxisController.SteeringPosition.Kd;
                steering.N = jetAxisController.SteeringPosition.N;
                steering.IMax = jetAxisController.SteeringPosition.IMax;
                steering.IThreshold = jetAxisController.SteeringPosition.IThreshold;
                steering.ISlewLimit = jetAxisController.SteeringPosition.ISlewLimit;
                steering.ErrorThreshold = jetAxisController.SteeringPosition.ErrorThreshold;
                steering.OpenLoopCurrent = jetAxisController.SteeringPosition.OpenLoopCurrent;
                steering.OpenLoopPulseTime = jetAxisController.SteeringPosition.OpenLoopPulseTime;
                steering.GiveUpOnUnachievedPositionTime = jetAxisController.SteeringPosition.GiveUpOnUnachievedPositionTime;
                steering.SolenoidPolarityInversion = jetAxisController.SteeringPosition.SolenoidPolarityInversion;
                steering.PositionSensorPolarityInversion = jetAxisController.SteeringPosition.PositionSensorPolarityInversion;
                steering.StuckTimeout = jetAxisController.SteeringPosition.StuckTimeout;

                reverse.Kp = jetAxisController.ReversePosition.Kp;
                reverse.Kd = jetAxisController.ReversePosition.Kd;
                reverse.N = jetAxisController.ReversePosition.N;
                reverse.IMax = jetAxisController.ReversePosition.IMax;
                reverse.IThreshold = jetAxisController.ReversePosition.IThreshold;
                reverse.ISlewLimit = jetAxisController.ReversePosition.ISlewLimit;
                reverse.ErrorThreshold = jetAxisController.ReversePosition.ErrorThreshold;
                reverse.OpenLoopCurrent = jetAxisController.ReversePosition.OpenLoopCurrent;
                reverse.OpenLoopPulseTime = jetAxisController.ReversePosition.OpenLoopPulseTime;
                reverse.GiveUpOnUnachievedPositionTime = jetAxisController.ReversePosition.GiveUpOnUnachievedPositionTime;
                reverse.SolenoidPolarityInversion = jetAxisController.ReversePosition.SolenoidPolarityInversion;
                reverse.PositionSensorPolarityInversion = jetAxisController.ReversePosition.PositionSensorPolarityInversion;
                reverse.StuckTimeout = jetAxisController.ReversePosition.StuckTimeout;

                // NOTE that the message must be less than HJProtocol::TextDiagnostic::TextCapacity (which is 221 - so don't panic)
                PerformNodeRecordContentCheck( nodeRecordIsValid, (JetAxesManager::ParametersAreSupported( steering, reverse )),
                                               "JetAxesManager: Unsupported Steering/Reverse Parameters" );
            }
            {
                auto& jetShaftSpeed = _nodeRecord.Parameters.PropulsionLine.JetShaftSpeed;
                // NOTE that the message must be less than HJProtocol::TextDiagnostic::TextCapacity (which is 221 - so don't panic)
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               (JetShaftSpeedMonitor::ParametersAreSupported( jetShaftSpeed.ShaftSpeedInputIsFitted,
                                                                                              jetShaftSpeed.ShaftSpeedInput.FeatureCount )),
                                               "JetShaftSpeedMonitor: Unsupported Jet Shaft Speed Parameters" );
            }
            PerformNodeRecordContentCheck( nodeRecordIsValid,
                                           ( JetOilMonitor::ParametersAreSupported( _nodeRecord.Parameters.PropulsionLine.JetOilStatus ) ),
                                           "JetOilMonitor: Unsupported Jet Oil Status Parameters" );
            // Validate ThrottleManager Parameters
            const auto& engineInterfaceParameters = _nodeRecord.Parameters.PropulsionLine.EngineInterface;
            {
                const ThrottleManagerParameterData throttleManagerParameterData
                {
                    ThrottleParameterData{ engineInterfaceParameters.PrimaryThrottle },
                    ThrottleParameterData{ engineInterfaceParameters.SecondaryThrottle },
                    engineInterfaceParameters.ThrottleOutput.Minimum,
                    engineInterfaceParameters.ThrottleOutput.Maximum,
                    engineInterfaceParameters.ThrottleOutput.IdleSwitchThreshold,
                    engineInterfaceParameters.ThrottleOutput.HighThrottleThreshold
                };

                const auto& engineInterfaceConfiguration = _nodeRecord.Configuration.EngineInterface;
                const ThrottleManagerConfigurationData throttleManagerConfigurationData
                {
                    engineInterfaceConfiguration.UseInternalThrottleSwitching,
                    engineInterfaceConfiguration.SecondaryThrottleOutputIsFitted,
                    engineInterfaceConfiguration.PrimaryAndSecondaryThrottlesAreSimultaneous,
                    engineInterfaceConfiguration.ThrottleSelectIsWiredToIncrementDecrement,
                    engineInterfaceConfiguration.PrimaryThrottleOutputType,
                    engineInterfaceConfiguration.SecondaryThrottleOutputType
                };

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               ThrottleManager::ThrottleParametersAreSupported( throttleManagerParameterData,
                                                                                                throttleManagerConfigurationData ) );
            }
            {
                // Currently there are no Engine State Manager Parameters to check
                EngineStateManagerParameterData engineStateManagerParameterData;

                EngineStateManagerConfigurationData engineStateManagerConfigurationData;
                engineStateManagerConfigurationData.EngineSpeedInputIsFitted = _nodeRecord.Configuration.EngineInterface.EngineSpeedInputIsFitted;
                engineStateManagerConfigurationData.EngineStateInputIsFitted = _nodeRecord.Configuration.EngineInterface.EngineStateInputIsFitted;

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               EngineStateManager::ParametersAreSupported( engineStateManagerParameterData,
                                                                                           engineStateManagerConfigurationData ) );
            }

            // This should always be found, but we can't crash on bad data. Fortunately, we're in just the right place to report it.
            const auto* plocalBinding = FindPropulsionLine( _nodeRecord.Binding, _nodeRecord.Context.Local.Location );
            PerformNodeRecordContentCheck( nodeRecordIsValid, ( plocalBinding != nullptr ),
                                           "Binding for the Local Propulsion Line was not found" );
            if ( plocalBinding != nullptr )
            {
                HydraulicPowerManagerConfiguration hydraulicPowerManagerConfigurationData
                {
                    // PENDING - IPA - AVX Express Hybrid/Electric:
                    VesselPropulsionType::InternalCombustion,
                    plocalBinding->GearboxIsFitted,
                    _nodeRecord.Configuration.Local.HydraulicPowerDetectionMethod
                };

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               HydraulicPowerManager::ParametersAreSupported( hydraulicPowerManagerConfigurationData ) );
            }

            const auto& gearboxInterface = _nodeRecord.Configuration.GearboxInterface;
            const auto& engineInterface = _nodeRecord.Configuration.EngineInterface;
            const auto& relayParameters = _nodeRecord.Parameters.PropulsionLine.Relay;
            const OutputFunction configurableOutputs[]
            {
                gearboxInterface.DriveSolenoidOutputFunction,
                gearboxInterface.NeutralSolenoidOutputFunction,
                gearboxInterface.BackflushSolenoidOutputFunction,
                engineInterface.EngineStartInterlockOutputFunction,
                engineInterface.ThrottleIncrementOutputFunction,
                engineInterface.ThrottleDecrementOutputFunction,
                engineInterface.ThrottleSelectSwitchOutputFunction,
                relayParameters.IdleSwitch1OutputFunction
            };

            const InputFunction configurableInputs[]
            {
                gearboxInterface.Feedback1InputFunction,
                gearboxInterface.Feedback2InputFunction,
                gearboxInterface.ShiftInhibit1InputFunction,
            };

            if ( ( plocalBinding != nullptr ) && plocalBinding->GearboxIsFitted )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               std::any_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                            Utilities::IsGearboxOutputFunction ),
                                               "Unsupported: Gearbox is Fitted but no Outputs configured to any of the Gearbox Functions" );

                if ( plocalBinding->GearboxBackflushIsFitted )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                                Utilities::IsEqual( OutputFunction::BackflushGearboxSolenoid ) ),
                                                   "Unsupported: Gearbox Backflush is Fitted but no Outputs configured" );
                }

                // Currently there is no Gearbox Manager Configuration information in the Node Record to check for the CCU
                GearboxManagerConfigurationData gearboxManagerConfigurationData;
                gearboxManagerConfigurationData.InputShaftIsCoupledToElectricMachine = false;

                GearboxManagerParameterData gearboxManagerParameterData;
                gearboxManagerParameterData.RemoteDriveIdleThrottleJack = _nodeRecord.Parameters.PropulsionLine.GearboxInterface.Limits.RemoteDriveIdleThrottleJack;
                gearboxManagerParameterData.ThrottleOutputDisengageLimit = _nodeRecord.Parameters.PropulsionLine.GearboxInterface.Limits.ThrottleOutputDisengageLimit;


                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               GearboxManager::ParametersAreSupported( gearboxManagerParameterData,
                                                                                       gearboxManagerConfigurationData ) );

                // PENDING: This check is currently also in Field Support. Consider removing.
                // In the case that there is Feedback and the Simulated Feedback times are Fitted, it's a logical error that is now impossible
                // in FieldSupport (they are disabled) but the Node App couldn't care less - we don't even look at them when Feedback is Fitted.
                // In the case that the Simulated Feedback times are NotFitted but needed, it might be incorrect but we will just report
                // Feedback immediately (equivalent to setting these explicitly to 0).
                // So this check is very much of the type where it could probably be just in FieldSupport, as the issue is communicating
                // the ambiguity to the FSE (or handling it on their behalf), and not actually protecting the Node App.
                if ( std::any_of( std::begin( configurableInputs ), std::end( configurableInputs ), Utilities::IsGearboxInputFunction ) )
                {
                    // Cannot use Simulated Feedback: Both should be set to NotFitted.
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   !IsInRange( _nodeRecord.Configuration.GearboxInterface.SimulatedFeedbackEngageTime ) &&
                                                   !IsInRange( _nodeRecord.Configuration.GearboxInterface.SimulatedFeedbackDisengageTime ),
                                                   "Unsupported: Simulated Engage/Disengage Times with actual Gearbox Feedback" );
                }
                else
                {
                    // Simulated Feedback
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   IsInRange( _nodeRecord.Configuration.GearboxInterface.SimulatedFeedbackEngageTime ) &&
                                                   IsInRange( _nodeRecord.Configuration.GearboxInterface.SimulatedFeedbackDisengageTime ),
                                                   "Unsupported: Must specify Engage/Disengage Times with Simulated Gearbox Feedback" );
                }
            }

            {
                const MutuallyExclusiveGearboxOutputHardware::OutputConfiguration mutuallyExclusiveOutputs[]
                {
                    {
                        gearboxInterface.DriveSolenoidOutputFunction,
                        gearboxInterface.DriveSolenoidActiveState,
                        gearboxInterface.DriveSolenoidPulseTime
                    },
                    {
                        gearboxInterface.NeutralSolenoidOutputFunction,
                        gearboxInterface.NeutralSolenoidActiveState,
                        gearboxInterface.NeutralSolenoidPulseTime
                    },
                    {
                        gearboxInterface.BackflushSolenoidOutputFunction,
                        gearboxInterface.BackflushSolenoidActiveState,
                        gearboxInterface.BackflushSolenoidPulseTime
                    },
                };
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               MutuallyExclusiveGearboxOutputHardware::ParametersAreSupported( mutuallyExclusiveOutputs ) );
            }
        }
        return nodeRecordIsValid;
    }

    Key32 CCUControl::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return Key32::None;
    }

    // NOTE that this is ALWAYS called whenever we try to Load a Node Record (i.e. during Main Task initialisation AND by the System Membership
    // when a new Node Record has been retrieved from our glorious Leader) - regardless of the validity or correctness of that Node Record, or
    // even of its very existence.
    // This is to give any dependent classes a chance to revert to defaults if the Node Record is missing or in some way invalid.
    // Use NodeRecordExists() and/or NodeRecordContentIsValid() to check the status of the Node Record where necessary.
    void CCUControl::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        // Do this BEFORE Measurements as for CCUControl some Measurements are validated against values loaded from Parameters
        CCUControlParameters::Init();

        // We checked while validating parameters that JetShaftFeatureCount is in range, so the cast below is safe
        JetShaftSpeedMonitor::Configure( CCUControlParameters::ShaftSpeedInputIsFitted(),
                                         static_cast<uint_fast8_t>( CCUControlParameters::JetShaftFeatureCount() ),
                                         CCUControlParameters::ShaftSpeedPowerIs12V() );

        if ( NodeRecordExists() )
        {
            bool isSingleJetSystem = ( Binding().PropulsionLineCount == 1 );

            RemoteDemandController::SetSingleJetSystem( isSingleJetSystem );
            Transfer::SetSwayInputIsFitted( !isSingleJetSystem );
        }

        // Not Supported here (yet)
        PropulsionLineIOExpander::Enable( false );

        DIO::Configure(
            FixedSizeArray(
            {
                // Gearbox Feedback (CCU has 1/2 not D/N/B): These are just GPIO Inputs off the same source, so aren't Mux Dependent.
                // See sheet 20 of the CCU (117904D2_AVX3_CCU) schematic.
                DIO::InputConfiguration
                {
                    HWMap::InputPin::InputGB_FB1,
                    false,
                    PropulsionControlParameters::GearboxFeedback1InputFunction(),
                    PropulsionControlParameters::GearboxFeedback1ActiveState()
                },
                DIO::InputConfiguration
                {
                    HWMap::InputPin::InputGB_FB2,
                    false,
                    PropulsionControlParameters::GearboxFeedback2InputFunction(),
                    PropulsionControlParameters::GearboxFeedback2ActiveState()
                },
                // Shift Inhibit (just the one on the CCU): Same setup as the Gearbox Feedback.
                DIO::InputConfiguration
                {
                    HWMap::InputPin::InputSHIFT_INHIBIT,
                    false,
                    PropulsionControlParameters::ShiftInhibit1InputFunction(),
                    PropulsionControlParameters::ShiftInhibit1ActiveState()
                },
                // IMPORTANT: DIO is currently critically sized, if adding any more inputs here you need to check the maximum input count
            } ),
            FixedSizeArray(
            {
                // Gearbox Solenoid Drivers: These are Mux Dependent, attempting to write these without the Mux will fail, as there is
                // only one GPIO expander device and losing the Mux severs the bus.
                // See sheet 11 of the CCU (117904D2_AVX3_CCU) schematic.
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputGB_DRV,
                    true,
                    PropulsionControlParameters::GearboxDriveOutputFunction(),
                    PropulsionControlParameters::GearboxDriveOutputActiveState(),
                    PropulsionControlParameters::GearboxDrivePulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputGB_NEUT,
                    true,
                    PropulsionControlParameters::GearboxNeutralOutputFunction(),
                    PropulsionControlParameters::GearboxNeutralOutputActiveState(),
                    PropulsionControlParameters::GearboxNeutralPulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputGB_BACK,
                    true,
                    PropulsionControlParameters::GearboxBackflushOutputFunction(),
                    PropulsionControlParameters::GearboxBackflushOutputActiveState(),
                    PropulsionControlParameters::GearboxBackflushPulseTime()
                },
                // Idle Switch (just the one on the CCU): On the same "EG" chip as the Gearbox Solenoid Drivers above.
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputTH_IDLE_SW,
                    true,
                    PropulsionControlParameters::IdleSwitch1OutputFunction(),
                    PropulsionControlParameters::IdleSwitch1ActiveState(),
                    PropulsionControlParameters::IdleSwitch1PulseTime()
                },
                // Throttle Inc/Dec/Select: Same deal again with the Mux.
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputTH_INC_SW,
                    true,
                    PropulsionControlParameters::ThrottleIncrementOutputFunction(),
                    PropulsionControlParameters::ThrottleIncrementOutputActiveState(),
                    PropulsionControlParameters::ThrottleIncrementPulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputTH_DEC_SW,
                    true,
                    PropulsionControlParameters::ThrottleDecrementOutputFunction(),
                    PropulsionControlParameters::ThrottleDecrementOutputActiveState(),
                    PropulsionControlParameters::ThrottleDecrementPulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputTH_SELECT,
                    true,
                    PropulsionControlParameters::ThrottleSelectSwitchOutputFunction(),
                    PropulsionControlParameters::ThrottleSelectSwitchActiveState(),
                    PropulsionControlParameters::ThrottleSelectSwitchPulseTime()
                },
                // Engine Start Enable: On the same "EG" chip again
                // Note that the pin is internally "Engine Start Enable" which seems different than the external "Engine Start Interlock" name.
                // DIO always writes sense aware assuming that "active" means "closed", which is the normal convention.
                // This pin however is inverted in HAL, Hardware, AND the Active State of the original function was Open.
                // Fortunately, even though it has some extra flips along the way, it all works out and can still be treated normally here.
                // From Hayden: "When ENG_START_EN# is driven low the MOSFETS turn on and short ENG_START_1 to ENG_START_2,
                // effectively closing the switch. When ENG_START_EN# is driven high, the switch is open."
                // HAL::WritePin(HWMap::OutputPin::OutputENG_START_EN, true, true) -> Closed Contact, and
                // HAL::WritePin(HWMap::OutputPin::OutputENG_START_EN, false, true) -> Open Contact, which ends up being just like normal.
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputENG_START_EN,
                    true,
                    PropulsionControlParameters::EngineStartInterlockOutputFunction(),
                    PropulsionControlParameters::EngineStartInterlockActiveState(),
                    PropulsionControlParameters::EngineStartInterlockPulseTime()
                }
                // IMPORTANT: DIO is currently critically sized, if adding any more outputs here you need to check the maximum output count
            } ),
            // Remote DIO is not supported in AVXexpress (yet)
            HamJet::RTE::Collections::Span<const DIO::RemoteIOConfiguration*>{ nullptr, nullptr }
        );

        // -----------------------------------------------------------------------------
        // Load Measurements
        // For CCUControl must be done AFTER Parameters
        // At this point, NewVesselKeyDetected() has been called if we have switched vessels.
        // CCU's also need to know if they have switched Propulsion-Lines.
        if ( NodeRecordExists() )
        {
            // Node Record status is "Valid"
            // Call 'Setup()' from the valid Node Record. This will detect changes and wipe Measurements if necessary...
            CCUControlMeasurements::Setup( NodeIdentity::NodeNumber(), Context().Local.Location );
        }
        else
        {
            // Node Record status is "Invalid" or "Unknown"
            // Call base 'Setup()' with just our Node Number. This will still load/default Measurements but will leave any saved Setup intact...
            CCUControlMeasurements::Setup( NodeIdentity::NodeNumber() );
        }
        Measurements::Load();

        // -----------------------------------------------------------------------------
        // Load Adjustments
        // For CCUControl must be done AFTER the Node Record (it uses 'Context')
        CCUControlAdjustmentsOwner::Load();

        // Call this AFTER BOTH Parameters and Adjustments have been Init'ed and Loaded
        CCUControlAdjustmentsOwner::CheckAdjustments();
    }

    CCUControlNodeRecord::BindingSection& CCUControl::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<CCUControlNodeRecord, CCUControlNodeRecord::BindingSection>();
    }

    CCUControlNodeRecord::ConfigurationSection& CCUControl::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<CCUControlNodeRecord, CCUControlNodeRecord::ConfigurationSection>();
    }

    CCUControlNodeRecord::ContextSection& CCUControl::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<CCUControlNodeRecord, CCUControlNodeRecord::ContextSection>();
    }

    CCUControlNodeRecord::ParametersSection& CCUControl::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<CCUControlNodeRecord, CCUControlNodeRecord::ParametersSection>();
    }

    CCUControlNodeRecord::ExpectedUnitsSection& CCUControl::ExpectedCrossBusUnits()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetExpectedUnits<CCUControlNodeRecord, CCUControlNodeRecord::ExpectedUnitsSection>();
    }

    // Determine whether the CCUControl is override-able or not.
    bool CCUControl::IsOverrideable()
    {
        bool overrideable = false;

        if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            // Checks for the active CCUControl node to become override-able
            if ( !GroupMemberNodeTracker::AllMembersOverrideable() )
            {
                // Not all members are override-able, which means we are not override-able
                overrideable = false;
            }
            else if ( (OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonFunctional) ||
                      (OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonParticipating) )
            {
                overrideable = true;
            }
            else
            {
                // Node is Operational - check InControlSet and API state
                //
                if ( (Transfer::ControlSetInControl() != nullptr) &&
                     (Transfer::ControlSetInSafeState( *Transfer::ControlSetInControl() ) == Transfer::ControlSetState::Unsafe) )
                {
                    // In Control Standard Control Set Throttle Levers must be idle and Reverse Duct Levers must be zero to become override-able,
                    // OR In Control Three Axis Control Set must be Centered,
                    // OR the Control-Set In-Control is unsupported (must be override-able so that this can be corrected)
                    overrideable = false;
                }
                else if ( AutopilotController::IsEngaged() )
                {
                    // Autopilot must not be engaged to become override-able
                    overrideable = false;
                }
                else if ( RemoteBackupController::IsActiveOnAnyPropulsionLine() )
                {
                    // Remote backup control must not be active for all propulsion lines
                    overrideable = false;
                }
                else if ( IsValid( ThrottleManager::ThrottleOutput() ) &&
                          !PropulsionOutputController::EngineThrottleIsIdle() )
                {
                    // Throttle must be Not Fitted, Unknown, in Error or at idle to be over-ridable. If it is
                    // valid and not at idle then it is not over-ridable.
                    overrideable = false;
                }
                else if ( ( GearboxManager::Gear() == GearboxState::Drive ) ||
                          ( GearboxManager::Gear() == GearboxState::Backflush ) )
                {
                    // Gearbox must not be in Drive or Backflush to be over-ridable
                    overrideable = false;
                }
                else
                {
                    // Passed all the checks! we are override-able
                    overrideable = true;
                }
            }
        }
        else
        {
            // If this Node isn't the active Vessel Leader, then IsOverrideable is true
            overrideable = true;
        }

        return overrideable;
    }


    bool CCUControl::HandleUnitContextRequest( NetworkPortReference sourceNetwork,
                                               ISO11783Protocol::Address sourceAddress,
                                               ISO11783Protocol::AcknowledgementMessage& ack )
    {
        // There are no fields that need to be set for this Request,
        // so don't even bother unpacking the parameter pair fields

        // The UnitContext message reports Propulsion Line Location in terms of System Context
        // so we must translate from P-Line Location to System Context to pack into UnitContext
        AVX3Types::SystemContext context = Utilities::ConvertToSystemContext( Context::PropulsionLineLocation() );

        // Send out
        HamJet::Protocols::AVX3Protocol::UnitContext message(context);
        // Send an Ack if we fail to send the Unit Context message
        return !NetworkService::Send( &message, sourceNetwork, sourceAddress );
    }


    void CCUControl::JetSetupCommandThyself( uint32_t pgn, const BaseProtocol::BaseParameterPairs& parameterPairs,
                                             NMEA2000Protocol::AcknowledgeGroupFunction& ack )
    {
        if ( pgn == AVX3Protocol::PGNumber::PGNJetSetup )
        {
            (void)JetSetupSlave::HandleJetSetupCommand( static_cast<const AVX3Protocol::JetSetupParameterPairs&>( parameterPairs ), ack );
        }
        else if ( pgn == AVX3Protocol::PGNumber::PGNJetSetupAxisMeasurements )
        {
            (void)CCUControlMeasurements::HandleJetSetupAxisMeasurementsCommand(
                                                    static_cast<const AVX3Protocol::JetSetupAxisMeasurementsParameterPairs&>(parameterPairs), ack );
        }
        else
        {
            _DEBUG_ASSERT_INFO_( false, "Unhandled Jet-Setup Command PGN - Code extension required!" );
        }
    }

    bool CCUControl::GetRecordedAddresses( HWMap::CANPort port,
                                           uint8_t portIndex,
                                           NetworkPortReference sourceNetwork,
                                           RecordedAddressesReporter::AddressArray& recordedAddresses,
                                           uint8_t& recordedAddressesCount )
    {
        bool canReply = false;

        recordedAddressesCount = 0;

        if ( sourceNetwork != NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) )
        {
            // Do nothing - only reply to requests on (our) Network 0, because our direct connected CAN cross buses is our Network 0.
            // However, our Network 0 may be either referred to as either Network 0 or Network 1 by the Support Tool,
            // so only replying on our Network 0 lets the Support Tool figure out the fully qualified Network Addresses
        }
        else
        {
            if ( NodeMonitor::RecorderIsAvailableForPort( port ) )
            {
                recordedAddressesCount = NodeMonitor::GetActiveAddresses( recordedAddresses, SystemConstraints::MaximumNodeAddressesPerBus, port, portIndex );
                canReply = true;
            }
        }
        return canReply;
    }

    uint8_t CCUControl::GetCrossBusAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        // Get all addresses we can see from all Port Indexes on CrossBus port.

        uint8_t addressesOnPortIndex0 = NodeMonitor::GetActiveAddresses( recordedAddresses, SystemConstraints::MaximumNodeAddressesPerBus,
                                                                       HamJet::Drivers::HWMap::CANPort::CrossBus, 0 );

        uint8_t addressesOnPortIndex1 = 0;
        if ( addressesOnPortIndex0 < SystemConstraints::MaximumNodeAddressesPerBus )
        {
            addressesOnPortIndex1 = NodeMonitor::GetActiveAddresses( recordedAddresses + addressesOnPortIndex0, SystemConstraints::MaximumNodeAddressesPerBus,
                                                                   HamJet::Drivers::HWMap::CANPort::CrossBus, 1 );
        }
        else
        {
            _DEBUG_ASSERT_INFO_( false, "Too many addresses on CrossBus!" );
        }

        return addressesOnPortIndex0 + addressesOnPortIndex1;
    }

    PropulsionLineLocation CCUControl::ReadJetPositionSwitch()
    {
        //                  JET_POS#
        // Jet      SW       4-2-1
        // -----------------------
        // Single   0        H H H
        // -        1        H H L
        // SO       2        H L H
        // SI       3        H L L
        // C        4        L H H
        // PI       5        L H L
        // PO       6        L L H
        // -        7        L L L
        //
        // These are all defined as ACTIVE LOW in the HAL.
        //

        PropulsionLineLocation location = PropulsionLineLocation::Unknown;
        bool jetPos4, jetPos2, jetPos1;

        if ( HAL::ReadPin( HWMap::InputJET_POS4, jetPos4, true ) &&
             HAL::ReadPin( HWMap::InputJET_POS2, jetPos2, true ) &&
             HAL::ReadPin( HWMap::InputJET_POS1, jetPos1, true ) )
        {
            uint_fast8_t result = ( jetPos4 ? 4 : 0 ) + ( jetPos2 ? 2 : 0 ) + ( jetPos1 ? 1 : 0 );

            _positionSwitchIsSetToSingleJet = ( result == 0 );

            switch ( result )
            {
            case 0:
            case 4:
                // Single Jet and Centre
                location = PropulsionLineLocation::Centre;
                break;
            case 2:
                location = PropulsionLineLocation::StarboardOuter;
                break;
            case 3:
                location = PropulsionLineLocation::StarboardInner;
                break;
            case 5:
                location = PropulsionLineLocation::PortInner;
                break;
            case 6:
                location = PropulsionLineLocation::PortOuter;
                break;
            default:
                break;
            }
        }
        return location;
    }

    void CCUControl::CheckJetPositionSwitch()
    {
        // Update the cached value...
        _lastReadPosition = ReadJetPositionSwitch();

        if ( !OperatingConditionManager::IsOperational() )
        {
            // Whenever this gets read and we're NOT Operational - Update the RingDriver of its expected 'Status' based on the Position Switch.
            // This allows the switches to all get set correctly on an unbound system without needing to power-cycle.
            // In the context of CCU, the following are RingStatus meanings:
            //      - Working = Ring is not faulty and there is no need to bridge (PO and Single(C) don't bridge)
            //      - Broken = Ring is faulty and bridging happens (PO and Single(C) bridge)
            //      - Forced Break = ALWAYS bridge and never check for Faults (ALL except PO and Single(C))
            RingDriver* pcanRingDriver = HAL::RingPort(HWMap::RingPort::CrossBus);
            if ( _positionSwitchIsSetToSingleJet ||
                 ( _lastReadPosition == PropulsionLineLocation::PortOuter ) ||
                 ( _lastReadPosition == PropulsionLineLocation::Unknown ) )
            {
                pcanRingDriver->SetRingStatus( RingDriverDiagnostics::RingStatus::Working );
            }
            else
            {
                pcanRingDriver->SetRingStatus( RingDriverDiagnostics::RingStatus::ForcedBreak );
            }
        }
    }

}
// namespace AVX3


// PENDING - Find a nicer way of doing this (e.g. pass NodeIdentity a functor that will return the node number)
NodeNumber HamJet::Characteristics::Identity::NodeIdentity::ReadNodeNumber()
{
    bool bNotA;
    if ( HAL::ReadPin( HWMap::InputBNOTA, bNotA ) )
    {
        return ( static_cast<HJTypes::NodeNumber>( bNotA ? 1 : 0 ) );
    }
    return NodeNumber::Invalid;
}
