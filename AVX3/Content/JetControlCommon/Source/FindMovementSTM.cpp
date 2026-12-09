/// Find Movement STM
///

// Includes
#include "FindMovementSTM.h"
#include "JetSetupSlave.h"
#include "JetAxesManager.h"
#include "JetControlParameters.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;


// Defines & Macros

// Types

// Local Functions

// Class Implementation

namespace AVX3
{
    FindMovementSTM::FindMovementSTM( const JetAxis& axis, JetSetupResultCallback& resultCallback ) :
        JetSetupBase( axis, resultCallback),
        _current( CurrentBipolar::Error ),
        _stepSize( CurrentBipolar::Error ),
        _pulseTime( TimeInterval::Error ),
        _waitForStopCallback( this, &FindMovementSTM::Stopped ),
        _waitForStopTimer( _waitForStopCallback ),
        _noMovementAndMaximumCurrentReached( false )
    {
        StartMachine();
    }

    void FindMovementSTM::StartStep( CurrentBipolar startingCurrent,
                                  CurrentBipolar stepSize,
                                  TimeInterval pulseTime )
    {
        _current = startingCurrent;
        _stepSize = stepSize;
        _pulseTime = pulseTime;

        // Assume succeed...
        _result = JetSetupResult::Succeed;
        _noMovementAndMaximumCurrentReached = false;

        Start();
    }

    void FindMovementSTM::Changed( State previous, State current ) const
    {
        ( void )previous;
        Trace::WriteLineIf( _Trace, "%s: state = 0x%04X", __FUNCTION__, current );
    }

    void FindMovementSTM::ApplyCurrentPulse()
    {
        if ( _noMovementAndMaximumCurrentReached )
        {
            // AX: I would love to have this trigger at where the _noMovementAndMaximumCurrentReached flag is set.
            //     However that is in a path of a transition and the way we generate state machine code
            //     does not allow us changing state half way.

            _result = JetSetupResult::MaximumCurrentReached;
            Failed();
        }
        else
        {
            JetSetupSlave::ApplyCurrentPulse( _current, _pulseTime );
        }
    }

    void FindMovementSTM::StepCurrent()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );

        Current maxCurrent = ( _axis == JetAxis::Reverse ? JetControlParameters::ReversePositionIMax()
                                                         : JetControlParameters::SteeringPositionIMax() );

        // Last applied current reached maximum current and no movement (wouldn't reach here if movement was detected).
        if ( ( Current )( ( uint16_t )Math::Abs( _current ) ) >= maxCurrent )
        {
            _noMovementAndMaximumCurrentReached = true;
        }
        else
        {
            _current = _current + _stepSize;
            // Capped at maximum current.
            if ( ( Current )( ( uint16_t )Math::Abs( _current ) ) > maxCurrent )
            {
                _current = ( CurrentBipolar )( ( _current > 0 ? 1 : -1 ) * maxCurrent );
            }
        }
    }

    void FindMovementSTM::WaitForStop()
    {
        _waitForStopTimer.StartOneShot( _WaitForStopTimeInMillisecond );
    }

    void FindMovementSTM::StopAxis()
    {
        JetSetupSlave::ApplyCurrentPulse( 0, 0 );
    }

    void FindMovementSTM::ReportResult()
    {
        Trace::WriteLineIf( _Trace, "%s: result = %u", __FUNCTION__, _result );
        _resultCallback( _result );
    }

    // PENDING: This is not tested in simulation.
    void FindMovementSTM::CheckTooFarFromMiddle( Ratio position, Ratio low, Ratio high )
    {
        if ( HamJet::Types::IsInRange( position ) &&
             HamJet::Types::IsInRange( low ) &&
             HamJet::Types::IsInRange( high ) )
        {
            Ratio tenPercent = ( high - low ) / _TooFarFromMiddleThreshold;
            if ( ( position <= ( low + tenPercent ) ) ||
                 ( position >= ( high - tenPercent ) ) )
            {
                _result = JetSetupResult::TooFarFromMiddle;
                Failed();
            }
        }
    }

    void FindMovementSTM::FailedWrongDirection()
    {
        if ( GetState() == State::ApplyCurrentPulse )
        {
            StopAxis();

            _result = JetSetupResult::WrongDirection;
            Failed();
        }
    }
}
