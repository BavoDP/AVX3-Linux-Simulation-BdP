/// An implementation of an angular axis provided by orthogonal pair measurement using ADCs.
/// Provides the angle as the Axis `SignalBipolar`, and also as an Angle in Degrees and as a Field Value - such as for use with an RateOfChangeAxis for example.
///

// Includes
#include "AngularOrthogonalADCAxis.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;


// Class Implementation

AngularOrthogonalADCAxis::AngularOrthogonalADCAxis( HWMap::ADCChannel xADC, HWMap::ADCChannel yADC, uint16_t filterSampleCount,
                                                    const AxisCalibration& calibrationX, const AxisCalibration& calibrationY ) :
    _xADC( xADC ), _yADC( yADC ),
    _fieldXFilter( filterSampleCount ), _fieldYFilter( filterSampleCount ),
    _calibrationXLow( calibrationX.FieldLow ),
    _calibrationXHigh( calibrationX.FieldHigh ),
    _calibrationYLow( calibrationY.FieldLow ),
    _calibrationYHigh( calibrationY.FieldHigh ),
    _calibrationStatus( ( calibrationX.Status() == Discrete::On ) && ( calibrationY.Status() == Discrete::On ) ? Discrete::On
                        : ( calibrationX.Status() == Discrete::NotFitted ) && ( calibrationY.Status() == Discrete::NotFitted ) ? Discrete::NotFitted
                                                                                                                               : Discrete::Error ),
    _isInverted( ( _calibrationStatus == Discrete::On ) &&
                 // The Min and Max are ALWAYS 180° (100%) apart - so this will ALWAYS result in Signal Nominal Max (+100%) or Min (-100%)
                 ( ( calibrationX.ValueHigh - calibrationX.ValueLow ) == SignalBipolar::NominalMinimum ) &&
                 ( ( calibrationY.ValueHigh - calibrationY.ValueLow ) == SignalBipolar::NominalMinimum ) )
{
    _DEBUG_ASSERT_INFO_( !calibrationX.IsThreePoint() && !calibrationY.IsThreePoint(), "AngularOrthogonalADCAxis only uses 2-point Calibration - 'Mid' is ignored!" );
}


void AngularOrthogonalADCAxis::Read() /*override*/
{
    if ( ( _xADC != HWMap::ChannelNone ) && ( _yADC != HWMap::ChannelNone ) )
    {
        int32_t adcReadings[2];
        if ( HAL::ReadMultipleADCs( { _xADC, _yADC }, adcReadings ) )
        {
            // This should be a 1-1 scale, but just to be pedantic about it...
            static_assert( FieldValue::Maximum == ADCDriver::BaseFSD, "Incorrect assumption in AngularOrthogonalADCAxis - FieldValue MUST match ADCDriver FSD" );

            _fieldX = Convert::IntegerTo<FieldValue>( adcReadings[0] );
            _fieldY = Convert::IntegerTo<FieldValue>( adcReadings[1] );
        }
        else
        {
            _fieldX = _fieldY = FieldValue::Error;
        }
    }
}

void AngularOrthogonalADCAxis::Update() /*override*/
{
    if ( IsInRange( _fieldX ) && IsInRange( _fieldY ) && ( Discrete::Error != _calibrationStatus ) )
    {
        if ( Discrete::On == _calibrationStatus )
        {
            // Calibrate!!!
            // First we need to clamp to within the calibration range (these things are a bit noisy and could easily go over)
            _fieldX = Math::Limit( _fieldX, _calibrationXLow, _calibrationXHigh );
            _fieldY = Math::Limit( _fieldY, _calibrationYLow, _calibrationYHigh );
            _fieldX = Convert::ScaleToNominalRange( _fieldX, _calibrationXLow, _calibrationXHigh );
            _fieldY = Convert::ScaleToNominalRange( _fieldY, _calibrationYLow, _calibrationYHigh );
        }

        // Apply the filter
        _fieldXFilter.Add( _fieldX );
        _fieldYFilter.Add( _fieldY );

        // Convert to something we can do the Trig with...
        // PENDING: FiFi: Should we create a 'Ratio, Bipolar' just for this purpose? That's what we really want (what we really, really want)...
        // But it won't ever go on the wire... But it would remove the need for the divide-by 100 below...
        const PercentageBipolar x = Convert::Polarise<PercentageBipolar>( FieldValue( _fieldXFilter.Value() ) );
        const PercentageBipolar y = Convert::Polarise<PercentageBipolar>( FieldValue( _fieldYFilter.Value() ) );

        const int32_t last = (int32_t)Angle.BaseValue();
        auto angle = Math::RadiansToDegrees( Math::ATan2( Convert::ToFloat( y ) / 100.0f, Convert::ToFloat( x ) / 100.0f ) );
        if ( _isInverted )
        {
            // PENDING: FiFi: Move this to HamRTime in a HamJet::RTE::Math::Geometry::Invert( degrees )???
            angle = angle > 0 ? angle - 180.0f
                              : angle + 180.0f;
        }
        Angle = Convert::FloatTo<AngleDegreesBipolar>( angle );

        Changed = Changed || Fault || ( Math::Abs( last - (int32_t)Angle.BaseValue() ) >= _ChangedThreshold );
        Fault = false;
    }
    else if ( ( FieldValue::NotFitted == _fieldX ) || ( FieldValue::NotFitted == _fieldY ) )
    {
        // Mark as a Fault - Otherwise let sleeping dogs lie...
        Changed = !Fault ? true : Changed;
        Fault = true;
        // NOTE that this type of Axis can NEVER go 'OOR' or 'OverLimit' - and that is by design...
    }
    else
    {
        // Reset the filter
        _fieldXFilter.Reset();
        _fieldYFilter.Reset();

        Changed = ( AngleDegreesBipolar::Error != Angle ) ? true : Changed;
        Angle = AngleDegreesBipolar::Error;
        Fault = true;
        // NOTE that this type of Axis can NEVER go 'OOR' or 'OverLimit' - and that is by design...
    }
    // These conversions are intended to preserve 'Not Fitted' values.
    // 'Not Fitted' => 'Not Fitted' / !InRange => 'Error' / in-range => in-range...
    Value = AngleDegreesBipolar::NotFitted == Angle ? SignalBipolar::NotFitted
                                                    : _calibrationStatus == Discrete::Error ? SignalBipolar::InvalidCalibration
                                                                                            : Convert::ScaleTo<SignalBipolar>( Angle );
    // Same for Depolarise<>() - if both types have 'Not Fitted' it will be preserved...
    Field = _calibrationStatus == Discrete::Error ? FieldValue::InvalidCalibration
                                                  : Convert::Depolarise<FieldValue>( Value );
}
