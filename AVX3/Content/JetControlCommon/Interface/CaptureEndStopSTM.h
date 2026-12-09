/// Find End Stop STM
/// End stop is captured while there is a current holding the axis on to its end position.
///

#pragma once

// Includes
#include "Generated/BaseCaptureEndStopSTM.h"
#include "JetSetupBase.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Timing/Timer.h"

// Defines

// Types

namespace AVX3
{

    class CaptureEndStopSTM : public BaseCaptureEndStopSTM, JetSetupBase
    {
    public:

        /// see constructor for JetSetupBase
        ///
        CaptureEndStopSTM( const HamJet::Types::HJTypes::JetAxis& axis, JetSetupResultCallback& resultCallback );

        /// Start the state machine with the given configuration.
        ///
        void StartStep( HamJet::Types::HJTypes::CurrentBipolar holdingCurrent );

        /// Report step result to the parent.
        ///
        void ReportResult() final;

        /// Apply the final current pulse for holding the axis on to its maximum position.
        ///
        void ApplyEndStopCurrentPulse() final;

        /// Start the timer for capturing.
        ///
        void StartCaptureTimer() final;

        /// Reset the measured end stops.
        ///
        void ResetMeasuredValues();

    private:
        /// True to turn debug/trace messages on.
        static const bool _Trace = false;

        // Values carried from FieldSupport.
        static constexpr uint_fast8_t _HoldingTimeInSeconds = 4u;
        static constexpr uint_fast16_t _CaptureTimeInMilliseconds = 2000u;

        // Configurations
        HamJet::Types::HJTypes::CurrentBipolar _current;
        const HamJet::Types::HJTypes::TimeInterval _pulseTime;

        // Capture timer
        HamJet::RTE::Patterns::Functor<CaptureEndStopSTM, void> _captureCallback;
        HamJet::RTE::Timing::Timer _captureTimer;

        // Captured end stops
        HamJet::Types::HJTypes::Ratio _capturedEndStopHigh;
        HamJet::Types::HJTypes::Ratio _capturedEndStopLow;

        /// Notify of state machine changes - required by our standard state machine implementation.
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        ///
        void Emit( Signal signal ) const override { ( void )signal; };

        /// Capture the end stop
        ///
        void CaptureEndStop();
    };
}
