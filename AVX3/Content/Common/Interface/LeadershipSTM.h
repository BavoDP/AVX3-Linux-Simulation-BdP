/// Leadership State Machine for a Leader Node.
///

#pragma once

//Includes
#include "BaseLeadershipSTM.h"

#include "AVX3Types/Types.h"


namespace AVX3
{
class LeadershipSTM : public BaseLeadershipSTM
{
public:
    LeadershipSTM()
    {
        StartMachine();
    };

    /// IStateMachine Changed() function implementation.
    /// Calls the StateChanged() Trigger function.
    ///
    void Changed( State previous, State current ) const override;

    /// IStateMachine Emit() function implementation.
    /// Currently does NOTHING!
    ///
    void Emit( Signal signal ) const override;

private:

    /// Passes on Leadership state changes to any handlers.
    ///
    /// @attribute Trigger(LeadershipSTMStateChanged, Function)
    ///
    static void StateChanged( const LeadershipSTM* psignallingSTM, State previous, State current );
};

}
// namespace AVX3
