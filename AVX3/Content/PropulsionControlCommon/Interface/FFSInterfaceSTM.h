/// Class to implement Fire-Fighting System (FFS) Interface state machine functions for a Propulsion-Line.
///

#pragma once


// Includes
#include "Generated/BaseFFSInterfaceSTM.h"
#include "HamRTime/Timing/Timer.h"
#include "HJTypes/Types.h"


// Types

namespace AVX3
{
    class FFSInterfaceSTM : public BaseFFSInterfaceSTM
    {
    public:
        /// Constructor
        ///
        FFSInterfaceSTM() :
            _timerExpiredCallback( this, &FFSInterfaceSTM::TimerExpired ),
            _disengageDelay( _timerExpiredCallback )
        { }

        /// Start the state machine
        ///
        void Start()
        {
            StartMachine();
        }

        /// Stop the state machine (used if there is no FFS)
        ///
        void Stop()
        {
            SetState( State::Invalid );
        }

        bool IsRunning() const { return GetState() != State::Invalid; }

        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed( State previous, State current ) const override;

        /// Indicates the current state of this Propulsion-Line's FFS Interface.
        ///
        HamJet::Types::HJTypes::JETfighterState FiFiState() const;

    private:
        /// IStateMachine Emit() function implementation.
        /// Calls the SignalEmitted() Trigger function.
        ///
        void Emit( Signal signal ) const override;

        /// Passes on state changes to any handlers.
        ///
        /// @attribute Trigger(FFSInterfaceSTMChanged, Function)
        ///
        static void StateChanged( State previous, State current );

        /// Passes on signals emitted by the state machine to any handlers.
        ///
        /// @attribute Trigger(FFSInterfaceSignal, Function)
        ///
        static void SignalEmitted( Signal signal );


        ///  Guard Function Implementations
        bool FiFiTypeIsShared() override;
        bool IsLeading() override;

        /// Action Function Implementations
        void DisablePumpClutchInterlock() override;
        void EnablePumpClutchInterlock() override;
        void Start1sDelay() override;

        HamJet::RTE::Patterns::Functor<FFSInterfaceSTM, void> _timerExpiredCallback;
        HamJet::RTE::Timing::Timer _disengageDelay;
    };

}
