/// Generic sensor base class
///

#pragma once

// Includes
#include <stdint.h>

#include "HJTypes/Types.h"

// Defines

// Types

namespace AVX3
{
    class SensorBase
    {
    public:
        /// The Maximum value for any of the resistor divider configurations.
        /// There is no real mathematical reason for this - and you can use any
        /// scale you like really - but this lines up with all of the AVX3 Types
        /// 'Resistance' Maximum values; and so it will detect passing in
        /// ResistanceHigh::Error, ResistanceVeryHigh::NotFitted, etc.
        ///
        static const uint32_t ResistorMax = 65500u;

        static_assert(HamJet::Types::HJTypes::ResistanceHigh::Maximum <= AVX3::SensorBase::ResistorMax, "Need to check the Sensor::ResistorMax assumption!");
        static_assert(HamJet::Types::HJTypes::ResistanceVeryLow::Maximum <= AVX3::SensorBase::ResistorMax, "Need to check the Sensor::ResistorMax assumption!");
        static_assert(HamJet::Types::HJTypes::ResistanceSuperLow::Maximum <= AVX3::SensorBase::ResistorMax, "Need to check the Sensor::ResistorMax assumption!");

        /// Current state of the sensor
        ///
        /// Discrete::On - No fault detected
        /// Discrete::Off - Sensor unplugged
        /// Discrete::Error - Other error
        /// Discrete::NotFitted - Not initialised
        ///
        virtual HamJet::Types::HJTypes::Discrete SensorState() const { return HamJet::Types::HJTypes::Discrete::NotFitted; };

        /// Update the current value of the sensor
        ///
        virtual void Update() = 0;
    };

    template< typename ValueT >
    class Sensor : public SensorBase
    {
    public:

        /// Create a new Sensor that initially has an invalid Hardware set-up
        ///
        Sensor()
            : _value( ErrorValue() ), _hardwareInvalid( true ) {}


        /// Return the current value of the sensor, or ErrorValue if
        /// the hardware set-up is invalid
        ///
        ValueT Value() const { return _hardwareInvalid ? ErrorValue() : _value; };

        /// Error Value
        /// Indicates that the sensor reading is invalid, or the hardware
        /// set-up is invalid
        ///
        ValueT ErrorValue() const { return ValueT::Error; };

    protected:

        /// Invalidate the sensor reading
        ///
        void Invalidate() { _value = ErrorValue(); };

        ValueT _value;
        bool _hardwareInvalid;
    };

}
