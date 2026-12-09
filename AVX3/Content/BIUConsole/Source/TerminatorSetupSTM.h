/// TerminatorSetup state-machine
///
/// Based on various inputs this determines the state of the Terminator Setup in the BIU
///
///

#pragma once

//Includes
#include "Generated/BaseTerminatorSetupSTM.h"
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Patterns/Functor.h"

#include "CANTerminator.h"

namespace AVX3
{
class TerminatorSetupSTM : public BaseTerminatorSetupSTM
{
public:
    TerminatorSetupSTM():
        _notOperationalCoolDownTimerCallback( this, &TerminatorSetupSTM::CoolDownTimeout ),
        _notOperationalCoolDownTimer( _notOperationalCoolDownTimerCallback ),
        _thirdButtonTimerCallback( this, &TerminatorSetupSTM::ThirdButtonPressTimeout ),
        _thirdButtonTimer( _thirdButtonTimerCallback ),
        _terminatorIsOnFunction( CANTerminator::IsSet )
    {
    };

    void StartMachine() { BaseTerminatorSetupSTM::StartMachine(); }

    /// Find out whether terminator is on or not.
    ///
    bool TerminatorIsOn() override { return ( _terminatorIsOnFunction() == HamJet::Types::HJTypes::Discrete::On ); }

    /// Start the cool down timer.
    ///
    void StartCoolDownTimer() override;

    /// Start third button timer.
    ///
    void StartThirdButtonTimer() override;

    /// IStateMachine Changed() function implementation.
    /// Calls the StateChanged() Trigger function.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Calls the SignalEmitted() Trigger function.
    ///
    void Emit( Signal signal ) const override;

    /// Passes on state changes actioned by the TerminatorSetupSTM to any handlers
    ///
    /// @attribute Trigger(TerminatorSetupSTMStateChanged, Function)
    ///
    static void StateChanged( State previous, State current );

    /// Passes on signals emitted by the TerminatorSetupSTM to any handlers.
    ///
    /// @attribute Trigger(TerminatorSetupSTMSignal, Function)
    ///
    static void SignalEmitted( Signal signal );

private:

    /// Cool down time before we enable the terminator key press sequence.
    /// See: "Systems\AVX\03 System Design\01 System Requirements\02 Systems Models (SYSML)\AVXBindingActivities_v1.vsd"
    ///      'ACT: Application CAN Terminator Setup'
    static const uint32_t _NotOperationalCoolDownTime = 10000;

    /// Time before we reset the key sequence while waiting for the third button press.
    /// See: "Systems\AVX\03 System Design\01 System Requirements\02 Systems Models (SYSML)\AVXBindingActivities_v1.vsd"
    ///      'ACT: Application CAN Terminator Setup'
    static const uint32_t _ThirdButtonWaitTime = 10000;

    HamJet::RTE::Patterns::Functor<TerminatorSetupSTM, void> _notOperationalCoolDownTimerCallback;
    HamJet::RTE::Timing::Timer _notOperationalCoolDownTimer;
    HamJet::RTE::Patterns::Functor<TerminatorSetupSTM, void> _thirdButtonTimerCallback;
    HamJet::RTE::Timing::Timer _thirdButtonTimer;

    HamJet::RTE::Patterns::Function<HamJet::Types::HJTypes::Discrete> _terminatorIsOnFunction;
};

}