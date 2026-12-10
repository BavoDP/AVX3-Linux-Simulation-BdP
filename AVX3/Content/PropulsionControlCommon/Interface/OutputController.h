/// Interface to a generic "Output Controller".
/// Spawned from the original 'HybridOutputController' implementation.
/// Provides default 'safe' implementations for all virtual functions.
///

#pragma once

#include <optional>

#include "PropulsionControlParameters.h"
#include "PropulsionControlTypes.h"
#include "ThrottleManager.h"
#include "ZeroThrustElectricStop.h"

#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"


namespace AVX3
{
    // Defined here because this is the only interface that exposes these (for now...)
    struct UpcomingEvent
    {
        HamJet::Types::AVX3Types::PropulsionLineEvent Event = HamJet::Types::AVX3Types::PropulsionLineEvent::None;
        HamJet::Types::HJTypes::TimeIntervalShorter Countdown = HamJet::Types::HJTypes::TimeIntervalShorter::NotFitted;
    };

    class OutputController
    {
    public:
        OutputController()
        {
            // ALWAYS clear this on construction...
            _pleadingRemoteController = nullptr;
        }
        // MUST have virtual destructor for use with Builder...
        virtual ~OutputController() = default;

        /// An Output Controller that implements HandlePowerModeSTMStateChanged must Start their STM
        /// using this function, and NOT the constructor. Anything else that may fire a trigger may be done
        /// here too.
        /// If Start is called in the constructor:
        /// 1) If the STM takes a this pointer it is invalid to access it before the constructor ends
        /// 2) The PowerModeSTMStateChanged trigger will fire before the constructor ends,
        ///    which means it can't be routed to the handler!
        virtual void Start()
        { }

        /// Handle Measurements being updated - should be called by the building (static) class
        ///
        virtual void HandleMeasurementsUpdated()
        { }

        /// Handle the System Model being updated - should be called by the building (static) class.
        /// ALSO the inheriting classes MUST call this base implementation explicitly if they override this function.
        ///
        virtual void HandleSystemModelUpdated()
        {
            // ALWAYS clear this here too to ensure we don't have any dangling System Model pointers - we've been bitten by that too many times!
            _pleadingRemoteController = nullptr;
        }

        /// Some Output Controllers currently depend on being Updated at (and only at) the `ExpectedUpdatePeriod` to keep working as designed.
        /// Others do not mind being called as frequently as possible.
        /// To satisfy the former kind while avoiding any unnecessary processing lag for the latter kind, this function may be called
        /// as often as desired, however isExpectedUpdate must be set appropriately whether the `Update` is occurring due to an event
        /// that occurs periodically at the `ExpectedUpdatePeriod`, or otherwise.
        ///
        virtual void Update( Protected<LinearThrottle> throttleOutput,
                             Protected<JetShaftRPM> shaftSpeedOutput,
                             HamJet::Types::AVX3Types::PropulsionLineMode propulsionLineMode,
                             HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                             ZeroThrustElectricStop::AtZeroThrust atZeroThrust,
                             bool isExpectedUpdate )
        { }

        static constexpr auto ExpectedUpdatePeriod = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::TimeInterval>( 0.1 );

        /// Handle Propulsion-Line Power Mode state machine changes - should be called by the owned StateMachine on its Parent OutputController.
        /// Most Output Controllers will include a Power Mode state machine of some kind. Since there can be only one we can force them all
        /// to provide the same Trigger signature.
        ///
        /// This does NOT use the FunctionTrigger code-generation: At present, it doesn't work to define two Triggers with the same name
        /// (even with a different signature). Only one actually gets properly generated and the other is silently ignored.
        /// To boot, the STM is owned by an Output Controller will usually already have a reference, so it can just call this function directly.
        ///
        /// @param previous     The previous state of the running Propulsion-Line Power Mode state machine (as a PropulsionLinePowerMode).
        /// @param current      The current state of the running Propulsion-Line Power Mode state machine (as a PropulsionLinePowerMode).
        ///
        virtual void HandlePowerModeSTMStateChanged( HamJet::Types::AVX3Types::PropulsionLinePowerMode previous,
                                                     HamJet::Types::AVX3Types::PropulsionLinePowerMode current )
        { }

        /// Handle Propulsion-Line Mode Updated - Used for synchronising to the peer when in stand-down
        ///
        virtual void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
        { }

        /// Handle Updates from the Electric Machine via the System Model.
        ///
        virtual void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
        { }

        /// Handle the Operating Condition being Stopped.
        ///
        virtual void HandleStoppedActive()
        { }

        /// The current physical Gearbox output
        /// For hybrid vessels in Electric-only mode this may differ from the Shaft Engagement output.
        ///
        virtual HamJet::Types::HJTypes::GearboxState PhysicalGearboxOutput() const
        {
            return HamJet::Types::HJTypes::GearboxState::NotFitted;
        }

        /// The current effective Shaft Engagement feedback to report.
        /// This is here as in Electric-only mode we need to report the demand ("virtual" gearbox state) rather than the actual gearbox state.
        ///
        virtual HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback() const
        {
            return PhysicalGearboxOutput();
        }

        /// Gearbox Engage Interlock - the Gearbox can NEVER be engaged if this is set, and it needs to be
        /// disengaged immediately if so.
        /// Note it is not necessary to call this method for determining whether to inhibit a shift - use GearboxShiftInhibit for that.
        ///
        /// Interlock = disallow being in a particular state, including forcing a transition out of that state if necessary
        ///
        virtual bool GearboxEngageInterlock() const
        {
            return false;
        }

        /// Inhibit a gear shift, based on the state of the transmission.
        /// This should only prevent changing the gearbox state, and does not require immediate disengagement
        /// unlike the Gearbox Engage Interlock.
        ///
        /// Inhibit = disallow an event such as a state transition
        ///
        virtual bool GearboxShiftInhibit( HamJet::Types::HJTypes::GearboxState toState ) const
        {
            return false;
        }

        /// This function determines whether a shift to Shaft-Engagement would be inhibited based on the current propulsion-line configuration and state:
        /// For diesel-only vessels: Returns the same result as GearboxManager::ShiftInhibit.
        /// For electric and hybrid vessels: Uses either GearboxManager or the Electric Machine emulated gearbox,
        /// @return true if the shift would be inhibited, false otherwise.

        virtual bool ShiftWouldBeInhibited() const
        {
            return false;
        }

        /// This is here as in Electric-only mode , we dont have physical gearbox
        /// we need to count no of times virtual gearbox got inhibited.
        ///
        virtual uint32_t ElectricEmulatedGearboxShiftInhibitCount()
        {
            return 0;
        }

        /// When the Output Controller forces (or is forced to set) the Shaft Engagement to Neutral,
        /// the Propulsion Output Controller needs to trigger a Force Neutral to cause the Remote Demand to follow up,
        /// to avoid http://hamctl/trac/ticket/8154
        ///
        /// Also, when the FFS is 'Active' in Non-Shared or Pump Station Mode the Gearbox is forced to Neutral and held there. While we can't
        /// activate the FFS in anything BUT Neutral - we can be in 'Auto-Neutral' if this is a Boost Jet. So this is also used to force the
        /// Remote Demand to be Neutral and not 'Auto-Neutral'.
        ///
        /// This is one-shot, and calling this method may reset internal state, so only call it if you're actually going to action it!
        ///
        virtual bool IsForcingNeutral()
        {
            return false;
        }

        /// True when the Output Controller needs to trigger a Throttle Shutdown.
        /// Use this rather than "Mode() == Failsafe" as was done previously as that was causing
        /// Throttle Shutdown to be missed in some cases if the internal state machine advanced before
        /// anything had actioned the Throttle Shutdown.
        /// This is may or may not be one-shot, and calling this method may reset internal state,
        /// so only call it if you're actually going to action it!
        ///
        virtual bool IsRequestingThrottleShutdown()
        {
            return false;
        }

        /// An Output Controller should expect Jet Shaft rotation when there is no Gearbox, or when a Gearbox is engaged,
        /// and/or an Electric Machine or other system is attempting to engage the shaft.
        ///
        virtual bool ExpectJetShaftRotation() const
        {
            return false;
        }

        /// Similar to ExpectJetShaftRotation, with the additional constraint that the shaft engagement is in the forwards direction.
        /// This is because thrust and hydraulic pressure should not be expected when in Backflush, even though the shaft will be rotating.
        ///
        virtual bool ExpectForwardJetShaftRotation() const
        {
            return false;
        }

        /// An Output Controller will have Shaft Engagement Control if there is a Gearbox Fitted, and/or if an Electric Machine or other
        /// system can be used to engage/disengage the shaft. This is intended to be a reflection of the physical configuration of the
        /// powertrain, and is not intended to represent a dynamic condition such a loss of control due to a fault.
        ///
        virtual bool HasShaftEngagementControl() const
        {
            return false;
        }

        /// An Output Controller may be using an Electric Machine (if it has one) to drive the shaft.
        /// Note that this does not mean that the Shaft is actually engaged, just that if it were to be engaged, it would be an
        /// Electric Machine doing it. This may be always true (for a full Electric), always false (for a Diesel Only), or dynamic
        /// (for a Hybrid).
        ///
        virtual bool IsInElectric() const
        {
            return false;
        }

        /// If an Output Controller is controlling a Powertrain with an Electric Machine fitted, is it reporting that it is under
        /// its own Local control? Note that this is different to an AVX Propulsion Line being in Local, and is instead similar
        /// to the Engine In Local signal.
        ///
        virtual bool ElectricMachineIsInLocal() const
        {
            return false;
        }

        /// Depending on the configuration of the Powertrain it may be impossible or inadvisable to control shaft engagement in certain circumstances,
        /// such as when the Electric Machine is in Local or control of a component is Lost.
        /// This check does not include other checks that would be duplicated across multiple Output Controller implementations, check the call site.
        /// This is intended to be a final check, assuming that higher-level or common concerns have already been taken care of.
        /// The intent is for this to also deal with any Parameters so that the caller does not need to worry about them.
        /// Therefore, if adding Parameters for this, check the other Output Controllers to make sure implementation parity is kept.
        ///
        virtual HamJet::Types::AVX3Types::GearboxControlStatus ShaftEngagementControlStatus( HamJet::Types::AVX3Types::PropulsionLineMode mode ) const
        {
            return HamJet::Types::AVX3Types::GearboxControlStatus::Available;
        }

        virtual JetShaftRPM ThrottleOutputToShaftRPM( LinearThrottle throttle ) const
        {
            return JetShaftRPM( JetShaftRPM::Unknown );
        }

        virtual LinearThrottle ShaftRPMToThrottleOutput( JetShaftRPM shaftSpeed ) const
        {
            return LinearThrottle( LinearThrottle::Unknown );
        }

        /// Does the Output Controller use engine throttle?
        /// This may be used for determining whether a throttle calibration is valid.
        /// Hybrid Output Controllers should return true if they use engine throttle in any mode.
        ///
        virtual bool UsesEngineThrottle() const
        {
            return true;
        }

        /// The current linear throttle output, after applying any limits.
        /// In most cases this will be the same as the input throttle output, but may be limited during a transition, or if throttle output
        /// is higher than what is allowed in the current mode.
        /// Also, in electric, below the "ThrottleForIdenticalDieselAndElectricRPM" percentage this will be lower than the input linear throttle
        /// if the electric Idle is lower, as this is ALWAYS the output as a percentage from Diesel Idle to Max (clamping at zero when below
        /// Diesel Idle).
        /// NOTE it is NOT the throttle to be applied to the Diesel engine - use EngineThrottleOutput() to determine that.
        ///
        virtual LinearThrottle ThrottleOutput() const
        {
            return LinearThrottle( LinearThrottle::NotFitted );
        }

        // The current throttle output expressed as a Jet Shaft RPM.
        virtual JetShaftRPM JetShaftSpeedOutput() const
        {
            return JetShaftRPM { HamJet::Types::HJTypes::RPM::Values::NotFitted };
        }

        virtual PhysicalThrottle EngineThrottleOutput() const
        {
            return PhysicalThrottle( PhysicalThrottle::NotFitted );
        }

        virtual HamJet::Types::HJTypes::Signal ThrottleFeedback() const
        {
            return HamJet::Types::HJTypes::Signal::Values::NotFitted;
        }

        virtual std::optional<HamJet::Protocols::AVX3Protocol::PROVISIONALThrottleControllerDetails> ThrottleControllerDetails() const
        {
            return {};
        }

        virtual std::optional<HamJet::Types::HJTypes::Discrete> AuxiliaryClutchOutput() const
        {
            return {};
        }

        virtual HamJet::Types::HJTypes::PowerUltraHighBipolar ElectricMachinePower() const
        {
            return HamJet::Types::HJTypes::PowerUltraHighBipolar::Values::NotFitted;
        }
        virtual HamJet::Types::HJTypes::RPMBipolar ElectricMachineRPM() const
        {
            return HamJet::Types::HJTypes::RPMBipolar::Values::NotFitted;
        }
        virtual HamJet::Types::HJTypes::RPM PropulsionRPMFeedback() const
        {
            return HamJet::Types::HJTypes::RPM::Values::NotFitted;
        }
        virtual HamJet::Types::HJTypes::TorqueBipolar ElectricMachineTorque() const
        {
            return HamJet::Types::HJTypes::TorqueBipolar::Values::NotFitted;
        }
        virtual HamJet::Types::HJTypes::ElectricMachineMode ElectricMachineMode() const
        {
            return HamJet::Types::HJTypes::ElectricMachineMode::NotFitted;
        }

        /// Current Propulsion-Line power mode.
        /// Don't use this for detecting if a Throttle Shutdown is needed as you might
        /// miss it - use IsRequestingThrottleShutdown instead.
        ///
        virtual HamJet::Types::AVX3Types::PropulsionLinePowerMode PowerMode() const
        {
            return HamJet::Types::AVX3Types::PropulsionLinePowerMode::Invalid;
        }

        virtual uint8_t PowerModeSequence() const
        {
            return 0;
        }

        virtual bool PowerModeIsLocked() const { return false; }

        virtual bool ZeroThrustElectricStopIsActive() const { return false; }

        virtual struct UpcomingEvent UpcomingEvent() const { return {};  }

        virtual bool DieselIsAvailable() const { return false; }
        virtual bool ElectricIsAvailable() const { return false; }
        virtual bool GenerationIsAvailable() const { return false; }
        virtual bool BoostIsAvailable() const { return false; }

        virtual bool AllowGearShiftAtSpeed() const { return false; }
        virtual bool ThrottleIsUnderElectricControl() const { return false; }
        // This is considered in addition to (as a logical OR with) the Parameter of the same name: Idle will always be forced if the Parameter is true,
        // but this allows an Output Controller to trigger the same behaviour on entry to backup or local when necessary, even if the Parameter itself is false.
        // If this is not overridden, the default implementation results in only the Parameter being taken into account.
        virtual bool ForceEngineIdleOnEntryToBackupOrLocal() const { return false; }
        virtual bool InternalCombustionAndElectricMachineRPMControlConflictIsPresent() const { return false; }

        /// What percentage the electric machine is contributing to the throttle?
        /// In torque or power mode it is based on the fraction of shaft power contributed by the electric machine
        virtual HamJet::Types::HJTypes::PercentageShort ElectricThrottleContribution()
        {
            return HamJet::Types::HJTypes::PercentageShort::NotFitted;
        }

        /// If true, the throttle output will be forced to idle when operating from an Inc/Dec control (local or backup).
        ///
        virtual bool ShouldForceIncDecIdle() const { return false; }

        virtual void UpdateHybridPowerModeLimits( HamJet::Types::HJTypes::RPM& maxElectricRPM,
                                                  HamJet::Types::HJTypes::RPM& maxDieselRPM,
                                                  HamJet::Types::HJTypes::RPM& maxGenerationRPM,
                                                  HamJet::Types::HJTypes::RPM& maxBoostRPM,
                                                  HamJet::Types::HJTypes::RPMUnipolarCoarse& maximumGenerationPowerRPM ) const { }

        /// The minimumThrottle provided must take into account any Idle Adjust / Idle Jack / Gain etc.
        /// See http://hamctl/trac/ticket/10372
        ///
        /// Returns the RPM (at the Jet Shaft) this powertrain is configured to deliver at the minimum throttle, based on the current Power Mode.
        /// It does not necessarily represent the RPM that will be achieved or even demanded:
        /// Ramps, limits, component faults or local control are not included in this calculation.
        ///
        /// This is used only to provide indication of the Idle RPM to the user, rather than having any control function.
        ///
        virtual JetShaftRPM IdleRPM( const LinearThrottle& minimumThrottle ) const
        {
            return JetShaftRPM{ JetShaftRPM::NotFitted };
        }

        /// Indicates that the propulsion is currently power limited.
        /// This means that the Propulsion-Line RPM may not be fully following up, and is presented as indication to the user instead of an Alarm.
        /// http://hamctl/trac/ticket/10557
        ///
        /// By default, detecting Power Limits is not implemented, and this returns false.
        ///
        virtual bool PowerLimitIsActive() const { return false; }

        // Common static functions (generic and common to ALL Output Controllers)

        /// State of the "Hybrid Transition Failed To Engage Gearbox" Error.
        ///
        static bool GearboxHasFailedToEngage() { return UpdateAndCheckCountout( _failedToEngageGearboxCountout ); }

        /// State of the "Hybrid Transition Failed To Disengage Gearbox" Error.
        ///
        static bool GearboxHasFailedToDisengage() { return UpdateAndCheckCountout( _failedToDisengageGearboxCountout ); };

        /// State of the "Hybrid Transition Failed To Engage Auxiliary Clutch" Error.
        ///
        static bool AuxiliaryClutchHasFailedToEngage() { return UpdateAndCheckCountout( _failedToEngageAuxiliarlyClutchCountout ); };

        /// State of the "Hybrid Transition Failed To Disengage Auxiliary Clutch" Error.
        ///
        static bool AuxiliaryClutchHasFailedToDisengage() { return UpdateAndCheckCountout( _failedToDisengageAuxiliarlyClutchCountout ); };

        /// @attribute Handler(TransitionFailedToEngageGearbox, Function)
        static void HandleTransitionFailedToEngageGearbox();

        /// @attribute Handler(TransitionFailedToDisengageGearbox, Function)
        static void HandleTransitionFailedToDisengageGearbox();

        /// @attribute Handler(TransitionFailedToEngageAuxiliaryClutch, Function)
        static void HandleTransitionFailedToEngageAuxiliaryClutch();

        /// @attribute Handler(TransitionFailedToDisengageAuxiliaryClutch, Function)
        static void HandleTransitionFailedToDisengageAuxiliaryClutch();

        /// Handle Vessel Power Mode Updated - Used to latch onto the active Leader for Vessel Power Mode and Power Mode Sequence.
        ///
        /// @attribute Handler(VesselPowerModeUpdated, Function)
        ///
        static void HandleVesselPowerModeUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
        {
            // We only get updated from the active leader
            if ( eventFlags.LatchedSourceUpdated )
            {
                // We assume that the Source Manager will only call this handler when Operational...
                // ... and we assume this is checked in enough other places that we don't need to #include "HamRTime/Diagnostics/Debug.h" here
                // also too as well...
                _pleadingRemoteController = &remoteController;
            }
        }

    protected:
        /// True to enable extended Debug/Trace message output.
        static constexpr bool _Trace = false;

        static HamJet::Types::AVX3Types::VesselPowerMode VesselPowerMode()
        {
            if ( _pleadingRemoteController == nullptr )
            {
                return HamJet::Types::AVX3Types::VesselPowerMode::Invalid;
            }
            return _pleadingRemoteController->VesselPowerMode().Value( HamJet::Types::AVX3Types::VesselPowerMode::Invalid );
        }

        static uint8_t VesselPowerModeSequence()
        {
            if ( _pleadingRemoteController == nullptr )
            {
                return 0;
            }
            return _pleadingRemoteController->PowerModeSequence().Value( 0 );
        }

        static bool InHybridAutomatic()
        {
            if ( _pleadingRemoteController == nullptr )
            {
                return false;
            }
            return _pleadingRemoteController->InHybridAutomatic().Value( false );
        }

        /// Should be called by each Output Controller when the Electric Machine In Local changes.
        ///
        /// @attribute Trigger(ElectricMachineIsInLocalChanged, Function)
        ///
        void ElectricMachineIsInLocalChanged();

        static inline HamJet::Models::SystemModels::AVX3::RemoteController* _pleadingRemoteController = nullptr;


    private:
        static constexpr uint32_t _GearShiftFailedReportCount = 5;
        static inline uint32_t _failedToEngageGearboxCountout = 0;
        static inline uint32_t _failedToDisengageGearboxCountout = 0;
        static inline uint32_t _failedToEngageAuxiliarlyClutchCountout = 0;
        static inline uint32_t _failedToDisengageAuxiliarlyClutchCountout = 0;

        static bool UpdateAndCheckCountout( uint32_t& countout );
    };

}
