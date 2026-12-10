/// GearboxSTM class to implement state machine functions
///

// Includes
#include "GearboxSTM.h"

#include "GearboxManager.h"
#include "PropulsionControlParameters.h"
#include "DIO.h"
#include "HamRTime/Diagnostics/Trace.h"

using AVX3::GearboxSTM;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

/// Constructor
///
GearboxSTM::GearboxSTM() :
    _shiftInhibitCount( 0 ),
    _feedbackState( GearboxState::Unknown ),
    _backflushIsFitted( false )
{

}

/// Start the state machine.
///
void GearboxSTM::Start()
{
    _feedbackState = GearboxState::Unknown;

    StartMachine();
}

/// IStateMachine Changed() function implementation.
/// Calls the StateChanged() Trigger function.
///
void GearboxSTM::Changed( State previous, State current ) const
{
    StateChanged( this, previous, current );
}

/// IStateMachine Emit() function implementation.
/// Calls the SignalEmitted() Trigger function.
///
void GearboxSTM::Emit( Signal signal ) const
{
    SignalEmitted( this, signal );

}

bool GearboxSTM::ShiftInhibited( GearboxState toState )
{
    bool inhibit = GearboxManager::ShiftInhibited( toState );
    if ( inhibit )
    {
        _shiftInhibitCount++;
    }
    return inhibit;
}

void GearboxSTM::ExitTo( State next )
{
    BaseGearboxSTM::ExitTo( next );

    TimeInterval feedbackDelay = TimeInterval::NotFitted;
    // Restart our state time on every state change
    switch ( next )
    {
    case State::EngagingBackflush:
    case State::EngagingDrive:
        feedbackDelay = PropulsionControlParameters::GearboxSimulatedFeedbackEngageTime();
        break;
    case State::CancellingDriveEngagement:
    case State::CancellingBackflushEngagement:
    case State::DisengagingDrive:
    case State::DisengagingBackflush:
        feedbackDelay = PropulsionControlParameters::GearboxSimulatedFeedbackDisengageTime();
        break;
    default:
        // Leave as NotFitted
        break;
    }

    _simulatedFeedbackTimer.Start( HamJet::Types::IsInRange( feedbackDelay ) ? ( uint32_t )feedbackDelay : 0 );
}

void GearboxSTM::SetFeedback( GearboxState feedbackState )
{
    _feedbackState = feedbackState;

    switch ( _feedbackState )
    {
    case GearboxState::Neutral:
        FeedbackNeutral();
        break;
    case GearboxState::Drive:
        FeedbackDrive();
        break;
    case GearboxState::Backflush:
        FeedbackBackflush();
        break;
    case GearboxState::Unknown:
        // The STM doesn't currently handle Feedback Unknown
        break;
    case GearboxState::AutoDrive:
    case GearboxState::AutoNeutral:
        // Shouldn't happen - the 'Auto' states are not used for STM Feedback
    case GearboxState::NotFitted:
        // Shouldn't happen
        _DEBUG_ASSERT_( false );
        break;
    }
}
