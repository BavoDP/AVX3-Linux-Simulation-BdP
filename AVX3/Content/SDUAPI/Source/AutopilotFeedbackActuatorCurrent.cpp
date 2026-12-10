/// An Autopilot Feedback Actuator for Current-based Autopilots.
///

// Includes
#include "AutopilotFeedbackActuatorCurrent.h"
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
using AVX3::AutopilotFeedbackActuatorCurrent;

bool AutopilotFeedbackActuatorCurrent::ParametersAreSupported( const CurrentRange& range,
                                                               HWMap::AACChannel outputChannel )
{
    CurrentUltraLow highestCurrent = Math::Max<CurrentUltraLow>( range.Port, range.Stbd );
    return ( IsInRange( range.Port ) &&
             IsInRange( range.Stbd ) &&
             ( range.Port != range.Stbd ) &&
             // Spans are ALWAYS symmetrical about the mid point
             ( ( range.Port + range.Stbd ) / 2 == range.Mid ) );
}


AutopilotFeedbackActuatorCurrent::AutopilotFeedbackActuatorCurrent( const AutopilotFeedbackOutputHardware& outputHardware,
                                                                    const CurrentRange& range ) :
    _OutputHardware( outputHardware ),
    _Range( range ),
    // Usually 'Port' is a more Negative output than 'Starboard' - and this is how our demands/outputs/etc. are
    _IsInverted( range.Stbd < range.Port ),
    _MinimumOutputValue( Math::Min( range.Port, range.Stbd ) ),
    _MaximumOutputValue( Math::Max( range.Port, range.Stbd ) ),
    // These will get over-written with the ACTUAL values when we configure the AAC
    _minimumAACValue( Math::Min( range.Port, range.Stbd ) ),
    _maximumAACValue( Math::Max( range.Port, range.Stbd ) )
{
    _DEBUG_ASSERT_( outputHardware.IsValid() );
    Status = ( outputHardware.IsValid() && ParametersAreSupported( range, outputHardware.OutputDriver ) ) ? ErrorOK : ErrorInvalid;

    // Set-up the Hardware - ALWAYS do this - regardless of 'Status'.
    // If anything in the Output Hardware is HWMap::ChannelNone, HAL functions will _DEBUG_ASSERT_()
    // but otherwise do nothing - and we've already had a _DEBUG_ASSERT_ for !outputHardware.IsValid()
    // anyway, so don't bother checking...
    // Current Actuators use a DAC in combination with an AAC that can output
    // one of a number of Current ranges (X-YY mA) proportional to DAC 0-FSD.
    // We need to record the actual minimum & maximum of the range we get...
    ( void )HAL::ConfigureAACOutput( outputHardware.OutputDriver, _minimumAACValue, _maximumAACValue );
    Status = ( ( Status == ErrorOK ) &&
               IsInRange( _minimumAACValue ) &&
               IsInRange( _maximumAACValue ) ) ? ErrorOK : ErrorInvalid;

    // Current Output doesn't use any PWM
    // Disable the Output Switch (which will force the pin to its 'Inactive' state - which will
    // actually select DAC1)
    HAL::EnablePWM( outputHardware.OutputSwitch, false );

    // Disable the Open-Drain Switch (which will force the pin to its 'Inactive' state - which will
    // 'float' the output - NOTE that this is inverted on SDU API)
    HAL::EnablePWM( outputHardware.OpenDrainSwitch, false );
}

AutopilotFeedbackActuatorCurrent::~AutopilotFeedbackActuatorCurrent()
{
    // Return the Output Hardware to a 'default' state... This basically means undoing anything that was done in `SetOutput()`...
    // Disable the output Driver
    ( void )HAL::EnableAAC( _OutputHardware.OutputDriver, false );
    // Revert both DACs to 0
    HAL::SetDAC( _OutputHardware.Output1, 0u );
    HAL::SetDAC( _OutputHardware.Output2, 0u );
}


void AutopilotFeedbackActuatorCurrent::SetOutput( HamJet::Types::HJTypes::PercentageBipolar output )
{
    // Never drive the actuator to anything other than Midpoint when the Status is not OK.
    if ( IsInRange( output ) && ( Status == ErrorNo::ErrorOK ) )
    {
        _output = output;
    }
    else
    {
        _output = HJTypes::PercentageBipolar::Error;
    }

    if ( _OutputHardware.Output1 != HWMap::ChannelNone )
    {
        // Set the Output in terms of the Parameter points, and return Midpoint if output is Out Of Range
        CurrentUltraLow value = Convert::ScaleTo( _output,  _MinimumOutputValue, _MaximumOutputValue,
                                                  _IsInverted, _Range.Mid );
        uint16_t dacValue = Convert::ScaleToInteger<uint16_t>( value, _minimumAACValue, _maximumAACValue, 0, DACDriver::BaseFSD );
        HAL::SetDAC( _OutputHardware.Output1, dacValue );
        // Output 1 is the DAC Output selected by the Output Switch. Set Output 2 to be the same to remove
        // any chance of Output 'glitches' if the switch unexpectedly switches.
        // Just like the Throttle Outputs which use the same circuit - See #8780 (http://hamctl/trac/ticket/8780)
        HAL::SetDAC( _OutputHardware.Output2, dacValue );
    }

    // Enable the output after setting the DAC value
    // This is so on reset we don't drive the Actuator until we've set the new value
    if ( _OutputHardware.OutputDriver != HWMap::ChannelNone )
    {
        ( void )HAL::EnableAAC( _OutputHardware.OutputDriver, true );
        // NOTE that there is no need to re-configure the AAC Output Range as the Driver
        // remembers it, and the 'Enable' command re-applies that same output configuration
        // to the device.
        // If this behaviour of the AACDriver ever changes, we should re-configure it here to
        // cope with the device resetting of its own accord.
    }
}

void AutopilotFeedbackActuatorCurrent::UpdateOutputMonitor()
{
    // We cannot read the actual Current being output
    // So we just pretend that Everything Is Awesome...
    _monitor = Convert::TypeTo<SignalBipolar, PercentageBipolar>( _output );
}
