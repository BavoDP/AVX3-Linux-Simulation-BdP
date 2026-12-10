/// Class for reading a "Ratiometric" sensor.
/// Originally imported from bA2 RatiometricSensor, but bears little resemblance to that now
///
/// NOTE that we assume that the Reference V may need to be scaled to the Sensor V - not the other way around.
///

#pragma once

// Includes
#include <stdint.h>
#include "Sensor.h"

#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"


// Defines

// Types

namespace AVX3
{
    // PENDING - The bA2 Ratiometric sensor also supported measuring a resistance based
    // on the ratio of two ADCs, by using an ADC to measure VRef rather than assuming
    // a constant value. Voltage and Current could also be measured in that way.
    // If this is needed, this class could be made templated and inheritic a la Absolute Sensor
    //
    // 'ValueInversion' defaults to 'Off' - it is publicly available and can be changed after construction if required.
    // Default was chosen to allow existing code to function without modification.
    class RatiometricSensor : public Sensor<HamJet::Types::HJTypes::Ratio>
    {
    public:
        /// Create a new Ratiometric Sensor.
        /// Starts with RatioNotFitted, switches to RatioError on expiry.
        /// Resistor-divider values are uint16_t so they can be ANY Resistance range.
        /// NOTE that we assume that the Reference V may need to be scaled to the Sensor V - not the other way around.
        RatiometricSensor( HamJet::Drivers::HWMap::ADCChannel sensorChannel, HamJet::Drivers::HWMap::ADCChannel referenceChannel,
                           HamJet::Drivers::HWMap::OutputPin power12VSelect = (HamJet::Drivers::HWMap::OutputPin)HamJet::Drivers::HWMap::ChannelNone,
                           uint16_t sensorRHigh = 0, uint16_t sensorRLow = 1, uint16_t referenceRHigh = 0, uint16_t referenceRLow = 1 );

        /// Re-configure the Ratiometric Sensor after construction.
        /// Resistor-divider values are uint16_t so they can be ANY Resistance range.
        /// NOTE that we assume that the Reference V may need to be scaled to the Sensor V - not the other way around.
        void Configure( uint16_t sensorRHigh, uint16_t sensorRLow, uint16_t referenceRHigh, uint16_t referenceRLow );

        /// Set power 12v select
        ///
        void SelectPower12V( bool select12V );

        // PENDING - Is this needed?
        bool ReferenceInvalid() { return _referenceInvalid; };

        /// @see Sensor::Update
        ///
        void Update() override;

        /// Set to On if it is required to invert the sensor value
        HamJet::Types::HJTypes::Discrete ValueInversion;

    private:
        HamJet::Drivers::HWMap::ADCChannel _sensorChannel;
        HamJet::Drivers::HWMap::ADCChannel _referenceChannel;
        HamJet::Drivers::HWMap::OutputPin _power12VSelect;

        uint16_t _sensorField;
        uint16_t _referenceField;

        uint16_t _referenceMultiplier;
        uint16_t _referenceDivisor;

        bool _referenceInvalid;

        /// Update the raw ADC values for the sensor
        /// Returns false if no reading was obtained
        ///
        bool UpdateFields();

        static bool CalculateReferenceScalars( uint16_t& referenceMultiplier, uint16_t& referenceDivisor,
                                               uint16_t sensorRHigh, uint16_t sensorRLow, uint16_t referenceRHigh, uint16_t referenceRLow );

        /// Number of samples to read before filtering
        static const uint_fast8_t _NumSamples = 8;
    };

}
// namespace AVX3


// Global data

// Macros

// Functions
