/// ThrottleActuator
///
///

// Includes
#include "ThrottleActuator.h"
#include "PropulsionControlParameters.h"
#include "Utilities.h"
#include "HJDataUtilities/Convert.h"

using AVX3::ThrottleActuator;
using AVX3::ThrottleOutputHardware;
using AVX3::ThrottleMonitorHardware;
using AVX3::ThrottleActuatorDiagnostics;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

ThrottleActuator::ThrottleActuator( HamJet::Types::HJTypes::ThrottleType type,
                                    bool ignoreStartupFaults,
                                    const ThrottleOutputHardware& outputHardware,
                                    const ThrottleMonitorHardware& monitorHardware ) :
    _OutputHardware( outputHardware ),
    _MonitorHardware( monitorHardware ),
    _Type( type ),
    _output( HamJet::Types::HJTypes::PercentageUnipolar::Error ),
    _feedback( HamJet::Types::HJTypes::Signal::Error ),
    _ignoreStartupFaults( ignoreStartupFaults ),
    _hasLatchedFault( false ),
    _feedbackFaultBucket( _FeedbackFaultIncrement, _FeedbackFaultDecrement )
{}

void ThrottleActuator::ResetFault()
{
    ClearLatchedFault();
    _feedbackFaultBucket.Reset();
}

void ThrottleActuator::ClearLatchedFault()
{
    _hasLatchedFault = false;
}

void ThrottleActuator::ClearDiagnostics()
{
    _diagnostics.Clear();
}

bool ThrottleActuator::HasFaultNow() const
{
    return ( ( _feedbackFaultBucket.IsFaulty() ) ||
             ( Status != ErrorOK ) );
}

bool ThrottleActuator::HasFault() const
{
    return ( HasFaultNow() || _hasLatchedFault );
}

const ThrottleActuatorDiagnostics& ThrottleActuator::Diagnostics() const
{
    return _diagnostics;
}

void ThrottleActuator::UpdateFeedbackFault( bool outputIsInRange, bool isWithinTolerance, bool latchFaultIfPresent )
{
    // The output may not be set correctly. This is not a fault with the Actuator, so only compare in-range expected feedback.
    if ( outputIsInRange )
    {
        if ( isWithinTolerance )
        {
            // Throttle Feedback is now "Operational"
            _ignoreStartupFaults = false;
        }

        if ( !_ignoreStartupFaults )
        {
            if ( isWithinTolerance )
            {
                _feedbackFaultBucket.Decrement();
            }
            else
            {
                _feedbackFaultBucket.Increment();
            }
        }
    }

    if ( _feedbackFaultBucket.IsFaulty() && latchFaultIfPresent )
    {
        _hasLatchedFault = true;
    }
}
