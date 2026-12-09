/// A Builder for Autopilot Transducers (Sensors and  Actuators).
/// According to the Wikipedia page for "Transducer":
///     Transducers can be categorized by which direction information passes through them :
///      - A *sensor* is a transducer that receives and responds to a signal or stimulus from
///         a physical system. It produces a signal [...]
///      - An *actuator* is a device that is responsible for moving or controlling a mechanism
///         or system. It is controlled by a signal [...]
///
/// Can only provide ONE Actuator Type and ONE Sensor Type at a time.
///
/// @file   AutopilotTransducerBuilder.h
/// @date   05/03/2019
///

#pragma once

// Includes
#include "AutopilotFeedbackActuatorVoltage.h"
#include "AutopilotFeedbackActuatorFrequency.h"
#include "AutopilotFeedbackActuatorPWM.h"
#include "AutopilotFeedbackActuatorCurrent.h"
#include "AutopilotInputSensorAnalog.h"
#include "AutopilotInputSensorBangBang.h"
#include "HJDataUtilities/DataHelpers.h"


// Defines & Macros

// Types

namespace AVX3
{
    class AutopilotTransducerBuilder
    {
    public:
        /// Create a Builder. Each Builder can make ONE Actuator Type and ONE Sensor Type at
        /// a time.
        /// Constructed with all the static data. Copies the values given.
        ///
        AutopilotTransducerBuilder( AutopilotFeedbackOutputHardware outputHardware,
                                    HamJet::Drivers::HWMap::ADCChannel outputMonitor,
                                    AutopilotInputSensorHardware inputHardware );

        /// This probably shouldn't happen but if it does, clean up the active Transducers.
        ///
        ~AutopilotTransducerBuilder();

        /// Test in advance whether the Feedback Configuration is supported.
        /// Unsupported configurations may still be safely attempted,
        /// this is for the purposes of reporting a fault with the Node Record.
        ///
        bool ParametersAreSupported( HamJet::Types::HJTypes::AutopilotFeedbackType type,
                                     const AutopilotFeedbackActuator::VoltageRange& voltageRange,
                                     const AutopilotFeedbackActuator::FrequencyRange& frequencyRange,
                                     const AutopilotFeedbackActuator::PWMRange& pwmRange,
                                     const AutopilotFeedbackActuator::CurrentRange& currentRange );

        /// Test in advance whether the Input Configuration is supported.
        /// Unsupported configurations may still be safely attempted,
        /// this is for the purposes of reporting a fault with the Node Record.
        ///
        bool ParametersAreSupported( HamJet::Types::HJTypes::AutopilotInputType type,
                                     HamJet::Types::HJTypes::TimeIntervalShort inputSlewRate,
                                     HamJet::Types::HJTypes::VoltageBipolar portVoltage,
                                     HamJet::Types::HJTypes::VoltageBipolar midVoltage,
                                     HamJet::Types::HJTypes::VoltageBipolar stbdVoltage );

        /// Make a new Autopilot Feedback Actuator using runtime data for the selected Type
        /// with the given configuration.
        /// Returns nullptr on failure.
        /// Repeated calls with the same type will re-construct each time.
        ///
        AutopilotFeedbackActuator* Make( HamJet::Types::HJTypes::AutopilotFeedbackType type,
                                         const AutopilotFeedbackActuator::VoltageRange& voltageRange,
                                         const AutopilotFeedbackActuator::FrequencyRange& frequencyRange,
                                         const AutopilotFeedbackActuator::PWMRange& pwmRange,
                                         const AutopilotFeedbackActuator::CurrentRange& currentRange );

        /// Make a new Autopilot Input Sensor using runtime data for the selected Type
        /// with the given configuration.
        /// Returns nullptr on failure.
        /// Repeated calls with the same type will re-construct each time.
        ///
        AutopilotInputSensor* Make( HamJet::Types::HJTypes::AutopilotInputType type,
                                    HamJet::Types::HJTypes::TimeIntervalShort inputSlewRate,
                                    HamJet::Types::HJTypes::TimeInterval updateTime,
                                    HamJet::Types::HJTypes::VoltageBipolar portVoltage,
                                    HamJet::Types::HJTypes::VoltageBipolar midVoltage,
                                    HamJet::Types::HJTypes::VoltageBipolar stbdVoltage );

        AutopilotFeedbackActuator* ActiveActuator() { return _pactiveActuator; }

        AutopilotInputSensor* ActiveSensor() { return _pactiveSensor; }

        /// Call the destructor on any active Transducers, if possible.
        ///
        void Clear();

    private:
        void ClearActuator();
        void ClearSensor();

        const AutopilotFeedbackOutputHardware _OutputHardware;
        const HamJet::Drivers::HWMap::ADCChannel _OutputMonitor;
        const AutopilotInputSensorHardware _InputHardware;

        AutopilotFeedbackActuator* _pactiveActuator;
        AutopilotInputSensor* _pactiveSensor;

        static constexpr uint32_t _ActuatorStorageSize = HamJet::Data::Utilities::MaximumSizeOf<AutopilotFeedbackActuatorVoltage,
                                                                                                AutopilotFeedbackActuatorFrequency,
                                                                                                AutopilotFeedbackActuatorPWM>();
        uint8_t _actuatorStorage[_ActuatorStorageSize];

        static constexpr uint32_t _SensorStorageSize = HamJet::Data::Utilities::MaximumSizeOf<AutopilotInputSensorBangBang,
                                                                                              AutopilotInputSensorAnalog>();
        uint8_t _sensorStorage[_SensorStorageSize];
    };

}
// namespace AVX3


// Global data

// Functions
