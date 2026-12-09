/// AutopilotFeedbackActuatorPWM is a Autopilot Feedback Actuator for PWM-based
/// Autopilots.
///

// Includes
#include "AutopilotFeedbackActuatorPWM.h"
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
using AVX3::AutopilotFeedbackActuatorPWM;

bool AutopilotFeedbackActuatorPWM::ParametersAreSupported( const PWMRange& range,
                                                           HWMap::PWMChannel outputPWM,
                                                           Frequency outputFrequency,
                                                           VoltageBipolar outputVoltage,
                                                           HWMap::AACChannel outputDriver )
{
    return ( IsInRange( range.Port ) &&
            IsInRange( range.Stbd ) &&
            IsValid( outputVoltage ) &&
            (range.Port != range.Stbd) &&
            // Spans are ALWAYS symmetrical about the mid point
            ( ( range.Port + range.Stbd ) / 2 == range.Mid ) &&
            ( (PWMDriver::MinFrequencyLimit <= outputFrequency) && (outputFrequency <= HAL::PWMMaximumFrequency( outputPWM )) ) &&
            ( (outputVoltage == VoltageBipolar::NotFitted) || (Math::Abs(outputVoltage) <= HAL::AACMaximumVoltage( outputDriver )) ) );
}


AutopilotFeedbackActuatorPWM::AutopilotFeedbackActuatorPWM( const AutopilotFeedbackOutputHardware& outputHardware,
                                                            const PWMRange& range,
                                                            Frequency outputFrequency,
                                                            VoltageBipolar outputVoltage ) :
    _OutputHardware( outputHardware ),
    _ValueSpan( Math::Abs( (int32_t)range.Stbd - (int32_t)range.Port ) ),
    _MidValue( range.Mid ),
    // Usually 'Port' is a more Negative output than 'Starboard' - and this is how our demands/outputs/etc. are
    _IsInverted( range.Stbd < range.Port ),
    _outputChannel( (HWMap::PWMChannel)HWMap::ChannelNone )
{
    static_assert( Frequency::Scale == 1, "ERROR: Invalid Assumption that HJTypes::Frequency::Scale matches HAL PWMDriver Frequency scale (Hz)" );
    _DEBUG_ASSERT_( outputHardware.IsValid() );
    Status = ( outputHardware.IsValid() &&
                ParametersAreSupported( range,
                                        outputHardware.OutputPWMChannel( outputVoltage ),
                                        outputFrequency,
                                        outputVoltage, outputHardware.OutputDriver ) )
            ? ErrorOK : ErrorInvalid;

    // Set-up the Hardware - ALWAYS do this - regardless of 'Status'.
    // If anything in the Output Hardware is HWMap::ChannelNone, HAL functions will _DEBUG_ASSERT_()
    // but otherwise do nothing - and we've already had a _DEBUG_ASSERT_ for !outputHardware.IsValid()
    // anyway, so don't bother checking...
    if ( outputVoltage == HJTypes::VoltageBipolar::NotFitted )
    {
        // Open-Drain Output - Configure the PWM Hardware
        // This is un-used in Open-Drain - Disable the Output Switch (which will force the pin
        // to its 'Inactive' state - which will actually select DAC1)
        HAL::EnablePWM( outputHardware.OutputSwitch, false );
        // Ensure the Output Driver AAC is OFF
        HAL::EnableAAC( outputHardware.OutputDriver, false );

        // Select the proper PWM Channel
        _outputChannel = outputHardware.OpenDrainSwitch;
    }
    else
    {
        // Push-Pull Output - Configure the PWM & AAC Hardware
        // Disable the Open-Drain Switch (which will force the pin to its 'Inactive' state - which will
        // 'float' the output - NOTE that this is inverted on SDU API)
        HAL::EnablePWM( outputHardware.OpenDrainSwitch, false );

        // Set-up the DAC and AAC
        // PENDING:(WLF:) For now, we assume Active HIGH PWM - so 10% duty cycle = 10% HIGH : 90% LOW.
        // This is what decides which DAC Channel is at 0 and which is at FSD.
        // At some point we may need to make this configurable...
        HAL::SetDAC( outputHardware.Output1, 0u );
        HAL::SetDAC( outputHardware.Output2, DACDriver::BaseFSD );
        // Only Set-up the AAC IF we have a valid O/P Voltage
        if ( IsInRange( outputVoltage ) && (Math::Abs( outputVoltage ) <= HAL::AACMaximumVoltage( outputHardware.OutputDriver )))
        {
            // PENDING:(WLF:) We should really check that the AAC is configured to our exact
            // output voltage and if not, adjust the Throttle1 DAC output accordingly...
            Voltage outputV = Convert::TypeTo<Voltage>( Math::Abs( outputVoltage ) );
            (void)HAL::ConfigureAACOutput( outputHardware.OutputDriver, outputV, (outputVoltage < 0) );
            HAL::EnableAAC( outputHardware.OutputDriver, true );
        }
        else
        {
            // Ensure the Output Driver AAC is OFF
            HAL::EnableAAC( outputHardware.OutputDriver, false );
        }
        // Select the proper PWM Channel
        _outputChannel = outputHardware.OutputSwitch;
    }
    // Initialise to the desired Frequency
    // NOTE that on STM32 hardware this will fail if we try to set 0 Hz - that's illegal!
    // But we've checked for that when we checked the Parameters
    HAL::SetPWMFrequency( _outputChannel, outputFrequency );
}

AutopilotFeedbackActuatorPWM::~AutopilotFeedbackActuatorPWM()
{
    // Return the Output Hardware to a 'default' state... This basically means undoing anything that was done in `SetOutput()`...
    // Disable the output Driver
    (void)HAL::EnableAAC( _OutputHardware.OutputDriver, false );
    // Disable the Output Switch (which will force the pin to its 'Inactive' state - which will
    // actually select DAC1)
    HAL::EnablePWM( _OutputHardware.OutputSwitch, false );
    // Disable the Open-Drain Switch (which will force the pin to its 'Inactive' state - which will
    // 'float' the output - NOTE that this is inverted on SDU API)
    HAL::EnablePWM( _OutputHardware.OpenDrainSwitch, false );

    // Revert DAC2 to 0
    HAL::SetDAC( _OutputHardware.Output2, 0u );
    // Revert the Duty Cycle - not that it really matters as we've disabled the PWMs...
    // Leave the Frequency alone as on STM32 hardware it will fail if we try to set 0 Hz - that's illegal!
    HAL::SetPWMDutyCycle( _outputChannel, 0u );
}


void AutopilotFeedbackActuatorPWM::SetOutput( HamJet::Types::HJTypes::PercentageBipolar output )
{
    // Re-Set-up the DAC and AAC - but don't bother about the PWM as that is uP internal...
    // PENDING:(WLF:) For now, we assume Active HIGH PWM - so 10% duty cycle = 10% HIGH : 90% LOW.
    // This is what decides which DAC Channel is at 0 and which is at FSD.
    // At some point we may need to make this configurable...
    HAL::SetDAC( _OutputHardware.Output1, 0u );
    HAL::SetDAC( _OutputHardware.Output2, DACDriver::BaseFSD );
    // Only enable the AAC if we're in Push-Pull (NOT Open-Drain)
    HAL::EnableAAC( _OutputHardware.OutputDriver, (_outputChannel == _OutputHardware.OutputSwitch) );
    // NOTE that there is no need to re-configure the AAC Output Range as the Driver
    // remembers it, and the 'Enable' command re-applies that same output configuration
    // to the device.
    // If this behaviour of the AACDriver ever changes, we should re-configure it here to
    // cope with the device resetting of its own accord

    if ( (Status == ErrorOK) && IsInRange( output ) )
    {
        _output = output;
    }
    else
    {
        _output = PercentageBipolar::Error;
    }

    // If _outputChannel == HWMap::ChannelNone, HAL::SetPWMDutyCycle() will _DEBUG_ASSERT_()
    // but otherwise do nothing - and we've already had a _DEBUG_ASSERT_ in the constructor
    // anyway, so don't bother checking...
    uint16_t dutyCycle = CalculateDutyCycle();
    HAL::SetPWMDutyCycle( _outputChannel, dutyCycle );

    // Enable the output after setting the PWM value
    // This is so on reset we don't drive the Output until we've set the new value
    HAL::EnablePWM( _outputChannel, true );
}

void AutopilotFeedbackActuatorPWM::UpdateOutputMonitor()
{
    // We cannot read the actual PWM being output
    // So we just pretend that Everything Is Awesome...
    _monitor = Convert::TypeTo<SignalBipolar, PercentageBipolar>( _output );
}


uint16_t AutopilotFeedbackActuatorPWM::CalculateDutyCycle() const
{
    // Note that this relies on the output being set to Error if any of the Parameters are bad.
    uint16_t result = 0u;
    if ( !IsInRange( _output ) )
    {
        // Set to the mid point if possible, otherwise set to the minimum
        if ( IsInRange( _MidValue ) )
        {
            result = Convert::ScaleToInteger<uint16_t, PercentageUnipolar>( _MidValue,
                                                                            PercentageUnipolar::NominalMinimum, PercentageUnipolar::NominalMaximum,
                                                                            0u, PWMDriver::BaseFSD );
        }
    }
    else
    {
        // Swap the sign of the output if Port output is more positive than Starboard
        int32_t output = _IsInverted ? (static_cast<int32_t>(_output) * -1) : static_cast<int32_t>(_output);

        // Get the Duty-Cycle in terms of a value between the Parameter points
        // Spans are ALWAYS symmetrical about the mid point
        PercentageUnipolar outputDuty( ( (output * (int32_t)_ValueSpan) / (int32_t)PercentageBipolar::Span ) + _MidValue );
        // Convert to PWMDriver::BaseFSD scale
        result = Convert::ScaleToInteger<uint16_t, PercentageUnipolar>( outputDuty,
                                                                        PercentageUnipolar::NominalMinimum, PercentageUnipolar::NominalMaximum,
                                                                        0u, PWMDriver::BaseFSD );
    }
    return result;
}
