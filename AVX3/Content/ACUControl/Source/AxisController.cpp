/// Controls the movement of the vessel in a single axis.
///

// Includes
#include "AxisController.h"

#include "HamRTime/Math/Math.h"

using namespace AVX3;
using namespace HamJet::RTE::Math;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

void AxisController::Reset()
{
    _positionController.Reset();
    _rateController.Reset();
}

void AxisController::SetCoefficients( float positionKp, float rateKp, float rateKi, float rateKaw, float rateKffp, float rateKffn, float rateKfftb, float timeStep )
{
    if ( IsFinite( positionKp ) &&
         IsFinite( rateKp ) &&
         IsFinite( rateKi ) &&
         IsFinite( rateKaw ) &&
         ( !IsFinite( rateKffp ) || ( ( rateKffp >= 0.0f ) && ( rateKffp <= 1.0f ) ) ) &&
         ( !IsFinite( rateKffn ) || ( ( rateKffn >= 0.0f ) && ( rateKffn <= 1.0f ) ) ) &&
         ( !IsFinite( rateKfftb ) || ( ( rateKfftb >= 0.0f ) && ( rateKfftb <= 1.0f ) ) ) &&
         IsFinite( timeStep ) )
    {
        _positionController.Init( positionKp );
        _rateController.Init( rateKp, rateKi, rateKaw, timeStep );
        _rateKffp = rateKffp;
        _rateKffn = rateKffn;
        _rateKfftb = rateKfftb;
    }
    else
    {
        _positionController.Disable();
        _rateController.Disable();
        _rateKffp = _rateKffn = _rateKfftb = NAN;
    }
}

float AxisController::ControlVelocity( float targetVelocity,
                                       float currentVelocity,
                                       float maximumVelocity,
                                       float maximumThrust,
                                       float controllerThrust,
                                       bool withFeedforward,
                                       float previousUsedThrust )
{
    return ControlVelocity( targetVelocity, currentVelocity,
                            maximumVelocity, -maximumVelocity,
                            maximumThrust, -maximumThrust,
                            controllerThrust, -controllerThrust,
                            withFeedforward,
                            previousUsedThrust );
}

float AxisController::ControlVelocity( float targetVelocity,
                                       float currentVelocity,
                                       float maximumPositiveVelocity,
                                       float maximumNegativeVelocity,
                                       float maximumPositiveThrust,
                                       float maximumNegativeThrust,
                                       float controllerPositiveThrust,
                                       float controllerNegativeThrust,
                                       bool withFeedforward,
                                       float previousUsedThrust )
{
    float targetVelocityRatio = Limit( targetVelocity,
                                       maximumNegativeVelocity,
                                       maximumPositiveVelocity ) / ( ( targetVelocity >= 0.0f ) ? maximumPositiveVelocity
                                                                                                : Abs( maximumNegativeVelocity ) );
    float currentVelocityRatio = Limit( currentVelocity,
                                        maximumNegativeVelocity,
                                        maximumPositiveVelocity ) / ( ( currentVelocity >= 0.0f ) ? maximumPositiveVelocity
                                                                                                  : Abs( maximumNegativeVelocity ) );

    float feedforwardThrust = ( withFeedforward &&
                                IsFinite( _rateKfftb ) &&
                                IsFinite( _rateKffp ) &&
                                IsFinite( _rateKffn ) ) ? ( _rateKfftb *
                                                            ( ( targetVelocity >= 0.0f ) ? _rateKffp : _rateKffn ) *
                                                            targetVelocityRatio *
                                                            ( ( targetVelocity >= 0.0f ) ? maximumPositiveThrust : Abs( maximumNegativeThrust ) ) ) +
                                                          ( ( 1.0f - _rateKfftb ) *
                                                            ( ( currentVelocity >= 0.0f ) ? _rateKffp
                                                                                          : _rateKffn ) *
                                                            currentVelocityRatio *
                                                            ( ( currentVelocity >= 0.0f ) ? maximumPositiveThrust
                                                                                          : Abs( maximumNegativeThrust ) ) )
                                                        : 0.0f;

    return feedforwardThrust +
           _rateController.Step( targetVelocity,
                                 currentVelocity,
                                 Min( Max( maximumPositiveThrust - feedforwardThrust, 0.0f ), controllerPositiveThrust ),
                                 Max( Min( maximumNegativeThrust - feedforwardThrust, 0.0f ), controllerNegativeThrust ),
                                 previousUsedThrust );
}

float AxisController::ControlVelocityFromPosition( float positionError,
                                                   float currentVelocity,
                                                   float maximumVelocity,
                                                   float restrictedVelocity,
                                                   float maximumThrust,
                                                   float controllerThrust,
                                                   bool withFeedforward,
                                                   float previousUsedThrust )
{
    return ControlVelocityFromPosition( positionError, currentVelocity,
                                        maximumVelocity, -maximumVelocity,
                                        restrictedVelocity, -restrictedVelocity,
                                        maximumThrust, -maximumThrust,
                                        controllerThrust, -controllerThrust,
                                        withFeedforward,
                                        previousUsedThrust );
}

float AxisController::ControlVelocityFromPosition( float positionError,
                                                   float currentVelocity,
                                                   float maximumPositiveVelocity,
                                                   float maximumNegativeVelocity,
                                                   float restrictedPositiveVelocity,
                                                   float restrictedNegativeVelocity,
                                                   float maximumPositiveThrust,
                                                   float maximumNegativeThrust,
                                                   float controllerPositiveThrust,
                                                   float controllerNegativeThrust,
                                                   bool withFeedforward,
                                                   float previousUsedThrust )
{
    // Controller for Position with Cascaded Control of the Rate
    // The limit ensures the output of the outer PID (Position) are within the input limits of the inner PID (Rate).
    // This helps to protect the inner PID terms, especially with large positional errors, and makes it much easier to tune.
    auto limitedNegativeVelocity = IsFinite( restrictedNegativeVelocity ) ? Max( restrictedNegativeVelocity, maximumNegativeVelocity ) : maximumNegativeVelocity;
    auto limitedPositiveVelocity = IsFinite( restrictedPositiveVelocity ) ? Min( restrictedPositiveVelocity, maximumPositiveVelocity ) : maximumPositiveVelocity;

    return ControlVelocity( Limit( _positionController.Step( positionError ), limitedNegativeVelocity, limitedPositiveVelocity ),
                            currentVelocity,
                            maximumPositiveVelocity,
                            maximumNegativeVelocity,
                            maximumPositiveThrust,
                            maximumNegativeThrust,
                            controllerPositiveThrust,
                            controllerNegativeThrust,
                            withFeedforward,
                            previousUsedThrust );
}
