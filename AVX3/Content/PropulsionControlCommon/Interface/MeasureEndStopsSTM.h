/// Measure End Stops state machine
/// This state machine is designed to automate the jet end stops measurement procedure.
///

#pragma once

// Includes
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "MuxManager.h"

#include "Generated/BaseMeasureEndStopsSTM.h"
#include "JetSetupBase.h"

// Defines

// Types

namespace AVX3
{

    class MeasureEndStopsSTM : public BaseMeasureEndStopsSTM, JetSetupBase
    {
    public:

        /// Create a new state machine.
        ///
        MeasureEndStopsSTM( HamJet::Types::HJTypes::JetAxis& axis, JetSetupResultCallback& resultCallback );

        /// Start a new end stops measurement on a axis.
        ///
        void StartMeasurement( HamJet::Types::HJTypes::CurrentBipolar minus, HamJet::Types::HJTypes::CurrentBipolar plus,
                               HamJet::Types::HJTypes::Ratio midPosition );

        /// Configure and kick off the step!
        ///
        void StartFindMovementMinus() final;
        void StartFindMovementPlus() final;
        void StartFindEndStopMinus() final;
        void StartFindEndStopPlus() final;
        void CaptureEndStopMinus() final;
        void CaptureEndStopPlus() final;
        void StartReturnToMiddle() final;

        /// Report the measurement procedure result to the parent.
        ///
        void ReportResult() final;

        /// Result callback handlers for the steps/actions.
        ///
        void HandleFindMovementResult( HamJet::Types::AVX3Types::JetSetupResult result, HamJet::Types::HJTypes::CurrentBipolar current );
        void HandleFindEndStopResult( HamJet::Types::AVX3Types::JetSetupResult result );
        void HandleCaptureEndStopResult( HamJet::Types::AVX3Types::JetSetupResult result, uint_fast8_t nodeIndex );
        void HandleGoToPositionResult( HamJet::Types::AVX3Types::JetSetupResult result );

        /// Return true if STM is actively working.
        ///
        bool IsActiveRunning() { return InRunning() && GetState() != State::ReportResult; }

        /// Commanding failed.
        ///
        void FailCommanding();

    private:
        /// True to turn debug/trace messages on.
        static const bool _Trace = false;

        /// Notify of state machine changes - required by our standard state machine implementation.
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        ///
        void Emit( Signal signal ) const override { ( void )signal; };

        /// Constants
        static constexpr float _EndStopStepSize = 0.2f;

        // Initial currents
        HamJet::Types::HJTypes::CurrentBipolar _movementMinusCurrent;
        HamJet::Types::HJTypes::CurrentBipolar _movementPlusCurrent;

        HamJet::Types::HJTypes::Ratio _midPosition;

        bool _highPointIsCaptured[2];
        bool _lowPointIsCaptured[2];
    };
}
