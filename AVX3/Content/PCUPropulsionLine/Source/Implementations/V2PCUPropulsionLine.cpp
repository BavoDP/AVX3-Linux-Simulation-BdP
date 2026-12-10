/// PCUPropulsionLine-v2-specific HMI
///

// Includes
#include "Generated/HWMap.h"

#include "AuxiliaryRelayManager.h"
#include "BatteryInputManager.h"
#include "EmergencyDisengageMonitor.h"
#include "EngineStateManager.h"
#include "ErrorController.h"
#include "Context.h"
#include "FaultMonitor.h"
#include "FeedbackManager.h"
#include "GearboxManager.h"
#include "HydraulicPowerManager.h"
#include "InterlockOverrideMonitor.h"
#include "JetSetupMaster.h"
#include "LeadershipManager.h"
#include "MuxManager.h"
#include "OperatingConditionManager.h"
#include "PCULocalUnitIdentityReporter.h"
#include "PCUmainPowerMonitor.h"
#include "PCUPropulsionLine.h"
#include "PCUPropulsionLineAdjustmentsOwner.h"
#include "PCUPropulsionLineMeasurements.h"
#include "PCUPropulsionLineParameters.h"
#include "PerformanceMonitor.h"
#include "PowerSupplyManager.h"
#include "PropulsionLineErrorControllerData.h"
#include "PropulsionOutputController.h"
#include "StatusLamp.h"
#include "SystemPowerManager.h"
#include "ThrottleBiasManager.h"
#include "ThrottleManager.h"
#include "DIO.h"
#include "AIO.h"
#include "PropulsionLineIOExpander.h"
#include "Utilities.h"
#include "MutuallyExclusiveGearboxOutputHardware.h"
#include "Bounds.h"
#include "JetSetupShaftEngagementManager.h"
#include "FFSController.h"

#include "Generated/NetworkMap.h"
#include "HJNetworkComms/NetworkStack.h"
#include "PropulsionLineFrameFilters.h"

#include "AVX3SystemTracking/GroupMemberNodeTracker.h"
#include "AVX3Population/PCUmainV2Population.h"
#include "AVX3Calibration/PCUmainV2Calibration.h"
#include "AVX3SystemModel/Caster.h"

#include "HJTypes/Convert.h"

#include "HJDataLinkComms/NodeMonitor.h"

#include "HJIdentity/NodeIdentity.h"
#include "HJDataUtilities/Enum.h"

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/Pair.h"

using HamJet::Characteristics::Identity::NodeIdentity;

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::DataLink;
using namespace HamJet::Models;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;


namespace AVX3
{
    // Class Implementation
    const Function<bool> PCUPropulsionLine::_IsOverrideableFunction( &IsOverrideable );

    PCUPropulsionLine::PCUPropulsionLine() :
        LeaderNode( AVX3Types::Group::Vessel, PCUPropulsionLineNodeRecord::Version, true,
                    AVX3Types::Group::PropulsionLine, AVX3Types::Group::None,
                    &_IsOverrideableFunction )
    {
        // -----------------------------------------------------------------------------
        // Initialise Adjustments
        PCUPropulsionLineAdjustmentsOwner::Init();

        // -----------------------------------------------------------------------------
        // Initialise Calibration and Population services
        PCUmainV2Calibration::Init();
        PCUmainV2Population::Init();

        HAL::SetInternalADCVref( HJTypes::Voltage{ PCUmainV2Calibration::InternalADCVREF } );

        // -----------------------------------------------------------------------------
        // Initialise Measurements (just initialises the *class* - doesn't load any Measurements)
        PCUPropulsionLineMeasurements::Init();

        // -----------------------------------------------------------------------------
        // Initialise Interlock Override Monitor
        InterlockOverrideMonitor::Init( HWMap::InputOVERRIDE );

        // -----------------------------------------------------------------------------
        // Initialise Power Monitor & Emergency Disengage Monitor
        PCUmainPowerMonitor::Init();
        EmergencyDisengageMonitor::Init( HWMap::InputROLLOVER, HWMap::InputENG_DISENGAGE );

        // -----------------------------------------------------------------------------
        // Initialise indicators
        StatusLamp::Init( HWMap::OutputLED_GRN, HWMap::OutputLED_RED );

        // -----------------------------------------------------------------------------
        // Initialise RecordedAddresses request handler with our special function which
        // only responds to requests on our Network 0
        static RecordedAddressesReporter::GetRecordedAddressesFunction getRecordedAddresses( &GetRecordedAddresses );
        RecordedAddressesReporter::Init( HWMap::CANPortCount, &getRecordedAddresses );

        // -----------------------------------------------------------------------------
        // Initialise GroupMemberNodeTracker with application type
        GroupMemberNodeTracker::Init( AVX3Types::AppType::PCUPropulsionLineNode );

        // Need to Init the Mux BEFORE FaultMonitor so that the PowerMonitor can read the ISLs.
        // NOTE that unlike ALL the others, PCU v2 uses a "MUX_IS_REQD" input instead of the
        // usual "MUX_NOREQ" input (i.e. the meaning of a 'Hi' level is opposite).
        constexpr Flags nonMuxCriticalFaults(
        {
            AVX3Types::PCUPropulsionLineFaultFlagID::UnitMaturity,
            AVX3Types::PCUPropulsionLineFaultFlagID::LoadedApplication
        } );
        MuxManager::Init( NodeIdentity::NodeNumber(), HWMap::OutputPin::OutputMUX_REQ, HWMap::InputPin::InputMUX_MON,
                          HWMap::InputPin::InputMUX_IS_REQD, HWMap::InputPin::InputNone, HWMap::OutputPin::OutputNone,
                          nonMuxCriticalFaults.Cast<AVX3Types::GenericFaultFlagID>(),
                          false );
        // MuxManager is triggered by Operating Condition State Machine to request the Mux on entering 'Fully Operational' OR
        // entering 'Operational With Non-Critical Faults' with no Mux-Critical Faults present

        FaultMonitor::Init();

        auto shouldSend = Function<bool>( [] () { return LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ); } );
        const auto makeFaultCache = []() {
            return PropulsionLineFaultCache( HamJet::SystemAccess::AVX3::NodeTracker::Nodes(),
                                             HamJet::Characteristics::Identity::NodeIdentity::UnitGUID(),
                                             Context::PropulsionLineLocation() );
        };
        static PropulsionLineErrorControllerData errorControllerData( shouldSend, makeFaultCache );
        ErrorController::Init( ErrorController::DataVector( errorControllerData ) );

        // -----------------------------------------------------------------------------
        // Initialise Engine State Manager for managing the engine state
        EngineStateManager::Init( HWMap::InputPin::InputENG_RUN,
                                  HWMap::CaptureChannel::CaptureENG_RUNNING,
                                  HWMap::InputPin::InputENG_LOCAL );

        // -----------------------------------------------------------------------------
        // Initialise Throttle Bias Manager
        static ThrottleBiasActuator primaryThrottleBiasActuator( HWMap::PotentiometerChannel::PotentiometerT_P_BIAS_OUT,
                                                                 ( Voltage )PCUmainV2Calibration::BiasVREF,
                                                                 ( Voltage )PCUmainV2Calibration::BiasDiodeV,
                                                                 ( Resistance )PCUmainV2Population::BiasPotWiperR,
                                                                 PCUmainV2Population::BiasPotInversion );

        static ThrottleBiasActuator secondaryThrottleBiasActuator( HWMap::PotentiometerChannel::PotentiometerT_S_BIAS_OUT,
                                                                   ( Voltage )PCUmainV2Calibration::BiasVREF,
                                                                   ( Voltage )PCUmainV2Calibration::BiasDiodeV,
                                                                   ( Resistance )PCUmainV2Population::BiasPotWiperR,
                                                                   PCUmainV2Population::BiasPotInversion );

        ThrottleBiasManager::Init( primaryThrottleBiasActuator, secondaryThrottleBiasActuator );

        // -----------------------------------------------------------------------------
        // Initialise Throttle Manager for managing the engine throttle output
        // Must be done here as its HandleNewParametersLoaded function expects Init to have been called first.

        ThrottleOutputHardware primaryThrottleOutputHardware(
            HWMap::DACChannel::DACT_P_DAC1,
            HWMap::DACChannel::DACT_P_DAC2,
            HWMap::AACChannel::AACT_P_xOUT_DRIVE,
            HWMap::PWMChannel::PWMT_P_DAC_SW,
            HWMap::PWMChannel::PWMT_P_OPEN_D );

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
            HWMap::AACChannel::AACT_S_xOUT_DRIVE,
            HWMap::PWMChannel::PWMT_S_DAC_SW,
            HWMap::PWMChannel::PWMT_S_OPEN_D );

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
                               (ResistanceVeryLow)PCUmainV2Population::ThrottleMonitorRShunt );

        // -----------------------------------------------------------------------------
        // Initialise Gearbox Manager for managing the Gearbox commands from the PropulsionOutputController
        static Function engineRPMGetter{ &EngineStateManager::ECUBasedEngineRPM };

        OutputMonitorManager::Init( HWMap::ADCChannel::ADCGB_DRIVE_VSENSE,
                                    (ResistanceSuperLow) PCUmainV2Population::GBDRIVERShunt,
                                    HWMap::OutputGB_DRV,
                                    HWMap::ADCChannel::ADCGB_NEUTRAL_VSENSE,
                                    (ResistanceSuperLow) PCUmainV2Population::GBNEUTRALRShunt,
                                    HWMap::OutputGB_NEUT,
                                    HWMap::ADCChannel::ADCGB_BACKFLUSH_VSENSE,
                                    (ResistanceSuperLow) PCUmainV2Population::GBBACKFLUSHRShunt,
                                    HWMap::OutputGB_BACK );

        GearboxManager::Init( engineRPMGetter );

        static JetSetupShaftEngagementManager jetSetupShaftEngagementInstance{};

        // -----------------------------------------------------------------------------
        // Initialise PropulsionOutputController class to translate Demands to Outputs and Command messages
        // for the GearboxManager, EngineManager and JCUControl node
        PropulsionOutputController::Init();

        // -----------------------------------------------------------------------------
        // Initialise SystemPowerManager
        SystemPowerManager::Init( HWMap::InputKEY_SW_ON, HWMap::InputLC_PWR_OVRD,
                                  HWMap::OutputPWR_EN, HWMap::OutputSYS_PWR_ON );

        // -----------------------------------------------------------------------------
        // Initialise BatteryInputManager and turn on power supplies
        BatteryInputManager::Init();

        static PowerSupplyManager powerSupplyManager( PowerSupplies<4>
        {
            PowerSupply{ PowerSupplyRole::RemoteSystem, HWMap::OutputPin::OutputPWR_SHDN_VSL, ActiveSense::Shutdown },
            PowerSupply{ PowerSupplyRole::PropulsionLine, HWMap::OutputPin::OutputPWR_SHDN_JET_A, ActiveSense::Shutdown },
            PowerSupply{ PowerSupplyRole::PropulsionLine, HWMap::OutputPin::OutputPWR_SHDN_JET_B, ActiveSense::Shutdown },
            PowerSupply{ PowerSupplyRole::Local, HWMap::OutputPin::OutputPWR_SHDN_LC, ActiveSense::Shutdown }
        } );

        // -----------------------------------------------------------------------------
        // Initialise...
        JetSetupMaster::Init( PropulsionLineModelManager::Instance().SystemModel() );

        // Setup Remote DIO linkages
        const DIO::RemotePinSetAsInputFunction remotePinSetAsInput( &PropulsionLineIOExpander::SetAsInput );
        const DIO::RemotePinReadFunction remotePinRead( &PropulsionLineIOExpander::Read );
        const DIO::RemotePinWriteMultipleFunction remotePinWriteMultiple( &PropulsionLineIOExpander::WriteMultiple );
        DIO::SetRemotePinFunctions( remotePinSetAsInput, remotePinRead, remotePinWriteMultiple );

        // Setup Remote AIO linkages
        const AIO::RemoteReadAINFunction remoteReadAIN( &PropulsionLineIOExpander::Read );
        const AIO::RemoteSetAOUTFunction remoteSetAOUT( &PropulsionLineIOExpander::Set );
        AIO::SetRemotePinFunctions( remoteReadAIN, remoteSetAOUT );
    }

    void PCUPropulsionLine::NetworkStackDependentInit()
    {
        // Special PCUPropulsionLine Initialisation:

        // Init Bus Bridge frame filters:
        NetworkStack::BusBridge( BusBridgeID::System0 )->SetBridgedFrameFilter( PropulsionLineFrameFilters::System0BusBridgeFrameFilter );
        NetworkStack::BusBridge( BusBridgeID::System0 )->SetSentFrameFilter( PropulsionLineFrameFilters::System0BusSentFrameFilter );

        // Enable Node Tracker optimisation for this Node
        static AddressBook addressBook( NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ),
                                        NetworkStack::NetworkReference( NetworkPortID::SystemNetwork1 ) );
        NodeTracker::EnableAddressBookOptimisation( addressBook );
    }

    bool PCUPropulsionLine::CheckNodeRecordContent()
    {
        // Some checks can be done statically:
        static_assert( PCUPropulsionLineNodeRecord::BindingSection::
                       MaximumRemoteControllerCount <= SystemConstraints::MaximumRemoteControllers,
                       "Node record constraints exceed System Constraints" );

        bool nodeRecordIsValid = _nodeRecord.IsValid();
        if ( !nodeRecordIsValid )
        {
            _nodeRecordStatus = { ErrorInvalid, _nodeRecord.pInvalidContentDescription };
        }
        else
        {
            // Engine:
            if ( _nodeRecord.Configuration.Local.EngineIsFitted )
            {
                const auto& engineInterfaceParameters = _nodeRecord.Parameters.PropulsionLine.EngineInterface;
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

                // Validate Configuration and Parameters
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               ThrottleManager::ThrottleParametersAreSupported( throttleManagerParameterData,
                                                                                                throttleManagerConfigurationData ) );

                // Currently there are no Engine State Manager Parameters to check
                EngineStateManagerParameterData engineStateManagerParameterData;

                EngineStateManagerConfigurationData engineStateManagerConfigurationData;
                engineStateManagerConfigurationData.EngineSpeedInputIsFitted = _nodeRecord.Configuration.EngineInterface.EngineSpeedInputIsFitted;
                engineStateManagerConfigurationData.EngineStateInputIsFitted = _nodeRecord.Configuration.EngineInterface.EngineStateInputIsFitted;

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               EngineStateManager::ParametersAreSupported( engineStateManagerParameterData,
                                                                                           engineStateManagerConfigurationData ) );
            }

            // Hydraulic Power Manager:
            {
                HydraulicPowerManagerConfiguration hydraulicPowerManagerConfigurationData
                {
                    _nodeRecord.Configuration.Local.PropulsionType,
                    _nodeRecord.Configuration.Local.GearboxIsFitted,
                    _nodeRecord.Configuration.Local.HydraulicPowerDetectionMethod
                };

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               HydraulicPowerManager::ParametersAreSupported( hydraulicPowerManagerConfigurationData ) );
            }

            const auto& gearboxInterface = _nodeRecord.Configuration.GearboxInterface;
            const auto& engineInterface = _nodeRecord.Configuration.EngineInterface;
            const auto& relayParameters = _nodeRecord.Parameters.PropulsionLine.Relay;
            const auto& ioExpander = _nodeRecord.Parameters.PropulsionLine.IOExpander;
            const OutputFunction configurableOutputs[]
            {
                gearboxInterface.DriveSolenoidOutputFunction,
                gearboxInterface.NeutralSolenoidOutputFunction,
                gearboxInterface.BackflushSolenoidOutputFunction,
                engineInterface.EngineStartInterlockOutputFunction,
                engineInterface.ThrottleIncrementOutputFunction,
                engineInterface.ThrottleDecrementOutputFunction,
                engineInterface.ThrottleSelectSwitchOutputFunction,
                relayParameters.AuxiliaryRelay1OutputFunction,
                relayParameters.AuxiliaryRelay2OutputFunction,
                relayParameters.IdleSwitch1OutputFunction,
                relayParameters.IdleSwitch2OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO1].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO2].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO3].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO4].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO5].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO6].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO7].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO8].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO9].OutputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO10].OutputFunction,
                // Replay output ID starts from DIOCount
                ioExpander.RelayOutput[(uint32_t)PropulsionLineIOExpander::RelayOutput1 - (uint32_t)PropulsionLineIOExpander::DIOCount].Function,
                ioExpander.RelayOutput[(uint32_t)PropulsionLineIOExpander::RelayOutput2 - (uint32_t)PropulsionLineIOExpander::DIOCount].Function,
            };

            const InputFunction configurableInputs[]
            {
                gearboxInterface.DriveFeedbackInputFunction,
                gearboxInterface.NeutralFeedbackInputFunction,
                gearboxInterface.BackflushFeedbackInputFunction,
                gearboxInterface.ShiftInhibit1InputFunction,
                gearboxInterface.ShiftInhibit2InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO1].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO2].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO3].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO4].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO5].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO6].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO7].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO8].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO9].InputFunction,
                ioExpander.DigitalIO[PropulsionLineIOExpander::DIO10].InputFunction,
            };

            if ( _nodeRecord.Binding.IOExpanderIsFitted )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               std::all_of( std::begin( ioExpander.DigitalIO ), std::end( ioExpander.DigitalIO ),
                                                            [] ( PCUPropulsionLineNodeRecord::ParametersSection::PropulsionLineSection::IOExpanderSection::DigitalIOData extendedIO )
                                                               { return ( extendedIO.OutputFunction != OutputFunction::ThrottleSelect ); } ),
                                               "Unsupported: OutputFunction::ThrottleSelect cannot be assigned to extended IO." );
            }
            // Gearbox:
            if ( _nodeRecord.Configuration.Local.GearboxIsFitted )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               std::any_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                            Utilities::IsGearboxOutputFunction ),
                                               "Unsupported: Gearbox is Fitted but no Outputs configured to any of the Gearbox Functions" );

                if ( _nodeRecord.Configuration.Local.GearboxBackflushIsFitted )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                                Utilities::IsEqual( OutputFunction::BackflushGearboxSolenoid ) ),
                                                   "Unsupported: Gearbox Backflush is Fitted but no Outputs configured" );
                }

                GearboxManagerConfigurationData gearboxManagerConfigurationData;
                gearboxManagerConfigurationData.InputShaftIsCoupledToElectricMachine = ( _nodeRecord.Configuration.Local.ElectricMachineCoupling == ElectricMachineCoupling::Gearbox );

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

            // If no Engine is Fitted, we shouldn't allow certain Outputs to be fitted, as they either won't work, or won't work correctly:
            if ( !_nodeRecord.Configuration.Local.EngineIsFitted )
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               std::none_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                             Utilities::IsEngineOnlyOutputFunction ),
                                               "Unsupported: No Engine is Fitted but an Output is configured to an Engine-Only Function" );
            }

            // Output Configuration:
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

            // Shaft Brake:
            {
                const auto& shaftBrakeParameters = _nodeRecord.Parameters.PropulsionLine.ShaftBrake;
                const auto& shaftBrakeConfiguration = _nodeRecord.Configuration.Local.ShaftBrakeConfiguration;

                // See #9912 (http://hamctl/trac/ticket/9912)
                bool neutralOutputIsFittedToDriveShaftBrake = _nodeRecord.Configuration.GearboxInterface.NeutralSolenoidOutputFunction == HamJet::Types::HJTypes::OutputFunction::DriveShaftBrake;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               !neutralOutputIsFittedToDriveShaftBrake,
                                               "Invalid: DriveShaftBrake can't assigned to Neutral Solenoid Output Function" );

                bool shaftBrakeIsFitted = false;
                if ( shaftBrakeConfiguration == HJTypes::ShaftBrakeConfiguration::Manual )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableInputs ), std::end( configurableInputs ),
                                                                Utilities::IsEqual( InputFunction::ShaftBrakeEngaged ) ),
                                                   "Unsupported: Shaft Brake is Fitted but no Shaft Brake feedback is configured to any of the Input Functions." );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( IsInRange( shaftBrakeParameters.EngagementDelay ) &&
                                                     IsInRange( shaftBrakeParameters.NeutralDelay ) ),
                                                   "Invalid: Must specify parameters for Shaft Brake" );

                    shaftBrakeIsFitted = true;
                }
                else if ( shaftBrakeConfiguration == HJTypes::ShaftBrakeConfiguration::Auto ||
                          shaftBrakeConfiguration == HJTypes::ShaftBrakeConfiguration::EmergencyDisengage )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                                Utilities::IsEqual( OutputFunction::DriveShaftBrake ) ),
                                                   "Unsupported: Shaft Brake is Fitted but no Shaft Brake Output configured to any of the Output Functions." );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableInputs ), std::end( configurableInputs ),
                                                                Utilities::IsEqual( InputFunction::ShaftBrakeEngaged ) ),
                                                   "Unsupported: Shaft Brake is Fitted but no Shaft Brake feedback is configured to any of the Input Functions." );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( IsInRange( shaftBrakeParameters.EngagementDelay ) &&
                                                     IsInRange( shaftBrakeParameters.MonitorDelay ) &&
                                                     IsInRange( shaftBrakeParameters.NeutralDelay ) &&
                                                     IsInRange( shaftBrakeParameters.ShaftSpeedThreshold ) ),
                                                   "Invalid: Must specify parameters for Shaft Brake" );

                    shaftBrakeIsFitted = true;
                }
                else
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   shaftBrakeConfiguration == HJTypes::ShaftBrakeConfiguration::NotFitted,
                                                   "Invalid: Unexpected Shaft Brake configuration" );
                }
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               !shaftBrakeIsFitted || _nodeRecord.Configuration.Local.ShaftEngagementControlIsFitted,
                                               "Unsupported: Shaft Brake with no Shaft Engagement control" );
            }
            // PENDING: FiFi/CAP: FFSInterfaceIsFitted is currently in the parameter section of the node record.
            //                    This is to reduce the size when saving to NV. In CAP, this should be moved to
            //                    the binding section.
            if ( _nodeRecord.Parameters.PropulsionLine.FFSInterfaceIsFitted )
            {
                const AnalogInputFunction configurableAnalogInputs[]
                {
                    ioExpander.AnalogInput[PropulsionLineIOExpander::AIN1].Function,
                    ioExpander.AnalogInput[PropulsionLineIOExpander::AIN2].Function,
                    ioExpander.AnalogInput[PropulsionLineIOExpander::AIN3].Function,
                    ioExpander.AnalogInput[PropulsionLineIOExpander::AIN4].Function,
                };
                PerformNodeRecordContentCheck( nodeRecordIsValid, FFSController::ParametersAreSupported( configurableOutputs, configurableInputs, configurableAnalogInputs ) );
            }

            // Engine Start-Stop:
            {
                const auto& engineStartStopParameters = _nodeRecord.Parameters.PropulsionLine.HybridPropulsion.EngineStartStop;
                const bool automaticEngineStartIsFitted = IsInRange( engineStartStopParameters.AutomaticEngineStartGiveUpTime );
                const bool automaticEngineStopIsFitted = IsInRange( engineStartStopParameters.AutomaticEngineStopDelay );

                if ( automaticEngineStartIsFitted )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                                Utilities::IsEqual( OutputFunction::EngineStart ) ),
                                                   "Unsupported: Must configure an Output to Engine Start for Automatic Engine Start" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid, engineInterface.EngineSpeedInputIsFitted,
                                                   "Unsupported: Must configure with an Engine Speed Input for Automatic Engine Start" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid, ( !engineStartStopParameters.RequireFirstEngineStartByOperator || automaticEngineStopIsFitted ),
                                                   "Unsupported: Must configure Automatic Engine Stop to Require First Engine Start By Operator" );
                }


                if ( automaticEngineStopIsFitted )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                                Utilities::IsEqual( OutputFunction::EngineIgnition ) ),
                                                   "Unsupported: Must configure an Auxiliary Relay to Engine Ignition for Automatic Engine Stop" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid, ( engineInterface.EngineSpeedInputIsFitted || engineInterface.EngineStateInputIsFitted ),
                                                   "Unsupported: Must configure with an Engine State or Engine Speed Input for Automatic Engine Stop" );
                }

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               ( ( _nodeRecord.Configuration.Local.PropulsionType == HJTypes::VesselPropulsionType::InternalCombustion ) ||
                                                 ( _nodeRecord.Configuration.Local.PropulsionType == HJTypes::VesselPropulsionType::ParallelHybrid ) ||
                                                 ( _nodeRecord.Configuration.Local.PropulsionType == HJTypes::VesselPropulsionType::ExternalHybrid ) ||
                                                 ( _nodeRecord.Configuration.Local.PropulsionType == HJTypes::VesselPropulsionType::Electric ) ||
                                                 ( _nodeRecord.Configuration.Local.PropulsionType == HJTypes::VesselPropulsionType::SeriesHybrid ) ),
                                               "Unsupported: Propulsion Type" );
            }

            // Propulsion Type (Diesel/Hybrid/Electric) Specific:

            // PENDING - These checks should all be delegated to the Powertrain Output Controllers
            switch ( _nodeRecord.Configuration.Local.PropulsionType )
            {
            case HJTypes::VesselPropulsionType::ParallelHybrid:
            {

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Configuration.Local.EngineIsFitted,
                                               "Invalid: Engine Interface must be fitted for hybrid" );

                const auto& hybridTransitionParameters = _nodeRecord.Parameters.PropulsionLine.HybridPropulsion.ModeTransitions;

                const auto& ratioParameters = _nodeRecord.Parameters.PropulsionLine.GearboxInterface.Ratios;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( ratioParameters.DriveRatio ),
                                               "Invalid: Must specify Drive Gearbox ratio for hybrid" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( hybridTransitionParameters.GearChangeWaitTime ),
                                               "Invalid: Must specify Gear Change Wait-Time for hybrid" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( hybridTransitionParameters.AtSpeedThrottleThreshold ),
                                               "Invalid: Must specify At-Speed Throttle Threshold for hybrid" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( hybridTransitionParameters.UpdateOutputsGiveUpTime ),
                                               "Invalid: Must specify Update Outputs Give-Up Time for hybrid" );

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( hybridTransitionParameters.ElectricMachineIsStoppedThreshold ),
                                               "Invalid: Must specify Electric Machine Is Stopped Threshold for hybrid" );
                if ( _nodeRecord.Configuration.Local.AllowHybridModeTransitionsAtSpeed )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   IsInRange( hybridTransitionParameters.MatchedTorqueTolerance ),
                                                   "Invalid: Must specify Matched Torque Tolerance if Transitions At Speed allows" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   IsInRange( hybridTransitionParameters.BoostIsDisengagedThreshold ),
                                                   "Invalid: Must specify Boost Is Disengaged Tolerance if Transitions At Speed allows" );
                }



                const auto& internalCombustionPowertrainParameters = _nodeRecord.Parameters.PropulsionLine.System.InternalCombustionPowertrain;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( internalCombustionPowertrainParameters.IdleRPMDeadband ),
                                               "Invalid: Must specify Idle RPM Dead-band for hybrid" );

                // PENDING: To be implemented in http://hamctl/trac/ticket/9803
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Configuration.Local.ShaftBrakeConfiguration == HJTypes::ShaftBrakeConfiguration::NotFitted,
                                               "Unsupported: Shaft Brake with Parallel Hybrid" );

                if ( _nodeRecord.Configuration.Local.ElectricMachineCoupling == HJTypes::ElectricMachineCoupling::Direct )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( !_nodeRecord.Configuration.Local.GearboxBackflushIsFitted ||
                                                     IsInRange( ratioParameters.BackflushRatio ) ),
                                                   "Invalid: Must specify Backflush Gearbox ratio for hybrid with Gearbox Backflush" );
                }
                else if ( _nodeRecord.Configuration.Local.ElectricMachineCoupling == HJTypes::ElectricMachineCoupling::AuxiliaryClutch )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   IsInRange( hybridTransitionParameters.AuxiliaryClutchChangeWaitTime ),
                                                   "Invalid: Must specify Auxiliary Clutch Change Wait-Time for hybrid" );

                    // PENDING: This is an artificial limitation to constrain scope and complexity.
                    // There is no logical reason this can't be made to work in future.
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   !_nodeRecord.Configuration.Local.GearboxBackflushIsFitted,
                                                   "Unsupported: Auxiliary Clutch Hybrid with Gearbox Backflush" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   IsInRange( ratioParameters.AuxiliaryClutchRatio ),
                                                   "Invalid: Must specify Auxiliary Clutch Ratio for an Auxiliary Clutch Electric Machine Coupling" );
                    {
                        const auto& auxiliaryClutchParameters = _nodeRecord.Parameters.PropulsionLine.GearboxInterface.AuxiliaryClutch;

                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       PropulsionControl::Bounds<RPM>::AreValid( auxiliaryClutchParameters.MinimumPTIEngageRPM,
                                                                                                 auxiliaryClutchParameters.MaximumPTIEngageRPM ),
                                                       "Invalid: Auxiliary Clutch PTI Engage RPM: Minimum  must be less than or equal to the Maximum" );

                        PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                       PropulsionControl::Bounds<RPM>::AreValid( auxiliaryClutchParameters.MinimumPTIDisengageRPM,
                                                                                                 auxiliaryClutchParameters.MaximumPTIDisengageRPM ),
                                                       "Invalid: Auxiliary Clutch PTI Disengage RPM: Minimum  must be less than or equal to the Maximum" );
                    }

                    // Not yet supported:
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   !_nodeRecord.Configuration.Local.AllowHybridModeTransitionsAtSpeed,
                                                   "Unsupported: Auxiliary Clutch Transitions At Speed" );

                    // A Gearbox may have an automatic fall-out for Disengage so we won't check for Auxiliary Clutch Disengage Output.
                    // But we will insist on at least having an Engage Output.
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableOutputs ), std::end( configurableOutputs ),
                                                                Utilities::IsEqual( OutputFunction::AuxiliaryClutchEngage ) ),
                                                   "Invalid: Must configure an Output to Auxiliary Clutch Engage for this type of Coupling" );

                    // And while we could use Simulated or inferred Feedback, we will currently insist on having Feedback too:
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   std::any_of( std::begin( configurableInputs ), std::end( configurableInputs ),
                                                                Utilities::IsEqual( InputFunction::AuxiliaryClutchFeedback ) ),
                                                   "Invalid: Must configure an Input to Auxiliary Clutch Feedback for this type of Coupling" );
                }
                else
                {
                    // NotFitted, Gearbox or a value that didn't exist at time of writing
                    PerformNodeRecordContentCheck( nodeRecordIsValid, false, "Unsupported: Electric Machine Coupling" );
                }
                break;
            }
            case HJTypes::VesselPropulsionType::ExternalHybrid:
            {
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Configuration.Local.EngineIsFitted,
                                               "Invalid: Engine Interface must be fitted for hybrid" );

                const auto& ratioParameters = _nodeRecord.Parameters.PropulsionLine.GearboxInterface.Ratios;
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               IsInRange( ratioParameters.DriveRatio ),
                                               "Invalid: Must specify Drive Gearbox ratio for hybrid" );

                // PENDING: To be implemented in http://hamctl/trac/ticket/9803
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Configuration.Local.ShaftBrakeConfiguration == HJTypes::ShaftBrakeConfiguration::NotFitted,
                                               "Unsupported: Shaft Brake with External Hybrid" );

                const auto& hybridTransitionParameters = _nodeRecord.Parameters.PropulsionLine.HybridPropulsion.ModeTransitions;

                // hybridTransitionParameters.UpdateOutputsGiveUpTime must be InRange or 'NotFitted' for external Hybrid
                // The node record validation takes care of this automatically
                break;
            }
            case HJTypes::VesselPropulsionType::SeriesHybrid:
            case HJTypes::VesselPropulsionType::Electric:
            {
                if ( _nodeRecord.Configuration.Local.ElectricMachineCoupling == HJTypes::ElectricMachineCoupling::Direct )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   !_nodeRecord.Configuration.Local.GearboxIsFitted,
                                                   "Invalid: Electric with direct coupling but Gearbox Fitted" );
                }
                else if ( _nodeRecord.Configuration.Local.ElectricMachineCoupling == HJTypes::ElectricMachineCoupling::Gearbox )
                {
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   _nodeRecord.Configuration.Local.GearboxIsFitted,
                                                   "Invalid: Electric with Gearbox coupling but Gearbox Not Fitted" );

                    const auto& ratioParameters = _nodeRecord.Parameters.PropulsionLine.GearboxInterface.Ratios;
                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   IsInRange( ratioParameters.DriveRatio ),
                                                   "Invalid: Must specify Drive Gearbox ratio for Electric with Gearbox coupling" );

                    PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                   ( !_nodeRecord.Configuration.Local.GearboxBackflushIsFitted ||
                                                     IsInRange( ratioParameters.BackflushRatio ) ),
                                                   "Invalid: Must specify Backflush Gearbox ratio for hybrid with Gearbox Backflush" );
                }
                else
                {
                    // NotFitted, AuxiliaryClutch, or a value that didn't exist at time of writing
                    PerformNodeRecordContentCheck( nodeRecordIsValid, false, "Unsupported: Electric Machine Coupling" );
                }
                break;
            }
            case HJTypes::VesselPropulsionType::InternalCombustion:
            default:
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               _nodeRecord.Configuration.Local.EngineIsFitted,
                                               "Invalid: Engine Interface must be fitted" );
                break;
            }

            if ( Utilities::ElectricMachineIsFitted( _nodeRecord.Configuration.Local.PropulsionType ) )
            {
                const auto& hybridPropulsionParameters = _nodeRecord.Parameters.PropulsionLine.HybridPropulsion;

                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                                ( IsInRange( hybridPropulsionParameters.RPMLimits.IdleRPM ) &&
                                                  IsInRange( hybridPropulsionParameters.RPMLimits.MaximumRPM ) ),
                                                "Invalid: Must configure Idle RPM and Maximum RPM parameters" );
                PerformNodeRecordContentCheck( nodeRecordIsValid,
                                               !_nodeRecord.Parameters.PropulsionLine.FFSInterfaceIsFitted,
                                               "Invalid: FFS Interface is not supported for Hybrid or Electric vessels" );
            }
        }

        return nodeRecordIsValid;
    }

    HJTypes::Key32 PCUPropulsionLine::NodeRecordVesselKey()
    {
        if ( NodeRecordExists() )
        {
            return _nodeRecord.Vessel.Identity.VesselKey;
        }
        return HJTypes::Key32::None;
    }

    void PCUPropulsionLine::HandleNewNodeRecord()
    {
        // -----------------------------------------------------------------------------
        // Initialise Parameters
        // PCUPropulsionLine has been written to not care which goes first between Parameters and Measurements (see JetModelManager)
        PCUPropulsionLineParameters::Init();

        PropulsionLineIOExpander::Enable( NodeRecordExists() && PCUPropulsionLine::Binding().IOExpanderIsFitted );

        DIO::Configure(
            FixedSizeArray(
            {
                // Gearbox Feedback:
                DIO::InputConfiguration
                {
                    HWMap::InputPin::InputGB_DRV_FB,
                    false,
                    PropulsionControlParameters::GearboxDriveFeedbackInputFunction(),
                    PropulsionControlParameters::GearboxDriveFeedbackActiveState()
                },
                DIO::InputConfiguration
                {
                    HWMap::InputPin::InputGB_NEUT_FB,
                    false,
                    PropulsionControlParameters::GearboxNeutralFeedbackInputFunction(),
                    PropulsionControlParameters::GearboxNeutralFeedbackActiveState()
                },
                DIO::InputConfiguration
                {
                    HWMap::InputPin::InputGB_BACK_FB,
                    false,
                    PropulsionControlParameters::GearboxBackflushFeedbackInputFunction(),
                    PropulsionControlParameters::GearboxBackflushFeedbackActiveState()
                },
                // Shift Inhibits:
                DIO::InputConfiguration
                {
                    HWMap::InputPin::InputSHIFT_INHIBIT1,
                    false,
                    PropulsionControlParameters::ShiftInhibit1InputFunction(),
                    PropulsionControlParameters::ShiftInhibit1ActiveState()
                },
                DIO::InputConfiguration
                {
                    HWMap::InputPin::InputSHIFT_INHIBIT2,
                    false,
                    PropulsionControlParameters::ShiftInhibit2InputFunction(),
                    PropulsionControlParameters::ShiftInhibit2ActiveState()
                }
                // IMPORTANT: DIO is currently critically sized, if adding any more inputs here you need to check the maximum input count
            } ),
            FixedSizeArray(
            {
                // Gearbox Solenoid Drivers: These have two GPIO Expanders, one that does Drive+Monitor, and the other one just Monitors.
                // The Mux controls which chip the Node sees. Therefore, while these require the Mux to have any effect, writing to them
                // without the Mux will simply and safely behave as-if they have been written.
                // So there's no need for DIO to introduce the same effect. See Sheet 23 of the PCU (117027F0_AVX3_PCU) schematic.
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputGB_DRV,
                    false,
                    PropulsionControlParameters::GearboxDriveOutputFunction(),
                    PropulsionControlParameters::GearboxDriveOutputActiveState(),
                    PropulsionControlParameters::GearboxDrivePulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputGB_NEUT,
                    false,
                    PropulsionControlParameters::GearboxNeutralOutputFunction(),
                    PropulsionControlParameters::GearboxNeutralOutputActiveState(),
                    PropulsionControlParameters::GearboxNeutralPulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputGB_BACK,
                    false,
                    PropulsionControlParameters::GearboxBackflushOutputFunction(),
                    PropulsionControlParameters::GearboxBackflushOutputActiveState(),
                    PropulsionControlParameters::GearboxBackflushPulseTime()
                },
                // Aux Relays: The Aux Relays have the same setup as the Gearbox Solenoid Drivers (they're on the same chips even).
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputRELAY1_ON,
                    false,
                    PropulsionControlParameters::AuxiliaryRelay1OutputFunction(),
                    PropulsionControlParameters::AuxiliaryRelay1ActiveState(),
                    PropulsionControlParameters::AuxiliaryRelay1PulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputRELAY2_ON,
                    false,
                    PropulsionControlParameters::AuxiliaryRelay2OutputFunction(),
                    PropulsionControlParameters::AuxiliaryRelay2ActiveState(),
                    PropulsionControlParameters::AuxiliaryRelay2PulseTime()
                },
                // Idle Switches: These are GPIO Pins that have a Mux between them and the actual output. Therefore, these require the Mux
                // to have any effect, but are harmless to drive without it.
                // See Sheet 23 of the PCU (117027F0_AVX3_PCU) schematic.
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputT_P_IDLE_SW,
                    false,
                    PropulsionControlParameters::IdleSwitch1OutputFunction(),
                    PropulsionControlParameters::IdleSwitch1ActiveState(),
                    PropulsionControlParameters::IdleSwitch1PulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputT_S_IDLE_SW,
                    false,
                    PropulsionControlParameters::IdleSwitch2OutputFunction(),
                    PropulsionControlParameters::IdleSwitch2ActiveState(),
                    PropulsionControlParameters::IdleSwitch2PulseTime()
                },
                // Throttle: Same "Drive+Monitor/Monitor" expander chip setup as the Gearbox and Aux Relay Outputs.
                // See Sheet 34 of the PCU (117027F0_AVX3_PCU) schematic.
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputT_INC_SW,
                    false,
                    PropulsionControlParameters::ThrottleIncrementOutputFunction(),
                    PropulsionControlParameters::ThrottleIncrementOutputActiveState(),
                    PropulsionControlParameters::ThrottleIncrementPulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputT_DEC_SW,
                    false,
                    PropulsionControlParameters::ThrottleDecrementOutputFunction(),
                    PropulsionControlParameters::ThrottleDecrementOutputActiveState(),
                    PropulsionControlParameters::ThrottleDecrementPulseTime()
                },
                DIO::OutputConfiguration
                {
                    HWMap::OutputPin::OutputTH_SELECT,
                    false,
                    PropulsionControlParameters::ThrottleSelectSwitchOutputFunction(),
                    PropulsionControlParameters::ThrottleSelectSwitchActiveState(),
                    PropulsionControlParameters::ThrottleSelectSwitchPulseTime()
                },
                // Engine Start Enable: On the same chip as the Throttle above.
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
                    false,
                    PropulsionControlParameters::EngineStartInterlockOutputFunction(),
                    PropulsionControlParameters::EngineStartInterlockActiveState(),
                    PropulsionControlParameters::EngineStartInterlockPulseTime()
                }
                // IMPORTANT: DIO is currently critically sized, if adding any more outputs here you need to check the maximum output count
            } ),
            FixedSizeArray(
            {
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO1,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO1 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO2,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO2 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO3,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO3 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO4,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO4 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO5,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO5 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO6,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO6 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO7,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO7 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO8,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO8 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO9,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO9 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::DIO10,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::DIO10 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::RelayOutput1,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::RelayOutput1 )
                    },
                    DIO::RemoteIOConfiguration
                    {
                        PropulsionLineIOExpander::RelayOutput2,
                        PropulsionControlParameters::ExtendedDIOConfigurations( PropulsionLineIOExpander::RelayOutput2 )
                    },

                } )
        );

        {
            const auto remoteInputs = FixedSizeArray(
                        {
                            AIO::RemoteInputConfiguration
                            { PropulsionLineIOExpander::AIN1, PropulsionControlParameters::ExtendedAnalogInputs( PropulsionLineIOExpander::AIN1 ) },
                            AIO::RemoteInputConfiguration
                            { PropulsionLineIOExpander::AIN2, PropulsionControlParameters::ExtendedAnalogInputs( PropulsionLineIOExpander::AIN2 ) },
                            AIO::RemoteInputConfiguration
                            { PropulsionLineIOExpander::AIN3, PropulsionControlParameters::ExtendedAnalogInputs( PropulsionLineIOExpander::AIN3 ) },
                            AIO::RemoteInputConfiguration
                            { PropulsionLineIOExpander::AIN4, PropulsionControlParameters::ExtendedAnalogInputs( PropulsionLineIOExpander::AIN4 ) },
                        } );
            const auto remoteOutputs = FixedSizeArray(
                        {
                            AIO::RemoteOutputConfiguration
                            { PropulsionLineIOExpander::AOUT1, PropulsionControlParameters::ExtendedAnalogOutputs( PropulsionLineIOExpander::AOUT1 ) },
                            AIO::RemoteOutputConfiguration
                            { PropulsionLineIOExpander::AOUT2, PropulsionControlParameters::ExtendedAnalogOutputs( PropulsionLineIOExpander::AOUT2 ) },
                        } );
            AIO::ConfigureRemote( remoteInputs, remoteOutputs );
        }

        // -----------------------------------------------------------------------------
        // Load Measurements
        // PCUPropulsionLine has been written to not care which goes first between Parameters and Measurements (see JetModelManager)
        // At this point, NewVesselKeyDetected() has been called if we have switched vessels.
        // PCU's also need to know if they have switched Propulsion-Lines
        if ( NodeRecordExists() )
        {
            // Call 'Setup()' from the valid Node Record. This will detect changes and wipe Measurements if necessary...
            PCUPropulsionLineMeasurements::SetUp( Context().Local.Location );
        }
        else
        {
            // Call base 'Setup()'. This will still load/default Measurements but will leave any saved Setup intact...
            PCUPropulsionLineMeasurements::SetUp();
        }
        Measurements::Load();

        // -----------------------------------------------------------------------------
        // Load Adjustments
        PCUPropulsionLineAdjustmentsOwner::Load();

        // The Group Member Node Tracker is a common class so this Node-Record specific action needs to be done here.
        {
            auto& bindingModel = _nodeRecord.Binding;
            GroupMemberNodeTracker::ClearExpectedLocalPropulsionLineBusUnits();

            GroupMemberNodeTracker::AddExpectedLocalPropulsionLineBusUnit( bindingModel.JetController.SteeringBearingUnitDesignReference );
            if ( bindingModel.JetController.SteeringBearingUnitDesignReference != bindingModel.JetController.ReverseHydraulicUnitDesignReference )
            {
                GroupMemberNodeTracker::AddExpectedLocalPropulsionLineBusUnit( bindingModel.JetController.ReverseHydraulicUnitDesignReference );
            }
            if ( bindingModel.LocalControllerIsFitted )
            {
                GroupMemberNodeTracker::AddExpectedLocalPropulsionLineBusUnit( bindingModel.LocalController.UnitDesignReference );
            }
            if ( bindingModel.ElectricMachineInterfaceIsFitted )
            {
                GroupMemberNodeTracker::AddExpectedLocalPropulsionLineBusUnit( bindingModel.ElectricMachineInterface.UnitDesignReference );
            }
            if ( bindingModel.IOExpanderIsFitted )
            {
                GroupMemberNodeTracker::AddExpectedLocalPropulsionLineBusUnit( bindingModel.IOExpander.UnitDesignReference );
            }
            for ( uint_fast8_t i = 0; i < bindingModel.DirectPropulsionControllerCount; i++ )
            {
                GroupMemberNodeTracker::AddExpectedLocalPropulsionLineBusUnit( bindingModel.DirectPropulsionController[i].UnitDesignReference );
            }
        }
    }

    PCUPropulsionLineNodeRecord::BindingSection& PCUPropulsionLine::Binding()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetBinding<PCUPropulsionLineNodeRecord, PCUPropulsionLineNodeRecord::BindingSection>();
    }

    PCUPropulsionLineNodeRecord::ConfigurationSection& PCUPropulsionLine::Configuration()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetConfiguration<PCUPropulsionLineNodeRecord, PCUPropulsionLineNodeRecord::ConfigurationSection>();
    }

    PCUPropulsionLineNodeRecord::ContextSection& PCUPropulsionLine::Context()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetContext<PCUPropulsionLineNodeRecord, PCUPropulsionLineNodeRecord::ContextSection>();
    }

    PCUPropulsionLineNodeRecord::ParametersSection& PCUPropulsionLine::Parameters()
    {
        _TRACE_ASSERT_( NodeRecordExists() );
        return *GetParameters<PCUPropulsionLineNodeRecord, PCUPropulsionLineNodeRecord::ParametersSection>();
    }

    // Determine whether the PCUPropulsionLineNode is overrideable or not.
    bool PCUPropulsionLine::IsOverrideable()
    {
        bool overrideable = false;

        if ( LeadershipManager::IsLeading( AVX3Types::Group::PropulsionLine ) )
        {
            // Checks for the active PCUPropulsionLineNode to become overrideable
            if ( !GroupMemberNodeTracker::AllMembersOverrideable() )
            {
                overrideable = false;
            }
            else
            {
                if ( ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonFunctional ) ||
                     ( OperatingConditionManager::OperatingCondition() == AVX3Types::OperatingCondition::NonParticipating ) )
                {
                    overrideable = true;
                }
                else
                {
                    // Node is Operational - check Throttle and Gearbox state and PropulsionLine mode
                    // Note that even on a hybrid/electric boat we only need to check the Engine Throttle and the Shaft Engagement.
                    // If the Shaft Engagement is Neutral then the electric-machine is turned off
                    //
                    //
                    if ( IsValid( ThrottleManager::ThrottleOutput().Value ) &&
                                  !PropulsionOutputController::EngineThrottleIsIdle() )
                    {
                        // Throttle must be Not Fitted, Unknown, in Error or at idle to be overrideable. If it is
                        // valid and not at idle then it is not overrideable.
                        overrideable = false;
                    }
                    else if ( ( PowertrainOutput::Controller().ShaftEngagementFeedback() == HJTypes::GearboxState::Drive ) ||
                              ( PowertrainOutput::Controller().ShaftEngagementFeedback() == HJTypes::GearboxState::Backflush ) )
                    {
                        // Shaft engagement must not be in Drive or Backflush to be overrideable
                        overrideable = false;
                    }
                    else if ( ( PropulsionOutputController::Mode() != AVX3Types::PropulsionLineMode::Remote ) &&
                              ( PropulsionOutputController::Mode() != AVX3Types::PropulsionLineMode::ThrottleShutdown ) )
                    {
                        // Must be in Remote or Throttle Shutdown to be overrideable
                        overrideable = false;
                    }
                    else
                    {
                        // Passed all the checks! we are overrideable
                        overrideable = true;
                    }
                }
            }
        }
        else
        {
            // If the PCUPropulsionLine isn't the active leader, then IsOverrideable is true
            overrideable = true;
        }

        return overrideable;

    }

    uint8_t PCUPropulsionLine::GetPropulsionLineBusAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        return NodeMonitor::GetActiveAddresses( recordedAddresses, SystemConstraints::MaximumNodeAddressesPerBus, HWMap::CANPort::PropulsionLine );
    }

    uint8_t PCUPropulsionLine::GetLocalBusAddresses( BusStatus::AddressArray& recordedAddresses )
    {
        return NodeMonitor::GetActiveAddresses( recordedAddresses, SystemConstraints::MaximumNodeAddressesPerBus, HWMap::CANPort::LocalMicroLink );
    }

    bool PCUPropulsionLine::CheckDuplicatePropulsionLineLocation()
    {
        bool duplicateFound = false;

        if ( NodeRecordExists() )
        {
            // No need to check for nullptr as we're guaranteed Context if we have a node record
            const HJTypes::PropulsionLineLocation myLocation = PCUPropulsionLine::Context().Local.Location;

            for ( const auto& iterator : NodeTracker::Nodes() )
            {
                if ( const auto* ppcuNode = SystemModels::AVX3::Caster::Cast
                     <SystemModels::AVX3::PropulsionControlUnit::PCUPropulsionLineNode>( &iterator.Item() );
                     ppcuNode != nullptr )
                {
                    HJTypes::GUID28 myGUID = HamJet::Characteristics::Identity::NodeIdentity::UnitGUID();
                    HJTypes::PropulsionLineLocation theirLocation = ppcuNode->Unit().ReportedLocation();

                    if ( ( theirLocation != HJTypes::PropulsionLineLocation::Unknown ) &&
                         ( theirLocation == myLocation ) &&
                         ( ppcuNode->Unit().UnitGUID() != myGUID ) )
                    {
                        // Two different PCUs have been set with the same location
                        duplicateFound = true;
                    }
                }
                else if ( const auto* pjcuNode = SystemModels::AVX3::Caster::Cast
                          <SystemModels::AVX3::JetControlUnit::JCUControlNode>( &iterator.Item() );
                          pjcuNode != nullptr )
                {
                    HJTypes::PropulsionLineLocation theirLocation = pjcuNode->Unit().ReportedLocation();

                    if ( ( theirLocation != HJTypes::PropulsionLineLocation::Unknown ) &&
                         ( theirLocation == myLocation ) &&
                         ( ( pjcuNode->Unit().DesignReference() != PCUPropulsionLine::Binding().JetController.SteeringBearingUnitDesignReference ) &&
                           ( pjcuNode->Unit().DesignReference() != PCUPropulsionLine::Binding().JetController.ReverseHydraulicUnitDesignReference ) ) )
                    {
                        // A JCU not bound to this PCU has been given this PCU's Location
                        duplicateFound = true;
                    }
                }
                else
                {
                    // Other nodes not relevant
                }

                if ( duplicateFound )
                {
                    break;
                }
            }
        }

        return duplicateFound;
    }

    bool PCUPropulsionLine::GetRecordedAddresses( HWMap::CANPort port,
                                                  uint8_t portIndex,
                                                  NetworkPortReference sourceNetwork,
                                                  RecordedAddressesReporter::AddressArray& recordedAddresses,
                                                  uint8_t& recordedAddressesCount )
    {
        bool canReply = false;

        recordedAddressesCount = 0;

        if ( sourceNetwork != NetworkStack::NetworkReference( NetworkPortID::SystemNetwork0 ) )
        {
            // Do nothing - only reply to requests on (our) Network 0, because the Propulsion-Line bus
            // and link to Local and Backup are only connected to (our) Network 0. Our Network 0 may be either
            // referred to as either Network 0 or Network 1 by the Support Tool, so only replying on our Network 0
            // lets the Support Tool figure out the fully qualified Network Addresses
        }
        else
        {
            if ( NodeMonitor::RecorderIsAvailableForPort( port ) )
            {
                recordedAddressesCount = NodeMonitor::GetActiveAddresses( recordedAddresses, SystemConstraints::MaximumNodeAddressesPerBus,
                                                                          port, portIndex );
                canReply = true;
            }
        }
        return canReply;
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
