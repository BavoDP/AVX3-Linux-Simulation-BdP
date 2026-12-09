/// PropulsionOutputController
///

#pragma once

// Includes
#include "RateLimitedSender.h"
#include "IncDecBuffer.h"
#include "PropulsionLineModeSTM.h"
#include "OperatingConditionSTM.h"
#include "PowertrainOutput.h"
#include "FFSController.h"

#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"

#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Utilities/EdgeDetector.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Patterns/Steppable.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Lookup.h"
#include "HJDataUtilities/Utilities.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/BackupDemandController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Engine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Gearbox.h"


// Types

namespace AVX3
{
    class PropulsionOutputController
    {
    public:

        /// Initialise the PropulsionOutputController
        ///
        static void Init();

        /// Check if the Peer PropulsionOutputController is Synchronised with us when it comes to Outputs.
        ///
        static bool IsSynchronised();

        /// Indicates the mode that this propulsion-line is in.
        ///
        static HamJet::Types::AVX3Types::PropulsionLineMode Mode();

        /// Returns the Priority of the currently engaged DP (if any), otherwise None.
        ///
        static HamJet::Types::HJTypes::DirectPropulsionControlPriority DPPriority();

        static bool BackupIsPrecludedByLocal();

        /// Indicates whether an Emergency Disengage shift to Neutral is being forced.
        /// Sent in the ControlFeedback messages to align DemandControllers in other Nodes.
        ///
        static bool ForcedNeutral();

        /// Indicates whether or not the Physical Gearbox is firmly in Neutral or not.
        /// To be "In Neutral" we must have BOTH Feedback AND Demand as Neutral.
        /// NOTE that 'Auto-Neutral' counts as 'Neutral'.
        ///
        static bool GearboxIsInNeutral();

        /// Return whether the engine throttle output is at idle or not
        /// In EHX this method may return true even though the electric machine is spinning the shaft
        ///
        static bool EngineThrottleIsIdle();

        /// Exposed so it can be used for Throttle based shift inhibits
        ///
        static LinearThrottle ThrottleOutput() { return _finalThrottleOutput; }

        /// Indicates the last Reverse Output.
        /// Exposed so it can be compared to the Reverse Feedback and to determine if we are actively controlling the Jet with
        /// a valid Output.
        ///
        static HamJet::Types::HJTypes::PercentageUnipolar ReverseOutput() { return _reverseOutput; }

        /// Indicates the last Steering Output.
        /// Exposed so it can be compared to the Steering Feedback and to determine if we are actively controlling the Jet with
        /// a valid Output.
        ///
        static HamJet::Types::HJTypes::PercentageUnipolar SteeringOutput() { return _steeringOutput; }

        /// Calculates the theoretical feedback position of the reverse duct when it is at the 'Cut' position (just above the jet stream).
        /// This is an absolute position where +100% = "Ahead Physical End Stop".
        /// Callers should check the result for `IsInRange()` as it may be 'Error'.
        ///
        static HamJet::Types::HJTypes::PercentageUnipolar ReverseCutPosition();

        /// Returns true if the "Reverse Duct Clearing" is enabled. This means the feature is turned On AND we have everything we need
        /// to make it work (including a valid 'Cut' Position).
        ///
        static bool ReverseClearingIsEnabled();

        /// Returns true if we have effective control of ALL FITTED control surfaces of the Jet (Steering and Reverse).
        /// Note that if there is no Reverse control surface (e.g. Steerable Boost) this will only track the Steering.
        /// Note that if there are no Steering *OR* Reverse control surfaces (e.g. Pure Boost) this will always return true (no fault).
        ///
        /// *NOTE*: We will get Steering/ReversePositionController Faults if we are deliberately setting the Output to an
        /// OOR value (such as 'Unknown') as we do for a loss of Demand. This still counts as "No Jet Control".
        ///
        static bool HaveJetControl() { return _haveJetControl; }
        /// Return Shaft engagement Output.
        ///
        static HamJet::Types::HJTypes::GearboxState ShaftEngagementOutput();

        /// Return Last Shaft engagement Demand.
        ///
        static HamJet::Types::HJTypes::GearboxState ShaftEngagementDemand();

        /// Handle when new Parameters are loaded
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Handle when new Measurements are loaded
        ///
        /// @attribute Handler(MeasurementsUpdated, Function)
        ///
        static void HandleMeasurementsUpdated();

        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// Handle HandleOperatingConditionSTMStateChanged
        ///
        /// @param psignallingSTM  Pointer to the STM calling the trigger
        /// @param previous        The previous state of the STM
        /// @param current         The current state of the STM
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

        /// Handle RemotePropulsionDemand source updates. If we are in remote it will map demands
        /// from Remote to the outputs.
        ///
        /// @attribute Handler(RemotePropulsionDemandUpdated, Function)
        ///
        static void HandleRemotePropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle BackupPropulsionDemandUpdated sources. If we are in backup it will map demands
        /// from Backup to the outputs.
        ///
        /// @attribute Handler(BackupPropulsionDemandUpdated, Function)
        ///
        static void HandleBackupPropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::BackupDemandController& backupDemandController,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle LocalPropulsionDemandUpdated sources. If we are in local it will map demands
        /// from Local to the outputs.
        ///
        /// @attribute Handler(LocalPropulsionDemandUpdated, Function)
        ///
        static void HandleLocalPropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::LocalDemandController& localDemandController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Direct Propulsion Control Demand source updates. If we are in the right Direct mode it will map demands
        /// from the DPI to the outputs.
        ///
        /// @attribute Handler(DirectPropulsionControlDemandUpdated, Function)
        ///
        static void HandleDirectPropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::DirectPropulsionController& owner,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Propulsion-Line Mode signals.
        ///
        /// @attribute Handler(PropulsionLineModeSTMSignal, Function)
        ///
        static void HandlePropulsionLineModeSignal( AVX3::PropulsionLineModeSTM::Signal signal );

        /// @attribute Handler(StoppedActive, Function)
        ///
        static void HandleStoppedActive();

        /// @attribute Handler(EmergencyDisengageActive, Function)
        ///
        static void HandleEmergencyDisengageActive( bool signalChanged );

        /// @attribute Handler(EmergencyDisengageInactive, Function)
        ///
        static void HandleEmergencyDisengageInactive( bool signalChanged );

        /// Handle signals from the FFS Interface STM.
        ///
        /// @attribute Handler(FFSInterfaceSignal, Function)
        ///
        static void HandleSignal( AVX3::FFSInterfaceSTM::Signal signal );


        /// Sends the required output to the JCUControl, ESIUControlInterface nodes and the Standby PCUPropulsionLine and PCUBackupControl.
        /// Sent periodically, on change of Mode, and sent immediately on receipt:
        ///    of a RemotePropulsionDemand message (when in Remote)
        ///    or a LocalPropulsionDemand message (when in Local)
        ///    or a BackupPropulsionDemand message (when in Backup)
        ///
        /// Note that the Powertrain Output's Controller `Update()` must only be called at a consistent 100ms tick rate.
        /// So ALL explicit callers must pass true.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void UpdateAndSendPropulsionLineOutput( bool sendImmediately = false );
        static_assert( OutputController::ExpectedUpdatePeriod == HamJet::Types::HJTypes::TimeInterval::FromConstant( 0.1 ),
                       "Not meeting the OutputController's timing requirements" );

        /// Monitor the demand expiries every 100ms via the main SystemTick loop so that
        /// Timeout events can be generated for the PropulsionLineMode state-machine.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void MonitorExpiries();

        /// Handle when the GearboxOutput is updated (so that we can Synchronise our Output if we're in Standby)
        ///
        /// @attribute Handler(PowertrainOutputUpdated, Function)
        ///
        static void HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle when the ShaftEngagementFeedback is updated (so that we can Synchronise if we're in Standby)
        ///
        /// @attribute Handler(ControlShaftEngagementFeedbackUpdated, Function)
        ///
        static void HandleControlShaftEngagementFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle when the PropulsionLineMode is updated (so that we can Synchronise if we're in Standby)
        ///
        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle PropulsionOutputUpdated from the leader
        ///
        /// @attribute Handler(PropulsionOutputUpdated, Function)
        ///
        static void HandlePropulsionOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Engine Status Updated
        ///
        /// @attribute Handler(EngineStatusUpdated, Function)
        ///
        static void HandleEngineStatusUpdated( HamJet::Models::SystemModels::AVX3::Engine& engine,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(AutomaticShaftEngagementEnabledUpdated, Function)
        ///
        static void HandleAutomaticShaftEngagementEnabledUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(DPxIsAllowedFlagsUpdated, Function)
        ///
        static void HandleDPxIsAllowedFlagsUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );


        /// @attribute Handler(JetSetupStarted, Function)
        ///
        static void HandleJetSetupStarted();

        /// @attribute Handler(EngineInLocalChanged, Function)
        ///
        static void HandleEngineInLocalChanged();

        /// @attribute Handler(ElectricMachineIsInLocalChanged, Function)
        ///
        static void HandleElectricMachineIsInLocalChanged();

        /// @attribute Handler(AdjustmentItemUpdated, Function)
        ///
        static void HandleAdjustmentItemUpdated( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                                                 HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t newValue );

        /// Send a PropulsionLineStatusMessage every second or on change
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void SendNextStatusMessage( bool changed = false );

        /// @attribute Handler(CommandTick, 1000)
        ///
        static void SendHybridModeLimits();

        /// @attribute Handler(CommandTick, 1000)
        ///
        static void SendPowertrainLimits();

        /// Determine if the current Remote Control Method is "Thrust Vector" or not.
        ///
        /// @return     Discrete::On for 'Thrust Vector' / Discrete::Off for 'Any other valid value' / Discrete::Error for 'Unknown'
        ///
        static HamJet::Types::HJTypes::Discrete ControlMethodIsThrustVector();


        // == System Model Entities ==
        static HamJet::Models::SystemModels::AVX3::RemoteDemandController* RemoteDemandController() { return _premoteDemandController; }
        static HamJet::Models::SystemModels::AVX3::BackupDemandController* BackupDemandController() { return _pbackupDemandController; }
        static HamJet::Models::SystemModels::AVX3::LocalDemandController*  LocalDemandController()  { return _plocalDemandController; }
        static HamJet::Models::SystemModels::AVX3::DirectPropulsionController* DP1Interface() { return _pdp1Controller; }
        static HamJet::Models::SystemModels::AVX3::DirectPropulsionController* DP2Interface() { return _pdp2Controller; }
        static HamJet::Models::SystemModels::AVX3::DirectPropulsionController* DP3Interface() { return _pdp3Controller; }
        static HamJet::Models::SystemModels::AVX3::DirectPropulsionController* DPxInterface( HamJet::Types::HJTypes::DirectPropulsionControlPriority priority )
        {
            switch ( priority )
            {
            case HamJet::Types::HJTypes::DirectPropulsionControlPriority::One:
                return _pdp1Controller;
            case HamJet::Types::HJTypes::DirectPropulsionControlPriority::Two:
                return _pdp2Controller;
            case HamJet::Types::HJTypes::DirectPropulsionControlPriority::Three:
                return _pdp3Controller;
            default:
                break;
            }
            return nullptr;
        }
        static HamJet::Models::SystemModels::AVX3::DirectPropulsionController* ActiveDPInterface()
        {
            switch ( _propulsionLineModeSTM.GetState() )
            {
            case BasePropulsionLineModeSTM::State::Direct1:
                return _pdp1Controller;
            case BasePropulsionLineModeSTM::State::Direct2:
                return _pdp2Controller;
            case BasePropulsionLineModeSTM::State::Direct3:
                return _pdp3Controller;
            default:
                break;
            }
            return nullptr;
        }

    private:

        /// Class for ramping a single Jet Hydraulic Control Surface.
        using JetAxisRamp = HamJet::Data::Utilities::RampableHamJetType<HamJet::Types::HJTypes::PercentageBipolar>;
        /// Class for ramping the Engine Throttle Surface.
        using ThrottleRamp = HamJet::Data::Utilities::RampableHamJetType<HamJet::Types::HJTypes::PercentageUnipolar>;

        /// 'Linear Output Lookup' - From Bipolar; To Unipolar; 3 points (-100; 0; +100)
        using JetAxisOutputLookup = HamJet::Data::Utilities::BidirectionalLookup<HamJet::Types::HJTypes::PercentageBipolar,
                                                                                 HamJet::Types::HJTypes::PercentageUnipolar, 3>;

        using ShortishChangeDetector = HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::PercentageBipolarShortish>;
        using RPMChangeDetector = HamJet::RTE::Utilities::ChangeDetectorWithTolerance<HamJet::Types::HJTypes::RPM>;

        /// Update the cached Output Lookups - which are from a combination of Parameters and Measurements.
        ///
        static void UpdateLookups();

        /// Updates the local demand variables from the correct Sources depending on the Mode.
        /// Also handles the Emergency Disengage Force Neutral and Immediate Idle Flags.
        /// Will trigger the BackflushDisengagedAtSpeed event if it detects a change in
        /// Gearbox Demand out of Backflush when the Throttle Demand is too high.
        /// This is always called by UpdateAndSendPropulsionLineOutput right before sending
        /// the PropulsionLineOutput message.
        /// It needs to know whether it is being called on a periodic or not to ensure consistent
        /// updates of the Powertrain Output's Output Controller.
        /// PENDING: This is quite fragile. It would be nice to be able to statically enforce this.
        ///
        static void UpdateOutputs( bool onPeriodic );

        /// Updates the Output variables from the Remote Demands.
        /// Updates Outputs and ramps, and will stop the Emergency Disengage Neutral Timer if it sees an above Idle Throttle Demand.
        ///
        static void UpdateOutputsFromRemote();

        /// Updates the Output variables from the Direct Interface Demands.
        /// Updates Outputs and ramps.
        ///
        static void UpdateOutputsFromDirect();

        /// Updates the Output variables from the Backup Demands.
        /// Updates Outputs and ramps, and will stop the Emergency Disengage Neutral Timer if it sees an Increment in Throttle Demand.
        ///
        static void UpdateOutputsFromBackup();

        /// Updates the Output variables from the Local Demands.
        /// Updates Outputs and ramps, and will stop the Emergency Disengage Neutral Timer if it sees an above Idle Throttle Demand.
        ///
        static void UpdateOutputsFromLocal();

        /// Updates the local Output variables as befitting Throttle Shutdown.
        /// Updates Outputs and ramps.
        ///
        static void UpdateOutputsFromThrottleShutdown();

        /// Determines the Steering, Reverse, and Throttle Outputs based on the current Control Method and the Demand values read from
        /// the System Model.
        /// Note that only ONE of throttle and shaftSpeed will be set - the other will be left unchanged
        /// Returns the current Minimum Throttle as a Percentage.
        ///
        static HamJet::Types::HJTypes::PercentageUnipolar DetermineRemoteOutputs( HamJet::Types::HJTypes::PercentageUnipolar& steering,
                                                                                    HamJet::Types::HJTypes::PercentageUnipolar& reverse,
                                                                                    Unlimited<LinearThrottle>& throttle,
                                                                                    Unlimited<JetShaftRPM>& shaftSpeed,
                                                                                  bool& throttleIsInternallyOverridden,
                                                                                    bool applySteeringRamp,
                                                                                    bool applyReverseRamp,
                                                                                    bool applyThrottleRamp,
                                                                                    Unlimited<LinearThrottle> lastThrottleOutput,
                                                                                    HamJet::Types::HJTypes::GearboxState requestedGearboxState,
                                                                                    const HamJet::Types::HJTypes::Discrete controlMethodIsThrustVector );
        static bool IsRemoteThrottleAtIdle();

        static HamJet::Types::HJTypes::PercentageLowShorter DetermineDirectOutputs( const HamJet::Models::SystemModels::AVX3::DirectPropulsionController& pdpController,
                                                                                    HamJet::Types::HJTypes::PercentageUnipolar& steering,
                                                                                    HamJet::Types::HJTypes::PercentageUnipolar& reverse,
                                                                                    Unlimited<LinearThrottle>& throttle,
                                                                                    Unlimited<JetShaftRPM>& shaftSpeed,
                                                                                    Unlimited<LinearThrottle> lastThrottleOutput,
                                                                                    HamJet::Types::HJTypes::GearboxState requestedGearboxState );

        static HamJet::Types::HJTypes::PercentageUnipolar DetermineSteeringOutput( HamJet::Types::HJTypes::PercentageBipolar demand,
                                                                                   bool applyRamp );

        static HamJet::Types::HJTypes::PercentageUnipolar DetermineReverseOutput( HamJet::Types::HJTypes::PercentageBipolar demand,
                                                                                  bool applyRamp,
                                                                                  Unlimited<LinearThrottle> throttleOutput,
                                                                                  bool clearReverseImmediately );

        static void SetOutputsFromIncDec( const HamJet::Types::HJTypes::IncDec steeringIncDec,
                                          const HamJet::Types::HJTypes::IncDec reverseIncDec,
                                          const HamJet::Types::HJTypes::IncDec throttleIncDec,
                                          const HamJet::Types::HJTypes::Discrete incDecThrottleIncrement,
                                          const HamJet::Types::HJTypes::Discrete incDecThrottleDecrement,
                                          const bool forceOpenLoopSteering, const bool forceOpenLoopReverse,
                                          bool forceThrottleToIdle );

        static HamJet::Types::HJTypes::PercentageBipolar StepClosedLoopDemand( HamJet::Types::HJTypes::PercentageBipolar setPoint,
                                                                               HamJet::Types::HJTypes::IncDec incDec );


        static LinearDieselOnlyThrottle StepIncDecThrottleDemand( LinearDieselOnlyThrottle setPoint,
                                                                  HamJet::Types::HJTypes::IncDec incDec );

        static HamJet::Types::HJTypes::UnityScalar CalculateThrustScalingFactor();

        /// Determines if the specified Throttle level is considered to be at "Idle", given the specified Minimum Throttle level.
        /// Assumes both levels are "In Range" and does not do any validity checking.
        ///
        static bool ThrottleIsIdle( LinearThrottle throttle, HamJet::Types::HJTypes::PercentageUnipolar minimumThrottle );

        /// Determine whether (or to what degree) the Zero Thrust Electric Stop criteria are met
        ///
        static ZeroThrustElectricStop::AtZeroThrust IsAtZeroThrust();

        /// Force the Throttle Output to Idle, without a ramp.
        /// This is a one-shot call, so will only stick if we're in Backup or Local.
        ///
        static void ForceThrottleIdle();

        // Special Steppable Demand types for keeping track of the Inc/Dec Backup Demands:
        using IncDecThrottleDemand = HamJet::RTE::Patterns::Steppable<HamJet::Types::HJTypes::PercentageUnipolar, 15>;

        static PropulsionLineModeSTM _propulsionLineModeSTM;

        static RateLimitedSender _propulsionOutputSender;
        static RateLimitedSender _statusSender;
        static RateLimitedSender _propulsionControlResponseSender;
        // NOTE that this sender is shared between ElectricMachineOutput and ExternalHybridOutput sending as we either have one OR the other - never both...
        static RateLimitedSender _electricMachineOutputSender;

        static HamJet::Types::HJTypes::GearboxState _lastShaftEngagementDemand;

        // == System Model Entities ==
        // NOTE that for PCU this will always point at our Remote Leader (thanks to the "Pull Trigger" conditioning in PropulsionLineSourceManager).
        // CCU is a bit murkier...
        static HamJet::Models::SystemModels::AVX3::RemoteDemandController* _premoteDemandController;
        static HamJet::Models::SystemModels::AVX3::BackupDemandController* _pbackupDemandController;
        static HamJet::Models::SystemModels::AVX3::LocalDemandController* _plocalDemandController;
        static HamJet::Models::SystemModels::AVX3::DirectPropulsionController* _pdp1Controller;
        static HamJet::Models::SystemModels::AVX3::DirectPropulsionController* _pdp2Controller;
        static HamJet::Models::SystemModels::AVX3::DirectPropulsionController* _pdp3Controller;

        // == Outputs ==
        static inline auto _shaftEngagementOutput = HamJet::Types::HJTypes::GearboxState::Unknown;
        static inline auto _auxiliaryClutchOutput = HamJet::Types::HJTypes::Discrete::NotFitted;
        static inline auto _steeringOutput = HamJet::Types::HJTypes::PercentageUnipolar( HamJet::Types::HJTypes::PercentageUnipolar::Error );
        static inline auto _reverseOutput = HamJet::Types::HJTypes::PercentageUnipolar( HamJet::Types::HJTypes::PercentageUnipolar::Error );
        // This is the throttle output assigned by the PropulsionOutputController, based on the demand,
        // applying ramping the various safety limits, but before passing through the Powertrain Output's OutputController.
        // In EHX, it can be interpreted as a percentage on a scale from IdleRPM to MaximumRPM, and is not dependent on the power mode.
        // In non-EHX, it will always be the same as the engine throttle output.
        static inline Protected<LinearThrottle> _throttleOutput
        {
            LinearThrottle{ HamJet::Types::HJTypes::PercentageUnipolar::Error }
        };
        // This is the throttle output after passing through the Powertrain Output's OutputController.
        // In non-EHX, will always be identical to the _throttleOutput's Limited value.
        // In EHX it may be different to the _throttleOutput during transitions, due to Ramping, or due to
        // the limitations of a particular mode. In all cases any Limits will have been applied when assigning to this variable.
        static inline LinearThrottle _finalThrottleOutput = LinearThrottle{ HamJet::Types::HJTypes::PercentageUnipolar::Error };
        static inline LinearThrottle _idleThrottleOutput = LinearThrottle{ HamJet::Types::HJTypes::PercentageUnipolar::Error };
        // The Throttle Output to start any Inc/Dec from, as a Linear Diesel Only Throttle.
        // Must be a LinearThrottle rather than a PhysicalThrottle as we want to use it to create a new LinearThrottle Output.
        // Using a PhysicalThrottle would result in instability as the calibration will be repeatedly applied.
        // Must be a Diesel-Only Throttle as we want the 0-100% Steppable to step through the Diesel-Only range, rather than the entire
        // range and then loading up at the top end if the actual Maximum RPM is only achievable with Boost.
        // When the Limit changes in Inc/Dec Throttle control, we do not want to rise to meet it (like we do with Remote Throttle control).
        // See http://hamctl/trac/ticket/8327 for details.
        // So we need to feed any Throttle Limits back into the set point for the next step. However we also need to avoid repeatedly
        // round-tripping the set point as small numerical inaccuracies can result in un-commanded throttle changes. Therefore, it needs to
        // maintain its own Limit that is independent of the set point, even when under Inc/Dec control.
        static inline Protected<LinearDieselOnlyThrottle> _incDecThrottleSetPoint
        {
            LinearDieselOnlyThrottle{ HamJet::Types::HJTypes::PercentageUnipolar::Error }
        };
        static inline Protected<JetShaftRPM> _shaftSpeedOutput
        {
            JetShaftRPM{ HamJet::Types::HJTypes::RPM::Error }
        };
        static inline bool _throttleIncrementOutput = false;
        static inline bool _throttleDecrementOutput = false;
        // Open Loop Steering and Reverse Inc/Dec are sent to the Jet Controller, so buffer them to avoid accidentally dropping one
        static IncDecBuffer _steeringOpenLoopIncDecOutput;
        static IncDecBuffer _reverseOpenLoopIncDecOutput;

        using IncDecEdgeDetector = HamJet::RTE::Utilities::EdgeDetector<HamJet::Types::HJTypes::IncDec, HamJet::Types::HJTypes::IncDec::None>;
        // Inc/Dec is handled here so don't buffer it, but save it so we can detect changes
        static inline IncDecEdgeDetector _steeringIncDec;
        static inline IncDecEdgeDetector _reverseIncDec;
        static inline IncDecEdgeDetector _throttleIncDec;

        // Cache some things from Parameters and Measurements...
        static HamJet::Types::HJTypes::PercentageUnipolar _reverseCutPosition;
        static bool _reverseClearingIsEnabled;
        static JetAxisOutputLookup _steeringTable;
        static JetAxisOutputLookup _reverseTable;
        static JetAxisOutputLookup _reverseCutTable;

        // == Validity Tracking ==
        // All of the above Demand values can become Invalid: that's fine, however when in Backup, we always want to Inc/Dec the last valid demands.
        // If we don't do this then when we use the Steppable types above, they will reset us to 0.
        static inline auto _lastValidSteeringOutput = HamJet::Types::HJTypes::PercentageUnipolar( HamJet::Types::HJTypes::PercentageUnipolar::Error );
        static inline auto _lastValidReverseOutput = HamJet::Types::HJTypes::PercentageUnipolar( HamJet::Types::HJTypes::PercentageUnipolar::Error );
        static inline Unlimited<LinearThrottle> _lastValidThrottleOutput = { LinearThrottle{ HamJet::Types::HJTypes::PercentageUnipolar::Error } };
        static inline JetShaftRPM _lastValidShaftSpeedOutput = JetShaftRPM{ HamJet::Types::HJTypes::RPM::Error };
        // Additionally, if any Output is Unknown but the Unknown Output Grace Period hasn't yet expired,
        // the last valid Outputs will be sent instead.
        static inline uint32_t _lastValidSteeringTime;
        static inline uint32_t _lastValidReverseTime;
        static inline uint32_t _lastValidThrottleTime;
        static inline uint32_t _lastValidShaftSpeedTime;
        // We also need to track whether the Output has gone Invalid but not Unknown at any point since
        // the last Valid Output. This is to avoid sending the last valid values in the case of
        // Valid->Invalid->Unknown transition
        static inline bool _lastSteeringOutputWasValid;
        static inline bool _lastReverseOutputWasValid;
        static inline bool _lastThrottleOutputWasValid;
        static inline bool _lastShaftSpeedOutputWasValid;

        static inline HamJet::Types::HJTypes::GearboxState _gearboxDemandWhenEnteredRemote = HamJet::Types::HJTypes::GearboxState::Unknown;
        static inline HamJet::Types::HJTypes::PercentageUnipolar _throttleDemandWhenEnteredRemote = HamJet::Types::HJTypes::PercentageUnipolar::Error;
        static inline HamJet::Types::HJTypes::PercentageBipolar _steeringDemandWhenEnteredRemote = HamJet::Types::HJTypes::PercentageBipolar::Error;
        static inline HamJet::Types::HJTypes::PercentageBipolar _reverseDemandWhenEnteredRemote = HamJet::Types::HJTypes::PercentageBipolar::Error;

        // == Control Surface Ramping ==
        static JetAxisRamp _reverseRamp;
        static JetAxisRamp _steeringRamp;
        static ThrottleRamp _throttleRamp;
        // Separate the throttle ramp so it remains unaffected when calling DetermineRemoteOutput(...) for the minThrottle.
        static ThrottleRamp _forceToIdleThrottleRamp;


        // SID-3-23260: Throttle demand <= 10%
        static constexpr HamJet::Types::HJTypes::PercentageUnipolar _IdleThreshold =
                                                    HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageUnipolar>( 10 );

        // SID-3-23260: Shut the throttle down if the throttle driver circuit does not receive a valid throttle demand for greater than 1 second
        // on both sides.
        // Triggered by unexpected loss of both Throttle Demand and XDemand.
        static constexpr uint32_t _ThrottleDemandExpiryPeriod = 1000;
        // HLDM #256: Only send Unknown Outputs after a grace period has expired, to allow for transitions where
        // the Control Method has changed but no Demands for that Method have yet been received.
        // Continue sending the last known Outputs in the meantime. Excludes Gearbox Output.
        static constexpr uint32_t _UnknownOutputGracePeriod = HamJet::Models::SystemModels::AVX3::SystemConstraints::FastRateExpiryTime;

        // Timer used to delay shifting the Gearbox to Neutral when forced (Emergency Disengage for example).
        // This timer will be cancelled when the vessel is in Remote and is demanding a non-idle throttle, or
        // when in Backup and the throttle has been Incremented.
        static HamJet::RTE::Timing::ExpiryTimer _forceNeutralDelayTimer;

        // Force Neutral gear, for example following an Emergency Disengage or an interlock from the electrical system
        // Will be set when the EmergencyDisengageNeutralTimer has expired or the Powertrain Output's OutputController reports
        // a GearboxEngageInterlock, and will be cleared when the current Mode's DemandController is demanding Neutral.
        // Will be set When Shaft brake engaged manually and will clear when demand is Neutral
        static inline bool _forceNeutral = false;

        // When in Throttle Shutdown due to loss of Jet Control, we need to only trigger it once.
        // Additionally we need to wait a short time before triggering Throttle Shutdown, as we may temporarily lose control
        // and then recover when the Mux switches over.
        // 800ms comes straight from Adam and is chosen to be large enough to allow a reasonable time to recover Jet Control,
        // while being fast enough to still be considered fairly immediate.
        // PENDING: DP: This time could be reconsidered as we now send the Heartbeat on change of Mux state. See HLDM:1034 (20 Nov 2024).
        // Previously it was sent strictly monotonically at 1 s - which means the 800 ms was possibly a bit risky. Remember that the Faults
        // that switch the Mux may also have a considerable debounce on them already...
        // PENDING: DP: WLF:- Replace with a InstantlyHealingLeakyBucket??? And increment it quicker if there is only ONE Node??? Why wait
        // so long if we know there's nothing to switch to???
        // NOTE: MAKE SURE TO CHECK THAT http://hamctl/trac/ticket/9404 STILL WORKS WHEN/IF CHANGING THIS!!!
        static constexpr uint32_t _LostJetControlGracePeriod = 800;
        static HamJet::RTE::Timing::ExpiryTimer _lostJetControlTimer;
        static bool _haveJetControl;

        static HamJet::RTE::Utilities::ChangeDetector<bool> _remoteBackupControlIsActive;

        static ShortishChangeDetector _steeringChangeDetector;
        static ShortishChangeDetector _reverseChangeDetector;
        static RPMChangeDetector _rpmChangeDetector;

        static bool _powertrainControllerGearboxInterlockForcedNeutral;

        // 'On' if gearbox auto engage is available
        static HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::HJTypes::Discrete> _gearboxAutoEngagement;

        // Enable/Disable Trace message output
        static constexpr bool _Trace = false;
    };

}
// namespace AVX3
