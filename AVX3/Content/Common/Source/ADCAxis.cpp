/// An implementation of an ADC axis provided by measurement from one ADC channel
///

#include "ADCAxis.h"
#include "HJHAL/ADCDriver.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJHAL/ADCDriver.h"
#include "HJTypes/Types.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Utilities;

// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr SignalBipolar ADCAxis::_SignalAtEndstop;
constexpr AngleDegrees ADCAxis::_EndstopToWarningThreshold;
constexpr AngleDegrees ADCAxis::_EndstopToFaultThreshold;


ADCAxis::ADCAxis() :
    _adc( (HWMap::ADCChannel)HWMap::ChannelNone ),
    _MovedLimit( 10 ),
    _axisFilter( 2 ),
    _BurstSampleCount( 1 )
{
    Value = SignalBipolar::Error;
    Field = FieldValue::Error;
}

ADCAxis::ADCAxis( HWMap::ADCChannel adcChannel, AngleDegrees rangeLow, AngleDegrees rangeHigh,
                  const AxisCalibration& calibration, FieldValue movedLimit,
                  uint16_t filterSampleCount, uint16_t burstSampleCount ) :
    _adc( adcChannel ),
    _MovedLimit( movedLimit ),
    _thresholdsAreInRange( false ),
    _normalisedCalibration(),
    _axisFilter( filterSampleCount ),
    _BurstSampleCount( burstSampleCount )
{
    Value = SignalBipolar::OutOfRange;
    Field = FieldValue::OutOfRange;

    _DEBUG_ASSERT_( _adc != HWMap::ChannelNone );
    _DEBUG_ASSERT_( _BurstSampleCount <= _MaxBurstSamples );

    if ( _adc != HWMap::ChannelNone )
    {
        _fieldRange = ADCDriver::BaseFSD;

        InitCalibration( calibration );
        InitThresholds( rangeLow, rangeHigh );
    }
}

ADCAxis::ADCAxis( HWMap::ADCChannel adcChannel, SignalBipolar warningThreshold, SignalBipolar faultThreshold,
                  const AxisCalibration& calibration, FieldValue movedLimit,
                  uint16_t filterSampleCount, uint16_t burstSampleCount ) :
    _adc( adcChannel ),
    _MovedLimit( movedLimit ),
    _thresholdsAreInRange( false ),
    _normalisedCalibration(),
    _axisFilter( filterSampleCount ),
    _BurstSampleCount( burstSampleCount )
{
    Value = SignalBipolar::OutOfRange;
    Field = FieldValue::OutOfRange;

    _DEBUG_ASSERT_( _adc != HWMap::ChannelNone );
    _DEBUG_ASSERT_( _BurstSampleCount <= _MaxBurstSamples );

    if ( _adc != HWMap::ChannelNone )
    {
        _fieldRange = ADCDriver::BaseFSD;

        InitCalibration( calibration );
        InitThresholds( warningThreshold, faultThreshold );
    }
}


void ADCAxis::Read()
{
    if ( _adc != HWMap::ChannelNone )
    {
        if ( (_BurstSampleCount > 1) && (_BurstSampleCount <= _MaxBurstSamples) )
        {
            int32_t fieldVals[_MaxBurstSamples];
            // Burst read then average
            if ( !HAL::ReadADCBurst( _adc, fieldVals, _BurstSampleCount ) )
            {
                Field = FieldValue::Error;
            }
            else
            {
                // Sum, average, and set the Field
                int32_t sum = 0;
                for ( uint_fast16_t i = 0; i < _BurstSampleCount; i++ )
                {
                    sum += fieldVals[i];
                }
                Field = sum / _BurstSampleCount;
            }
        }
        else if ( _BurstSampleCount == 1 )
        {
            int32_t fieldVal;
            if ( !HAL::ReadADC( _adc, fieldVal ) )
            {
                Field = FieldValue::Error;
            }
            else
            {
                Field = fieldVal;
            }
        }
        else
        {
            // Supplied burst read value is less than 1 or bigger than buffer. This is bad.
            Field = FieldValue::Error;
        }
    }
}

void ADCAxis::Update()
{
    // Record the last result here before updating
    _lastValue = Value;

    bool fault = true;
    bool oor = true;
    bool overlimit = true;

    if ( _adc == HWMap::ChannelNone )
    {
        // PENDING: NE: Should this be SignalBipolar::NotFitted ?
        Value = SignalBipolar::Error;
    }
    else if ( (_normalisedCalibration.Status() != Discrete::On) || !_thresholdsAreInRange )
    {
        // We MUST have a valid Calibration AND Thresholds - this class doesn't currently deal with having NO Calibration ("Not Fitted")
        Value = SignalBipolar::InvalidCalibration;
    }
    else if ( Field > FieldValue::Maximum )
    {
        // ADC reading is totally out of range - error with signal
        Value = SignalBipolar::Error;
    }
    else
    {
        // Read a valid value and have a valid calibration - so no fault
        fault = false;

        // Normalize the scaled field value
        _fieldNormalised = (Field + _offset) % _fieldRange;
        // Adjust for inversion
        if ( _isInverted )
        {
            _fieldNormalised = (uint16_t)( (int32_t)_normalisedCalibration.FieldHigh + _normalisedCalibration.FieldLow - _fieldNormalised );
        }
        else
        {
            // Not inverted so keep as-is
        }

        // Check if beyond fault threshold on low side
        if ( _fieldNormalised < _faultThreshold.Low )
        {
            Value = SignalBipolar::OutOfRangeLow;
        }
        // Check if beyond fault threshold on high side
        else if ( _fieldNormalised > _faultThreshold.High )
        {
            Value = SignalBipolar::OutOfRangeHigh;
        }
        else
        {
            // Not out of range
            oor = false;

            if ( ( _fieldNormalised < _warningThreshold.Low ) || ( _fieldNormalised > _warningThreshold.High ) )
            {
                // We are over limit, throw an over limit fault but continue sending
                // the attempted read
            }
            else
            {
                // Not over limit
                overlimit = false;
            }

            // Add to axis filter
            _axisFilter.Add( _fieldNormalised );
            // Get signal value from filtered average
            Value = NormalisedFieldToSignal( _axisFilter.Value() );
        }
    }

    // Update flag and out-of-range / limit flags
    Fault = fault;
    OOR = oor;
    OverLimit = overlimit;

    // Keep a track of how much the signal has changed.
    if ( !IsInRange( _lastValue ) )
    {
        // if _`lastValue` isn't "In-Range" (i.e. in the range of valid Signal Values) then the last value was an error.
        // if Field is a new error this is a change we should send
        // if Field is an actual value this is a change we should send
        if ( Value != _lastValue )
        {
            Changed = true;
        }
    }
    else
    {
        // `_lastValue` was an actual numerical value
        int32_t change = (int32_t)Value - _lastValue;

        if ( (uint32_t)Abs( change ) > _MovedLimit )
        {
            Changed = true;
        }
        else
        {
            // Accumulate the error
            _ti = _ti + (int16_t)change;

            if ( (uint32_t)Abs( _ti ) > _MovedLimit )
            {
                Changed = true;
            }
        }
    }
}

void ADCAxis::AcknowledgeChanged()
{
    Axis::AcknowledgeChanged();
    _ti = 0;
    _lastValue = Value;
}

void ADCAxis::InitCalibration( const AxisCalibration& rawCalibration )
{
    // Note that this is kept in a separate function that can be re-called if
    // the calibration is changed under testing (i.e. by Diagnostics)
    // Note also that we always re-check the calibration for validity.
    // Again, this is so we can still play with the calibration under testing (i.e. by Diagnostics).

    _DEBUG_ASSERT_INFO_( rawCalibration.IsThreePoint(), "ADCAxis::InitCalibration() requires 3-Point Calibration!!!" );
    // If Calibration is bung in some way, bang out now
    // If we haven't been given a 3-Point Calibration this will leave the normalised Calibration as 'Not Fitted' - or if we're
    // in a Test, whatever it was before (but at least we'll get the Trace message from the Debug Assert)...
    if ( ( rawCalibration.Status() != Discrete::On ) || !rawCalibration.IsThreePoint() )
    {
        return;
    }

    // Handle sensors where the direction is inverted (as raw increases, calibrated decreases).
    // handling negative ranges is harder than inverting due to the out of range margins.
    // if the order of raw values is low->mid->high->... then its not inverted,
    // if the order of raw values is high->mid->low->... then it is inverted.
    uint16_t min = Min( rawCalibration.FieldLow, rawCalibration.FieldMid, rawCalibration.FieldHigh );
    uint16_t max = Max( rawCalibration.FieldLow, rawCalibration.FieldMid, rawCalibration.FieldHigh );

    _isInverted = ( ( min == rawCalibration.FieldHigh && max == rawCalibration.FieldLow ) ||
                    ( min == rawCalibration.FieldMid && max == rawCalibration.FieldHigh ) ||
                    ( min == rawCalibration.FieldLow && max == rawCalibration.FieldMid ) );

    // Calculate the offset
    FieldValue wrappedOffset = _fieldRange - ( (rawCalibration.FieldHigh + rawCalibration.FieldLow) / 2 );
    FieldValue unwrappedOffset = _fieldRange - ( ( (rawCalibration.FieldHigh + rawCalibration.FieldLow + _fieldRange) / 2 ) % _fieldRange );

    if ( ( _isInverted && (rawCalibration.FieldLow < rawCalibration.FieldHigh) ) ||
         ( !_isInverted && (rawCalibration.FieldHigh < rawCalibration.FieldLow) ) )
    {
        _offset = wrappedOffset;
    }
    else
    {
        _offset = unwrappedOffset;
    }

    // Normalise the calibration points
    // The MLX sensor converts an angle to a field value, but the orientation can vary
    // and so due to wraparound, can have e.g. high<low for a non-inverted axis.
    // This is annoying the deal with later, so we normalise the field values by applying an offset
    // and calculating the offset so that numerically low < mid < high,
    // and mid is at the centre of the numerical range
    if ( _isInverted )
    {
        _normalisedCalibration.FieldHigh = (rawCalibration.FieldLow + _offset) % _fieldRange;
        _normalisedCalibration.FieldLow = (rawCalibration.FieldHigh + _offset) % _fieldRange;
        _normalisedCalibration.FieldMid = (rawCalibration.FieldMid + _offset) % _fieldRange;
        // Mirror the position of the mid
        _normalisedCalibration.FieldMid = (uint16_t)( (int32_t)_normalisedCalibration.FieldHigh
                                                           + _normalisedCalibration.FieldLow
                                                           - _normalisedCalibration.FieldMid );
    }
    else
    {
        _normalisedCalibration.FieldHigh = (rawCalibration.FieldHigh + _offset) % _fieldRange;
        _normalisedCalibration.FieldLow = (rawCalibration.FieldLow + _offset) % _fieldRange;
        _normalisedCalibration.FieldMid = (rawCalibration.FieldMid + _offset) % _fieldRange;
    }
    _normalisedCalibration.ValueHigh = rawCalibration.ValueHigh;
    _normalisedCalibration.ValueMid = rawCalibration.ValueMid;
    _normalisedCalibration.ValueLow = rawCalibration.ValueLow;

    // Update the Status now that we've changed it
    _normalisedCalibration.DetermineStatus();
}

void ADCAxis::InitThresholds( AngleDegrees rangeLow, AngleDegrees rangeHigh )
{
    // We don't actually need to know the range in the current implementation, but we can use it for validation.
    // The axis range in degrees (from midpoint to End-stop), converted to a field value, should match the field value at 102% - up to rounding errors
    // PENDING:NE This only really works if the sensor response is linear, and the calibration points are accurate.
    // The closure was off by 3 degrees in tests on the rig.
    if ( !IsInRange( rangeLow ) || !IsInRange( rangeHigh ) )
    {
        _thresholdsAreInRange = false;
        return;
    }
    // If Calibration is bung in some way, bang out now
    if ( _normalisedCalibration.Status() != Discrete::On )
    {
        return;
    }

    // Calculate fields at End-stop
    FieldValue fieldEndstopHigh = SignalToNormalisedField( _SignalAtEndstop );
    FieldValue fieldEndstopLow = SignalToNormalisedField( -1 * _SignalAtEndstop );

    // Calculate fields at 'Warning' level
    // Change of field value between the End-stop and the warning threshold
    FieldValue endstopToWarningDeltaField = AngleToDeltaField( _EndstopToWarningThreshold );

    // Check thresholds are within the normalised range
    _DEBUG_ASSERT_( (uint64_t)fieldEndstopHigh + endstopToWarningDeltaField <= FieldValue::Maximum );
    _DEBUG_ASSERT_( (int64_t)fieldEndstopLow - endstopToWarningDeltaField >= FieldValue::Minimum );

    // Field values above/below which a warning should be triggered
    _warningThreshold.High = fieldEndstopHigh + endstopToWarningDeltaField;
    _warningThreshold.Low = fieldEndstopLow - endstopToWarningDeltaField;

    // Calculate fields at 'OOR' (Fault) level
    // Change of field value between the End-stop and the fault threshold
    FieldValue endstopToFaultDeltaField = AngleToDeltaField( _EndstopToFaultThreshold );

    // Check thresholds are within the normalised range
    _DEBUG_ASSERT_( (uint64_t)fieldEndstopHigh + endstopToFaultDeltaField <= FieldValue::Maximum );
    _DEBUG_ASSERT_( (int64_t)fieldEndstopLow - endstopToFaultDeltaField >= FieldValue::Minimum );

    // Field values above/below which a fault should be triggered
    _faultThreshold.High = fieldEndstopHigh + AngleToDeltaField( _EndstopToFaultThreshold );
    _faultThreshold.Low = fieldEndstopLow - AngleToDeltaField( _EndstopToFaultThreshold );

    // Field values which corresponds to SignalBipolar::Minimum/Maximum
    // Note that if the +/-100% value is close enough to the actual range of the ADC, actually achieving +/-120% is mathematically impossible.
    // In this case the thresholds will be truncated to FieldValue::Maximum so won't correspond to exactly +/-120%.
    // So be careful when adding new use cases for these values.
    _maxSignalThreshold.High = SignalToNormalisedField( SignalBipolar::Maximum );
    _maxSignalThreshold.Low = SignalToNormalisedField( SignalBipolar::Minimum );

    _thresholdsAreInRange = true;
}

void ADCAxis::InitThresholds( SignalBipolar warningThreshold, SignalBipolar faultThreshold )
{
    if ( !IsInRange( warningThreshold ) || !IsInRange( faultThreshold ) )
    {
        _thresholdsAreInRange = false;
        return;
    }
    // If Calibration is bung in some way, bang out now
    if ( _normalisedCalibration.Status() != Discrete::On )
    {
        return;
    }

    // Field values above/below which a warning should be triggered
    _warningThreshold.High = SignalToNormalisedField( warningThreshold );
    _warningThreshold.Low = SignalToNormalisedField( -1 * warningThreshold );

    // Field values above/below which a fault should be triggered
    _faultThreshold.High = SignalToNormalisedField( faultThreshold );
    _faultThreshold.Low = SignalToNormalisedField( -1 * faultThreshold );

    // Field values which corresponds to SignalBipolar::Minimum/Maximum
    // Note that if the +/-100% value is close enough to the actual range of the ADC, actually achieving +/-120% is mathematically impossible.
    // In this case the thresholds will be truncated to FieldValue::Maximum so won't correspond to exactly +/-120%.
    // So be careful when adding new use cases for these values.
    _maxSignalThreshold.High = SignalToNormalisedField( SignalBipolar::Maximum );
    _maxSignalThreshold.Low = SignalToNormalisedField( SignalBipolar::Minimum );

    _thresholdsAreInRange = true;
}


/// Convert an angle to a field delta.
/// Note that this does not give an absolute field value, but a change in field value
/// corresponding to the given angular change.
///
FieldValue ADCAxis::AngleToDeltaField( AngleDegrees angle )
{
    return ( (uint32_t)angle * _fieldRange / (AngleDegrees::Scale * 360) );
}

FieldValue ADCAxis::SignalToNormalisedField( SignalBipolar signal )
{
    // If Calibration is bung in some way, bang out now
    if ( _normalisedCalibration.Status() != Discrete::On )
    {
        return FieldValue::Error;
    }

    // Use uint32_t here rather than FieldValue type to avoid wrapping
    int32_t field;
    if ( signal < SignalBipolar::Minimum )
    {
        return SignalToNormalisedField( SignalBipolar::Minimum );
    }
    else if ( signal > SignalBipolar::Maximum )
    {
        return SignalToNormalisedField( SignalBipolar::Maximum );
    }
    else if ( signal >= 0 )
    {
        // Handle signal>=0
        // We have already checked that this won't cause a divide-by-zero
        field = ( (int32_t)signal - _normalisedCalibration.ValueMid )
                * (int32_t)( _normalisedCalibration.FieldHigh - _normalisedCalibration.FieldMid )
                / (int32_t)( _normalisedCalibration.ValueHigh - _normalisedCalibration.ValueMid )
                + _normalisedCalibration.FieldMid;
    }
    else
    {
        // Handle signal<0
        // We have already checked that this won't cause a divide-by-zero
        field = ( (int32_t)signal - _normalisedCalibration.ValueLow )
                * (int32_t)( _normalisedCalibration.FieldMid - _normalisedCalibration.FieldLow )
                / (int32_t)( _normalisedCalibration.ValueMid - _normalisedCalibration.ValueLow )
                + _normalisedCalibration.FieldLow;
    }

    // Make sure the conversion from this number to a FieldValue does not wrap!
    // Rather, limit to the mathematically possible range.
    return Min<int32_t>( Max<int32_t>( field, FieldValue::Minimum ), FieldValue::Maximum );
}

SignalBipolar ADCAxis::NormalisedFieldToSignal( FieldValue field )
{
    // If Calibration is bung in some way, bang out now
    if ( _normalisedCalibration.Status() != Discrete::On )
    {
        return SignalBipolar::Error;
    }

    SignalBipolar value;
    // Check if field is out of range of Signal type
    // if so, clip to Minimum/Maximum
    if ( field < _maxSignalThreshold.Low )
    {
        value = SignalBipolar::Minimum;
    }
    else if ( field > _maxSignalThreshold.High )
    {
        value = SignalBipolar::Maximum;
    }
    else if ( field >= _normalisedCalibration.FieldMid )
    {
        // Field corresponds to positive signal
        // Convert field to signal
        value = (SignalBipolar)( ( (int32_t)field - (int32_t)_normalisedCalibration.FieldMid )
                                 * ( _normalisedCalibration.ValueHigh - _normalisedCalibration.ValueMid )
                                 / (int32_t)( _normalisedCalibration.FieldHigh - _normalisedCalibration.FieldMid )
                                 + _normalisedCalibration.ValueMid );
    }
    else
    {
        // Field corresponds to negative signal
        // Convert field to signal
        value = (SignalBipolar)( ( (int32_t)field - (int32_t)_normalisedCalibration.FieldLow )
                                 * ( _normalisedCalibration.ValueMid - _normalisedCalibration.ValueLow )
                                 / (int32_t)( _normalisedCalibration.FieldMid - _normalisedCalibration.FieldLow )
                                 + _normalisedCalibration.ValueLow );
    }
    return value;
}