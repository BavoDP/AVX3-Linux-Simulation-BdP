/// Diagnostics for ThrottleActuators.
/// All ThrottleActuators supply a uniform set of Diagnostics,
/// with irrelevant fields set to NotFitted.
///

// Includes
#include "HJTypes/Types.h"

#pragma once

// Defines & Macros

// Types

namespace AVX3
{
    struct ThrottleActuatorDiagnostics
    {
    public:
        /// Leave as NotFitted for not-applicable Diagnostics
        /// Will be automatically reset on Throttle Actuator change
        /// as the Actuator itself will be reconstructed.
        ///
        ThrottleActuatorDiagnostics()
        {
            Clear();
        }

        void Clear()
        {
            VoltageInternal = HamJet::Types::HJTypes::Voltage::NotFitted;
            CurrentInternal = HamJet::Types::HJTypes::CurrentUltraLow::NotFitted;
            FrequencyFeedback = HamJet::Types::HJTypes::Frequency::NotFitted;
            DutyCycleFeedback = HamJet::Types::HJTypes::PercentageUnipolar::NotFitted;
        }

        // Public access still gives nice encapsulation as it is expected that this is a
        // protected member of the ThrottleActuator and is only exposed as a const reference.
        HamJet::Types::HJTypes::Voltage VoltageInternal;
        HamJet::Types::HJTypes::CurrentUltraLow CurrentInternal;
        HamJet::Types::HJTypes::Frequency FrequencyFeedback;
        HamJet::Types::HJTypes::PercentageUnipolar DutyCycleFeedback;

    };

    // A default implementation for when no Diagnostics exist
    static const ThrottleActuatorDiagnostics DefaultThrottleActuatorDiagnostics;
}
