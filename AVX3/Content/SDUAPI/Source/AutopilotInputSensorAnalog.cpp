/// AutopilotInputSensorAnalog is a Autopilot Input Sensor for Analog-Input-based Autopilots.
///

// Includes
#include "AutopilotInputSensorAnalog.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;

using namespace HamJet::RTE::Diagnostics;


// Class Implementation
using AVX3::AutopilotInputSensorAnalog;


bool AutopilotInputSensorAnalog::ParametersAreSupported( VoltageBipolar portValue,
                                                        VoltageBipolar midValue,
                                                        VoltageBipolar starboardValue )
{
    return ( IsInRange( portValue ) &&
            IsInRange( starboardValue ) &&
            ( portValue != starboardValue ) &&
            // Spans are ALWAYS symmetrical about the mid point
            ( (portValue + starboardValue) / 2 == midValue ) );
}


AutopilotInputSensorAnalog::AutopilotInputSensorAnalog( VoltageBipolar portValue,
                                                        VoltageBipolar midValue,
                                                        VoltageBipolar starboardValue,
                                                        HWMap::ADCChannel inputSensor ) :
    _InputSensor( inputSensor ),
    _ValueSpan( Math::Abs( starboardValue - portValue ) ),
    _MidValue( midValue ),
    // Usually 'Port' is a more Negative output than 'Starboard' - and this is how our signals/inputs/etc. are
    _IsInverted( starboardValue < portValue ),
    _inputVoltage( VoltageBipolar::Error )
{
    _DEBUG_ASSERT_( inputSensor != HWMap::ChannelNone );
    Status = ( ( inputSensor != HWMap::ChannelNone ) &&
                ParametersAreSupported( portValue, midValue, starboardValue ) )
            ? ErrorOK : ErrorInvalid;
}


void AutopilotInputSensorAnalog::UpdateInput( bool isActivated )
{
    // This Sensor doesn't care about Activation
    (void)isActivated;
    // Default to Error awaiting a successful reading
    _input = SignalBipolar::Error;
    _inputVoltage = VoltageBipolar::Error;

    VoltageBipolarLong reading = 0;
    if ( HAL::ReadADC( _InputSensor, reading ) )
    {
        // 'reading' is guaranteed to be valid here (i.e.- it's not an error code)
        _input = CalculateInputValue( reading );
    }
}


SignalBipolar AutopilotInputSensorAnalog::CalculateInputValue( VoltageBipolarLong adcReading )
{
    // First of all, downscale our ADC Voltage
    _inputVoltage = Convert::TypeTo<VoltageBipolar>( adcReading );
    if ( ( Status == ErrorOK ) && IsInRange( _inputVoltage ) )
    {
        // Now scale that to a SignalBipolar - based on our configured range
        // Note that we may get a result slightly greater than 100% - but we don't throw a
        // hissy-fit about it unless it goes beyond SignalBipolar::Minimum/Maximum
        static_assert(SignalBipolar::Offset == 0, "Incorrect assumption about SignalBipolar::Offset - Revisit this calculation!");

        int32_t result = ((int32_t)(_inputVoltage - _MidValue) * SignalBipolar::NominalMaximum) / (_ValueSpan / 2);
        result = result * ( _IsInverted ? -1 : 1 );

        if ( result < SignalBipolar::Minimum )
        {
            return SignalBipolar::OutOfRangeLow;
        }
        if ( SignalBipolar::Maximum < result )
        {
            return SignalBipolar::OutOfRangeHigh;
        }
        return SignalBipolar( (int16_t)result );
    }
    return SignalBipolar::Error;
}
