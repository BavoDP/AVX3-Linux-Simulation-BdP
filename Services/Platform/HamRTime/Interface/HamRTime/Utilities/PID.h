/// A collection of basic controllers that can be used individually or in tandem to form a control strategy.
///

#pragma once

#include "HamRTime/Math/Integrator.h"

namespace HamJet::RTE::Utilities::PID
{
    class ProportionalController
    {
    public:
        ProportionalController() = default;

        void Init( float gain );

        /// A Disabled Controller will always do nothing and return 0 on Step, until Init is called again.
        ///
        void Disable();

        /// Reset all internal state of the constructor, except what is configured by Init.
        ///
        void Reset();

        float Step( float error );

        // Diagnostics:
        float ControlVariable() const { return _controlVariable; }

        float Error() const { return _error; }

    private:
        float _gain = 0.0f;
        float _controlVariable = 0.0f;
        float _error = 0.0f;
    };

    class IntegralController
    {
    public:
        IntegralController() = default;

        void Init( float gain, float antiWindup, float timeStep );

        /// A Disabled Controller will always do nothing and return 0 on Step, until Init is called again.
        ///
        void Disable();

        /// Reset all internal state of the constructor, except what is configured by Init.
        ///
        void Reset();

        float Step( float error, float positiveLimit, float negativeLimit, float previousUsedControlVariable );

        // Diagnostics:
        float ControlVariable() const { return _controlVariable; }

        float Error() const { return _integrator.Get(); }

        float AntiWindupTerm() const { return _antiWindupTerm; }

    private:
        float _gain = 0.0f;
        float _antiWindup = 0.0f;
        float _timeStep = 0.0f;
        HamJet::RTE::Math::Integrator _integrator;
        float _controlVariable = 0.0f;
        float _antiWindupTerm = 0.0f;
    };

    // PENDING: Implement a Derivative Controller here when needed.

    // All-In-One controller: Currently just PI
    // Once a Derivative Controller is added it should also be added to this.
    // If you only want a limited subset of the controller, use the individual ones above to avoid paying for
    // what you're not using.
    class Controller
    {
    public:
        Controller() = default;

        void Init( float proportionalGain, float integralGain, float antiWindup, float timeStep );

        /// A Disabled Controller will always do nothing and return 0 on Step, until Init is called again.
        ///
        void Disable();

        /// Reset all internal state of the constructor, except what is configured by Init.
        ///
        void Reset();

        float Step( float setPoint, float processVariable, float integralTermPositiveLimit, float integralTermNegativeLimit, float previousUsedControlVariable );

        // Diagnostics:
        const ProportionalController& Proportional() const { return _proportionalController; }
        const IntegralController& Integral() const { return _integralController; }

    private:
        ProportionalController _proportionalController;
        IntegralController _integralController;
    };
}
