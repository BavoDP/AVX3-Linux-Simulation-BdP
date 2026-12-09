/// Definitions of the Transitions between the different Hybrid Modes
///

#pragma once

#include "ParallelHybridOutput.h"
#include "ParallelHybridPowertrain.h"
#include "PowertrainStatus.h"
#include "RampControl.h"
#include "RampedOutput.h"
#include "HamRTime/Timing/ExpiryTimer.h"

namespace AVX3
{
    class Transition
    {
    public:
        enum class Result
        {
            // The caller should call Update again immediately
            CallAgain,
            // The caller should just continue, and call Update again the next time around
            Continue,
            // The Transition is complete, the caller should End the Transition and move on
            Complete,
            // The Transition could not be completed, but is left in a state where it's safe
            // to return to the prior Power Mode. The caller should End the Transition and return
            // to the prior state.
            GracefulFailure,
            // The Transition could not be completed, and has left control in a state where
            // there's no graceful return (or in an unknown state).
            // The caller should End the Transition and go to Failsafe.
            // PENDING - IPA - These failure modes should be kept to an absolute minimum.
            // This is just a prompt to think carefully about the result of aborting a transition,
            // and the required actions to return to the prior Power Mode at each step.
            CriticalFailure
        };

        // Enums just because constructing with 6 booleans is hard to keep track of
        enum class RPMControl { No, Yes, ToDisengageOnly };

        enum class PowerControl { No, Yes };

        enum class TorqueControl { No, Yes };

        enum class EngineControlIfAtSpeed { No, Yes };

        enum class IgnoreShiftInhibitsIfAtSpeed { No, Yes };

        enum class AtIdle { No, Yes };

        struct ControlRequirements
        {
            enum RPMControl RPMControl = RPMControl::No;
            enum PowerControl PowerControl = PowerControl::No;
            enum TorqueControl TorqueControl = TorqueControl::No;
            // To perform synchronised gearbox transitions at speed requires Start/Stop as well as
            // Throttle Calibration and Engine RPM monitoring, as well as Torque Control,
            // and requires the ability to ignore the usual Gearbox Shift Inhibits, BUT only if done at Speed.
            // Transitions that require these should also implement handling that does not rely on these features,
            // if not done at Speed.
            enum EngineControlIfAtSpeed EngineControlIfAtSpeed = EngineControlIfAtSpeed::No;
            enum IgnoreShiftInhibitsIfAtSpeed IgnoreShiftInhibitsAtSpeed = IgnoreShiftInhibitsIfAtSpeed::No;
            enum AtIdle AtIdle = AtIdle::No;
        };

        using SpecialRequirementsAreMetFunction = bool();

        const struct Requirements
        {
            SpecialRequirementsAreMetFunction* pSpecial;
            ControlRequirements Control;

            bool SpecialRequirementsAreMet() const
            {
                // No special requirements = OK
                return ( ( pSpecial == nullptr ) || ( *pSpecial )( ) );
            }
        } Requirements;

        static constexpr ControlRequirements NoRequirements
        {
            RPMControl::No,
            PowerControl::No,
            TorqueControl::No,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::No,
            AtIdle::No
        };
        static constexpr ControlRequirements GenerationRequirements
        {
            RPMControl::No,
            PowerControl::Yes,
            TorqueControl::No,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::No,
            AtIdle::No
        };
        static constexpr ControlRequirements BoostRequirements
        {
            RPMControl::No,
            PowerControl::No,
            TorqueControl::Yes,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::No,
            AtIdle::No
        };
        static constexpr ControlRequirements ElectricToDieselRequirements
        {
            RPMControl::Yes,
            PowerControl::No,
            TorqueControl::Yes,
            EngineControlIfAtSpeed::Yes,
            IgnoreShiftInhibitsIfAtSpeed::Yes,
            AtIdle::No
        };
        static constexpr ControlRequirements ElectricToDieselUnmatchedRequirements
        {
            // With auxiliary clutch, we need RPM control as we need to ensure
            // the EM RPM is within the disengage bounds.
            // If we don't have RPM control, we should use the via-Failsafe transition instead
            RPMControl::ToDisengageOnly,
            PowerControl::No,
            TorqueControl::No,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::No,
            AtIdle::Yes
        };
        static constexpr ControlRequirements GenerationAndBoostRequirements
        {
            RPMControl::No,
            PowerControl::Yes,
            TorqueControl::Yes,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::No,
            AtIdle::No
        };
        static constexpr ControlRequirements ElectricToGenerationRequirements
        {
            RPMControl::Yes,
            PowerControl::Yes,
            TorqueControl::Yes,
            EngineControlIfAtSpeed::Yes,
            IgnoreShiftInhibitsIfAtSpeed::Yes,
            AtIdle::No
        };
        static constexpr ControlRequirements ElectricToGenerationUnmatchedRequirements
        {
            RPMControl::Yes,
            PowerControl::Yes,
            TorqueControl::No,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::No,
            AtIdle::Yes
        };
        static constexpr ControlRequirements ElectricToBoostRequirements
        {
            RPMControl::Yes,
            PowerControl::No,
            TorqueControl::Yes,
            EngineControlIfAtSpeed::Yes,
            IgnoreShiftInhibitsIfAtSpeed::Yes,
            AtIdle::No
        };
        static constexpr ControlRequirements DieselToElectricRequirements
        {
            RPMControl::Yes,
            PowerControl::No,
            TorqueControl::Yes,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::Yes,
            AtIdle::No
        };
        static constexpr ControlRequirements BoostToElectricRequirements
        {
            RPMControl::Yes,
            PowerControl::No,
            TorqueControl::Yes,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::Yes,
            AtIdle::No
        };
        static constexpr ControlRequirements GenerationToElectricRequirements
        {
            RPMControl::Yes,
            PowerControl::No,
            TorqueControl::Yes,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::Yes,
            AtIdle::No
        };
        static constexpr ControlRequirements ToElectricUnmatchedRequirements
        {
            RPMControl::Yes,
            PowerControl::No,
            TorqueControl::No,
            EngineControlIfAtSpeed::No,
            IgnoreShiftInhibitsIfAtSpeed::No,
            AtIdle::Yes
        };

        Transition() : Requirements{ nullptr, NoRequirements } {}

        explicit Transition( ControlRequirements requirements ) :
            Requirements { nullptr, requirements }
        {}

        Transition( SpecialRequirementsAreMetFunction* pspecialRequirements, ControlRequirements requirements ) :
            Requirements{ pspecialRequirements, requirements }
        {}

        // Type definitions for injecting different functions to Transitions:
        using UpdateOutputsFunction = PropulsionControl::PowertrainStatus( PropulsionControl::ParallelHybridOutput );
        using IsCompleteFunction = bool( HamJet::Types::HJTypes::GearboxState shaftEngagement );

        virtual void Start() = 0;
        virtual void End() = 0;

        virtual Result Update( PropulsionControl::ParallelHybridPowertrain& powertrain,
                               const PropulsionControl::ParallelHybridOutput& output ) = 0;

    protected:
        static constexpr bool _Trace = false;

        static Result AwaitCompletion( PropulsionControl::PowertrainStatus status )
        {
            return ( status == PropulsionControl::PowertrainStatus::Ready ) ? Result::Complete : Result::Continue;
        }

        static void HandleTransitionFailed( PropulsionControl::PowertrainStatus statusWhenFailed );

        /// @attribute Trigger(TransitionFailedToEngageGearbox, Function)
        static void FailedToEngageGearbox();

        /// @attribute Trigger(TransitionFailedToDisengageGearbox, Function)
        static void FailedToDisengageGearbox();

        /// @attribute Trigger(TransitionFailedToEngageAuxiliaryClutch, Function)
        static void FailedToEngageAuxiliaryClutch();

        /// @attribute Trigger(TransitionFailedToDisengageAuxiliaryClutch, Function)
        static void FailedToDisengageAuxiliaryClutch();

        static void StartTransitionFailedTimer( HamJet::RTE::Timing::ExpiryTimer& timer, PropulsionControl::PowertrainStatus handoverStatus );

        /// Additional grace on top of the wait time to wait for the output to change
        static constexpr auto _GearChangeGraceTime = HamJet::Types::HJTypes::TimeInterval::FromConstant( 1 );

        static HamJet::Types::HJTypes::TimeInterval GearChangeWaitTime();
        static HamJet::Types::HJTypes::TimeInterval AuxiliaryClutchChangeWaitTime();

        static JetShaftRPM MaximumUnmatchedHandoverRPM();
    };

    class NullTransition : public Transition
    {
    public:
        NullTransition() = default;

        void Start() override {}
        void End() override {}

        Result Update( PropulsionControl::ParallelHybridPowertrain& powertrain,
                       const PropulsionControl::ParallelHybridOutput& output ) override
        {
            return Result::Complete;
        }
    };

    class ToFailsafeTransition : public Transition
    {
    public:
        enum class Step
        {
            Inactive,
            Initial,
            AwaitingDisengage,
        };

        ToFailsafeTransition() = default;

        void Start() override
        {
            _step = Step::Initial;
            _doItAnywayTimer.Stop();
        }

        void End() override { _step = Step::Inactive; }

        Result Update( PropulsionControl::ParallelHybridPowertrain& powertrain,
                       const PropulsionControl::ParallelHybridOutput& output ) override;

    private:
        Step _step = Step::Inactive;
        // This transition will err on the side of "doing it anyway" rather than failing in the event of timeout.
        HamJet::RTE::Timing::ExpiryTimer _doItAnywayTimer;
    };

    class DirectTransition : public Transition
    {
    public:
        enum class Step
        {
            Inactive,
            // Run the provided Update Outputs function
            Initial,
            // Keep running the transition until it is completed
            WaitForCompletion
        };

        DirectTransition( UpdateOutputsFunction* pupdateOutputs,
                          IsCompleteFunction* pisComplete,
                          SpecialRequirementsAreMetFunction* pspecialRequirements,
                          ControlRequirements controlRequirements ) :
            Transition( pspecialRequirements, controlRequirements ),
            _pupdateOutputs( pupdateOutputs ),
            _pisComplete( pisComplete )
        {}

        void Start() override
        {
            _step = Step::Initial;
            _transitionFailedTimer.Stop();
        }

        void End() override { _step = Step::Inactive; }

        /// Outputs are frozen at the start (if configured) and any changes will be ramped to at the end of the transition
        ///
        Result Update( PropulsionControl::ParallelHybridPowertrain& powertrain,
                       const PropulsionControl::ParallelHybridOutput& output ) override;

    private:
        Step _step = Step::Inactive;
        UpdateOutputsFunction* _pupdateOutputs;
        IsCompleteFunction* _pisComplete;
        HamJet::RTE::Timing::ExpiryTimer _transitionFailedTimer;
    };

    class FailsafeToDieselTransition : public Transition
    {
    public:
        enum class Step
        {
            Inactive,
            Initial,
            StartingEngine,
            PrepareHandover,
            Handover,
        };

        explicit FailsafeToDieselTransition( SpecialRequirementsAreMetFunction* pspecialRequirements ) :
            Transition( pspecialRequirements, NoRequirements )
        {}

        void Start() override
        {
            _step = Step::Initial;
            _doItAnywayTimer.Stop();
            _engineRampDelayTimer.Stop();
            _engineStartStaggerDelayTimer.Stop();
        }

        void End() override { _step = Step::Inactive; }

        Result Update( PropulsionControl::ParallelHybridPowertrain& powertrain,
                       const PropulsionControl::ParallelHybridOutput& output ) override;

    private:
        static constexpr bool _Debug = false;
        Step _step = Step::Inactive;
        HamJet::RTE::Timing::ExpiryTimer _transitionFailedTimer;
        // If the transmission is disengaged, there is no benefit to failing gracefully back to Failsafe,
        // so if this timer expires this Transition will just complete
        HamJet::RTE::Timing::ExpiryTimer _doItAnywayTimer;
        HamJet::RTE::Timing::ExpiryTimer _engineRampDelayTimer;
        HamJet::RTE::Timing::ExpiryTimer _engineStartStaggerDelayTimer;
    };

    class ElectricToDieselGenerationOrBoostTransition : public Transition
    {
    public:
        enum class Step
        {
            Inactive,
            Initial,
            StartingEngine,
            // Always Handover to Diesel, the transition between Diesel and Generation or Boost is handled by UpdateOutputs
            Handover,
            UpdateOutputs,
        };

        enum class ShaftEngagementStrategy
        {
            TorqueMatch,
            Unmatched,
            ForceNeutral,
        };

        // UpdateOutputs and IsComplete Functions may be nullptr in the case of transitioning to Diesel only
        ElectricToDieselGenerationOrBoostTransition( ShaftEngagementStrategy strategy,
                                                     UpdateOutputsFunction* pupdateOutputs,
                                                     IsCompleteFunction* pisComplete,
                                                     SpecialRequirementsAreMetFunction* pspecialRequirements,
                                                     ControlRequirements requirements ) :
            Transition( pspecialRequirements, requirements ),
            _pupdateOutputs( pupdateOutputs ),
            _pisComplete( pisComplete ),
            _strategy( strategy )
        {}

        void Start() override
        {
            _step = Step::Initial;
            _transitionFailedTimer.Stop();
            _engineRampDelayTimer.Stop();
            _engineStartStaggerDelayTimer.Stop();
        }

        void End() override { _step = Step::Inactive; }

        Result Update( PropulsionControl::ParallelHybridPowertrain& powertrain,
                       const PropulsionControl::ParallelHybridOutput& output ) override;

    private:
        Step _step = Step::Inactive;
        UpdateOutputsFunction* _pupdateOutputs;
        IsCompleteFunction* _pisComplete;
        HamJet::RTE::Timing::ExpiryTimer _transitionFailedTimer;
        HamJet::RTE::Timing::ExpiryTimer _engineRampDelayTimer;
        HamJet::RTE::Timing::ExpiryTimer _engineStartStaggerDelayTimer;
        ShaftEngagementStrategy _strategy;
    };

    class ToElectricTransition : public Transition
    {
    public:
        enum class Step
        {
            Inactive,
            Initial,
            Handover,
        };

        ToElectricTransition( SpecialRequirementsAreMetFunction* pspecialRequirements,
                              ControlRequirements requirements, bool isMatched ) :
            Transition( pspecialRequirements, requirements ),
            _lastPowertrainStatus( PropulsionControl::PowertrainStatus::Invalid ),
            _isMatched( isMatched )
        {
        }

        ToElectricTransition( ControlRequirements requirements, bool isMatched ) :
            ToElectricTransition( nullptr, requirements, isMatched )
        {
        }

        void Start() override
        {
            _step = Step::Initial;
            _transitionFailedTimer.Stop();
        }

        Result Update( PropulsionControl::ParallelHybridPowertrain& powertrain,
                       const PropulsionControl::ParallelHybridOutput& output ) override;

        void End() override { _step = Step::Inactive; }

        void UpdateHandoverThrottleRampTime( HamJet::Types::HJTypes::TimeInterval rampTime,
                                             HamJet::Types::HJTypes::TimeInterval updatePeriod,
                                             JetShaftRPM rpmMin,
                                             JetShaftRPM rpmMax )
        {
            _handoverRPM.SetMaxRampTime( rampTime, updatePeriod, rpmMin.Value, rpmMax.Value );
        }

    protected:
        PropulsionControl::RampedJetShaftRPMOutput _handoverRPM;

    private:
        Step _step = Step::Inactive;
        HamJet::RTE::Timing::ExpiryTimer _transitionFailedTimer;
        PropulsionControl::PowertrainStatus _lastPowertrainStatus;
        bool _isMatched;
    };

    class DieselToElectricTransition : public ToElectricTransition
    {
    public:
        // Currently: Requires Torque to transition, and if done at speed requires ignoring Gearbox Shift Inhibits.
        explicit DieselToElectricTransition( bool isMatched ) :
            ToElectricTransition( isMatched ? Transition::DieselToElectricRequirements : Transition::ToElectricUnmatchedRequirements,
                                  isMatched )
        {}
    };

    class BoostToElectricTransition : public ToElectricTransition
    {
    public:
        // Currently: Requires Torque to transition, and if done at speed requires ignoring Gearbox Shift Inhibits.
        // Boost To Electric ALWAYS matched - if we're able to be in boost mode, we can definately do matched transition.
        BoostToElectricTransition() :
            ToElectricTransition( Transition::BoostToElectricRequirements, true )
        {}
    };

    class GenerationToElectricTransition : public ToElectricTransition
    {
    public:
        // Currently: Requires Torque to transition, and if done at speed requires ignoring Gearbox Shift Inhibits.
        GenerationToElectricTransition( bool isMatched, SpecialRequirementsAreMetFunction* pspecialRequirements ) :
            ToElectricTransition( pspecialRequirements, isMatched ? Transition::GenerationToElectricRequirements : Transition::ToElectricUnmatchedRequirements,
                                  isMatched )
        {}
    };
}