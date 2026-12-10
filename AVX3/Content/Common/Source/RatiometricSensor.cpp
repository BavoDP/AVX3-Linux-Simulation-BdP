/// Class for reading a "Ratiometric" sensor.
/// Originally imported from bA2 RatiometricSensor, but bears little resemblance to that now
///
/// NOTE that we assume that the Reference V may need to be scaled to the Sensor V - not the other way around.
///

// Includes
#include "RatiometricSensor.h"
#include "HamRTime/Utilities/MeanFilter.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"


using namespace HamJet::Data::Utilities::Convert;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types::HJTypes;

using namespace AVX3;


// Defines

// Types

// Local Functions


// 'ValueInversion' defaults to 'Off' - it is publicly available and can be changed after construction if required.
// Default was chosen to allow existing code to function without modification.
RatiometricSensor::RatiometricSensor( HWMap::ADCChannel sensorChannel, HWMap::ADCChannel referenceChannel,
                                      HWMap::OutputPin power12VSelect /*= ChannelNone*/,
                                      uint16_t sensorRHigh /*= 0*/, uint16_t sensorRLow /*= 1*/,
                                      uint16_t referenceRHigh /*= 0*/, uint16_t referenceRLow /*= 1*/ ) :
    ValueInversion( Discrete::Off ),
    _sensorChannel( sensorChannel ),
    _referenceChannel( referenceChannel ),
    _power12VSelect( power12VSelect ),
    _sensorField( 0 ),
    _referenceField( 0 ),
    _referenceInvalid( false )
{
    // '_hardwareInvalid' defaults to 'true';

    Configure( sensorRHigh, sensorRLow, referenceRHigh, referenceRLow );
}

void RatiometricSensor::Configure( uint16_t sensorRHigh, uint16_t sensorRLow, uint16_t referenceRHigh, uint16_t referenceRLow )
{
    if ( CalculateReferenceScalars( _referenceMultiplier, _referenceDivisor, sensorRHigh, sensorRLow, referenceRHigh, referenceRLow ) &&
        (_sensorChannel != HWMap::ChannelNone) && (_referenceChannel != HWMap::ChannelNone) )
    {
        _hardwareInvalid = false;
    }
    else
    {
        _hardwareInvalid = true;
    }
}

void RatiometricSensor::SelectPower12V( bool select12V )
{
    if ( _power12VSelect != HWMap::ChannelNone )
    {
        HAL::WritePin( _power12VSelect, select12V, true );
    }
}

void RatiometricSensor::Update()
{
    if ( _hardwareInvalid )
    {
        Invalidate();
        // Bung oot NOW!!!
        return;
    }
    if ( !UpdateFields() )
    {
        // Set Error Value and bung oot as we have no good value anymore
        Invalidate();
        return;
    }

    if ( _referenceField == 0 )
    {
        Invalidate();
        _referenceInvalid = true;
        return;
    }
    _referenceInvalid = false;

    _value = FractionTo<Ratio>( _sensorField, _referenceField, true );

    // Invert the value if required, and/or handle misconfiguration
    // NOTE that we are ALWAYS In-Range here as we have clamped to it above...
    if ( ( ValueInversion == Discrete::Error ) ||
         ( ValueInversion == Discrete::NotFitted ) )
    {
        Invalidate();
    }
    else if ( ValueInversion == Discrete::On )
    {
        _value = Ratio::Maximum - _value;
    }
    else
    {
        // ValueInversion == Discrete::Off, so no inversion required
    }
}

bool RatiometricSensor::UpdateFields()
{
    uint16_t sensorSamples[_NumSamples];
    uint16_t referenceSamples[_NumSamples];
    int32_t tempSensorSample;
    int32_t tempReferenceSample;
    uint32_t sampleCount = 0;

    // Attempt NumSamples samples, discard any invalid ones
    for ( uint32_t i = 0; i < _NumSamples; i++ )
    {
        bool validSensor = HAL::ReadADC( _sensorChannel, tempSensorSample );
        bool validReference = HAL::ReadADC( _referenceChannel, tempReferenceSample );
        // Both readings must be valid for either to mean anything
        if ( validSensor && validReference )
        {
            if ( ( 0 <= tempSensorSample ) && ( tempSensorSample <= UINT16_MAX ) &&
                ( 0 <= tempReferenceSample ) && ( tempReferenceSample <= UINT16_MAX ) )
            {
                sensorSamples[sampleCount] = tempSensorSample;
                referenceSamples[sampleCount] = tempReferenceSample;
                sampleCount++;
            }
            else
            {
                // We've hooked this Sensor up to something that's too high resolution,
                // or is signed.
                // PENDING: Change Sensor interface to support higher resolution/signed ADCs
                _DEBUG_ASSERT_( false );
            }
        }
        else
        {
            // Throw away both readings
        }
    }
    if ( sampleCount == 0 )
    {
        // No valid readings
        return false;
    }
    else
    {
        _sensorField = MeanFilter::Filter( sensorSamples, sampleCount );
        // NOTE that we assume that the Reference V may need to be scaled to the Sensor V - not the other way around.
        uint32_t referenceAverage = MeanFilter::Filter( referenceSamples, sampleCount );
        _referenceField = (uint16_t)( referenceAverage * (uint32_t)_referenceMultiplier / (uint32_t)_referenceDivisor );
        return true;
    }
}


bool RatiometricSensor::CalculateReferenceScalars( uint16_t& referenceMultiplier, uint16_t& referenceDivisor,
                                                   uint16_t sensorRHigh, uint16_t sensorRLow, uint16_t referenceRHigh, uint16_t referenceRLow )
{
    uint32_t multiplier = sensorRLow * ( referenceRHigh + referenceRLow );
    uint32_t divisor = ( sensorRHigh + sensorRLow ) * referenceRLow;

    // Reduce the Multiplier and Divisor to uint16_t to avoid overflow when scaling
    // We go down as far as we can in multiples of 10...
    while ( (multiplier > UINT16_MAX) || (divisor > UINT16_MAX) ||
            ( ((multiplier % 10) == 0) && ((divisor % 10) == 0) ) )
    {
        multiplier /= 10;
        divisor /= 10;
    }
    Trace::WriteLine( "%s: Mul = %u: Div = %u", __FUNCTION__, multiplier, divisor );
    // This only succeeds if neither number is Zero
    if ( (multiplier != 0) && (divisor != 0) )
    {
        referenceMultiplier = (uint16_t)multiplier;
        referenceDivisor = (uint16_t)divisor;
        return true;
    }
    return false;
}