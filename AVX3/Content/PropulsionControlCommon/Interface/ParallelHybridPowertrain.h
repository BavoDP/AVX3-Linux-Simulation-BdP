/// A model of a Parallel Hybrid Powertrain.
/// Maps Jet Shaft RPM, Gear, and optionally Generation load or Boost torque Demands to the actual Outputs,
/// as well as providing the ability to hand-over between Propulsion Line Power Modes.
/// It is composed of a mix of models of real, physical outputs such as the Internal Combustion Powertrain and Electric Machine,
/// as well as intermediate components that model the desired behaviour such as the Electric Transmission and Generation/Boost Clutches.
///

#pragma once

#include <optional>

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Utilities.h"

#include "AuxiliaryClutch.h"
#include "Bounds.h"
#include "Clutch.h"
#include "ElectricMachine.h"
#include "AuxiliaryElectricTransmission.h"
#include "GearboxManager.h"
#include "InternalCombustionPowertrain.h"
#include "JetModelManager.h"
#include "PowertrainStatus.h"
#include "PropulsionControlParameters.h"
#include "RampedOutput.h"
#include "Transmission.h"

namespace HamJet::RTE::Utilities
{
    template<uint8_t Capacity>
    class LinearInterpolater1D;
}

namespace AVX3::PropulsionControl
{
    static constexpr uint32_t MaxPowerCurvePoints = 15;
    using PowerCurve = HamJet::RTE::Utilities::LinearInterpolater1D<MaxPowerCurvePoints>;

    struct ParallelHybridPowertrain
    {
        explicit ParallelHybridPowertrain( HamJet::Types::HJTypes::ElectricMachineCoupling coupling );

        // Internal Combustion Throttle Control is achieved by a combination of the open-loop Throttle Calibration table,
        // with the addition of a limited closed-loop "fine-tuning" controller.
        void ConfigureInternalCombustionThrottleControl( HamJet::Types::HJTypes::RPM maximumRPMCompensation,
                                                         HamJet::Types::HJTypes::TimeInterval timeStep,
                                                         HamJet::Types::HJTypes::GainLow proportional,
                                                         HamJet::Types::HJTypes::GainLow integral,
                                                         HamJet::Types::HJTypes::Gain antiWindup )
        {
            _internalCombustion.Configure( maximumRPMCompensation, timeStep, proportional, integral, antiWindup );
        }

        [[nodiscard]]
        bool HasElectricMachineAuxiliaryClutch() const;

        /// Feedback Update functions
        void UpdateElectricMachineFeedback( HamJet::Types::HJTypes::ElectricMachineMode mode,
                                            HamJet::Types::HJTypes::RPMBipolar rpm,
                                            HamJet::Types::HJTypes::TorqueBipolar torque,
                                            HamJet::Types::HJTypes::PowerUltraHighBipolar power );

        void UpdateInternalCombustionFeedback( EngineRPM rpm );

        void UpdateJetShaftFeedback( JetShaftRPM rpm );

        /// Output Update functions.
        /// All of these functions set ALL of the state of the Powertrain to the correct state for the Power Mode and Gearbox State
        /// including managing transitions between states.
        ///
        PowertrainStatus UpdateElectric( JetShaftRPM rpmOutput,
                                         HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                         JetShaftRPM inGearRPMThreshold,
                                         bool forceFeedbackDriveIfDemandingDrive );

        PowertrainStatus UpdateDiesel( JetShaftRPM rpmOutput,
                                       HamJet::Types::HJTypes::GearboxState shaftEngagementOutput );

        /// Used when in Generation
        ///
        PowertrainStatus UpdateGeneration( JetShaftRPM rpmOutput,
                                           HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                           HamJet::Types::HJTypes::PowerUltraHighBipolar generationPower );

        /// Used when in Boost
        ///
        PowertrainStatus UpdateBoost( JetShaftRPM rpmOutput,
                                      HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                      const PowerCurve& powerCurve );

        /// Power Mode Transitions while in Drive:
        /// These also set ALL of the state of the Powertrain to the correct state
        /// IE: Call either one of the Update functions, or one of the Transition functions
        /// once per update cycle.
        /// All return PowertrainStatus::Ready when complete, otherwise will return the
        /// PowertrainStatus reflecting the stage of the Handover that is currently being executed.


        /// Engage the Boost Clutch to match Torque, then disengage the physical Gearbox and engage the Electric Transmission
        /// Diesel to Electric
        /// Generation to Electric (Phase 2)
        /// Boost to Electric (Phase 2)
        ///
        PowertrainStatus HandoverDieselToElectric( JetShaftRPM rpmOutput,
                                                   JetShaftRPM matchRPM,
                                                   HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                                   JetShaftRPM inGearRPMThreshold,
                                                   HamJet::Types::HJTypes::TorqueBipolar matchedJetShaftTorqueTolerance );

        /// Handover without matching torque by disengaging the physical Gearbox and then engage the Electric Transmission
        /// Diesel to Electric Unmatched
        /// Generation to Electric (Phase 2) Unmatched
        /// Boost to Electric (Phase 2)
        ///
        PowertrainStatus HandoverDieselToElectricUnmatched( Protected<JetShaftRPM> rpmOutput,
                                                            HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                                            JetShaftRPM inGearRPMThreshold,
                                                            JetShaftRPM maximumHandoverRPM );

        /// Disengage the Electric Gearbox Emulator and engage the physical Gearbox
        /// Electric to Diesel
        /// Electric to Generation (Phase 1)
        /// Electric to Boost (Phase 1)
        ///
        PowertrainStatus HandoverElectricToDiesel( Protected<JetShaftRPM> rpmOutput,
                                                   HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                                   JetShaftRPM inGearRPMThreshold,
                                                   JetShaftRPM maximumElectricRPM,
                                                   HamJet::Types::HJTypes::TorqueBipolar matchedJetShaftTorqueTolerance );

        /// Handover without matching torque by disengaging the Electric Gearbox Emulator then engaging the physical gearbox
        /// Electric to Diesel
        /// Electric to Generation (Phase 1)
        /// Electric to Boost (Phase 1)
        ///
        PowertrainStatus HandoverElectricToDieselUnmatched( Protected<JetShaftRPM> rpmOutput,
                                                            HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                                            JetShaftRPM maximumHandoverRPM );

        /// Handover from failsafe to Diesel
        /// Will ensure it is safe and then attempt to engage the physical gearbox if
        /// necessary
        ///
        PowertrainStatus HandoverFailsafeToDiesel( HamJet::Types::HJTypes::GearboxState gearboxOutput );

        /// Set the ICE to idle, disengage all transmissions and clutches.
        /// May take several calls to complete, will return true when the Electric Machine is
        /// off.
        /// The auxiliary clutch, if fitted, will be disengaged, but the main clutch will be left
        /// in its current state.
        /// Note that this will ignore auxiliary-clutch lower disengage limits to allow transmissions to be
        /// disengaged at zero-speed if necessary
        ///
        [[nodiscard]]
        bool DisengageAllTransmissions();

        /// Update the length in time of the ramp applied after starting the engine.
        /// The specified time will be taken as the time to ramp from rpmMin to rpmMax
        /// Setting *any* argument to an out-of-range value will result in the ramp time being set to 0 (i.e. no ramping)
        ///
        void UpdateEngineStartThrottleRampTime( HamJet::Types::HJTypes::TimeInterval rampTime,
                                                HamJet::Types::HJTypes::TimeInterval updatePeriod,
                                                JetShaftRPM rpmMin,
                                                JetShaftRPM rpmMax )
        {
            _handoverToDieselRPM.SetMaxRampTime( rampTime, updatePeriod, rpmMin.Value, rpmMax.Value );
        }

        void ForceHandoverDieselThrottle( JetShaftRPM idleRPM )
        {
            // This is Idle, it is safe to say there are no limits to apply here
            (void)_handoverToDieselRPM.UpdateAndGetRampedValue( Protected{ idleRPM }, false );
        }

        // Read-only accessors:
        // Outputs:
        const InternalCombustionPowertrain& InternalCombustion() const { return _internalCombustion; }
        const struct ElectricMachine& ElectricMachine() const { return _electricMachine; }
        std::optional<HamJet::Types::HJTypes::Discrete> ElectricMachineAuxiliaryClutchOutput() const;
        /// The current linear throttle output, expressed as a percentage from Diesel Idle to Maximum.
        /// When in electric, below the "ThrottleForIdenticalDieselAndElectricRPM" percentage this will be lower than the input linear throttle
        /// if the electric Idle is lower, as this is ALWAYS the output as a percentage from Diesel Idle to Max (clamping at zero when below Diesel Idle).
        LinearThrottle ThrottleOutput() const { return _throttleOutput; }

        JetShaftRPM JetShaftSpeedOutput() const { return _jetShaftOutput; }

        // Feedbacks:

        /// The best effort Jet Shaft RPM feedback, obtained by (basic) sensor fusion of the Electric Machine, Jet Shaft and Engine RPM Feedback.
        /// Is always the Absolute value, even when a Bipolar Feedback is available.
        ///
        [[nodiscard]]
        JetShaftRPM SelectedJetShaftRPMFeedback() const;

        HamJet::Types::HJTypes::GearboxState ShaftEngagementFeedback() const { return _feedback.ShaftEngagement; }
        HamJet::Types::HJTypes::ElectricMachineMode ElectricMachineModeFeedback() const { return _feedback.ElectricMachineMode; }
        /// We may have an Auxiliary Clutch Feedback available via the GearboxManager, but not attached to the Electric Machine.
        /// This is going to filter the Feedback based on whether this Powertrain has an Auxiliary Clutch.
        [[nodiscard]]
        HamJet::Types::HJTypes::Discrete ElectricMachineAuxiliaryClutchFeedback() const;

        /// The Feedback of the Electric Machine, converted to the Jet Shaft Equivalents.
        /// This is NOT NECESSARILY the Jet Shaft RPM/Torque/Power, in the case where there is a disengaged Aux Clutch the Electric Machine
        /// may be freely spinning (or not) independently to the actual Jet Shaft.
        ///
        JetShaftRPMBipolar JetShaftEquivalentElectricMachineRPMFeedback() const;
        HamJet::Types::HJTypes::TorqueBipolar JetShaftEquivalentElectricMachineTorqueFeedback() const;
        // Just for symmetry, Power is preserved across a Transmission (ignoring losses) so this is always equivalent to the Feedback itself.
        HamJet::Types::HJTypes::PowerUltraHighBipolar JetShaftEquivalentElectricMachinePowerFeedback() const;

        bool WouldBeAtSpeed( Unlimited<LinearThrottle> throttleOutput ) const;
        bool ElectricTransmissionIsEngaged() const { return _electricTransmission.IsEngaged(); }
        bool GenerationIsEngaged() const { return _generationClutch.IsEngaged(); }
        bool BoostIsEngaged() const { return _boostClutch.IsEngaged(); }
        bool InDieselOnly() const;
        bool GearboxEngageInhibit() const;

        // We apply a small grace to the At-Speed throttle threshold when applying it to the RPM feedback
        // This is to avoid errors in the engine calibration meaning that it is possible to transition on one side but not the other
        // when the throttle output is just below the threshold. We only apply this to the RPM feedback check, not the
        // throttle output check, which ensures adding this grace doesn't just push the problem up the scale.
        // Set to 2%, which is 35 RPM on Aria
        static constexpr LinearThrottle _AtSpeedRPMGrace{ HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::PercentageUnipolar>( 2 ) };
        bool IsAtSpeed() const;

        [[nodiscard]]
        Bounds<HamJet::Types::HJTypes::RPM> EngageGenerationJetShaftRPMBounds() const;

        [[nodiscard]]
        Bounds<HamJet::Types::HJTypes::RPM> DisengageGenerationJetShaftRPMBounds( bool ignoreLowerLimit = false ) const;

        bool ElectricMachineIsControllingShaftRPM() const;
        bool InternalCombustionIsControllingShaftRPM() const;

        void ForceNeutral();
        [[nodiscard]]
        /// Does the powertrain require a force neutral?
        /// This is one-shot, and calling this method will reset the _forceNeutral flag,
        /// so only call it if you're actually going to action it!
        /// If you want to know whether a Forced Neutral is happening, call PropulsionOutputController::ForcedNeutral
        bool IsForcingNeutral();

        bool EngineStartIsAllowed() const { return _engineStartIsAllowed; }
        void SetEngineStartAllowed( bool allowed ) { _engineStartIsAllowed = allowed; }

    private:
        static constexpr bool _Trace = false;

        struct Feedback
        {
            // Feedback from the Electric Machine
            HamJet::Types::HJTypes::ElectricMachineMode ElectricMachineMode = HamJet::Types::HJTypes::ElectricMachineMode::Unknown;
            HamJet::Types::HJTypes::RPMBipolar ElectricMachineRPM = HamJet::Types::HJTypes::RPMBipolar::Error;
            HamJet::Types::HJTypes::TorqueBipolar ElectricMachineTorque = HamJet::Types::HJTypes::TorqueBipolar::Error;
            HamJet::Types::HJTypes::PowerUltraHighBipolar ElectricMachinePower = HamJet::Types::HJTypes::PowerUltraHighBipolar::Error;

            // Jet-shaft speed from the JCU
            AVX3::JetShaftRPM JetShaftRPM{ HamJet::Types::HJTypes::RPM::Error };

            EngineRPM InternalCombustionRPM{ HamJet::Types::HJTypes::RPM::Error };

            /// Note that we set this internally, so it's the reported Shaft Engagement Feedback, NOT the real physical Gearbox Feedback.
            HamJet::Types::HJTypes::GearboxState ShaftEngagement = HamJet::Types::HJTypes::GearboxState::Unknown;
        };

        /// Ensure Disengaged functions:
        /// Return PowertrainState::Ready if the Transmission is disengaged, otherwise will return
        /// the PowertrainStatus reflecting the stage of the disengagement that is currently being
        /// executed.
        /// If the return type is not Ready, no other EnsureXDisengaged function should be called.
        ///
        [[nodiscard]]
        PowertrainStatus EnsureElectricTransmissionIsDisengaged( JetShaftRPM rpmOutput,
                                                                 HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                                                 bool ignoreAuxiliaryClutchDisengageLowerLimit = false );

        [[nodiscard]]
        PowertrainStatus EnsureBoostClutchIsDisengaged( JetShaftRPM rpmOutput,
                                                        HamJet::Types::HJTypes::GearboxState shaftEngagementOutput );

        [[nodiscard]]
        PowertrainStatus EnsureGenerationClutchIsDisengaged( JetShaftRPM rpmOutput,
                                                             HamJet::Types::HJTypes::GearboxState shaftEngagementOutput,
                                                             bool ignoreAuxiliaryClutchDisengageLowerLimit = false );

        [[nodiscard]]
        PowertrainStatus EnsureSafeForDiesel();

        /// Basic Update functions.
        /// All Update/Handover functions in the public interface must call one (and only one)
        /// of these functions.
        /// This is to make it easier to ensure that all variables are always being updated,
        /// and never freeze and become stale.
        void Update( JetShaftRPM rpm,
                     HamJet::Types::HJTypes::GearboxState physicalGearboxOutput );

        void Update( AuxiliaryElectricTransmission::Output output );

        void Update( JetShaftRPM rpm,
                     BoostClutch::Output output );

        void Update( JetShaftRPM rpm,
                     GenerationClutch::Output output );

        void UpdateAuxiliaryClutchOutput( HamJet::Types::HJTypes::Discrete output );

        [[nodiscard]]
        HamJet::Types::HJTypes::RPMBipolar JetShaftRPMToElectricMachine( JetShaftRPMBipolar rpm ) const;

        [[nodiscard]]
        HamJet::Types::HJTypes::TorqueBipolar JetShaftTorqueToElectricMachine( HamJet::Types::HJTypes::TorqueBipolar torque ) const;

        [[nodiscard]]
        HamJet::Types::HJTypes::PowerUltraHighBipolar JetShaftPowerToElectricMachine( HamJet::Types::HJTypes::PowerUltraHighBipolar power ) const;

        [[nodiscard]]
        Bounds<HamJet::Types::HJTypes::RPM> JetShaftEquivalentAuxiliaryClutchPTIEngageRPMBounds() const;

        [[nodiscard]]
        Bounds<HamJet::Types::HJTypes::RPM> JetShaftEquivalentAuxiliaryClutchPTIDisengageRPMBounds( bool ignoreLowerLimit = false ) const;

        InternalCombustionPowertrain _internalCombustion;
        struct ElectricMachine _electricMachine;

        // Only one transmission can be engaged at a time, and there are certain rules about what must happen before a transmission can engage.
        AuxiliaryElectricTransmission _electricTransmission;
        BoostClutch _boostClutch;
        GenerationClutch _generationClutch;

        const PowerCurve* _plastBoostPowerCurve = nullptr;

        // A parallel Hybrid Powertrain may or may not have an Auxiliary Clutch to connect the Electric Machine to the Jet Shaft.
        // If it does not, the Electric Machine is assumed directly connected to the Jet Shaft.
        std::optional<AuxiliaryClutch> _auxiliaryClutch;

        RampedJetShaftRPMOutput _handoverToDieselRPM;
        struct Feedback _feedback;
        /// The current linear throttle output, expressed as a percentage from Diesel Idle to Maximum.
        LinearThrottle _throttleOutput;
        // The current throttle output expressed as an RPM.
        JetShaftRPM _jetShaftOutput;
        bool _forceNeutral = false;
        bool _engineStartIsAllowed = false;
    };
}
