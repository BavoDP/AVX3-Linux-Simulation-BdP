/// Controls the operator jet setup measurement process
///

#pragma once

#include "OperatingConditionSTM.h"


namespace AVX3
{

    class SDUJetSetupController
    {
    public:

        /// Tick the SDUJetSetupController
        /// (and the JetSetupController too)
        ///
        static void Tick();

        /// Start entering setup
        ///
        static void EnterSetup();


        /// Handler for changes to the operating condition
        ///
        /// @param psignallingSTM  Pointer to the STM calling the trigger
        /// @param previous        Previous state of the STM
        /// @param current         Current state of the STM
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

    private:
        static constexpr bool _Trace = true;

        /// Private deleted constructor and destructor as static class
        SDUJetSetupController() = delete;
        ~SDUJetSetupController() = delete;
    };
}
