/// A Throttle Actuator for Pulse controlled Throttles.
/// Caterpillar & Cummins Engines - Duty Cycle
/// DDEC Engines - Frequency
///

#pragma once

// Includes
#include "ThrottleActuator.h"

namespace AVX3
{
    class ThrottleActuatorPulse : public ThrottleActuator
    {
    public:
        /// Check in advance whether the parameters are supported.
        /// Invalid parameters may still be used, but the resulting Actuator will have an Invalid Status.
        ///
        static bool ParametersAreSupported( HamJet::Types::HJTypes::ThrottleType throttleType,
                                            HamJet::Types::HJTypes::Voltage outputVoltage,
                                            HamJet::Types::HJTypes::Frequency minimumFrequency,
                                            HamJet::Types::HJTypes::Frequency maximumFrequency,
                                            HamJet::Types::HJTypes::PercentageUnipolar minimumDutyCycle,
                                            HamJet::Types::HJTypes::PercentageUnipolar maximumDutyCycle,
                                            HamJet::Drivers::HWMap::PWMChannel pwmChannel,
                                            HamJet::Drivers::HWMap::AACChannel outputChannel );

        /// Create a Pulse based Throttle Actuator with the given configuration.
        ///
        ThrottleActuatorPulse( HamJet::Types::HJTypes::ThrottleType throttleType,
                                    const ThrottleOutputHardware& outputHardware,
                                    const ThrottleMonitorHardware& monitorHardware,
                                    HamJet::Types::HJTypes::Voltage outputVoltage,
                                    HamJet::Types::HJTypes::Frequency closedThrottleFrequency,
                                    HamJet::Types::HJTypes::Frequency wideOpenThrottleFrequency,
                                    HamJet::Types::HJTypes::PercentageUnipolar closedThrottleDutyCycle,
                                    HamJet::Types::HJTypes::PercentageUnipolar wideOpenThrottleDutyCycle
                                    );

        /// @see ThrottleActuator::SetThrottle
        ///
        void SetThrottle( HamJet::Types::HJTypes::PercentageUnipolar output ) override;

        /// @see ThrottleActuator::UpdateFeedback
        ///
        void UpdateFeedback( bool latchFaultIfPresent, bool selected ) override;

    protected:

        /// Set DAC and AAC
        ///
        void SetDACandAAC();

        /// Get the Duty Cycle (a uint16_t as a % of FSD) for the set throttle.
        /// If the set throttle or any of the Parameters are not InRange, it will return the
        /// minimum Duty Cycle specified by the Parameter if possible, and '0' if not.
        ///
        uint16_t CalculateDutyCycle() const;

        /// Get the Frequency (a uint32_t in Hz) for the set throttle.
        /// If the set throttle or any of the Parameters are not InRange, it will return the
        /// minimum Frequency specified by the Parameter if possible, and '0' if not.
        ///
        uint32_t CalculateFrequency() const;

        /// Update feedback for diagnostics and fault detection
        ///
        void UpdateFrequencyFeedback( bool latchFaultIfPresent );
        void UpdateDutyCycleFeedback( bool latchFaultIfPresent );

        const HamJet::Types::HJTypes::Voltage _OutputVoltage;
        const HamJet::Types::HJTypes::Frequency _MinimumOutputFrequency;
        const HamJet::Types::HJTypes::Frequency _MaximumOutputFrequency;
        const HamJet::Types::HJTypes::PercentageUnipolar _MinimumOutputDutyCycle;
        const HamJet::Types::HJTypes::PercentageUnipolar _MaximumOutputDutyCycle;

        HamJet::Drivers::HWMap::PWMChannel _outputChannel;
    };

}
