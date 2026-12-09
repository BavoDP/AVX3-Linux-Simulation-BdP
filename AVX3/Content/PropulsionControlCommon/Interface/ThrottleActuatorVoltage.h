/// ThrottleActuatorVoltage is a Throttle Actuator for Voltage Throttles.
///

#pragma once

// Includes
#include "ThrottleActuatorAmplitude.h"


// Types

namespace AVX3
{
    class ThrottleActuatorVoltage : public ThrottleActuatorAmplitude<HamJet::Types::HJTypes::Voltage>
    {
    public:
        /// Check in advance whether the parameters are supported.
        /// Invalid parameters may still be used, but the resulting Actuator will have an Invalid Status.
        ///
        static bool ParametersAreSupported( HamJet::Types::HJTypes::Voltage closedThrottle,
                                            HamJet::Types::HJTypes::Voltage wideOpenThrottle,
                                            HamJet::Drivers::HWMap::AACChannel outputChannel );

        /// Constructor for a voltage throttle actuator
        ///
        /// @param outputHardware     Hardware for the Actuator Output
        /// @param monitorHardware    Hardware for the Actuator Monitor
        /// @param closedThrottle     Voltage for 0% throttle
        /// @param wideOpenThrottle   Voltage for 100% throttle
        ///
        ThrottleActuatorVoltage( const ThrottleOutputHardware& outputHardware,
                                 const ThrottleMonitorHardware& monitorHardware,
                                 HamJet::Types::HJTypes::Voltage closedThrottle,
                                 HamJet::Types::HJTypes::Voltage wideOpenThrottle );

        /// @see ThrottleActuator::UpdateFeedback
        ///
        void UpdateFeedback( bool latchFaultIfPresent, bool selected ) override;

    private:
        /// Get the Feedback value (-20:+120%) from a Voltage reading.
        ///
        HamJet::Types::HJTypes::Signal CalculateFeedbackValue( HamJet::Types::HJTypes::Voltage voltage ) const;
    };

}
