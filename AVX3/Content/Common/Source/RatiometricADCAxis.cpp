/// An extension of ADCAxis for Ratiometric sensor readings
///

// Includes
#include "RatiometricADCAxis.h"
#include "HamRTime/Utilities/MeanFilter.h"
#include "HJDataUtilities/Convert.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

using namespace AVX3;

namespace AVX3
{
    // Constructors
    // BurstSampleCount is not used - The RatioMetricSensor has a fixed sample count
    RatiometricADCAxis::RatiometricADCAxis( const HamJet::Drivers::HWMap::ADCChannel adcChannel,
                                            const HamJet::Drivers::HWMap::ADCChannel referenceChannel,
                                            const HamJet::Types::HJTypes::AngleDegrees rangeLow,
                                            const HamJet::Types::HJTypes::AngleDegrees rangeHigh,
                                            const AxisCalibration& calibration,
                                            const HamJet::Types::HJTypes::FieldValue movedLimit,
                                            const uint16_t filterSampleCount,
                                            const HamJet::Types::HJTypes::FieldValue referenceNominal ) :
        ADCAxis( adcChannel, rangeLow, rangeHigh, calibration, movedLimit, filterSampleCount, 1 ),
        _ReferenceNominal( referenceNominal ),
        _ratiometricSensor( adcChannel, referenceChannel )
    { }

    RatiometricADCAxis::RatiometricADCAxis( const HamJet::Drivers::HWMap::ADCChannel adcChannel,
                                            const HamJet::Drivers::HWMap::ADCChannel referenceChannel,
                                            const SignalBipolar warningThreshold,
                                            const SignalBipolar faultThreshold,
                                            const AxisCalibration& calibration,
                                            const HamJet::Types::HJTypes::FieldValue movedLimit,
                                            const uint16_t filterSampleCount,
                                            const HamJet::Types::HJTypes::FieldValue referenceNominal ) :
        ADCAxis( adcChannel, warningThreshold, faultThreshold, calibration, movedLimit, filterSampleCount, 1 ),
        _ReferenceNominal( referenceNominal ),
        _ratiometricSensor( adcChannel, referenceChannel )
    { }

    RatiometricADCAxis::RatiometricADCAxis() :
        _ratiometricSensor( ( HWMap::ADCChannel )HWMap::ChannelNone, ( HWMap::ADCChannel )HWMap::ChannelNone )
    { }


    // Overrides ADCAxis::Read to fetch the ratiometric sensor's value
    void RatiometricADCAxis::Read()
    {
        _ratiometricSensor.Update();
        Ratio value = _ratiometricSensor.Value();

        // Ratiometric Sensor ALWAYS returns a valid Ratio unless it has been somehow invalidated...
        Field = HamJet::Types::IsInRange( value ) ? ( ( value * _ReferenceNominal ) / Ratio::Scale ) : FieldValue::Error;
    }
}
