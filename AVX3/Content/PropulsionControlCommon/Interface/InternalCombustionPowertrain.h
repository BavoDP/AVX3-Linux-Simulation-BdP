/// A model of a physical Internal Combustion Powertrain, consisting of an Engine mated to a Gearbox.
/// Maps Jet Shaft RPM and Gear demands to the actual outputs for these components.
/// Contains an Engine RPM Closed-Loop controller.
///

#pragma once

#include "HJTypes/Types.h"
#include "GearboxMechanics.h"
#include "HamRTime/Utilities/PID.h"

namespace AVX3::PropulsionControl
{
    struct InternalCombustionPowertrain
    {
        InternalCombustionPowertrain() :
            EnginePhysicalThrottle( HamJet::Data::Utilities::Zero<HamJet::Types::HJTypes::PercentageUnipolar> ),
            Gearbox( HamJet::Types::HJTypes::GearboxState::Unknown ),
            _engineRPMDemand( HamJet::Types::HJTypes::RPM::NotFitted ),
            _rpmCompensation( 0.0f ),
            _maximumRPMCompensation( 0.0f )
        {}

        InternalCombustionPowertrain( LinearThrottle linearThrottle, PhysicalThrottle throttle,
                                      HamJet::Types::HJTypes::GearboxState gearbox ) :
            EnginePhysicalThrottle( throttle ),
            Gearbox( gearbox ),
            _engineRPMDemand( HamJet::Types::HJTypes::RPM::NotFitted ),
            _rpmCompensation( 0.0f ),
            _maximumRPMCompensation( 0.0f )
        {}

        /// The throttle output that we have allocated to the (probably diesel) engine
        PhysicalThrottle EnginePhysicalThrottle;
        HamJet::Types::HJTypes::GearboxState Gearbox;

        void Configure( HamJet::Types::HJTypes::RPM maximumRPMCompensation,
                        HamJet::Types::HJTypes::TimeInterval timeStep,
                        HamJet::Types::HJTypes::GainLow proportional,
                        HamJet::Types::HJTypes::GainLow integral,
                        HamJet::Types::HJTypes::Gain antiWindup );

        // The 'gear' argument is just used to decide which gearbox ratio to
        // use when converting jet-shaft RPM to engine RPM
        void Set( JetShaftRPM jetShaftRPMDemand,
                  EngineRPM engineRPMFeedback,
                  bool limitToDieselOnly,
                  HamJet::Types::HJTypes::GearboxState gear );

        void SetIdle();

        // Diagnostic accessors:
        HamJet::Types::HJTypes::RPMUnipolarCoarse RPMDemand() const;
        HamJet::Types::HJTypes::RPMBipolarCoarse RPMError() const;
        HamJet::Types::HJTypes::RPMBipolarCoarse ProportionalTerm() const;
        HamJet::Types::HJTypes::RPMBipolarCoarse IntegralTerm() const;
        HamJet::Types::HJTypes::RPMBipolarCoarse TotalContribution() const;

    private:
        EngineRPM StepEngineController( float demand, float feedback, float min, float max );

        HamJet::RTE::Utilities::PID::Controller _throttleController;
        EngineRPM _engineRPMDemand;
        float _rpmCompensation;
        float _maximumRPMCompensation;
    };
}