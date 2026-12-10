/// Measure I Dead-band state machine
/// This state machine is designed to automate the jet I dead-band measurement procedure.
///

#pragma once

// Includes
#include "Generated/BaseMeasureIDeadbandSTM.h"
#include "MuxManager.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include "JetSetupBase.h"


// Defines


// Types

namespace AVX3
{

    class MeasureIDeadbandSTM : public BaseMeasureIDeadbandSTM, JetSetupBase
    {
    public:

        /// Create a new state machine.
        ///
        MeasureIDeadbandSTM( HamJet::Types::HJTypes::JetAxis& axis, JetSetupResultCallback& resultCallback );

        /// Start a new end stops measurement on a axis.
        ///
        void StartMeasurement( HamJet::Types::HJTypes::CurrentBipolar minus, HamJet::Types::HJTypes::CurrentBipolar plus,
                               HamJet::Types::HJTypes::Ratio midPosition );

        /// Report the measurement procedure result to the parent.
        ///
        void ReportResult() final;

        /// Configure and kick off the step!
        ///
        void StartFindMovementMinus() final;
        void StartFindMovementPlus() final;
        void StartReturnToMiddle() final;

        /// Return true if IDeadbandMinus/Plus is not measured in the current measuring cycle.
        ///
        bool NeedToMeasureIDeadbandMinus();
        bool NeedToMeasureIDeadbandPlus();

        /// Apply I Dead-bands
        ///
        void ApplyIDeadbands() final;

        void NodeAApplySucceed();
        void NodeBApplySucceed();

        /// Expose the measured values
        ///
        HamJet::Types::HJTypes::CurrentBipolar IDeadbandMinus() const { return _measuredIDeadbandMinus; }
        HamJet::Types::HJTypes::CurrentBipolar IDeadbandPlus() const { return _measuredIDeadbandPlus; }

        /// Result callback handlers for the steps.
        ///
        void HandleFindMovementResult( HamJet::Types::AVX3Types::JetSetupResult result, HamJet::Types::HJTypes::CurrentBipolar current );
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

        // Constants
        static constexpr float _IDeadbandStepSize = 0.1f;
        static constexpr float _MinimumCurrentStepSize = 0.001f;

        // Too short of a pulse means that the dead-band will be overestimated
        // (and the control loop will overcompensate)
        // Anywhere between 3.0 and 1.5 seconds is OK, anything shorter overestimates
        // it and causes oscillations after reaching the set point.
        // See http://hamctl/trac/ticket/5478
        // 2s is the Maximum pulse - As specified in SID ("AVX3_R1_MISC_007_AVX System Implementation Document"): 6.3 - SID-6-1310 (see Table 74)
        static constexpr uint_fast8_t _PulseTimeInSeconds = 2;

        HamJet::Types::HJTypes::Ratio _midPosition;

        // Results
        HamJet::Types::HJTypes::CurrentBipolar _measuredIDeadbandMinus;
        HamJet::Types::HJTypes::CurrentBipolar _measuredIDeadbandPlus;

        HamJet::Types::HJTypes::CurrentBipolar _searchingIDeadbandMinus;
        HamJet::Types::HJTypes::CurrentBipolar _searchingIDeadbandPlus;
        HamJet::Types::HJTypes::CurrentBipolar _searchingSetpSizeMinus;
        HamJet::Types::HJTypes::CurrentBipolar _searchingSetpSizePlus;

        bool _nodeAApplySucceed;
        bool _nodeBApplySucceed;
    };
}
