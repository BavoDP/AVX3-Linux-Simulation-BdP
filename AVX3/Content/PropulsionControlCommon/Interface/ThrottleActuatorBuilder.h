/// A Builder for Throttle Actuators.
/// Can only provide one Throttle Actuator Type at a time.
///

#pragma once

// Includes
#include "ThrottleActuator.h"
#include "ThrottleActuatorVoltage.h"
#include "ThrottleActuatorCurrent.h"
#include "ThrottleActuatorPulse.h"
#include "HJDataUtilities/DataHelpers.h"


// Defines & Macros

// Types

namespace AVX3
{
    class ThrottleActuatorBuilder
    {
    public:
        /// Create a Builder. Each Builder can make one Throttle Actuator at a time.
        /// Constructed with all the static data.
        /// Copies the values given.
        ///
        ThrottleActuatorBuilder( ThrottleOutputHardware outputHardware,
                                 ThrottleMonitorHardware throttleMonitorHardware );

        /// This probably shouldn't happen but if it does, clean up the active throttle.
        ///
        ~ThrottleActuatorBuilder();

        /// Test in advance whether the Configuration is supported.
        /// Unsupported configurations may still be safely attempted,
        /// this is for the purposes of reporting a fault with the Node Record.
        ///
        bool ParametersAreSupported( HamJet::Types::HJTypes::ThrottleType type,
                                        HamJet::Types::HJTypes::Voltage minimumVoltage,
                                        HamJet::Types::HJTypes::Voltage maximumVoltage,
                                        HamJet::Types::HJTypes::CurrentUltraLow minimumCurrent,
                                        HamJet::Types::HJTypes::CurrentUltraLow maximumCurrent,
                                        HamJet::Types::HJTypes::PercentageUnipolar minimumDutyCycle,
                                        HamJet::Types::HJTypes::PercentageUnipolar maximumDutyCycle,
                                        HamJet::Types::HJTypes::Voltage pwmVoltage,
                                        HamJet::Types::HJTypes::Frequency pwmFrequency,
                                        HamJet::Types::HJTypes::Frequency minimumFrequency,
                                        HamJet::Types::HJTypes::Frequency maximumFrequency,
                                        HamJet::Types::HJTypes::Voltage frequencyVoltage );

        /// Make a new Throttle Actuator using runtime data:
        /// The selected Type, with the given configuration.
        /// Returns nullptr on failure.
        /// Repeated calls with the same type will re-construct each time.
        ///
        ThrottleActuator* Make( HamJet::Types::HJTypes::ThrottleType type,
                                HamJet::Types::HJTypes::Voltage minimumVoltage,
                                HamJet::Types::HJTypes::Voltage maximumVoltage,
                                HamJet::Types::HJTypes::CurrentUltraLow minimumCurrent,
                                HamJet::Types::HJTypes::CurrentUltraLow maximumCurrent,
                                HamJet::Types::HJTypes::PercentageUnipolar minimumDutyCycle,
                                HamJet::Types::HJTypes::PercentageUnipolar maximumDutyCycle,
                                HamJet::Types::HJTypes::Frequency minimumFrequency,
                                HamJet::Types::HJTypes::Frequency maximumFrequency,
                                HamJet::Types::HJTypes::ResistanceVeryLow shuntResistance );

    private:
        /// Call the destructor on the active throttle, if possible.
        ///
        void Clear();

        const ThrottleOutputHardware _OutputHardware;
        const ThrottleMonitorHardware _ThrottleMonitorHardware;

        ThrottleActuator* _pactiveThrottle;

        static constexpr uint32_t _StorageSize = HamJet::Data::Utilities::MaximumSizeOf<ThrottleActuatorVoltage,
                                                                                        ThrottleActuatorCurrent,
                                                                                        ThrottleActuatorPulse>();
        uint8_t _storage[_StorageSize];
    };

}
