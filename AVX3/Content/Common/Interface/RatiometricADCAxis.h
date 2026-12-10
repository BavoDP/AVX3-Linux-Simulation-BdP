/// An extension of ADCAxis for Ratiometric sensor readings
///

#pragma once

// Includes
#include "ADCAxis.h"
#include "RatiometricSensor.h"


// Types
namespace AVX3
{
class RatiometricADCAxis : public ADCAxis
{
public:

    RatiometricADCAxis( const HamJet::Drivers::HWMap::ADCChannel adcChannel,
                        const HamJet::Drivers::HWMap::ADCChannel referenceChannel,
                        const HamJet::Types::HJTypes::AngleDegrees rangeLow,
                        const HamJet::Types::HJTypes::AngleDegrees rangeHigh,
                        const AxisCalibration& calibration,
                        const HamJet::Types::HJTypes::FieldValue movedLimit,
                        const uint16_t filterSampleCount,
                        const HamJet::Types::HJTypes::FieldValue referenceNominal );

    RatiometricADCAxis( const HamJet::Drivers::HWMap::ADCChannel adcChannel,
                        const HamJet::Drivers::HWMap::ADCChannel referenceChannel,
                        const HamJet::Types::HJTypes::SignalBipolar warningThreshold,
                        const HamJet::Types::HJTypes::SignalBipolar faultThreshold,
                        const AxisCalibration& calibration,
                        const HamJet::Types::HJTypes::FieldValue movedLimit,
                        const uint16_t filterSampleCount,
                        const HamJet::Types::HJTypes::FieldValue referenceNominal );

    // Default constructor for allowing adding to array
    // Only to be used for creating dummy axes for allocating arrays
    // WILL NOT construct a functional Axis
    RatiometricADCAxis();

    // Overrides ADCAxis::Read to fetch the ratiometric sensor's value
    void Read() override;

private:
    const HamJet::Types::HJTypes::FieldValue _ReferenceNominal;
    RatiometricSensor _ratiometricSensor;
};

}