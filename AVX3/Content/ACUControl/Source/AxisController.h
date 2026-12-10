/// Controls the movement of the vessel in a single axis.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Utilities/PID.h"

// Defines

// Types

/// PENDING: Note this has the same name but is different to the JCU's AxisController.
/// This could be refactored into a set of common classes that can be used to implement
/// different control loops with the same interface.
///
namespace AVX3 {

    class AxisController
    {
    public:
        AxisController() = default;

        /// Resets the controller.
        void Reset();

        /// Note: the TimeStep is in Seconds
        void SetCoefficients( float positionKp, float rateKp, float rateKi, float rateKaw, float rateKffp, float rateKffn, float rateKfftb, float timeStep );

        float ControlVelocity( float targetVelocity,
                               float currentVelocity,
                               float maximumVelocity,
                               float maximumThrust,
                               float controllerThrust,
                               bool withFeedforward,
                               float previousUsedThrust );
        
        float ControlVelocity( float targetVelocity,
                               float currentVelocity,
                               float maximumPositiveVelocity,
                               float maximumNegativeVelocity,
                               float maximumPositiveThrust,
                               float maximumNegativeThrust,
                               float controllerPositiveThrust,
                               float controllerNegativeThrust,
                               bool withFeedforward,
                               float previousUsedThrust );

        float ControlVelocityFromPosition( float positionError,
                                           float currentVelocity,
                                           float maximumVelocity,
                                           float restrictedVelocity,
                                           float maximumThrust,
                                           float controllerThrust,
                                           bool withFeedforward,
                                           float previousUsedThrust );
        
        float ControlVelocityFromPosition( float positionError,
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
                                           float previousUsedThrust );

        /// Controller details accessors

        float PositionError() const { return _positionController.Error(); }
        float RateError() const { return _rateController.Proportional().Error(); }
        float RateIntegralError() const { return _rateController.Integral().Error(); }

        float PositionProportionalTerm() const { return _positionController.ControlVariable(); }
        float RateProportionalTerm() const { return _rateController.Proportional().ControlVariable(); }
        float RateIntegralTerm() const { return _rateController.Integral().ControlVariable(); }
        float RateIntegralAntiWindupTerm() const { return _rateController.Integral().AntiWindupTerm(); }

    private:
        HamJet::RTE::Utilities::PID::ProportionalController _positionController;
        HamJet::RTE::Utilities::PID::Controller _rateController;
        float _rateKfftb;
        float _rateKffp;
        float _rateKffn;
    };

}
