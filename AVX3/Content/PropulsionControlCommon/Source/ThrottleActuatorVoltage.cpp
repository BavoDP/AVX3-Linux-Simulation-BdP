/// ThrottleActuatorVoltage is a Throttle Actuator for Voltage Throttles.
///

// Includes
#include "ThrottleActuatorVoltage.h"
#include "Utilities.h"

#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE;


// Class Implementation
using AVX3::ThrottleOutputHardware;
using AVX3::ThrottleMonitorHardware;
using AVX3::ThrottleActuatorVoltage;

bool ThrottleActuatorVoltage::ParametersAreSupported( HJTypes::Voltage closedThrottle,
                                                      HJTypes::Voltage wideOpenThrottle,
                                                      HWMap::AACChannel outputChannel )
{
    // "Maximum" and "Minimum" refer to *Throttle* - NOT Voltage.
    // It is perfectly acceptable to have Maximum Throttle at a lower Voltage than Minimum...
    HJTypes::Voltage highestVoltage = Convert::TypeTo<HJTypes::Voltage>( Math::Max( closedThrottle, wideOpenThrottle ) );
    return ( IsInRange( closedThrottle ) &&
             IsInRange( wideOpenThrottle ) &&
             ( closedThrottle != wideOpenThrottle ) &&
             ( ( outputChannel == HWMap::ChannelNone ) ||
               ( highestVoltage <= HAL::AACMaximumVoltage( outputChannel ) ) ) );
}


ThrottleActuatorVoltage::ThrottleActuatorVoltage( const ThrottleOutputHardware& outputHardware,
                                                  const ThrottleMonitorHardware& monitorHardware,
                                                  HJTypes::Voltage closedThrottle,
                                                  HJTypes::Voltage wideOpenThrottle ) :
    // Voltage Throttle Monitoring is good to go on startup
    ThrottleActuatorAmplitude( HJTypes::ThrottleType::Voltage,
                               false,
                               outputHardware,
                               monitorHardware,
                               closedThrottle,
                               wideOpenThrottle )
{
    // Voltage Throttle Actuators use a DAC in combination with an AAC that can output
    // one of a number of Voltage ranges (0-XX V) proportional to DAC 0-FSD.
    // The AAC can either be directly controlled by software or be hardware controlled
    // and have the mode and range set

    // We currently ALWAYS assume 0V minimum, and we need to record the actual maximum of
    // the range we get...
    _minimumAACValue = HJTypes::Voltage::Minimum;
    if ( outputHardware.OutputIsAAC &&
        ( outputHardware.AACThrottleOutput != HWMap::ChannelNone ) )
    {
        (void)HAL::ConfigureAACOutput( outputHardware.AACThrottleOutput, _maximumAACValue, false );
    }
    else
    {
        HAL::SetPotentiometer( outputHardware.PotThrottleOutput, outputHardware.VoltageModePotValue );
        _maximumAACValue = outputHardware.VoltageModeMax;
    }

    Status = ( ( Status == ErrorOK ) &&
               IsInRange( _minimumAACValue ) &&
               IsInRange( _maximumAACValue ) ) ? ErrorOK : ErrorInvalid;

}

void ThrottleActuatorVoltage::UpdateFeedback( bool latchFaultIfPresent, bool selected )
{
    // 5% Tolerance can be exceeded temporarily when quickly wiggling the levers, or during advanced controls,
    // which results in false positive faults.
    // Increasing to 10% solves that problem but is too high as to result in false negatives.
    // This is why the feedback fault uses a Leaky Bucket.
    constexpr auto Tolerance = Convert::ConstantTo<HJTypes::Signal>( 5 );
    static_assert( Tolerance <= ( HJTypes::Signal::Maximum - HJTypes::Signal::NominalMaximum ),
                    "Tolerance too large for type: OOR will not be detected." );

    auto expectedFeedback = Convert::TypeTo<HJTypes::Signal>( _output );

    // Default to Error awaiting a successful reading
    _feedback = HJTypes::Signal::Error;

    // NOTE: Feedback signals can be *monitored* simultaneously, BUT we shouldn't update the Fault Bucket unless we're SELECTED.
    // This stops a short on the Throttle output pins from 'healing' when we are switched to the other Throttle, which
    // will then be seen as 'OK' when we switch back (at least until the Leaky Bucket expires again) - which will clear all
    // 'Latched' Faults in the case of the Primary - which will then cause ping-ponging as the short switches from the
    // Primary to the Secondary and then back again...
    if ( HJTypes::VoltageBipolarLong reading{};
         ( Status == ErrorOK ) && HAL::ReadADC( _MonitorHardware.VoltageOutputMonitor, reading ) )
    {
        // NOTE that we can get a very small negative voltage if minimum throttle is at 0V.
        // `ScaleToVoltage()` will ignore this and return 0 V for a negative reading.
        // See Ticket #7571
        const auto feedbackVoltage = Utilities::ScaleToVoltage( reading, _MonitorHardware.VoltageOutputMonitorRHigh,
                                                                         _MonitorHardware.VoltageOutputMonitorRLow );
        _diagnostics.VoltageInternal = feedbackVoltage;
        _feedback = CalculateFeedbackValue( feedbackVoltage );
    }
    else
    {
        _diagnostics.VoltageInternal = HJTypes::Voltage::Error;
    }

    // See above - Feedback signals can be *monitored* simultaneously, BUT we shouldn't update the Fault Bucket unless we're SELECTED.
    if ( selected )
    {
        const bool isWithinTolerance = IsWithinTolerance( expectedFeedback, _feedback, Tolerance );
        UpdateFeedbackFault( IsInRange( expectedFeedback ), isWithinTolerance, latchFaultIfPresent );
    }
}

HJTypes::Signal ThrottleActuatorVoltage::CalculateFeedbackValue( HJTypes::Voltage voltage ) const
{
    HJTypes::Signal signal = HJTypes::Signal::Error;
    if ( IsInRange( voltage ) &&
        IsInRange( _MinimumOutputValue ) &&
        IsInRange( _MaximumOutputValue ) )
    {
        // Get the Signal in terms of the Parameter points:
        signal = Convert::ScaleTo<HJTypes::Signal>( voltage, _MinimumOutputValue, _MaximumOutputValue );
        if ( _IsInverted )
        {
            signal = HJTypes::Signal( HJTypes::Signal::NominalMaximum ) - signal;
        }
    }
    return signal;
}
