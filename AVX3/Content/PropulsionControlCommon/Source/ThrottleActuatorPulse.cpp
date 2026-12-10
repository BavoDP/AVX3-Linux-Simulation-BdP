/// A Throttle Actuator for Pulse controlled Throttles.
/// Caterpillar & Cummins Engines - Duty Cycle
/// DDEC Engines - Frequency
///

// Includes
#include "ThrottleActuatorPulse.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;


// Class Implementation
using AVX3::ThrottleOutputHardware;
using AVX3::ThrottleMonitorHardware;
using AVX3::ThrottleActuatorPulse;


bool ThrottleActuatorPulse::ParametersAreSupported( HJTypes::ThrottleType throttleType,
    HJTypes::Voltage outputVoltage,
    HJTypes::Frequency minimumFrequency,
    HJTypes::Frequency maximumFrequency,
    HJTypes::PercentageUnipolar minimumDutyCycle,
    HJTypes::PercentageUnipolar maximumDutyCycle,
    HWMap::PWMChannel pwmChannel,
    HWMap::AACChannel outputChannel )
{
    return ( IsInRange( minimumFrequency ) &&
        IsInRange( maximumFrequency ) &&
        IsInRange( minimumDutyCycle ) &&
        IsInRange( maximumDutyCycle ) &&
        ( minimumFrequency <= maximumFrequency ) &&
        ( minimumDutyCycle <= maximumDutyCycle ) &&
        // Driver limits
        ( PWMDriver::MinFrequencyLimit <= minimumFrequency ) &&
        ( maximumFrequency <= HAL::PWMMaximumFrequency( pwmChannel ) ) &&
        // Fixed Duty Cycle for Frequency Throttle, OR Fixed Frequency for PWM Throttle
        ( ( ( throttleType == HJTypes::ThrottleType::Frequency ) && ( minimumDutyCycle == maximumDutyCycle ) ) ||
            ( ( throttleType == HJTypes::ThrottleType::PWM ) && ( minimumFrequency == maximumFrequency ) ) ) &&
        IsValid( outputVoltage ) &&
        ( ( ( outputChannel == HWMap::ChannelNone ) || ( outputVoltage == HJTypes::Voltage::NotFitted ) ) ||
            ( outputVoltage <= HAL::AACMaximumVoltage( outputChannel ) ) ) );
}

ThrottleActuatorPulse::ThrottleActuatorPulse( HJTypes::ThrottleType throttleType,
                                                        const ThrottleOutputHardware& outputHardware,
                                                        const ThrottleMonitorHardware& monitorHardware,
                                                        HJTypes::Voltage outputVoltage,
                                                        HJTypes::Frequency closedThrottleFrequency,
                                                        HJTypes::Frequency wideOpenThrottleFrequency,
                                                        HJTypes::PercentageUnipolar closedThrottleDutyCycle,
                                                        HJTypes::PercentageUnipolar wideOpenThrottleDutyCycle ) :
    ThrottleActuator( throttleType, false, outputHardware, monitorHardware ),
    _OutputVoltage( outputVoltage ),
    _MinimumOutputFrequency( closedThrottleFrequency ),
    _MaximumOutputFrequency( wideOpenThrottleFrequency ),
    _MinimumOutputDutyCycle( closedThrottleDutyCycle ),
    _MaximumOutputDutyCycle( wideOpenThrottleDutyCycle )
{
    _DEBUG_ASSERT_( _OutputHardware.IsValid() );

    Status = ( _OutputHardware.IsValid() &&
               monitorHardware.IsValid( TypeOfThrottle() ) &&
               ParametersAreSupported( throttleType, _OutputVoltage,
                                       _MinimumOutputFrequency, _MaximumOutputFrequency,
                                       _MinimumOutputDutyCycle, _MaximumOutputDutyCycle,
                                       outputHardware.ThrottleSwitch, outputHardware.AACThrottleOutput ) ) ? ErrorOK : ErrorInvalid;

    if ( Status == ErrorOK )
    {
        if ( outputVoltage == HJTypes::Voltage::NotFitted &&
             outputHardware.ThrottleOpenDrain != (HWMap::PWMChannel) HWMap::ChannelNone )
        {
            // Open-Drain Output - Configure the PWM Hardware
            // This is un-used in Open-Drain...
            HAL::EnablePWM( outputHardware.ThrottleSwitch, false );

            // Select the proper Frequency Channel
            _outputChannel = outputHardware.ThrottleOpenDrain;
        }
        else
        {
            // Push-Pull Output - Configure the PWM & AAC Hardware
            // This is un-used in Push-Pull...
            // The CCU does not have an open drain
            if ( outputHardware.ThrottleOpenDrain != (HWMap::PWMChannel) HWMap::ChannelNone )
            {
                HAL::EnablePWM( outputHardware.ThrottleOpenDrain, false );
            }

            // The AAC can either be directly controlled by software or be hardware controlled
            // and have the mode and range set
            if ( outputHardware.OutputIsAAC &&
                ( outputHardware.AACThrottleOutput != HWMap::ChannelNone ) )
            {
                // Set-up the AAC
                // PENDING:(WLF:) We should really check that the AAC is configured to our exact
                // output voltage and if not, adjust the Throttle1 DAC output accordingly...
                (void) HAL::ConfigureAACOutput( outputHardware.AACThrottleOutput, outputVoltage );
            }
            else
            {
                // Set to voltage mode. The actual voltage level is set using the DAC.
                HAL::SetPotentiometer( outputHardware.PotThrottleOutput, outputHardware.VoltageModePotValue );
            }

            // Select the proper Frequency Channel
            _outputChannel = outputHardware.ThrottleSwitch;
        }
        // We MUST have a valid '_outputChannel' here - it CANNOT be "ChannelNone"
        // Set-up Throttle to 'Idle' (Minimum)
        // NOTE:- At this point '_output" is 'Error', so CalculateFrequency() will select an appropriate minimum.
        HAL::SetPWMFrequency( _outputChannel, CalculateFrequency() );
        HAL::SetPWMDutyCycle( _outputChannel, CalculateDutyCycle() );

        // Set-up the DAC and AAC
        SetDACandAAC();

        // Finally, turn the correct PWM ON
        HAL::EnablePWM( _outputChannel, true );

        // Finally, Finally, turn OFF the bias so that we have control on the output driver.
        if ( _OutputHardware.ThrottleBiasOn != HWMap::ChannelNone )
        {
            (void) HamJet::Drivers::HAL::WritePin( _OutputHardware.ThrottleBiasOn, false, true );
        }
    }
    // If Status is NOT OK - don't touch anything!
}

void ThrottleActuatorPulse::SetThrottle( HJTypes::PercentageUnipolar output )
{
    // Set-up the DAC and AAC - but don't bother about the PWM as that is uP internal...
    SetDACandAAC();

    // NOTE that there is no need to re-configure the AAC Output Range as the Driver
    // remembers it, and the 'Enable' command re-applies that same output configuration
    // to the device.
    // If this behaviour of the AACDriver ever changes, we should re-configure it here to
    // cope with the device resetting of its own accord

    if ( ( Status == ErrorOK ) && IsInRange( output ) )
    {
        _output = output;
    }
    else
    {
        _output = HJTypes::PercentageUnipolar::Error;
    }

    if ( TypeOfThrottle() == HJTypes::ThrottleType::Frequency )
    {
        uint32_t frequency = CalculateFrequency();
        HAL::SetPWMFrequency( _outputChannel, frequency );
    }
    else if ( TypeOfThrottle() == HJTypes::ThrottleType::PWM )
    {
        uint16_t dutyCycle = CalculateDutyCycle();
        HAL::SetPWMDutyCycle( _outputChannel, dutyCycle );
    }
    else
    {
        _DEBUG_ASSERT_INFO_( false, "Incorrect throttle type!" );
    }
}

void ThrottleActuatorPulse::UpdateFeedback( bool latchFaultIfPresent, bool selected )
{
    if ( selected )
    {
        if ( TypeOfThrottle() == HJTypes::ThrottleType::Frequency )
        {
            UpdateFrequencyFeedback( latchFaultIfPresent );
        }
        else if ( TypeOfThrottle() == HJTypes::ThrottleType::PWM )
        {
            UpdateDutyCycleFeedback( latchFaultIfPresent );
        }
        else
        {
            _DEBUG_ASSERT_INFO_( false, "Incorrect throttle type!" );
        }
    }
    else
    {
        // Cannot monitor feedback if not selected.
        _diagnostics.FrequencyFeedback = HJTypes::PercentageUnipolar::NotFitted;
        _diagnostics.DutyCycleFeedback = HJTypes::PercentageUnipolar::NotFitted;
        _feedback = HJTypes::Signal::NotFitted;
    }
}

void ThrottleActuatorPulse::SetDACandAAC()
{
    if ( _OutputHardware.OutputIsAAC )
    {
        // PENDING:(WLF:) For now, we assume Active HIGH PWM - so 10% duty cycle = 10% HIGH : 90% LOW.
        // This is what decides which DAC Channel is at 0 and which is at FSD.
        // At some point CJ thinks we will probably need to make this configurable...
        HAL::SetDAC( _OutputHardware.Throttle1, 0u );
        HAL::SetDAC( _OutputHardware.Throttle2, DACDriver::BaseFSD );

        // Only enable the AAC if we're in Push-Pull (NOT Open-Drain)
        HAL::EnableAAC( _OutputHardware.AACThrottleOutput, ( _outputChannel == _OutputHardware.ThrottleSwitch ) );
    }
    else
    {
        // PENDING:(WLF:) For now, we assume Active HIGH PWM - so 10% duty cycle = 10% HIGH : 90% LOW.
        // This is what decides which DAC Channel is at 0 and which is at FSD.
        // At some point CJ thinks we will probably need to make this configurable...
        HAL::SetDAC( _OutputHardware.Throttle1, 0u );
        uint16_t dacValue = Convert::ScaleToInteger<uint16_t>( _OutputVoltage,
                                                               Convert::ConstantTo<HJTypes::Voltage>( 0 ), _OutputHardware.VoltageModeMax,
                                                               0, DACDriver::BaseFSD );
        HAL::SetDAC( _OutputHardware.Throttle2, dacValue );
    }
}

uint16_t ThrottleActuatorPulse::CalculateDutyCycle() const
{
    HJTypes::PercentageUnipolar dutyCycle;

    if ( TypeOfThrottle() == HJTypes::ThrottleType::Frequency )
    {
        // Fixed Duty Cycle
        dutyCycle = _MinimumOutputDutyCycle;
    }
    else if ( !IsInRange( _output ) ||
              !IsInRange( _MinimumOutputDutyCycle ) ||
              !IsInRange( _MaximumOutputDutyCycle ) ||
              ( _MinimumOutputDutyCycle > _MaximumOutputDutyCycle ) )
    {
        // Set to the minimum configured Duty Cycle if possible, otherwise set to 0%
        bool minimumIsValid = IsInRange( _MinimumOutputDutyCycle ) && ( _MinimumOutputDutyCycle <= _MaximumOutputDutyCycle );
        dutyCycle = ( minimumIsValid ) ? _MinimumOutputDutyCycle : HJTypes::PercentageUnipolar( HJTypes::PercentageUnipolar::Minimum );
    }
    else
    {
        // Get the Duty Cycle in terms of the Parameter points...
        dutyCycle = Convert::ScaleToReducedRange<HJTypes::PercentageUnipolar>( _output, _MinimumOutputDutyCycle, _MaximumOutputDutyCycle );
    }

    uint16_t result = Convert::ScaleToInteger<uint16_t>( dutyCycle,
                                                         HJTypes::PercentageUnipolar( HJTypes::PercentageUnipolar::Minimum ),
                                                         HJTypes::PercentageUnipolar( HJTypes::PercentageUnipolar::Maximum ),
                                                         0u, PWMDriver::BaseFSD );
    return result;
}

uint32_t ThrottleActuatorPulse::CalculateFrequency() const
{
    HJTypes::Frequency frequency;

    if ( TypeOfThrottle() == HJTypes::ThrottleType::PWM )
    {
        // Fixed Frequency
        frequency = _MinimumOutputFrequency;
    }
    else if ( !IsInRange( _output ) ||
              !IsInRange( _MinimumOutputFrequency ) ||
              !IsInRange( _MaximumOutputFrequency ) ||
              ( _MinimumOutputFrequency > _MaximumOutputFrequency ) )
    {
        // Set to the minimum configured Frequency if possible, otherwise set to 0 Hz
        bool minimumIsValid = IsInRange( _MinimumOutputFrequency ) && ( _MinimumOutputFrequency <= _MaximumOutputFrequency );
        frequency = ( minimumIsValid ) ? _MinimumOutputFrequency : HJTypes::Frequency( HJTypes::Frequency::Minimum );
    }
    else
    {
        // Get the Frequency in terms of the Parameter points...
        frequency = Convert::ScaleTo<HJTypes::Frequency>( _output, _MinimumOutputFrequency, _MaximumOutputFrequency );
    }

    static_assert( HJTypes::Frequency::Scale == 1u, "ERROR: Incorrect assumption about HJTypes::Frequency - no longer matches PWMDriver scale." );
    // PWMDriver::SetFrequency() takes HERTZ - and HJTypes::Frequency is in HERTZ
    uint32_t result = static_cast<uint32_t>( frequency );
    return result;
}

void ThrottleActuatorPulse::UpdateFrequencyFeedback( bool latchFaultIfPresent )
{
    constexpr auto Tolerance = Convert::ConstantTo<HJTypes::Signal>( 5 );
    static_assert( Tolerance <= ( HJTypes::Signal::Maximum - HJTypes::Signal::NominalMaximum ),
        "Tolerance too large for type: OOR will not be detected." );

    auto expectedFeedback = Convert::TypeTo<HJTypes::Signal>( _output );

    uint32_t reading = 0;
    if ( ( Status == ErrorOK ) &&
        HAL::ReadPulseInFrequency( _MonitorHardware.PulseInMonitor, reading ) )
    {
        HJTypes::Frequency frequency = Convert::IntegerTo<HJTypes::Frequency>( reading );
        _diagnostics.FrequencyFeedback = frequency;
        _feedback = Convert::ScaleTo<HJTypes::Signal>( frequency, _MinimumOutputFrequency, _MaximumOutputFrequency );
    }
    else
    {
        _diagnostics.FrequencyFeedback = HJTypes::Frequency::Error;
    }

    const bool isWithinTolerance = IsWithinTolerance( expectedFeedback, _feedback, Tolerance );
    UpdateFeedbackFault( IsInRange( expectedFeedback ), isWithinTolerance, latchFaultIfPresent );
}

void ThrottleActuatorPulse::UpdateDutyCycleFeedback( bool latchFaultIfPresent )
{
    constexpr auto Tolerance = Convert::ConstantTo<HJTypes::Signal>( 20 );
    static_assert( Tolerance <= ( HJTypes::Signal::Maximum - HJTypes::Signal::NominalMaximum ),
        "Tolerance too large for type: OOR will not be detected." );

    auto expectedFeedback = Convert::TypeTo<HJTypes::Signal>( _output );

    // PWM duty cycle monitoring isn't accurate enough for HMI display due to hardware constraint.
    // We just echo back what we expect. Only use the monitored feedback for fault detection.
    _feedback = expectedFeedback;

    // Default to Error awaiting a successful reading
    HamJet::Types::HJTypes::Signal monitoredFeedback = HJTypes::Signal::Error;

    uint16_t reading = 0;
    if ( ( Status == ErrorOK ) && HAL::ReadPulseInDutyCycle( _MonitorHardware.PulseInMonitor, reading ) )
    {
        HJTypes::PercentageUnipolar dutyCycle = Convert::FractionTo<HJTypes::PercentageUnipolar>( reading * 100, PulseInDriver::BaseFSD );
        _diagnostics.DutyCycleFeedback = dutyCycle;
        monitoredFeedback = Convert::ScaleTo<HJTypes::Signal>( dutyCycle, _MinimumOutputDutyCycle, _MaximumOutputDutyCycle );
    }
    else
    {
        _diagnostics.DutyCycleFeedback = HJTypes::PercentageUnipolar::Error;
    }

    bool isWithinTolerance = IsWithinTolerance( expectedFeedback, monitoredFeedback, Tolerance );
    UpdateFeedbackFault( IsInRange( expectedFeedback ), isWithinTolerance, latchFaultIfPresent );
}