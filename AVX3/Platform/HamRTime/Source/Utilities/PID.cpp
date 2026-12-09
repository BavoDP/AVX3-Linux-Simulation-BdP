/// A collection of basic controllers that can be used individually or in tandem to form a control strategy.
///

#include "HamRTime/Utilities/PID.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Utilities::PID;
using namespace HamJet::RTE::Math;

// Proportional Controller:

void ProportionalController::Init( float gain )
{
    _gain = gain;
    Reset();
}

void ProportionalController::Disable()
{
    Init( 0.0f );
    // Note that Init calls Reset so a Disabled controller will always have completely zeroed out state
}

void ProportionalController::Reset()
{
    _controlVariable = 0.0f;
    _error = 0.0f;
}

float ProportionalController::Step( float error )
{
    _error = error;
    _controlVariable = _gain * _error;
    return ControlVariable();
}

// Integral Controller:

void IntegralController::Init( float gain, float antiWindup, float timeStep )
{
    _gain = gain;
    _antiWindup = antiWindup;
    _timeStep = timeStep;
    Reset();
}

void IntegralController::Disable()
{
    Init( 0.0f, 0.0f, 0.0f );
    // Note that Init calls Reset so a Disabled controller will always have completely zeroed out state
}

void IntegralController::Reset()
{
    _integrator.Reset();
    _controlVariable = 0.0f;
    _antiWindupTerm = 0.0f;
}

float IntegralController::Step( float error, float positiveLimit, float negativeLimit, float previousUsedControlVariable )
{
    if ( _gain != 0.0f )
    {
        // Note that the anti-windup is based off the difference between the Control Variable
        // we last returned, and the control variable that was actually used
        // (after taking into account whatever modifications or uncertainties were introduced downstream from us)
        //
        _antiWindupTerm = _antiWindup * ( previousUsedControlVariable - _controlVariable );
        float integralError = _integrator.Step( error + ( _antiWindupTerm / _gain ),
                                                positiveLimit / _gain / _timeStep,
                                                negativeLimit / _gain / _timeStep );

        _controlVariable = _gain * integralError * _timeStep;
    }
    else
    {
        _antiWindupTerm = 0.0f;
        _controlVariable = 0.0f;
    }

    return ControlVariable();
}

// All-In-One controller: Currently just PI
void Controller::Init( float proportionalGain, float integralGain, float antiWindup, float timeStep )
{
    _proportionalController.Init( proportionalGain );
    _integralController.Init( integralGain, antiWindup, timeStep );
}

void Controller::Disable()
{
    _proportionalController.Disable();
    _integralController.Disable();
}

void Controller::Reset()
{
    _proportionalController.Reset();
    _integralController.Reset();
}

float Controller::Step( float setPoint, float processVariable, float maximumPositiveLimit, float maximumNegativeLimit, float previousUsedControlVariable )
{
    // The result of a call to Limit with a min higher than the max would result in the minimum given (ie, the higher of the two),
    // no matter the actual value passed in.
    // Note that if they are equal, the controller will always be at that point. This is OK, and is relied upon for the case at 0
    // to completely inhibit the controller from acting at all.
    //
    // Also note that with the current implementation of the integral controller, these must strictly be positive and negative, or 0.
    // If they are not then the integral controller will be unbounded.
    //
    // This is likely a programming or data error, and should have been prevented before getting here,
    // but if it does get here will result in undesirable controller activity.
    // Instead, deactivate the controller until Step is called with sensible limits.
    if ( ( maximumNegativeLimit > maximumPositiveLimit ) ||
         ( maximumNegativeLimit > 0 ) ||
         ( maximumPositiveLimit < 0 ) )
    {
        _DEBUG_ASSERT_( false );
        Reset();
        return 0.0f;
    }

    float error = setPoint - processVariable;

    float proportionalTerm = Limit( _proportionalController.Step( error ), maximumNegativeLimit, maximumPositiveLimit );

    // Only allow the integral to work within the range that is left over.
    // Acts as a form of integral reset.
    maximumPositiveLimit = Min( Max( maximumPositiveLimit - proportionalTerm, 0.0f ), maximumPositiveLimit );
    maximumNegativeLimit = Max( Min( maximumNegativeLimit - proportionalTerm, 0.0f ), maximumNegativeLimit );

    return ( proportionalTerm +
             _integralController.Step( error, maximumPositiveLimit, maximumNegativeLimit, previousUsedControlVariable ) );
}
