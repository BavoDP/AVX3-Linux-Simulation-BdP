/// TerminatorSetup state-machine
///
/// Based on various inputs this determines the state of the Terminator Setup in the BIU
///
///

//Includes
#include "TerminatorSetupSTM.h"

namespace AVX3
{
    void TerminatorSetupSTM::StartCoolDownTimer()
    {
        _notOperationalCoolDownTimer.StartOneShot( _NotOperationalCoolDownTime );
    }

    void TerminatorSetupSTM::StartThirdButtonTimer()
    {
        _thirdButtonTimer.StartOneShot( _ThirdButtonWaitTime );
    }

    /// IStateMachine Changed() function implementation.
    ///
    void TerminatorSetupSTM::Changed( State previous, State current ) const
    {
        StateChanged( previous, current );
    }

    /// IStateMachine Emit() function implementation.
    ///
    void TerminatorSetupSTM::Emit( Signal signal ) const
    {
        SignalEmitted( signal );
    }

}