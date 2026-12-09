/// The Vessel Dynamics Controller for Advanced Controls.
///
/// Dynamics concerns itself with the motion of bodies, taking into account the forces acting upon them.
/// Compare Kinematics which only concerns itself with the motion, independent of any forces.
///
/// This Controller runs control loops on Surge, Sway and Yaw Position and Velocity,
/// and outputs the required Surge, Sway and Yaw Control Inputs for the desired thrust.
///
///

#include "VesselDynamicsController.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE;

VesselDynamicsController::VesselDynamicsController() :
    _pactiveSurgeController( nullptr ),
    _pactiveSwayController( nullptr ),
    _pactiveYawController( nullptr ),
    _surge( NAN ),
    _sway( NAN ),
    _yaw( NAN ),
    _surgeThrust( HJTypes::PercentageBipolar::NotFitted ),
    _swayThrust( HJTypes::PercentageBipolar::NotFitted ),
    _yawThrust( HJTypes::PercentageBipolar::NotFitted )
{
    SetSurgeGains( 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f );
    SetSwayGains( 0.0f, 0.0f, 0.0f, 0.0f, 0.0f );
    SetAntiSwayGains( 0.0f );
    SetYawGains( 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f );
}

void VesselDynamicsController::SetSurgeGains( float positionKp, float rateKp, float rateKi, float rateKaw, float rateKffp, float rateKffn, float rateKfftb, float timeStep )
{
    _surgeController.SetCoefficients( positionKp, rateKp, rateKi, rateKaw, rateKffp, rateKffn, rateKfftb, timeStep );
}

void VesselDynamicsController::SetSwayGains( float positionKp, float rateKp, float rateKi, float rateKaw, float timeStep )
{
    // Sway does not feed-forward.
    _swayController.SetCoefficients( positionKp, rateKp, rateKi, rateKaw, 0.0f, 0.0f, 1.0f, timeStep );
}

void VesselDynamicsController::SetAntiSwayGains( float rateKp )
{
    // Anti sway has only been a rate proportional controller.
    // Check before extending the controller terms.
    // Sway does not feed-forward.
    _antiSwayController.SetCoefficients( 0.0f, rateKp, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f );
}

void VesselDynamicsController::SetYawGains( float positionKp, float rateKp, float rateKi, float rateKaw, float rateKffp, float rateKffn, float rateKfftb, float timeStep )
{
    _yawController.SetCoefficients( positionKp, rateKp, rateKi, rateKaw, rateKffp, rateKffn, rateKfftb, timeStep );
}

void VesselDynamicsController::StepPositionAndHeadingControl( const VesselSetPoint& setPoint,
                                                              const VesselVelocity& velocity,
                                                              float appliedThrustScalingFactor,
                                                              const HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                                              const HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                                              const MaximumVesselVelocity& maximumVelocity )
{
    ScaleToAppliedThrust( appliedThrustScalingFactor );

    if ( setPoint.IsValid() &&
         velocity.IsValid() )
    {
        _pactiveSurgeController = &_surgeController;
        _pactiveSwayController = &_swayController;
        _pactiveYawController = &_yawController;

        _surge = _pactiveSurgeController->ControlVelocityFromPosition( setPoint.SurgeError(),
                                                                       velocity.Surge(),
                                                                       maximumVelocity.SurgeAhead,
                                                                       -maximumVelocity.SurgeAstern,
                                                                       NAN,
                                                                       NAN,
                                                                       Convert::ToFloat( maximumThrust.SurgeAheadMax ),
                                                                       -Convert::ToFloat( maximumThrust.SurgeAsternMax ),
                                                                       Convert::ToFloat( controllerThrust.SurgeAheadMax ),
                                                                       -Convert::ToFloat( controllerThrust.SurgeAsternMax ),
                                                                       false,
                                                                       _surge );
        _sway = _pactiveSwayController->ControlVelocityFromPosition( setPoint.SwayError(),
                                                                     velocity.Sway(),
                                                                     maximumVelocity.Sway,
                                                                     NAN,
                                                                     Convert::ToFloat( maximumThrust.SwayMax ),
                                                                     Convert::ToFloat( controllerThrust.SwayMax ),
                                                                     false,
                                                                     _sway );
        _yaw = _pactiveYawController->ControlVelocityFromPosition( setPoint.HeadingError(),
                                                                   velocity.Yaw(),
                                                                   maximumVelocity.Yaw,
                                                                   NAN,
                                                                   Convert::ToFloat( maximumThrust.YawMax ),
                                                                   Convert::ToFloat( controllerThrust.YawMax ),
                                                                   false,
                                                                   _yaw );

        UpdateThrustFromControlVariables( maximumThrust );
    }
    else
    {
        // PENDING: NCF: Future fault condition for invalid vessel kinematics or set point
        Deactivate();
    }
}

void VesselDynamicsController::StepMooringControl( const VesselSetPoint& setPoint, const VesselVelocity& velocity,
                                                   float appliedThrustScalingFactor,
                                                   const HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                                   const HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                                   const MaximumVesselVelocity& maximumVelocity )
{
    ScaleToAppliedThrust( appliedThrustScalingFactor );

    if ( setPoint.IsValid() &&
         velocity.IsValid() )
    {
        _pactiveSurgeController = &_surgeController;
        _pactiveSwayController = &_antiSwayController;
        _pactiveYawController = &_yawController;

        _surge = _pactiveSurgeController->ControlVelocityFromPosition( setPoint.SurgeError(),
                                                                       velocity.Surge(),
                                                                       maximumVelocity.SurgeAhead,
                                                                       -maximumVelocity.SurgeAstern,
                                                                       NAN,
                                                                       NAN,
                                                                       Convert::ToFloat( maximumThrust.SurgeAheadMax ),
                                                                       -Convert::ToFloat( maximumThrust.SurgeAsternMax ),
                                                                       Convert::ToFloat( controllerThrust.SurgeAheadMax ),
                                                                       -Convert::ToFloat( controllerThrust.SurgeAsternMax ),
                                                                       false,
                                                                       _surge );
        _sway = _pactiveSwayController->ControlVelocity( 0.0f,
                                                         velocity.Sway(),
                                                         maximumVelocity.Sway,
                                                         Convert::ToFloat( maximumThrust.SwayMax ),
                                                         Convert::ToFloat( controllerThrust.SwayMax ),
                                                         false,
                                                         _sway );
        _yaw = _pactiveYawController->ControlVelocityFromPosition( setPoint.HeadingError(),
                                                                   velocity.Yaw(),
                                                                   maximumVelocity.Yaw,
                                                                   NAN,
                                                                   Convert::ToFloat( maximumThrust.YawMax ),
                                                                   Convert::ToFloat( controllerThrust.YawMax ),
                                                                   false,
                                                                   _yaw );

        UpdateThrustFromControlVariables( maximumThrust );
    }
    else
    {
        // PENDING: NCF: Future fault condition for invalid vessel kinematics or set point
        Deactivate();
    }
}


void VesselDynamicsController::StepHeadingAndVelocityControl( const VesselSetPoint& setPoint, const ManoeuvringInput& input,
                                                              const VesselVelocity& velocity,
                                                              float appliedThrustScalingFactor,
                                                              const HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                                              const HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                                              const MaximumVesselVelocity& maximumVelocity )
{
    ScaleToAppliedThrust( appliedThrustScalingFactor );

    if ( input.IsValid() &&
         setPoint.IsValid() &&
         velocity.IsValid() )
    {
        float surgeVelocity = input.Surge() * ( ( input.Surge() >= 0.0f ) ? maximumVelocity.SurgeAhead : maximumVelocity.SurgeAstern );
        float swayVelocity = input.Sway() * maximumVelocity.Sway;

        _pactiveSurgeController = &_surgeController;
        _pactiveSwayController = &_swayController;
        _pactiveYawController = &_yawController;

        _surge = _pactiveSurgeController->ControlVelocity( surgeVelocity,
                                                           velocity.Surge(),
                                                           maximumVelocity.SurgeAhead,
                                                           -maximumVelocity.SurgeAstern,
                                                           Convert::ToFloat( maximumThrust.SurgeAheadMax ),
                                                           -Convert::ToFloat( maximumThrust.SurgeAsternMax ),
                                                           Convert::ToFloat( controllerThrust.SurgeAheadMax ),
                                                           -Convert::ToFloat( controllerThrust.SurgeAsternMax ),
                                                           true,
                                                           _surge );
        _sway = _pactiveSwayController->ControlVelocity( swayVelocity,
                                                         velocity.Sway(),
                                                         maximumVelocity.Sway,
                                                         Convert::ToFloat( maximumThrust.SwayMax ),
                                                         Convert::ToFloat( controllerThrust.SwayMax ),
                                                         false,
                                                         _sway );
        _yaw = _pactiveYawController->ControlVelocityFromPosition( setPoint.HeadingError(),
                                                                   velocity.Yaw(),
                                                                   maximumVelocity.Yaw,
                                                                   Convert::ToFloat( input.MaximumRateOfTurn() ),
                                                                   Convert::ToFloat( maximumThrust.YawMax ),
                                                                   Convert::ToFloat( controllerThrust.YawMax ),
                                                                   true,
                                                                   _yaw );

        UpdateThrustFromControlVariables( maximumThrust );
    }
    else
    {
        // PENDING: NCF: Future fault condition for invalid vessel kinematics or set point
        Deactivate();
    }
}

void VesselDynamicsController::StepHeadingAndSurgeVelocityControl( const VesselSetPoint& setPoint, const ManoeuvringInput& input,
                                                                   const VesselVelocity& velocity,
                                                                   float appliedThrustScalingFactor,
                                                                   const HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                                                   const HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                                                   const MaximumVesselVelocity& maximumVelocity,
                                                                   ThrustPostProcessor* pthrustPostProcessor )
{
    ScaleToAppliedThrust( appliedThrustScalingFactor );

    if ( input.IsValid() &&
         setPoint.IsValid() &&
         velocity.IsValid() )
    {
        float surgeVelocity = input.Surge() * ( ( input.Surge() >= 0.0f ) ? maximumVelocity.SurgeAhead : maximumVelocity.SurgeAstern );

        _pactiveSurgeController = &_surgeController;
        DeactivateSway();
        _pactiveYawController = &_yawController;

        _surge = _pactiveSurgeController->ControlVelocity( surgeVelocity,
                                                           velocity.Surge(),
                                                           maximumVelocity.SurgeAhead,
                                                           -maximumVelocity.SurgeAstern,
                                                           Convert::ToFloat( maximumThrust.SurgeAheadMax ),
                                                           -Convert::ToFloat( maximumThrust.SurgeAsternMax ),
                                                           Convert::ToFloat( controllerThrust.SurgeAheadMax ),
                                                           -Convert::ToFloat( controllerThrust.SurgeAsternMax ),
                                                           true,
                                                           _surge );

        _sway = 0.0f;

        _yaw = _pactiveYawController->ControlVelocityFromPosition( setPoint.HeadingError(),
                                                                   velocity.Yaw(),
                                                                   maximumVelocity.Yaw,
                                                                   Convert::ToFloat( input.MaximumRateOfTurn() ),
                                                                   Convert::ToFloat( maximumThrust.YawMax ),
                                                                   Convert::ToFloat( controllerThrust.YawMax ),
                                                                   true,
                                                                   _yaw );

        if ( pthrustPostProcessor != nullptr )
        {
            pthrustPostProcessor( _surge, _sway, _yaw, maximumThrust, controllerThrust );
        }
        UpdateThrustFromControlVariables( maximumThrust );
    }
    else
    {
        // PENDING: NCF: Future fault condition for invalid vessel kinematics or set point
        Deactivate();
    }
}

void VesselDynamicsController::StepVelocityControl( const ManoeuvringInput& input,
                                                    const VesselVelocity& velocity,
                                                    float appliedThrustScalingFactor,
                                                    const HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                                    const HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                                    const MaximumVesselVelocity& maximumVelocity )
{
    ScaleToAppliedThrust( appliedThrustScalingFactor );

    // The Input will be held or not depending on the Control Method
    // It doesn't matter to us, we treat it the same either way.
    if ( velocity.IsValid() &&
         input.IsValid() &&
         maximumVelocity.IsValid() )
    {
        float surgeVelocity = input.Surge() * ( ( input.Surge() >= 0.0f ) ? maximumVelocity.SurgeAhead : maximumVelocity.SurgeAstern );
        float swayVelocity = input.Sway() * maximumVelocity.Sway;
        float yawVelocity = input.Yaw() * maximumVelocity.Yaw;

        _pactiveSurgeController = &_surgeController;
        _pactiveSwayController = &_swayController;
        _pactiveYawController = &_yawController;

        _surge = _pactiveSurgeController->ControlVelocity( surgeVelocity,
                                                           velocity.Surge(),
                                                           maximumVelocity.SurgeAhead,
                                                           -maximumVelocity.SurgeAstern,
                                                           Convert::ToFloat( maximumThrust.SurgeAheadMax ),
                                                           -Convert::ToFloat( maximumThrust.SurgeAsternMax ),
                                                           Convert::ToFloat( controllerThrust.SurgeAheadMax ),
                                                           -Convert::ToFloat( controllerThrust.SurgeAsternMax ),
                                                           false,
                                                           _surge );
        _sway = _pactiveSwayController->ControlVelocity( swayVelocity,
                                                         velocity.Sway(),
                                                         maximumVelocity.Sway,
                                                         Convert::ToFloat( maximumThrust.SwayMax ),
                                                         Convert::ToFloat( controllerThrust.SwayMax ),
                                                         false,
                                                         _sway );
        _yaw = _pactiveYawController->ControlVelocity( yawVelocity,
                                                       velocity.Yaw(),
                                                       maximumVelocity.Yaw,
                                                       Convert::ToFloat( maximumThrust.YawMax ),
                                                       Convert::ToFloat( controllerThrust.YawMax ),
                                                       false,
                                                       _yaw );

        UpdateThrustFromControlVariables( maximumThrust );
    }
    else
    {
        // PENDING: NCF: Future fault condition for invalid vessel kinematics or inputs
        Deactivate();
    }
}

void VesselDynamicsController::StepZeroThrustControl( const HJTypes::VesselThrustAllocationEnvelope& maximumThrust )
{
    // Don't involve any controllers ...
    Deactivate();

    ScaleToZeroThrust();

    UpdateThrustFromControlVariables( maximumThrust );
}

void VesselDynamicsController::StepThrustControl( CommandedThrust command,
                                                  const HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                                  const HJTypes::VesselThrustAllocationEnvelope& controllerThrust )
{
    ScaleToZeroThrust();

    if ( command.IsValid() )
    {
        // Don't involve any controllers ...
        Deactivate();

        _surge = Convert::ToFloat( command.SurgeThrust ) / 100.0f * ( ( command.SurgeThrust >= 0.0f ) ? Convert::ToFloat( controllerThrust.SurgeAheadMax )
                                                                                                      : Convert::ToFloat( controllerThrust.SurgeAsternMax ) );

        _sway = Convert::ToFloat( command.SwayThrust ) / 100.0f * Convert::ToFloat( controllerThrust.SwayMax );

        _yaw = Convert::ToFloat( command.YawThrust ) / 100.0f * Convert::ToFloat( controllerThrust.YawMax );


        UpdateThrustFromControlVariables( maximumThrust );
    }
    else
    {
        // PENDING: NCF: Future fault condition for invalid commanded thrust
        Deactivate();
    }
}

void VesselDynamicsController::StepThrustAndYawVelocityControl( CommandedThrustAndYawVelocity command,
                                                                const VesselVelocity& velocity,
                                                                float appliedThrustScalingFactor,
                                                                const HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                                                const HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                                                const MaximumVesselVelocity& maximumVelocity )
{
    ScaleToAppliedYawThrust( appliedThrustScalingFactor );

    if ( command.IsValid() &&
         velocity.IsValid() )
    {
        // Only use the yaw controller
        DeactivateSurge();
        DeactivateSway();
        _pactiveYawController = &_yawController;

        _surge = Convert::ToFloat( command.SurgeThrust ) / 100.0f * ( ( command.SurgeThrust >= 0.0f ) ? Convert::ToFloat( controllerThrust.SurgeAheadMax )
                                                                                                      : Convert::ToFloat( controllerThrust.SurgeAsternMax ) );

        _sway = Convert::ToFloat( command.SwayThrust ) / 100.0f * Convert::ToFloat( controllerThrust.SwayMax );

        _yaw = _pactiveYawController->ControlVelocity( Convert::ToFloat( command.YawVelocity ),
                                                       velocity.Yaw(),
                                                       maximumVelocity.Yaw,
                                                       Convert::ToFloat( maximumThrust.YawMax ),
                                                       Convert::ToFloat( controllerThrust.YawMax ),
                                                       false,
                                                       _yaw );

        UpdateThrustFromControlVariables( maximumThrust );
    }
    else
    {
        // PENDING: NCF: Future fault condition for invalid vessel kinematics or commanded thrust and yaw velocity
        Deactivate();
    }
}


HJTypes::PercentageBipolar VesselDynamicsController::SurgeThrust() const
{
    return _surgeThrust;
}

HJTypes::PercentageBipolar VesselDynamicsController::SwayThrust() const
{
    return _swayThrust;
}

HJTypes::PercentageBipolar VesselDynamicsController::YawThrust() const
{
    return _yawThrust;
}

void VesselDynamicsController::ScaleToAppliedThrust( float appliedThrustScalingFactor )
{
    _surge *= appliedThrustScalingFactor;
    _sway *= appliedThrustScalingFactor;
    _yaw *= appliedThrustScalingFactor;
}

void VesselDynamicsController::ScaleToZeroThrust()
{
    // Set all the unused control variables to zero
    _surge = 0.0f;
    _sway = 0.0f;
    _yaw = 0.0f;
}

void VesselDynamicsController::ScaleToAppliedYawThrust( float appliedThrustScalingFactor )
{
    // Set all the unused control variables to zero
    _surge = 0.0f;
    _sway = 0.0f;
    // The Yaw Velocity is still being actively controlled so apply the scaling factor as normal
    _yaw *= appliedThrustScalingFactor;
}

void VesselDynamicsController::UpdateThrustFromControlVariables( const HJTypes::VesselThrustAllocationEnvelope& maximumThrust )
{
    _surgeThrust = Utilities::ScaleThrustTremendouslyHighLongerToPercentage( _surge,
                                                                              ( _surge >= 0.0f ) ? maximumThrust.SurgeAheadMax : maximumThrust.SurgeAsternMax );
    _swayThrust = Utilities::ScaleThrustTremendouslyHighLongerToPercentage( _sway, maximumThrust.SwayMax );
    _yawThrust = Utilities::ScaleTorqueTremendouslyHighLongerToPercentage( _yaw, maximumThrust.YawMax );
}

void VesselDynamicsController::Deactivate()
{
    // Reset all controllers, nullify all active controllers, set all the control variables to zero, set all thrusts to zero
    DeactivateSurge();
    DeactivateSway();
    DeactivateYaw();
}

void VesselDynamicsController::DeactivateSurge()
{
    _surgeController.Reset();
    _pactiveSurgeController = nullptr;
    _surge = NAN;
    _surgeThrust = HJTypes::PercentageBipolar::NotFitted;
}

void VesselDynamicsController::DeactivateSway()
{
    _swayController.Reset();
    _antiSwayController.Reset();
    _pactiveSwayController = nullptr;
    _sway = NAN;
    _swayThrust = HJTypes::PercentageBipolar::NotFitted;
}

void VesselDynamicsController::DeactivateYaw()
{
    _yawController.Reset();
    _pactiveYawController = nullptr;
    _yaw = NAN;
    _yawThrust = HJTypes::PercentageBipolar::NotFitted;
}
