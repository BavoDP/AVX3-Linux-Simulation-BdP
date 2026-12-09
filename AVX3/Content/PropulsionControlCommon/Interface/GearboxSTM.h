/// GearboxSTM class to implement state machine functions
///

#pragma once


// Includes
#include <stdint.h>

#include "Generated/BaseGearboxSTM.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJTypes/Types.h"

// Defines & Macros

// Types

namespace AVX3
{
    class GearboxSTM : public BaseGearboxSTM
    {
    public:
        /// Constructor
        ///
        GearboxSTM();

        /// Start the state machine
        ///
        void Start();

        /// Passes on Gearbox state-machine changes to any handlers.
        ///
        /// @param pgearbox     Pointer to the GearboxSTM instance that had a state change.
        /// @param previous     Previous state of the Gearbox state machine.
        /// @param current      Current state of the Gearbox state machine.
        ///
        /// @attribute Trigger(GearboxSTMStateChanged, Function)
        ///
        static void StateChanged(const GearboxSTM* pgearbox, BaseGearboxSTM::State previous, BaseGearboxSTM::State current);

        /// Passes on signals emitted by Gearbox state-machine to any handlers.
        ///
        /// @param pgearbox     Pointer to the GearboxSTM instance that emitted a signal.
        /// @param signal       Signal that the Gearbox state machine emitted.
        ///
        /// @attribute Trigger(GearboxSTMSignal, Function)
        ///
        static void SignalEmitted(const GearboxSTM* pgearbox, Signal signal);

        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed(State previous, State current) const override;

        /// IStateMachine Emit() function implementation.
        /// Calls the SignalEmitted() Trigger function.
        ///
        void Emit(Signal signal) const override;

        /// Is gearshift inhibited right now?
        bool ShiftInhibitedToDrive() override { return ShiftInhibited( HamJet::Types::HJTypes::GearboxState::Drive ); }
        bool ShiftInhibitedToBackflush() override { return ShiftInhibited( HamJet::Types::HJTypes::GearboxState::Backflush ); }
        bool ShiftInhibitedToNeutral() override { return ShiftInhibited( HamJet::Types::HJTypes::GearboxState::Neutral ); }

        /// Does this gearbox have Backflush?
        bool BackflushIsFitted() override { return _backflushIsFitted; }

        /// Does the gearbox feedback say we are in Neutral?
        bool FeedbackIsNeutral() override { return _feedbackState == HamJet::Types::HJTypes::GearboxState::Neutral; }

        /// How many times have we been shift inhibited?
        uint32_t ShiftInhibitCount() const { return _shiftInhibitCount; };

        bool SimulatedFeedbackTimerExpired()
        {
            return _simulatedFeedbackTimer.IsExpired();
        }

        void SetFeedback( HamJet::Types::HJTypes::GearboxState feedbackState );

        HamJet::Types::HJTypes::GearboxState Feedback() const { return _feedbackState; }

        void SetBackflushIsFitted( bool isFitted ) { _backflushIsFitted = isFitted; }

    protected:
        void ExitTo( State next ) override;

    private:

        bool ShiftInhibited(HamJet::Types::HJTypes::GearboxState toState);

        /// The Simulated feedback timer is restarted on every state change. For simulated feedback, the GearboxManager::UpdateFeedback() method
        /// checks for expiry, and creates the necessary FedbackXXX() events
        HamJet::RTE::Timing::ExpiryTimer _simulatedFeedbackTimer;

        /// Were we shift inhibited last time we changed gear?
        uint32_t _shiftInhibitCount;

        HamJet::Types::HJTypes::GearboxState _feedbackState;
        bool _backflushIsFitted;
    };

}
