/// Interface to the Output Controller implementation for Parallel Hybrids.
/// Spawned from the original 'HybridOutputController' implementation.
///

#pragma once

#include "OutputController.h"
#include "HybridModeTransitions.h"
#include "ParallelHybridPowertrain.h"
#include "ParallelHybridPowerModeSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Patterns/Hermit.h"

#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"


namespace AVX3
{
    // NOTE that this is 'Hermit' purely for access between the static transition functions and the one true instance - NOT for outside consumption.
    // It's true there will only ever be ONE instance, but that's already managed by the ParallelHybridOutput's Builder.
    // The thing is, this was originally written as a static class, and some of the implementation is much easier like that...
    class ParallelHybridOutputController : public OutputController, public HamJet::RTE::Patterns::Hermit<ParallelHybridOutputController>
    {
        /// PENDING - FBA1 - Still to be implemented:
        ///     * Local ramps following non-direct mode transitions
        ///     * ParametersAreSupported check
        ///     * ????

    public:
        ParallelHybridOutputController();

        ~ParallelHybridOutputController()
        {
            // Clean up any state we may have set
            GearboxManager::ForceAuxiliaryClutchContinuousOutput( false );
        }

        void Start() override;

        void HandleMeasurementsUpdated() override;

        /// If an InRange ShaftSpeedOutput is given, it will use that for the RPM Output.
        /// Otherwise, it will use the Throttle Output and convert it to RPM based on the JetMechanics.
        /// It will always use the Throttle Output for determining automatic mode transitions.
        /// Must be called at the ExpectedUpdatePeriod to keep working as designed.
        ///
        void Update( Protected<LinearThrottle> throttleOutput,
                     Protected<JetShaftRPM> shaftSpeedOutput,
                     HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                     HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                     ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                     bool isExpectedUpdate ) override;

        /// Handle ParallelHybridPowerModeSTM state machine changes.
        ///
        /// @param previous     The previous state of the ParallelHybridPowerModeSTM state machine (as a PropulsionLinePowerMode).
        /// @param current      The current state of the ParallelHybridPowerModeSTM state machine (as a PropulsionLinePowerMode).
        ///
        void HandlePowerModeSTMStateChanged( HamJet::Types::AVX3Types::PropulsionLinePowerMode previous,
                                             HamJet::Types::AVX3Types::PropulsionLinePowerMode current ) override;

        /// Handle Propulsion-Line Mode Updated - Used for synchronising to the peer when in stand-down
        ///
        void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags ) override;

        /// Handle Updates from the Electric Machine via the System Model.
        ///
        void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags ) override;

        /// @see OutputController::HandleStoppedActive()
        ///
        void HandleStoppedActive() override;


        /// The current physical Gearbox feedback to report.
        /// In Electric-only mode this may differ from the effective Shaft Engagement feedback.
        ///
        HamJet::Types::HJTypes::GearboxState PhysicalGearboxOutput() const override { return _powertrain.InternalCombustion().Gearbox; }

        /// The current effective Shaft Engagement feedback to report.
        /// This is here as in Electric-only mode we need to report the demand ("virtual" gearbox state) rather than the actual gearbox state.
        ///
        HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback() const override;

        /// Provided by the Electric Machine (if present) - the Gearbox can NEVER be engaged if this is set, and it needs to be disengaged
        /// immediately if so.
        /// Note it is not necessary to call this method for determining whether to inhibit a shift - use GearboxShiftInhibit for that.
        ///
        /// Interlock = disallow being in a particular state, including forcing a transition out of that state if necessary
        ///
        bool GearboxEngageInterlock() const override { return _electricMachineGearboxInterlock; }

        /// The PHOC provides its own Gearbox Inhibit, specifically for the case where the shaft is spinning where the Electric Machine is in
        /// RPM Mode, or may have failed set, or to prevent gearbox transitions in Generation mode, if that is disallowed.
        /// This should only prevent changing the gearbox state, and does not require immediate disengagement
        /// unlike the Gearbox Engage Interlock.
        ///
        /// Inhibit = disallow an event such as a state transition
        ///
        virtual bool GearboxShiftInhibit( HamJet::Types::HJTypes::GearboxState toState ) const override;

        virtual bool ShiftWouldBeInhibited() const override
        {
             /* PENDING: need to be implemented in http://hamctl/trac/ticket/9803 */
            return false;
        }

        /// When the Hybrid Output Controller forces (or is forced to set) the Shaft Engagement to Neutral,
        /// the Propulsion Output Controller needs to trigger a Force Neutral to cause the Remote Demand to follow up,
        /// to avoid http://hamctl/trac/ticket/8154
        /// This is one-shot, and calling this method may reset internal state,
        /// so only call it if you're actually going to action it!
        ///
        bool IsForcingNeutral() override;

        /// True when the Output Controller needs to trigger a Throttle Shutdown.
        /// Use this rather than "Mode() == Failsafe" as was done previously as that was causing
        /// Throttle Shutdown to be missed in some cases if the internal state machine advanced before
        /// anything had actioned the Throttle Shutdown.
        /// This is may or may not be one-shot, and calling this method may reset internal state,
        /// so only call it if you're actually going to action it!
        ///
        bool IsRequestingThrottleShutdown() override;

        bool ExpectJetShaftRotation() const override;

        bool ExpectForwardJetShaftRotation() const override;

        bool HasShaftEngagementControl() const override { return true; }

        bool IsInElectric() const override { return ( _powerModeSTM.Mode() == HamJet::Types::AVX3Types::PropulsionLinePowerMode::Electric ); }

        /// PENDING: Actual Parallel Hybrid fault response implementation of Electric Machine Local is not yet implemented.
        /// This only reports the Feedback from the Electric Machine, triggering the common features implemented independently of
        /// the Output Controller.
        /// http://hamctl/trac/ticket/9017
        ///
        bool ElectricMachineIsInLocal() const override { return _electricMachineIsInLocal; }

        HamJet::Types::AVX3Types::GearboxControlStatus ShaftEngagementControlStatus( HamJet::Types::AVX3Types::PropulsionLineMode mode ) const override;

        JetShaftRPM ThrottleOutputToShaftRPM( LinearThrottle throttle ) const override;

        /// The current linear throttle output, after applying any limits.
        /// In most cases this will be the same as the input throttle output, but may be limited during a transition, or if throttle output
        /// is higher than what is allowed in the current mode.
        /// Also, in electric, below the "ThrottleForIdenticalDieselAndElectricRPM" percentage this will be lower than the input linear throttle
        /// if the electric Idle is lower, as this is ALWAYS the output as a percentage from Diesel Idle to Max (clamping at zero when below
        /// Diesel Idle).
        /// NOTE it is NOT the throttle to be applied to the Diesel engine - use EngineThrottleOutput() to determine that.
        ///
        LinearThrottle ThrottleOutput() const override { return _powertrain.ThrottleOutput(); }

        JetShaftRPM JetShaftSpeedOutput() const override { return _powertrain.JetShaftSpeedOutput(); }

        PhysicalThrottle EngineThrottleOutput() const override { return _powertrain.InternalCombustion().EnginePhysicalThrottle; }

        HamJet::Types::HJTypes::Signal ThrottleFeedback() const override;

        std::optional<HamJet::Protocols::AVX3Protocol::PROVISIONALThrottleControllerDetails> ThrottleControllerDetails() const override;

        std::optional<HamJet::Types::HJTypes::Discrete> AuxiliaryClutchOutput() const override { return _powertrain.ElectricMachineAuxiliaryClutchOutput(); }

        HamJet::Types::HJTypes::PowerUltraHighBipolar ElectricMachinePower() const override { return _powertrain.ElectricMachine().Power; }

        HamJet::Types::HJTypes::RPMBipolar ElectricMachineRPM() const override { return _powertrain.ElectricMachine().RPM; }

        HamJet::Types::HJTypes::TorqueBipolar ElectricMachineTorque() const override { return _powertrain.ElectricMachine().Torque; }

        HamJet::Types::HJTypes::ElectricMachineMode ElectricMachineMode() const override { return _powertrain.ElectricMachine().Mode; }

        HamJet::Types::AVX3Types::PropulsionLinePowerMode PowerMode() const override { return _powerModeSTM.Mode(); }

        HamJet::Types::HJTypes::RPM PropulsionRPMFeedback() const override;

        bool PowerModeIsLocked() const override { return IsLockedInPowerMode( PowerMode() ); }

        bool ZeroThrustElectricStopIsActive() const override { return _zeroThrustElectricStop.IsActive(); }

        struct UpcomingEvent UpcomingEvent() const override;

        bool DieselIsAvailable() const override;
        bool ElectricIsAvailable() const override;
        bool GenerationIsAvailable() const override;
        bool BoostIsAvailable() const override;

        bool AllowGearShiftAtSpeed() const override;
        bool ThrottleIsUnderElectricControl() const override;
        bool ForceEngineIdleOnEntryToBackupOrLocal() const override;
        bool InternalCombustionAndElectricMachineRPMControlConflictIsPresent() const override;

        /// @see OutputController::ElectricThrottleContribution()
        HamJet::Types::HJTypes::PercentageShort ElectricThrottleContribution() override;

        void UpdateHybridPowerModeLimits( HamJet::Types::HJTypes::RPM& maxElectricRPM,
                                          HamJet::Types::HJTypes::RPM& maxDieselRPM,
                                          HamJet::Types::HJTypes::RPM& maxGenerationRPM,
                                          HamJet::Types::HJTypes::RPM& maxBoostRPM,
                                          HamJet::Types::HJTypes::RPMUnipolarCoarse& maximumGenerationPowerRPM ) const override;

        /// @see OutputController:IdleRPM
        ///
        JetShaftRPM IdleRPM( const LinearThrottle& minimumThrottle ) const override;

        /// @see OutputController::PowerLimitIsActive
        ///
        bool PowerLimitIsActive() const override;

    private:
        void UpdateOutputs( PropulsionControl::ParallelHybridOutput output );
        PropulsionControl::PowertrainStatus UpdateOutputsElectric( PropulsionControl::ParallelHybridOutput output, bool startRamp );
        PropulsionControl::PowertrainStatus UpdateOutputsDiesel( PropulsionControl::ParallelHybridOutput output, bool startRamp );
        PropulsionControl::PowertrainStatus UpdateOutputsBoost( PropulsionControl::ParallelHybridOutput output, bool startRamp );
        PropulsionControl::PowertrainStatus UpdateOutputsGeneration( PropulsionControl::ParallelHybridOutput output, bool startRamp );

        Transition::TorqueControl ElectricMachineTorqueIsAvailable() const;
        Transition::PowerControl ElectricMachinePowerIsAvailable() const;
        Transition::RPMControl ElectricMachineRPMIsAvailable() const;

        HamJet::Types::HJTypes::ElectricMachineMode ElectricMachineModeFeedback();

        void StepTransitionIfActive( const PropulsionControl::ParallelHybridOutput& output );
        void EndActiveTransition();

        bool ElectricMachineDroppedOutOfElectric() const;
        bool TransitionIsAvailable( HamJet::Types::AVX3Types::PropulsionLinePowerMode powerMode ) const;

        // Given a Power Mode ("X"), which Power Mode will we end up using while Transitioning to it ("EngagingX").
        // If the given Power Mode is already an "Engaging" Mode, this returns what is given.
        HamJet::Types::AVX3Types::PropulsionLinePowerMode PowerModeToEngage( HamJet::Types::AVX3Types::PropulsionLinePowerMode powerMode ) const;

        // Given a Power Mode ("EngagingX), which Power Mode will we end up in once the Transition is complete ("X")?
        // If the given Power Mode is not an "Engaging" Mode, this returns what it is given.
        HamJet::Types::AVX3Types::PropulsionLinePowerMode PowerModeAfterEngagement( HamJet::Types::AVX3Types::PropulsionLinePowerMode powerMode ) const;

        Transition* GetTransition( HamJet::Types::AVX3Types::PropulsionLinePowerMode from,
                                   HamJet::Types::AVX3Types::PropulsionLinePowerMode to ) const;

        Transition* GetTransitionToDiesel( HamJet::Types::AVX3Types::PropulsionLinePowerMode from ) const;
        Transition* GetTransitionToElectric( HamJet::Types::AVX3Types::PropulsionLinePowerMode from ) const;
        Transition* GetTransitionToGeneration( HamJet::Types::AVX3Types::PropulsionLinePowerMode from ) const;
        Transition* GetTransitionToBoost( HamJet::Types::AVX3Types::PropulsionLinePowerMode from ) const;

        // Certain Transitions have special conditions, the common ones are here to avoid repetition:
        bool GenerationToElectricTransitionSpecialRequirementsAreMet() const;
        bool ElectricToGenerationSpecialRequirementsAreMet() const;

        // And there are also some common sub-conditions:
        bool ShaftEngagementInDriveOrGenerationAllowedToEngageDrive() const;
        bool PhysicalGearboxInDriveOrGenerationAllowedToEngageDrive() const;
        bool ElectricMachineClutchAbleToEngageIfNeeded() const;
        bool WithinEngageGenerationRPMBounds() const;
        bool WithinDisengageGenerationRPMBounds() const;

        bool IsLockedInPowerMode( HamJet::Types::AVX3Types::PropulsionLinePowerMode mode ) const;

        void ResetAutomaticStopTimers();

        using PowerCurvePointGetter = HamJet::Types::HJTypes::ShaftSpeedPowerPair( * )( uint_fast8_t );
        bool InitialisePowerCurve( PropulsionControl::PowerCurve& powerCurve, PowerCurvePointGetter pointGetter );
        HamJet::Types::HJTypes::RPM FindMaximumPowerPoint( const PropulsionControl::PowerCurve& powerCurve );
        HamJet::Types::HJTypes::PowerUltraHighBipolar PowerAtRPM( float rpm, const PropulsionControl::PowerCurve& powerCurve );
        HamJet::Types::HJTypes::TorqueBipolar TorqueAtRPM( float rpm, const PropulsionControl::PowerCurve& powerCurve );


        ParallelHybridPowerModeSTM _powerModeSTM;
        HamJet::Types::AVX3Types::PropulsionLineMode _mode;

        // Ramp on the Update whenever a transition ends
        bool _startOutputThrottleRampNextUpdate;
        PropulsionControl::RampedThrottleOutput _outputThrottle;

        Transition* _pactiveTransition;
        // The available Transitions.
        // NOTE that these are all static so we can return non-const pointers to them from const functions (which need to be const because
        // of reasons). The original implementation of the class (nee HybridOutputController) had them all as static anyway...
        static NullTransition _nullTransition;
        // These Transitions are fairly simple, and just rely on the UpdateOutputs functions to do the job.
        // Diesel to Generation or Boost (and vice versa) may be done at any speed.
        static DirectTransition _dieselToGeneration;
        static DirectTransition _dieselToBoost;
        static DirectTransition _generationToDiesel;
        static DirectTransition _generationToBoost;
        static DirectTransition _boostToDiesel;
        static DirectTransition _boostToGeneration;
        static FailsafeToDieselTransition _failsafeToDiesel;
        // The transition to failsafe is specialised, but it may be done at any speed.
        static ToFailsafeTransition _directlyToFailsafe;
        // These Transitions are more complex, and may be done at speed:
        static ElectricToDieselGenerationOrBoostTransition _electricToDiesel;
        static ElectricToDieselGenerationOrBoostTransition _electricToGeneration;
        static ElectricToDieselGenerationOrBoostTransition _electricToBoost;
        static DieselToElectricTransition _dieselToElectric;
        static DieselToElectricTransition _dieselToElectricUnmatched;
        static BoostToElectricTransition _boostToElectric;
        static GenerationToElectricTransition _generationToElectric;
        // These transitions may be used if torque control is not available, but not at speed
        static ElectricToDieselGenerationOrBoostTransition _electricToDieselUnmatched;
        static ElectricToDieselGenerationOrBoostTransition _electricToGenerationUnmatched;
        static GenerationToElectricTransition _generationToElectricUnmatched;
        // This transition is used when going from Electric to Diesel when in Backup/Local: ie when Backup/Local is entered
        // while in Electric.
        static ElectricToDieselGenerationOrBoostTransition _electricToDieselForceNeutral;


        PropulsionControl::ParallelHybridPowertrain _powertrain;

        HamJet::RTE::Timing::ExpiryTimer _automaticEngineStopTimer;
        bool _automaticEngineStopIsPending;
        ZeroThrustElectricStop _zeroThrustElectricStop;

        // Power curves. Note these are shaft RPM (bipolar) to Power in Watts
        PropulsionControl::PowerCurve _generationPowerCurve;
        PropulsionControl::PowerCurve _allSpeedBoostPowerCurve;
        PropulsionControl::PowerCurve _highSpeedBoostPowerCurve;

        // The RPM at which maximum power generation occurs.
        HamJet::Types::HJTypes::RPM _maximumGenerationPowerRPM;

        HamJet::Models::SystemModels::AVX3::ElectricMachineInterface* _pelectricMachineInterface;

        bool _electricMachineGearboxInterlock;
        bool _electricMachineIsInLocal;

        HamJet::Types::HJTypes::GearboxState _shaftEngagementOutput;

        bool _haveBeenInElectricSinceLeftStopped;
    };

}
