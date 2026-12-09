/// Operating Condition StateMachine for a node
///
/// Keeps track of the operating condition of a node.
/// States are NonOperational, NonParticipating, FullyOperational and OperationalWithCommsErrors
/// Substates of NonParticipating are InitialisingComms, EstablishingTrust, CommsRecovery, Stopped
///
/// @file OperatingConditionSTM.cpp
/// @date 25/05/2016
///

//Includes
#include "OperatingConditionSTM.h"

namespace AVX3 
{
    /// IStateMachine Changed() function implementation.
    ///
    void OperatingConditionSTM::Changed(State previous, State current) const
    {
        StateChanged( this, previous, current );
    }

    /// IStateMachine Emit() function implementation.
    ///
    void OperatingConditionSTM::Emit(Signal signal) const
    {
        (void)signal;
    }

} // namespace AVX3
