/// ShaftBrakeSTM class to implement state machine functions
///

#pragma once


// Includes
#include <stdint.h>

#include "Generated/BaseShaftBrakeSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Patterns/Hermit.h"
#include "HJTypes/Types.h"
#include "FeedbackManager.h"
#include "PropulsionOutputController.h"
// Defines & Macros

// Types

namespace AVX3
{
    class ShaftBrakeSTM : public BaseShaftBrakeSTM
    {
    public:
        /// Constructor
        ///
        ShaftBrakeSTM();

        /// Start the state machine
        ///
        void Start( HamJet::Types::HJTypes::ShaftBrakeConfiguration mode);

        void Tick();

        /// Passes on Shaft brake state-machine changes to any handlers.
        ///
        /// @param pshaftbrake     Pointer to the ShaftBrakeSTM instance that had a state change.
        /// @param previous     Previous state of the ShaftBrake state machine.
        /// @param current      Current state of the ShaftBrake state machine.
        ///
        /// @attribute Trigger(ShaftBrakeSTMStateChanged, Function)
        ///
        static void StateChanged(const ShaftBrakeSTM* pshaftbrake, BaseShaftBrakeSTM::State previous, BaseShaftBrakeSTM::State current);

        /// Passes on signals emitted by ShaftBrake state-machine to any handlers.
        ///
        /// @param pshaftBrake     Pointer to the ShaftBrakeSTM instance that emitted a signal.
        /// @param signal       Signal that the ShaftBrake state machine emitted.
        ///
        /// @attribute Trigger(ShaftBrakeSTMSignal, Function)
        ///
        static void SignalEmitted(const ShaftBrakeSTM* pshaftBrake, Signal signal);

        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed(State previous, State current) const override;

        /// IStateMachine Emit() function implementation.
        /// Calls the SignalEmitted() Trigger function.
        ///
        void Emit(Signal signal) const override;

        /// Is gearshift get inhibited?
        bool GearShiftNotInhibited() override { return  PowertrainOutput::Controller().ShiftWouldBeInhibited() == false; }
        bool ShaftEngagementDemandIsNeutral() override { return PropulsionOutputController::ShaftEngagementDemand() == HamJet::Types::HJTypes::GearboxState::Neutral; }
        bool ShaftEngagementFeedbackIsNeutral() override { return FeedbackManager::ShaftEngagement() == HamJet::Types::HJTypes::GearboxState::Neutral; }
        bool IsManual() override;
        bool IsNotFitted() override;
        bool ShaftSpeedIsBelowOrEqualThreshold() override;
        bool InputShaftBrakeEngaged() override;

    protected:
        void ExitTo( State next ) override;

    private:
        static constexpr bool _Trace = false;

        HamJet::Types::HJTypes::ShaftBrakeConfiguration _controlMode;
        HamJet::Types::HJTypes::ShaftBrakeStatus _shaftBrakeStatus;
        HamJet::RTE::Timing::ExpiryTimer _delayTimer;
        bool _isShaftBrakeFitted;

    };
}
