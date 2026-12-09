/// Measure End Stops state machine
///

// Includes
#include "MeasureEndStopsSTM.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataUtilities/Convert.h"

#include "AVX3Protocol/Protocol.h"
#include "JetSetupMaster.h"

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;

// Defines & Macros

// Types

// Local Functions

// Class Implementation

namespace AVX3
{
    MeasureEndStopsSTM::MeasureEndStopsSTM( JetAxis& axis, JetSetupResultCallback& resultCallback ):
        JetSetupBase( axis, resultCallback),
        _movementMinusCurrent( CurrentBipolar::Error ),
        _movementPlusCurrent( CurrentBipolar::Error ),
        _midPosition( Ratio::Error ),
        _highPointIsCaptured{ false, false },
        _lowPointIsCaptured{ false, false }
    {
        StartMachine();
    }

    void MeasureEndStopsSTM::StartMeasurement( CurrentBipolar minus, CurrentBipolar plus, Ratio midPosition )
    {
        for ( auto& pointIsCaptured : _highPointIsCaptured )
        {
            pointIsCaptured = false;
        }
        for ( auto& pointIsCaptured : _lowPointIsCaptured )
        {
            pointIsCaptured = false;
        }

        _movementMinusCurrent = minus;
        _movementPlusCurrent = plus;
        _midPosition = midPosition;

        Start();
    }

    void MeasureEndStopsSTM::StartFindMovementMinus()
    {
        if ( !JetSetupMaster::CommandJetSetup( JetSetupStep::FindMovement, _movementMinusCurrent,
                                               Convert::FloatTo<CurrentBipolar>( -1 * _EndStopStepSize ) ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureEndStopsSTM::StartFindMovementPlus()
    {
        if ( !JetSetupMaster::CommandJetSetup( JetSetupStep::FindMovement, _movementPlusCurrent, Convert::FloatTo<CurrentBipolar>( _EndStopStepSize ) ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureEndStopsSTM::StartFindEndStopMinus()
    {
        if ( !JetSetupMaster::CommandJetSetup( JetSetupStep::FindEndStop, _movementMinusCurrent + Convert::FloatTo<CurrentBipolar>( -1 * _EndStopStepSize ) ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureEndStopsSTM::StartFindEndStopPlus()
    {
        if ( !JetSetupMaster::CommandJetSetup( JetSetupStep::FindEndStop, _movementPlusCurrent + Convert::FloatTo<CurrentBipolar>( _EndStopStepSize ) ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureEndStopsSTM::CaptureEndStopMinus()
    {
        if ( !JetSetupMaster::CommandJetSetup( JetSetupStep::CaptureEndStop, _movementMinusCurrent + Convert::FloatTo<CurrentBipolar>( -1 * _EndStopStepSize ) ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureEndStopsSTM::CaptureEndStopPlus()
    {
        if ( !JetSetupMaster::CommandJetSetup( JetSetupStep::CaptureEndStop, _movementPlusCurrent + Convert::FloatTo<CurrentBipolar>( _EndStopStepSize ) ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureEndStopsSTM::StartReturnToMiddle()
    {
        if ( !JetSetupMaster::CommandJetSetup( _midPosition ) )
        {
            _result = JetSetupResult::FailedCommanding;
            Failed();
        }
    }

    void MeasureEndStopsSTM::ReportResult()
    {
        _resultCallback( _result );
    }

    void MeasureEndStopsSTM::HandleFindMovementResult( JetSetupResult result, CurrentBipolar current )
    {
        _result = result;
        if ( result == JetSetupResult::Succeed )
        {
            // Record the current
            if ( GetState() == State::FindMovementMinus )
            {
                _movementMinusCurrent = current;
            }
            else if ( GetState() == State::FindMovementPlus )
            {
                _movementPlusCurrent = current;
            }
            else
            {
                // Not handled.
            }

            StepSucceed();
        }
        else
        {
            if ( ( GetState() == State::FindMovementMinus ) && !_highPointIsCaptured )
            {
                // The other direction has not been measured yet. Try that.
                Retry();
            }
            else
            {
                // No where else we can go.
                Failed();
            }
        }
    }

    void MeasureEndStopsSTM::HandleFindEndStopResult( JetSetupResult result )
    {
        _result = result;
        if ( result == JetSetupResult::Succeed )
        {
            StepSucceed();
        }
        else
        {
            Failed();
        }
    }

    void MeasureEndStopsSTM::HandleCaptureEndStopResult( JetSetupResult result, uint_fast8_t nodeIndex )
    {
        _result = result;
        if ( result == JetSetupResult::Succeed )
        {
            if ( GetState() == State::CaptureEndStopMinus )
            {
                _lowPointIsCaptured[nodeIndex] = true;

                if ( !_highPointIsCaptured[0] && !_highPointIsCaptured[1] )
                {
                    MeasureOtherDirection();
                }
                else if ( _lowPointIsCaptured[0] && _lowPointIsCaptured[1] )
                {
                    DoneMeasuring();
                }
                else
                {
                    // Not handled.
                }
            }
            else if ( GetState() == State::CaptureEndStopPlus )
            {
                _highPointIsCaptured[nodeIndex] = true;

                if ( !_lowPointIsCaptured[0] && !_lowPointIsCaptured[1] )
                {
                    MeasureOtherDirection();
                }
                else if ( _highPointIsCaptured[0] && _highPointIsCaptured[1] )
                {
                    DoneMeasuring();
                }
                else
                {
                    // Not handled.
                }
            }
            else
            {
                // Not handled.
            }
        }
        else
        {
            Failed();
        }
    }

    void MeasureEndStopsSTM::HandleGoToPositionResult( JetSetupResult result )
    {
        _result = result;
        if ( result == JetSetupResult::Succeed )
        {
            ProcedureSucceed();
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Failed :-(", __FUNCTION__ );
            Failed();
        }
    }

    void MeasureEndStopsSTM::FailCommanding()
    {
        _result = JetSetupResult::FailedCommanding;
        Failed();
    }

    void MeasureEndStopsSTM::Changed( State previous, State current ) const
    {
        Trace::WriteLineIf( _Trace, "%s: state = 0x%04X", __FUNCTION__, current );
    }

}
