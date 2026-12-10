/// An implementation of an ADC axis provided by measurement from one ADC channel
///

#pragma once

// Includes
#include "Axis.h"
#include "HJTypes/Types.h"
#include "HamRTime/Utilities/MovingAverageFilter.h"
#include "HJHAL/HAL.h"
#include "HJDataUtilities/Convert.h"


// Defines
class TestADCAxis;


// Types
namespace AVX3
{
class ADCAxis : public Axis
{
public:

    friend class ::TestADCAxis;

    /// Construct an ADC axis
    /// 'Warning' and OOR Thresholds are the standard angular values from the SID will apply (5 deg and 10 deg respectively)
    ///
    ADCAxis( HamJet::Drivers::HWMap::ADCChannel adcChannel,
             HamJet::Types::HJTypes::AngleDegrees rangeLow,
             HamJet::Types::HJTypes::AngleDegrees rangeHigh,
             const AxisCalibration& calibration,
             HamJet::Types::HJTypes::FieldValue movedLimit,
             uint16_t filterSampleCount,
             uint16_t burstSampleCount );

    /// Construct an ADC axis
    /// 'Warning' and OOR Thresholds are as specifically specified
    ///
    ADCAxis( HamJet::Drivers::HWMap::ADCChannel adcChannel,
             HamJet::Types::HJTypes::SignalBipolar warningThreshold,
             HamJet::Types::HJTypes::SignalBipolar faultThreshold,
             const AxisCalibration& calibration,
             HamJet::Types::HJTypes::FieldValue movedLimit,
             uint16_t filterSampleCount,
             uint16_t burstSampleCount );

    /// Default constructor
    /// Only to be used for creating dummy axes for allocating arrays
    /// before initialisation. Axis constructed with this constructor will only
    /// ever return SignalBipolar::Error
    ///
    ADCAxis();

    /// @see Axis::Read
    ///
    virtual void Read() override;

    /// @see Axis::Update
    ///
    virtual void Update() override;

    /// @see Axis::AcknowledgeChanged
    ///
    virtual void AcknowledgeChanged() override;

protected:

    // Signal value at the end-stop (102% according to SID)
    static constexpr auto _SignalAtEndstop = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 102 );

    // Angle between end-stop and warning threshold (5 degrees according to SID)
    // This angle is used to calculate the threshold unless a specific Signal value is specified at construction
    static constexpr auto _EndstopToWarningThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::AngleDegrees>( 5 );

    // Angle between end-stop and fault threshold (10 degrees according to SID)
    // This angle is used to calculate the threshold unless a specific Signal value is specified at construction
    static constexpr auto _EndstopToFaultThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::AngleDegrees>( 10 );

    /// Struct for storing thresholds
    struct FieldThreshold
    {
        HamJet::Types::HJTypes::FieldValue High;
        HamJet::Types::HJTypes::FieldValue Low;
    };


    /// Initialise the Axis calibration.
    /// This basically involves calculating a bunch of intermediate variables
    /// so we only do it ONCE and not on every read of an Axis.
    ///
    void InitCalibration( const AxisCalibration& rawCalibration );

    /// Calculate the field values at which to trigger warnings and faults and the field values which correspond to SignalBipolar::Minimum/Maximum.
    /// This basically involves calculating a bunch of intermediate variables so we only do it ONCE and not on every read of an Axis.
    void InitThresholds( HamJet::Types::HJTypes::AngleDegrees rangeLow, HamJet::Types::HJTypes::AngleDegrees rangeHigh );
    void InitThresholds( HamJet::Types::HJTypes::SignalBipolar warningThreshold, HamJet::Types::HJTypes::SignalBipolar faultThreshold );

    /// Convert a normalised field value to a signal
    ///
    HamJet::Types::HJTypes::SignalBipolar NormalisedFieldToSignal( HamJet::Types::HJTypes::FieldValue field );

    /// Convert a signal value to a normalised field value
    ///
    HamJet::Types::HJTypes::FieldValue SignalToNormalisedField( HamJet::Types::HJTypes::SignalBipolar signal );

    /// Convert an angle to a field delta.
    /// Note that this does not give an absolute field value, but a change in field value
    /// corresponding to the given angular change.
    ///
    HamJet::Types::HJTypes::FieldValue AngleToDeltaField( HamJet::Types::HJTypes::AngleDegrees angle );

    HamJet::Drivers::HWMap::ADCChannel _adc;

    /// The full scale of the MLX ADC
    HamJet::Types::HJTypes::FieldValue _fieldRange;

    /// Field values beyond which a warning is triggered
    FieldThreshold _warningThreshold;

    /// Field values beyond which a fault is triggered
    FieldThreshold _faultThreshold;

    /// Field values corresponding to SignalBipolar::Minimum/Maximum
    FieldThreshold _maxSignalThreshold;

    /// Offset for normalising field value
    HamJet::Types::HJTypes::FieldValue _offset;

    /// Minimum amount the integrated field value must change to count as
    /// moved.
    const HamJet::Types::HJTypes::FieldValue _MovedLimit;

    /// Is the calibration inverted?
    bool _isInverted;
    /// Are the OOR and Warning Thresholds in-range?
    bool _thresholdsAreInRange;

    /// The current normalised field value
    HamJet::Types::HJTypes::FieldValue _fieldNormalised;
    /// The normalised field value when we last changed
    HamJet::Types::HJTypes::FieldValue _lastFieldNormalised;
    /// The previously computed value when we last changed
    HamJet::Types::HJTypes::SignalBipolar _lastValue;
    /// The integrated field error for detecting movement
    /// Not a FieldType as the error can be negative so need a signed type
    int32_t _ti;

    AxisCalibration _normalisedCalibration;

    HamJet::RTE::Utilities::MovingAverageFilter _axisFilter;

    // The number of samples to take during an ADC burst read
    const uint16_t _BurstSampleCount;

    // Maximum size of buffer for burst reading
    static const uint_fast16_t _MaxBurstSamples = 16;

};

}
// namespace AVX3
