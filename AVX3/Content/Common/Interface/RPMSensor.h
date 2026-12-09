///  RPM Sensor
///
/// We have abandoned attempts to determine shaft direction measurement as
/// the determination was unreliable at times, and some future jets will not
/// provide support for directional determination
///

#pragma once

// Includes
#include <stdint.h>
#include "Sensor.h"
#include "HJHAL/HAL.h"

#include "HJTypes/Types.h"

// Defines

// Types
// Necessary evil - forward declaration of the Unit Test class
class TestRPMSensor;

namespace AVX3
{
    class PulseSequenceBasedRPMSensor : public Sensor<HamJet::Types::HJTypes::RPM>
    {
    public:
        /// Create a new RPM Sensor.
        /// Starts with RPM::Error and stays there until Update() is called with a valid set-up
        PulseSequenceBasedRPMSensor();

        /// @see Sensor::Update
        void Update() override;
        // No need to override Sensor::Value() - it's perfect as it is!
        // No need to override Sensor::Invalidate() - it's perfect as it is!

        void Assign( HamJet::Drivers::HWMap::CaptureChannel sensorChannel );
        void Configure( uint_fast8_t intervalsPerRevolution );

    private:
        void Calculate(uint16_t* pintervals, uint16_t& rpm);

        HamJet::Drivers::HWMap::CaptureChannel _sensorChannel;

        uint8_t _intervalsPerRevolution;

        static const uint_fast8_t _MaximumIntervalsPerRevolution = 15;

        // Number of Updates without new pulse times before RPM is reported as zero
        static const uint_fast8_t _StoppedThreshold = 3;
    };

    class FrequencyBasedRPMSensor : public Sensor<HamJet::Types::HJTypes::RPM>
    {
    public:
        /// Create a new RPM Sensor.
        /// Starts with RPM::Error and stays there until Update() is called with a valid set-up
        FrequencyBasedRPMSensor();

        /// @see Sensor::Update
        void Update() override;

        // No need to override Sensor::Value() - it's perfect as it is!
        // No need to override Sensor::Invalidate() - it's perfect as it is!

        void Assign( HamJet::Drivers::HWMap::PulseInChannel sensorChannel );

        void Configure( HamJet::Types::HJTypes::Gain frequencyToRPMGain,
                        HamJet::Types::HJTypes::RPMBipolar rpmAtZeroHz );

    private:
        HamJet::Drivers::HWMap::PulseInChannel _sensorChannel;
        HamJet::Types::HJTypes::Gain _frequencyToRPMGain;
        HamJet::Types::HJTypes::RPMBipolar _rpmOffset;
    };
}
// namespace AVX3


// Global data

// Macros

// Functions
