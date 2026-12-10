/// Find Movement STM
/// This state machine is designed to find the current that moves the jet axis on a certain direction.
/// Starting from a given current and step up the current until jet moves or reaches the maximum current.
///

#pragma once

// Includes
#include "Generated/BaseFindMovementSTM.h"
#include "JetSetupBase.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Timing/Timer.h"

// Defines


// Types

namespace AVX3
{

    class FindMovementSTM : public BaseFindMovementSTM, public JetSetupBase
    {
    public:

        /// see constructor for JetSetupBase
        ///
        FindMovementSTM( const HamJet::Types::HJTypes::JetAxis& axis, JetSetupResultCallback& resultCallback );

        /// Start the state machine with the given configuration.
        ///
        void StartStep( HamJet::Types::HJTypes::CurrentBipolar startingCurrent,
                        HamJet::Types::HJTypes::CurrentBipolar stepSize,
                        HamJet::Types::HJTypes::TimeInterval pulseTime );

        /// Report step result to the parent.
        ///
        void ReportResult() final;

        /// Apply the current pulse.
        ///
        void ApplyCurrentPulse() final;

        /// Step the current by one step size. Limited at maximum current.
        ///
        void StepCurrent() final;

        /// Record the sensor position.
        ///
        void WaitForStop() final;

        /// Stop the jet axis.
        ///
        void StopAxis() final;

        /// Check if the jet axis is too far from the middle ( within 10% of the span to each end ).
        ///
        void CheckTooFarFromMiddle( HamJet::Types::HJTypes::Ratio position,
                                    HamJet::Types::HJTypes::Ratio low,
                                    HamJet::Types::HJTypes::Ratio high );

        /// Failed because of wrong movement direction detected.
        ///
        void FailedWrongDirection();

    private:
        /// True to turn debug/trace messages on.
        static const bool _Trace = false;

        static const uint_fast16_t _WaitForStopTimeInMillisecond = 1000;
        static const uint_fast8_t _TooFarFromMiddleThreshold = 10;

        // Configurations
        HamJet::Types::HJTypes::CurrentBipolar _current;
        HamJet::Types::HJTypes::CurrentBipolar _stepSize;
        HamJet::Types::HJTypes::TimeInterval _pulseTime;

        HamJet::RTE::Patterns::Functor<FindMovementSTM, void> _waitForStopCallback;
        HamJet::RTE::Timing::Timer _waitForStopTimer;

        bool _noMovementAndMaximumCurrentReached;

        /// Notify of state machine changes - required by our standard state machine implementation.
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        ///
        void Emit( Signal signal ) const override { ( void )signal; };
    };
}
