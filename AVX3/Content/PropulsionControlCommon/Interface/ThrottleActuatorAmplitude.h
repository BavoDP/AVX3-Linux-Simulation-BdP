/// A base class containing common "Amplitude" Throttle functionality.
///

#pragma once

// Includes
#include "ThrottleActuator.h"


// Types

namespace AVX3
{
    template<typename T>
    class ThrottleActuatorAmplitude : public ThrottleActuator
    {
    public:
        /// Create an Amplitude based Throttle Actuator with the given configuration.
        /// It is up to the user to ensure that the ThrottleType matches the type of the
        /// template.
        ///
        ThrottleActuatorAmplitude( HamJet::Types::HJTypes::ThrottleType throttleType,
                                   bool ignoreFaultsUntilFirstGoodReading,
                                   const ThrottleOutputHardware& outputHardware,
                                   const ThrottleMonitorHardware& monitorHardware,
                                   T closedThrottle, T wideOpenThrottle );

        /// All amplitude based Throttles drive it in the same way, just
        /// with a different AAC configuration.
        ///
        /// @see ThrottleActuator::SetThrottle
        ///
        void SetThrottle( HamJet::Types::HJTypes::PercentageUnipolar output ) override;

    protected:
        /// Get the configured value for the Minimum Throttle.
        /// If the configuration is bad, this returns the minimum T value instead.
        ///
        T ClosedThrottleValue() const;

        const bool _IsInverted;
        const T _MinimumOutputValue;
        const T _MaximumOutputValue;
        // Amplitude-based Throttle Actuators use a DAC in combination with an AAC that can
        // output one of a number of Voltage/Current ranges proportional to DAC 0-FSD.
        // The Actuator needs to record the actual minimum and maximum of the range it gets.
        T _minimumAACValue;
        T _maximumAACValue;
    };

}
