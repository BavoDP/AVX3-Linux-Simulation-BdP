/// A Builder for Absolute Sensors.
/// Can only provide one Absolute Sensor Type at a time.
///
///

#pragma once

// Includes
#include "AbsoluteSensor.h"
#include "HJDataUtilities/DataHelpers.h"


// Defines & Macros

// Types

namespace AVX3
{
    struct AbsoluteSensorMaterial
    {
    public:
        HamJet::Drivers::HWMap::ADCChannel ADCChannel = ( HamJet::Drivers::HWMap::ADCChannel )HamJet::Drivers::HWMap::ChannelNone;
        HamJet::Types::HJTypes::Voltage ReferenceVoltage = HamJet::Types::HJTypes::Voltage::NotFitted;
        HamJet::Types::HJTypes::Voltage UnpluggedVoltageThresholdLow = HamJet::Types::HJTypes::Voltage::NotFitted;
        HamJet::Types::HJTypes::Voltage UnpluggedVoltageThresholdHigh = HamJet::Types::HJTypes::Voltage::NotFitted;
        uint32_t SensorResistorHigh = 0;
        uint32_t SensorResistorLow = 65500;
        HamJet::Types::HJTypes::Gain InputGain = HamJet::Types::HJTypes::Gain::NotFitted;
        HamJet::Types::HJTypes::Voltage OnThreshold = HamJet::Types::HJTypes::Voltage::NotFitted;
        HamJet::Types::HJTypes::Voltage OffThreshold = HamJet::Types::HJTypes::Voltage::NotFitted;
        HamJet::Types::HJTypes::ResistanceVeryLow SensorResistorShunt = HamJet::Types::HJTypes::ResistanceVeryLow::NotFitted;
        HamJet::Types::HJTypes::Gain VoltageToResistanceCoeffM = HamJet::Types::HJTypes::Gain::NotFitted;
        HamJet::Types::HJTypes::ResistanceVeryLow VoltageToResistanceCoeffC = HamJet::Types::HJTypes::ResistanceVeryLow::NotFitted;
        HamJet::Types::HJTypes::Discrete VoltageToResistanceCoeffCIsPositive = HamJet::Types::HJTypes::Discrete::NotFitted;
    };

    class AbsoluteSensorBuilder
    {
    public:
        /// Create a Builder. Each Builder can make one Absolute Sensor at a time.
        /// Constructed with all the static data.
        /// Copies the values given.
        ///
        AbsoluteSensorBuilder();

        /// This probably shouldn't happen but if it does, clean up the active Absolute Sensor.
        ///
        ~AbsoluteSensorBuilder();

        IAbsoluteSensor* GetAbsoluteSensor()
        {
            return _pactiveAbsoluteSensor;
        }

        /// Make a new Absolute Sensor using runtime data:
        /// The selected Type, with the given configuration.
        /// Returns nullptr on failure.
        /// Repeated calls with the same type will re-construct each time.
        ///
        IAbsoluteSensor* Make( HamJet::Types::HJTypes::SignalType type,
                               AbsoluteSensorMaterial material );

    private:
        /// Call the destructor on the active throttle, if possible.
        ///
        void Clear();

        IAbsoluteSensor* _pactiveAbsoluteSensor;

        static constexpr uint32_t _StorageSize = HamJet::Data::Utilities::MaximumSizeOf<AbsoluteSensorVoltage,
                                                                                        AbsoluteSensorDiscrete,
                                                                                        AbsoluteSensorCurrent,
                                                                                        AbsoluteSensorResistance>();
        uint8_t _storage[_StorageSize];
    };

}
