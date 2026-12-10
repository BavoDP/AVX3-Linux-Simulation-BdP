/// ShaftBrakeSTM class to implement state machine functions
///

// Includes
#include "ShaftBrakeSTM.h"

#include "ShaftBrakeManager.h"
#include "PropulsionControlParameters.h"
#include "DIO.h"
#include "HamRTime/Diagnostics/Trace.h"


using AVX3::ShaftBrakeSTM;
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
ShaftBrakeSTM::ShaftBrakeSTM():
    _controlMode(HamJet::Types::HJTypes::ShaftBrakeConfiguration::NotFitted),
    _shaftBrakeStatus(HamJet::Types::HJTypes::ShaftBrakeStatus::Inactive)
{}

/// Start the state machine.
///
void ShaftBrakeSTM::Start( HamJet::Types::HJTypes::ShaftBrakeConfiguration mode)
{
    _controlMode = mode;
    StartMachine();
}

/// IStateMachine Changed() function implementation.
/// Calls the StateChanged() Trigger function.
///
void ShaftBrakeSTM::Changed( State previous, State current ) const
{
    StateChanged( this, previous, current );
}

/// IStateMachine Emit() function implementation.
/// Calls the SignalEmitted() Trigger function.
///
void ShaftBrakeSTM::Emit( Signal signal ) const
{
    SignalEmitted( this, signal );

}

bool ShaftBrakeSTM::IsManual()
{
    return _controlMode == HamJet::Types::HJTypes::ShaftBrakeConfiguration::Manual;
}

bool ShaftBrakeSTM::IsNotFitted()
{
    return _controlMode == HamJet::Types::HJTypes::ShaftBrakeConfiguration::NotFitted;
}

bool ShaftBrakeSTM::ShaftSpeedIsBelowOrEqualThreshold()
{
    // Parameter must be in-range: guaranteed by NRC check
    return HamJet::Data::Utilities::IsBelowOrEqual(FeedbackManager::JetShaftSpeed(), JetShaftRPM{ PropulsionControlParameters::ShaftBrakeShaftSpeedThreshold() } );
}

bool ShaftBrakeSTM::InputShaftBrakeEngaged()
{
    return ShaftBrakeManager::IsShaftBrakeEngaged();
}

void ShaftBrakeSTM::Tick()
{
    if ( _delayTimer.IsExpired() )
    {
        _delayTimer.Stop();
        ShaftBrakeTimerExpired();
    }

}

void ShaftBrakeSTM::ExitTo( State next )
{
    BaseShaftBrakeSTM::ExitTo( next );

    Trace::WriteLineIf( _Trace, "%s: Exited to %u", __FUNCTION__, next );

    TimeInterval delayTimer = TimeInterval::NotFitted;
    // Restart our state time on every state change
    switch ( next )
    {
        case State::ManualShaftBrakeActiveDelay:
        case State::ReduceThrottle:
            // Parameter must be in-range: guaranteed by NRC check
            delayTimer = PropulsionControlParameters::ShaftBrakeNeutralDelay();
            break;
        case State::ShaftBrakeActiveDelay:
            // Parameter must be in-range: guaranteed by NRC check
            delayTimer = PropulsionControlParameters::ShaftBrakeEngagementDelay();
            break;
        case State::ShaftBrakeActiveRequest:
        case State::ShaftBrakeDeactivateGearRequest:
        case State::ShaftBrakeDeactivate:
        case State::NotificationShaftBrakeFailed:
            // Parameter must be in-range: guaranteed by NRC check
            delayTimer = PropulsionControlParameters::ShaftBrakeMonitorDelay();
            break;
        default:
            // Leave as NotFitted
            break;
    }
    if ( HamJet::Types::IsInRange(delayTimer) )
    {
        _delayTimer.Start( delayTimer );
    }
    else
    {
        _delayTimer.Stop();
    }
}

