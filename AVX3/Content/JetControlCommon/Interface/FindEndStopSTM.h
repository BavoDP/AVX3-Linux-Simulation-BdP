/// Find End Stop STM
/// This state machine is designed to find the end stop of a jet axis on a given direction.
///

#pragma once

// Includes
#include "Generated/BaseFindEndStopSTM.h"
#include "JetSetupBase.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Timing/Timer.h"

// Defines

// Types

namespace AVX3
{

    class FindEndStopSTM : public BaseFindEndStopSTM, JetSetupBase
    {
    public:

        /// see constructor for JetSetupBase
        ///
        FindEndStopSTM( const HamJet::Types::HJTypes::JetAxis& axis, JetSetupResultCallback& resultCallback );

        /// Start the state machine with the given configuration.
        ///
        void StartStep( HamJet::Types::HJTypes::CurrentBipolar startingCurrent,
                     HamJet::Types::HJTypes::TimeInterval pulseTime );

        /// Report step result to the parent.
        ///
        void ReportResult() final;

        /// Apply the current pulse.
        ///
        void ApplyCurrentPulse() final;

    private:
        /// True to turn debug/trace messages on.
        static const bool _Trace = false;

        // Configurations
        HamJet::Types::HJTypes::CurrentBipolar _current;
        HamJet::Types::HJTypes::TimeInterval _pulseTime;

        /// Notify of state machine changes - required by our standard state machine implementation.
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        ///
        void Emit( Signal signal ) const override { ( void )signal; };
    };
}
