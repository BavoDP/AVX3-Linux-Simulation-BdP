/// Base class definition for ADC Driver.
///

// Includes
#include "HJHAL/ADCDriver.h"

using namespace HamJet::Drivers;
//using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;


// Class Implementation

// Take a singular reading from a single channel with the ADC Device and supply it as a (bipolar) Voltage.
// Some ADCs can do this natively, others require to be initialised with their Reference V. Some do
// not support it at all (such as Melexis Hall-effect rotation sensors).
//
bool ADCDriver::ReadVoltage( uint16_t channel, VoltageBipolarLong& reading )
{
    int32_t value;
    const auto referenceV = FullScaleVoltage( channel );
    if ( !IsInRange( referenceV ) || !Read( channel, value ) )
    {
        reading = VoltageBipolarLong::Error;
        return false;
    }
    static_assert( ( VoltageBipolarLong::ScaleDiv == 1 ) && ( VoltageBipolarLong::Offset == 0 ),
                   "ERROR: Invalid assumptions about VoltageBipolarLong scaling!" );
    // If ADC is Bipolar AND NOT natively 16-bit AND we have a -ve number, base is 32768 (0x8000)
    // If ADC is Bipolar AND NOT natively 16-bit AND we have a +ve number, base is 32767 (0x7FFF)
    // If ADC is Unipolar OR is natively 16-bit, base is 65535 (0xFFFF)
    const int32_t base = IsBipolar() && ( BaseFSD != FSD() ) ? ( value < 0 ) ? ( ( BaseFSD / 2 ) + 1 )
                                                                             : ( BaseFSD / 2 )
                                                             : BaseFSD;
    // We *could* go through `HamJet::Data::Utilities::Convert::FractionTo<VoltageBipolarLong>()`, but that gets quite verbose and
    // we'd be adding terms that actually would just cancel out.
    // Since this is in a Driver we will do this by hand to be more efficient.
    const auto result = Round<int64_t>( (int64_t)value * referenceV.BaseValue(),
                                        (int64_t)base );
    // This shouldn't happen if the `Read()` function succeeded, but be defensive and ensure that we can cast the result
    // directly to VoltageBipolarLong
    if ( ( static_cast<typename VoltageBipolarLong::BaseT>( result ) < VoltageBipolarLong::Minimum ) ||
         ( VoltageBipolarLong::Maximum < static_cast<typename VoltageBipolarLong::BaseT>( result ) ) )
    {
        reading = VoltageBipolarLong::Error;
        return false;
    }
    reading = VoltageBipolarLong{ static_cast<typename VoltageBipolarLong::BaseT>( result ) };
    return true;
}

int32_t ADCDriver::DenormaliseADCReading( uint16_t channel, int32_t reading ) const
{
    // Default
    (void)channel;
    return DenormaliseADCReading( reading, FSD(), IsBipolar() );
}

// Normalise a signed 32-bit raw reading from a device's channel to the ADCDriver 'Base' FSD.
// Available as a static function for maximum flexibility.
//
// Note that for signed channels the FSD is not per pole, and is instead the range, such that +100% is FSD/2
//
int32_t ADCDriver::NormaliseToBaseFSD( int32_t reading, int32_t fsd, bool isBipolar /*= false*/ )
{
    if ( BaseFSD == fsd )
    {
        // The VERY simple case
        return reading;
    }
    if ( !isBipolar )
    {
        // The simple case...
        return reading * BaseFSD /
                fsd;
    }
    // The problem child...
    const bool isNegative = isBipolar && ( reading < 0 );
    static constexpr int32_t BipolarBaseFSD = ( BaseFSD / 2 );

    return reading * ( isNegative ? ( BipolarBaseFSD + 1 ) : BipolarBaseFSD ) /
                     ( isNegative ? ( fsd + 1 ) : fsd );
}

int32_t ADCDriver::DenormaliseADCReading( int32_t reading, int32_t fsd, bool isBipolar )
{
    if ( BaseFSD == fsd )
    {
        // The VERY simple case
        return reading;
    }
    if ( !isBipolar )
    {
        // The simple case...
        return reading * fsd / BaseFSD;
    }
    // The problem child...
    const bool isNegative = isBipolar && (reading < 0);
    static constexpr int32_t BipolarBaseFSD = (BaseFSD / 2);

    return reading * (isNegative ? (fsd + 1) : fsd) /
                     (isNegative ? (BipolarBaseFSD + 1) : BipolarBaseFSD);
}