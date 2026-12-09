/// Leadership StateMachine for a node.
///

//Includes
#include "LeadershipSTM.h"

namespace AVX3
{
/// IStateMachine Changed() function implementation.
///
void LeadershipSTM::Changed( State previous, State current ) const
{
    StateChanged( this, previous, current );
}

/// IStateMachine Emit() function implementation.
///
void LeadershipSTM::Emit( Signal signal ) const
{
    (void)signal;
}

}
// namespace AVX3
