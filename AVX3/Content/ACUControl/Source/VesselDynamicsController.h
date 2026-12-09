/// The Vessel Dynamics Controller for Advanced Controls.
///
/// Dynamics concerns itself with the motion of bodies, taking into account the forces acting upon them.
/// Compare Kinematics which only concerns itself with the motion, independent of any forces.
///
/// This Controller runs control loops on Surge, Sway and Yaw Position and Velocity,
/// and outputs the required Surge, Sway and Yaw Control Inputs for the desired thrust.
///
///

#pragma once

// Includes
#include <functional>
#include "VesselSetPoint.h"
#include "VesselVelocity.h"
#include "ManoeuvringInput.h"
#include "AxisController.h"
#include "CommandedThrust.h"
#include "CommandedThrustAndYawVelocity.h"
#include "HJTypes/Types.h"

namespace AVX3
{
    struct MaximumVesselVelocity
    {
    public:
        // Surge Ahead in m/s
        float SurgeAhead;
        // Surge Astern in m/s
        float SurgeAstern;
        // Sway in m/s
        float Sway;
        // Yaw in rad/s
        float Yaw;

        bool IsValid() const
        {
            return ( HamJet::RTE::Math::IsFinite( SurgeAhead ) &&
                     HamJet::RTE::Math::IsFinite( SurgeAstern ) &&
                     HamJet::RTE::Math::IsFinite( Sway ) &&
                     HamJet::RTE::Math::IsFinite( Yaw ) );
        }
    };

    class VesselDynamicsController
    {
    public:
        /// Create a Controller that wraps all of the AxisControllers and can be stepped in several interesting ways.
        /// Defaults all AxisController gains to zero.
        ///
        VesselDynamicsController();

        /// Set the gains for the Surge Axis Controller
        ///
        void SetSurgeGains( float positionKp, float rateKp, float rateKi, float rateKaw, float rateKffp, float rateKffn, float rateKfftb, float timeStep );

        /// Set the gains for the Sway Axis Controller
        ///
        void SetSwayGains( float positionKp, float rateKp, float rateKi, float rateKaw, float timeStep );

        /// Set the gains for the Anti-Sway Axis Controller
        ///
        void SetAntiSwayGains( float rateKp );

        /// Set the gains for the Yaw Axis Controller
        ///
        void SetYawGains( float positionKp, float rateKp, float rateKi, float rateKaw, float rateKffp, float rateKffn, float rateKfftb, float timeStep );

        using ThrustPostProcessor = void( float& surgeThrust, float& swayThrust, float& yawThrust,
                                          const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                          const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& controllerThrust );

        /// Step the Controllers to control Position and Heading to attempt to remain at the given SetPoint,
        /// taking into account the current VesselVelocity and the ThrustScalingFactor actually applied the last
        /// time around.
        ///
        void StepPositionAndHeadingControl( const VesselSetPoint& setPoint, const VesselVelocity& velocity,
                                            float appliedThrustScalingFactor,
                                            const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                            const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                            const MaximumVesselVelocity& maximumVelocity );

        /// Step the Controllers to control Position and Heading to remain at the given Set Point,
        /// while only correcting for Sway Velocity using the Anti-Sway controller,
        /// taking into account the current VesselVelocity and the ThrustScalingFactor actually applied the last
        /// time around.
        ///
        void StepMooringControl( const VesselSetPoint& setPoint, const VesselVelocity& velocity,
                                 float appliedThrustScalingFactor,
                                 const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                 const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                 const MaximumVesselVelocity& maximumVelocity );

        /// Step the Controllers to control Heading and Velocity to remain at the given Heading and matching the
        /// given ManoeuvringInput for surge, taking into account the current VesselVelocity and the
        /// ThrustScalingFactor actually applied the last time around.
        ///
        void StepHeadingAndVelocityControl( const VesselSetPoint& setPoint, const ManoeuvringInput& input,
                                            const VesselVelocity& velocity,
                                            float appliedThrustScalingFactor,
                                            const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                            const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                            const MaximumVesselVelocity& maximumVelocity );

        /// Step the Controllers to control Heading and Surge Velocity to remain at the given Heading and matching the
        /// given ManoeuvringInput for surge, taking into account the current VesselVelocity and the
        /// ThrustScalingFactor actually applied the last time around.
        ///
        void StepHeadingAndSurgeVelocityControl( const VesselSetPoint& setPoint, const ManoeuvringInput& input,
                                                 const VesselVelocity& velocity,
                                                 float appliedThrustScalingFactor,
                                                 const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                                 const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                                 const MaximumVesselVelocity& maximumVelocity,
                                                 ThrustPostProcessor* pthrustPostProcessor );

        /// Step the Controllers to control Velocity to match the given ManoeuvringInput,
        /// taking into account the current VesselVelocity and the ThrustScalingFactor actually applied the last
        /// time around.
        ///
        void StepVelocityControl( const ManoeuvringInput& input, const VesselVelocity& velocity,
                                  float appliedThrustScalingFactor,
                                  const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                  const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                  const MaximumVesselVelocity& maximumVelocity );

        void StepZeroThrustControl( const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust );

        /// Set the internal control variables to provide a given thrust, without using any controllers.
        ///
        void StepThrustControl( CommandedThrust command,
                                const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& controllerThrust );

        /// Set the internal control variables to provide a given surge and sway thrust,
        /// while simultaneously attempting to maintain a constant yaw velocity using the yaw controller.
        ///
        void StepThrustAndYawVelocityControl( CommandedThrustAndYawVelocity command,
                                              const VesselVelocity& velocity,
                                              float appliedThrustScalingFactor,
                                              const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                              const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& controllerThrust,
                                              const MaximumVesselVelocity& maximumVelocity );

        /// Deactivate all Controllers.
        /// All Thrusts will return 0 until the next time this Processor is Stepped
        ///
        void Deactivate();

        const AxisController* ActiveSurgeController() const { return _pactiveSurgeController; }
        const AxisController* ActiveSwayController() const { return _pactiveSwayController; }
        const AxisController* ActiveYawController() const { return _pactiveYawController; }

        /// Get the Surge Thrust to send out after Stepping the Processor.
        ///
        HamJet::Types::HJTypes::PercentageBipolar SurgeThrust() const;

        /// Get the Sway Input to send out after Stepping the Processor.
        ///
        HamJet::Types::HJTypes::PercentageBipolar SwayThrust() const;

        /// Get the Yaw Input to send out after Stepping the Processor.
        ///
        HamJet::Types::HJTypes::PercentageBipolar YawThrust() const;

    private:
        /// Set the internal control variables to some fraction of their current value,
        /// given the ThrustScalingFactor that was applied when the last inputs were sent.
        /// This is to avoid winding up the controllers from unachievable thrusts.
        ///
        void ScaleToAppliedThrust( float appliedThrustScalingFactor );

        /// Set the internal control variables to zero thrust.
        /// Should be used when thrusts are being set directly without using the controllers,
        /// so no anti-windup is required.
        ///
        void ScaleToZeroThrust();

        /// Set the internal yaw control variable to some fraction of its current value,
        /// given the ThrustScalingFactor that was applied when the last inputs were sent.
        /// This is to avoid winding up the yaw controller from unachievable thrust.
        ///
        /// Scales the surge and sway control variables to zero, so should be used
        /// when those thrusts are being set directly without using the controllers.
        ///
        void ScaleToAppliedYawThrust( float appliedThrustScalingFactor );

        /// Update the values of [Surge,Sway,Yaw]Thrust from [_surge,_sway,_yaw] Control Variables.
        ///
        void UpdateThrustFromControlVariables( const HamJet::Types::HJTypes::VesselThrustAllocationEnvelope& maximumThrust );

        void DeactivateSurge();
        void DeactivateSway();
        void DeactivateYaw();

        AxisController _surgeController;
        AxisController _swayController;
        AxisController _antiSwayController;
        AxisController _yawController;

        AxisController* _pactiveSurgeController;
        AxisController* _pactiveSwayController;
        AxisController* _pactiveYawController;

        float _surge;
        float _sway;
        float _yaw;

        HamJet::Types::HJTypes::PercentageBipolar _surgeThrust;
        HamJet::Types::HJTypes::PercentageBipolar _swayThrust;
        HamJet::Types::HJTypes::PercentageBipolar _yawThrust;

    };
}
