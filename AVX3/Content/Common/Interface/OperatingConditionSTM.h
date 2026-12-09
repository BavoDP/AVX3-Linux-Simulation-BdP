/// Operating Condition StateMachine for a node.
///
/// Keeps track of the operating condition of a node.
/// States are NonOperational, NonParticipating, FullyOperational and OperationalWithCommsErrors
/// Substates of NonParticipating are InitialisingComms, EstablishingTrust, CommsRecovery, Stopped
///
#pragma once

//Includes
#include "BaseOperatingConditionSTM.h"

namespace AVX3
{
    class OperatingConditionSTM : public BaseOperatingConditionSTM
    {
    public:
        OperatingConditionSTM()
        {
            StartMachine();
        };

        /// IStateMachine Changed() function implementation.
        /// Calls the StateChanged() Trigger function.
        ///
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        ///  Currently does NOTHING!
        ///
        void Emit( Signal signal ) const override;

        /// Passes on OperatingCondition state changes to any handlers.
        ///
        /// @attribute Trigger(OperatingConditionSTMStateChanged, Function)
        ///
        static void StateChanged( const OperatingConditionSTM* psignallingSTM, State previous, State current );
    };

} // namespace AVX3
