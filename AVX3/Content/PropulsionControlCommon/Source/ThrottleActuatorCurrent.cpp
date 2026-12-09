/// A Current Throttle Actuator
///

// Includes
#include "ThrottleActuatorCurrent.h"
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
using AVX3::ThrottleActuatorCurrent;


bool ThrottleActuatorCurrent::ParametersAreSupported( HJTypes::CurrentUltraLow closedThrottle,
                                                      HJTypes::CurrentUltraLow wideOpenThrottle,
                                                      HWMap::AACChannel outputChannel )
{
    // "Maximum" and "Minimum" refer to *Throttle* - NOT Current.
    // It is perfectly acceptable to have Maximum Throttle at a lower Current than Minimum...
    HJTypes::CurrentUltraLow highestCurrent = Math::Max<HJTypes::CurrentUltraLow>( closedThrottle, wideOpenThrottle );
    return ( IsInRange( closedThrottle ) &&
             IsInRange( wideOpenThrottle ) &&
             ( closedThrottle != wideOpenThrottle ) &&
             ( ( outputChannel == HWMap::ChannelNone ) ||
               ( highestCurrent <= HAL::AACMaximumCurrent( outputChannel ) ) ) );
}


ThrottleActuatorCurrent::ThrottleActuatorCurrent( const ThrottleOutputHardware& outputHardware,
                                                  const ThrottleMonitorHardware& monitorHardware,
                                                  HJTypes::CurrentUltraLow closedThrottle,
                                                  HJTypes::CurrentUltraLow wideOpenThrottle,
                                                  HamJet::Types::HJTypes::ResistanceVeryLow shuntResistance ) :
    // Current Throttle Actuators will read an open-circuit from the ECU until the engine is started,
    // so ignore any faults until the first valid reading, or until the Engine is started, whichever is sooner.
    // http://hamctl/trac/ticket/7555
    ThrottleActuatorAmplitude( HJTypes::ThrottleType::Current,
                               true,
                               outputHardware,
                               monitorHardware,
                               closedThrottle,
                               wideOpenThrottle ),
    _ThrottleMonitorRShunt( shuntResistance )
{
    // Current Throttle Actuators use a DAC in combination with an AAC that can output
    // one of a number of Current ranges (X-YY mA) proportional to DAC 0-FSD.
    // We need to record the actual minimum & maximum of the range we get...
    // The AAC can either be directly controlled by software or be hardware controlled
    // and have the mode and range set
    if ( outputHardware.OutputIsAAC &&
         ( outputHardware.AACThrottleOutput != HWMap::ChannelNone ) )
    {
        (void)HAL::ConfigureAACOutput( outputHardware.AACThrottleOutput, _minimumAACValue, _maximumAACValue );
    }
    else
    {
        HAL::SetPotentiometer( outputHardware.PotThrottleOutput, outputHardware.CurrentModePotValue );
        _minimumAACValue = outputHardware.CurrentModeMin;
        _maximumAACValue = outputHardware.CurrentModeMax;
    }
    Status = ( ( Status == ErrorOK ) &&
               IsInRange( _minimumAACValue ) &&
               IsInRange( _maximumAACValue )) ? ErrorOK : ErrorInvalid;

}

void ThrottleActuatorCurrent::UpdateFeedback( bool latchFaultIfPresent, bool selected )
{
    // See comment below on the resistance.
    // Current throttle monitoring tolerance defined as +/- 20% since ticket #7420
    constexpr auto Tolerance = Convert::ConstantTo<HJTypes::Signal>( 20 );
    static_assert( Tolerance <= ( HJTypes::Signal::Maximum - HJTypes::Signal::NominalMaximum ),
                   "Tolerance too large for type: OOR will not be detected." );

    if ( selected )
    {
        auto expectedFeedback = Convert::TypeTo<HJTypes::Signal>( _output );
        // Current throttle monitoring isn't accurate enough for HMI display due to hardware constraint.
        // We just echo back what we expect. Only use the monitored feedback for fault detection.
        _feedback = expectedFeedback;

        // Default to Error awaiting a successful reading
        HamJet::Types::HJTypes::Signal monitoredFeedback = HJTypes::Signal::Error;
        bool isOpenCircuit = false;

        if ( HJTypes::VoltageBipolarLong lowSideReading{}, highSideReading{};
             ( Status == ErrorOK ) && HAL::ReadADC( _MonitorHardware.VoltageOutputMonitor, lowSideReading ) &&
                                      HAL::ReadADC( _MonitorHardware.VoltageReferenceMonitor, highSideReading ) )
        {
            const auto lowSideFeedbackVoltage = Utilities::ScaleToVoltage( lowSideReading, _MonitorHardware.VoltageOutputMonitorRHigh,
                                                                                           _MonitorHardware.VoltageOutputMonitorRLow );
            const auto highSideFeedbackVoltage = Utilities::ScaleToVoltage( highSideReading, _MonitorHardware.VoltageReferenceMonitorRHigh,
                                                                                             _MonitorHardware.VoltageReferenceMonitorRLow );
            const auto actualFeedbackV = HJTypes::Voltage{ (HJTypes::Voltage::BaseT)( highSideFeedbackVoltage.BaseValue() - lowSideFeedbackVoltage.BaseValue() ) };

            // Ticket: http://hamctl/trac/ticket/9994
            // When the the throttle's current loop is open circuit, the (AD5751) current driver will be
            // unable to meet its demand and will drive the Iout pin to the 14.7 V rail.
            // We detect an open circuit condition when the low side of our 100Ohm monitoring resistor
            // has floated above the ADC upper range, meaning the ADC reads Full Scale (typically 10 V).
            // The open circuit condition generates a ThrottleActuator fault.
            HJTypes::VoltageBipolarLong lowSideFullScale = HAL::FullScaleVoltage( _MonitorHardware.VoltageOutputMonitor );
            isOpenCircuit = lowSideReading.IsInRange() && lowSideFullScale.IsInRange() &&
                            lowSideReading == lowSideFullScale;

            // PENDING: Resistance varies over temperature ~6% from -30 to 80C. As a result of this,
            //          feedback tolerance is much bigger than usual unless we can come up with a linear ratio to close the gap.
            HJTypes::ResistanceVeryLow totalResistance = HJTypes::ResistanceVeryLow::NotFitted;
            if ( IsInRange( _ThrottleMonitorRShunt) )
            {
                totalResistance = _ThrottleMonitorRShunt + Convert::IntegerTo<HJTypes::ResistanceVeryLow>( 10 );
            }
            HJTypes::CurrentUltraLow current = Utilities::VoltageTo<HJTypes::CurrentUltraLow>( actualFeedbackV,
                                                                                               totalResistance );

            _diagnostics.CurrentInternal = current;
            monitoredFeedback = Convert::ScaleTo<HJTypes::Signal>( current, _MinimumOutputValue, _MaximumOutputValue );
        }
        else
        {
            _diagnostics.CurrentInternal = HJTypes::CurrentUltraLow::Error;
        }

        const bool isWithinTolerance = IsWithinTolerance( expectedFeedback, monitoredFeedback, Tolerance );
        UpdateFeedbackFault( IsInRange( expectedFeedback ), isWithinTolerance && !isOpenCircuit, latchFaultIfPresent );
    }
    else
    {
        // Cannot monitor feedback if not selected.
        _diagnostics.CurrentInternal = HJTypes::CurrentUltraLow::NotFitted;
        _feedback = HJTypes::Signal::NotFitted;
    }
}