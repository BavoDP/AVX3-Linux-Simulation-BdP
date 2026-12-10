/// AutopilotFeedbackActuatorVoltage is a Autopilot Feedback Actuator for Voltage-based
/// Autopilots.
///

// Includes
#include "AutopilotFeedbackActuatorVoltage.h"
#include "Utilities.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Math/Math.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;


// Defines & Macros

// Types

// Class Implementation
using AVX3::AutopilotFeedbackOutputHardware;
using AVX3::AutopilotFeedbackActuatorVoltage;

bool AutopilotFeedbackActuatorVoltage::ParametersAreSupported( const VoltageRange& range,
                                                               HWMap::AACChannel outputChannel )
{
    Voltage maximumVoltage = Convert::TypeTo<Voltage>( Math::Max( range.Port, range.Stbd ) );
    return ( IsInRange( range.Port ) &&
            IsInRange( range.Stbd ) &&
            ( range.Port != range.Stbd ) &&
            // Spans are ALWAYS symmetrical about the mid point...
            ( ( range.Port + range.Stbd ) / 2 == range.Mid ) &&
            // .. AND if they're bipolar - they're symmetrical around Zero
            ( ( ( range.Port >= 0) && ( range.Stbd >= 0) ) || (Math::Abs( range.Port ) == Math::Abs( range.Stbd )) ) &&
            ( maximumVoltage <= HAL::AACMaximumVoltage( outputChannel ) ) );
}


AutopilotFeedbackActuatorVoltage::AutopilotFeedbackActuatorVoltage( const AutopilotFeedbackOutputHardware& outputHardware,
                                                                    const VoltageRange& range,
                                                                    HWMap::ADCChannel outputMonitor ) :
    _OutputHardware( outputHardware ),
    _OutputMonitor( outputMonitor ),
    _ValueSpan( Math::Abs( range.Stbd - range.Port ) ),
    _MidValue( range.Mid ),
    // Usually 'Port' is a more Negative output than 'Starboard' - and this is how our demands/outputs/etc. are
    _IsInverted( range.Stbd < range.Port ),
    _IsBipolar( (range.Port < 0) || ( range.Stbd < 0) ),
    _maximumAACValue( VoltageBipolar::Error ),
    _monitoredOutput( VoltageBipolar::Error )
{
    _DEBUG_ASSERT_( outputHardware.IsValid() );
    Status = ( outputHardware.IsValid() &&
                ( outputMonitor != (HWMap::ADCChannel)HWMap::ChannelNone ) &&
                ParametersAreSupported( range, outputHardware.OutputDriver ) )
            ? ErrorOK : ErrorInvalid;

    if ( Status == ErrorOK )
    {
        // Voltage Actuators use a DAC in combination with an AAC that can output
        // one of a number of Voltage ranges (0-XX V) proportional to DAC 0-FSD.
        // We currently ALWAYS assume the range is either Unipolar (0V minimum) OR symmetrical
        // around 0V; and we need to record the actual maximum of the range we get...
        _maximumAACValue = Math::Max( range.Port, range.Stbd );
        Voltage maxAACOutput = Convert::TypeTo<Voltage>( _maximumAACValue );
        (void)HAL::ConfigureAACOutput( outputHardware.OutputDriver, maxAACOutput, _IsBipolar );
        _maximumAACValue = Convert::TypeTo<VoltageBipolar>( maxAACOutput );

        Status = IsInRange( _maximumAACValue ) ? ErrorOK : ErrorInvalid;
    }

    // Voltage Output doesn't use any PWM - ALWAYS do this - regardless of 'Status'.
    // If anything in the Output Hardware is HWMap::ChannelNone, HAL functions will _DEBUG_ASSERT_()
    // but otherwise do nothing - and we've already had a _DEBUG_ASSERT_ for !outputHardware.IsValid()
    // anyway, so don't bother checking...
    // Disable the Output Switch (which will force the pin to its 'Inactive' state - which will
    // actually select DAC1)
    HAL::EnablePWM( outputHardware.OutputSwitch, false );

    // Disable the Open-Drain Switch (which will force the pin to its 'Inactive' state - which will
    // 'float' the output - NOTE that this is inverted on SDU API)
    HAL::EnablePWM( outputHardware.OpenDrainSwitch, false );
}

AutopilotFeedbackActuatorVoltage::~AutopilotFeedbackActuatorVoltage()
{
    // Return the Output Hardware to a 'default' state... This basically means undoing anything that was done in `SetOutput()`...
    // Disable the output Driver
    (void)HAL::EnableAAC( _OutputHardware.OutputDriver, false );
    // Revert both DACs to 0
    HAL::SetDAC( _OutputHardware.Output1, 0u );
    HAL::SetDAC( _OutputHardware.Output2, 0u );
}


void AutopilotFeedbackActuatorVoltage::SetOutput( HamJet::Types::HJTypes::PercentageBipolar output )
{
    // Never drive the actuator to anything other than Midpoint when the Status is not OK.
    if ( IsInRange( output ) && ( Status == ErrorNo::ErrorOK ) )
    {
        _output = output;
    }
    else
    {
        _output = PercentageBipolar::Error;
    }

    // If _OutputHardware.Outputx == HWMap::ChannelNone, HAL::SetDAC() will _DEBUG_ASSERT_()
    // but otherwise do nothing - and we've already had a _DEBUG_ASSERT_ in the constructor
    // anyway, so don't bother checking...
    uint16_t dacValue = CalculateDACValue();
    HAL::SetDAC( _OutputHardware.Output1, dacValue );
    // Output 1 is the DAC Output selected by the Output Switch. Set Output 2 to be the same to remove
    // any chance of Output 'glitches' if the switch unexpectedly switches.
    // Just like the Throttle Outputs which use the same circuit - See #8780 (http://hamctl/trac/ticket/8780)
    HAL::SetDAC( _OutputHardware.Output2, dacValue );

    // Enable the output after setting the DAC value
    // This is so on reset we don't drive the Output until we've set the new value

    // Even though enabling the AAC can fail, and the AAC can in fact detect some faults,
    // we rely on our own Output Monitoring. Therefore ignore the AAC result.
    (void)HAL::EnableAAC( _OutputHardware.OutputDriver, true );
    // NOTE that there is no need to re-configure the AAC Output Range as the Driver
    // remembers it, and the 'Enable' command re-applies that same output configuration
    // to the device.
    // If this behaviour of the AACDriver ever changes, we should re-configure it here to
    // cope with the device resetting of its own accord.
}

void AutopilotFeedbackActuatorVoltage::UpdateOutputMonitor()
{
    // Default to Error awaiting a successful reading
    _monitor = SignalBipolar::Error;
    _monitoredOutput = VoltageBipolar::Error;

    VoltageBipolarLong reading{};
    if ( HAL::ReadADC( _OutputMonitor, reading ) )
    {
        // 'reading' is guaranteed to be valid here (i.e.- it's not an error code)
        // Out of Range voltages will be set to 'Error' with clampToRange=false
        _monitoredOutput = Convert::TypeTo<VoltageBipolar>( reading, false );
        _monitor = CalculateMonitoredValue();
    }
}


uint16_t AutopilotFeedbackActuatorVoltage::CalculateDACValue() const
{
    // Note that this relies on the output being set to Error if any of the Parameters are bad
    uint16_t dacValue = 0;
    if ( !IsInRange( _output ) )
    {
        // Set to the mid point if possible, otherwise set to the minimum
        if ( IsInRange( _MidValue ) && IsInRange( _maximumAACValue ) )
        {
            dacValue = (uint16_t)( ((int32_t)_MidValue * DACDriver::BaseFSD) / (int32_t)_maximumAACValue );
        }
        else
        {
            dacValue = 0u;
        }
    }
    else
    {
        // Swap the sign of the output if Port output is more positive than Starboard
        int32_t output = _IsInverted ? ( static_cast<int32_t>(_output) * -1 ) : static_cast<int32_t>(_output);

        // Get the Voltage in terms of a VoltageBipolar between the Parameter points
        // Spans are ALWAYS symmetrical about the mid point
        VoltageBipolar outputV = ( (output * (int32_t)_ValueSpan) / (int32_t)PercentageBipolar::Span ) + _MidValue;
        // Determine the DAC level required to get that Voltage, given the current AAC Range
        int32_t outputDAC = ( outputV * DACDriver::BaseFSD ) / (int32_t)_maximumAACValue;

        if ( _IsBipolar )
        {
            // The AAC is in a Bipolar mode - scale for half the range and offset (FSD / 2 = 0 V)
            dacValue = outputDAC / 2 + (((int32_t)DACDriver::BaseFSD + 1) / 2);
        }
        else
        {
            dacValue = outputDAC;
        }
    }

    return dacValue;
}

SignalBipolar AutopilotFeedbackActuatorVoltage::CalculateMonitoredValue()
{
    if ( (Status == ErrorOK) && IsInRange( _monitoredOutput ) )
    {
        // Now scale to a SignalBipolar - based on our configured range
        // Note that we may get a result slightly greater than 100% - but we don't throw a hissy-fit about it
        // unless it goes beyond SignalBipolar::Minimum/Maximum
        static_assert( SignalBipolar::Offset == 0, "Incorrect assumption about SignalBipolar::Offset - Revisit this calculation!");

        int32_t result = ((int32_t)(_monitoredOutput - _MidValue) * SignalBipolar::NominalMaximum) / (_ValueSpan / 2);
        result = result * ( _IsInverted ? -1 : 1 );

        if ( result < SignalBipolar::Minimum )
        {
            return SignalBipolar::OutOfRangeLow;
        }
        if ( SignalBipolar::Maximum < result )
        {
            return SignalBipolar::OutOfRangeHigh;
        }
        return SignalBipolar((int16_t)result);
    }
    return SignalBipolar::Error;
}
