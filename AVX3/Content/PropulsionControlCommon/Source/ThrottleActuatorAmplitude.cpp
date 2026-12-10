/// A base class containing common "Amplitude" Throttle functionality.
///

// Includes
#include "ThrottleActuatorAmplitude.h"
#include "Utilities.h"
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
using AVX3::ThrottleActuatorAmplitude;

template<typename T>
ThrottleActuatorAmplitude<T>::ThrottleActuatorAmplitude( HJTypes::ThrottleType throttleType,
                                                         bool ignoreFaultsUntilFirstGoodReading,
                                                         const ThrottleOutputHardware& outputHardware,
                                                         const ThrottleMonitorHardware& monitorHardware,
                                                         T closedThrottle, T wideOpenThrottle ) :
    ThrottleActuator( throttleType, ignoreFaultsUntilFirstGoodReading, outputHardware, monitorHardware ),
    _IsInverted( ( closedThrottle > wideOpenThrottle ) ),
    _MinimumOutputValue( Math::Min( closedThrottle, wideOpenThrottle ) ),
    _MaximumOutputValue( Math::Max( closedThrottle, wideOpenThrottle ) ),
    // These will get over-written with the ACTUAL values when we configure the AAC
    _minimumAACValue( Math::Min( closedThrottle, wideOpenThrottle ) ),
    _maximumAACValue( Math::Max( closedThrottle, wideOpenThrottle ) )
{
    _DEBUG_ASSERT_( _OutputHardware.IsValid() );

    Status = ( _OutputHardware.IsValid() &&
               monitorHardware.IsValid( TypeOfThrottle() ) &&
               IsInRange( _MinimumOutputValue ) &&
               IsInRange( _MaximumOutputValue ) &&
               ( _MinimumOutputValue != _MaximumOutputValue ) ) ? ErrorOK : ErrorInvalid;

    HAL::SetPWMDutyCycle( _OutputHardware.ThrottleSwitch, 0 );
    if ( outputHardware.ThrottleOpenDrain != ( HWMap::PWMChannel )HWMap::ChannelNone )
    {
        HAL::SetPWMDutyCycle ( _OutputHardware.ThrottleOpenDrain, 0 );
    }
}

template<typename T>
void ThrottleActuatorAmplitude<T>::SetThrottle( HJTypes::PercentageUnipolar output )
{
    HAL::EnablePWM( _OutputHardware.ThrottleSwitch, true );
    if ( _OutputHardware.ThrottleOpenDrain != ( HWMap::PWMChannel )HWMap::ChannelNone )
    {
        HAL::EnablePWM ( _OutputHardware.ThrottleOpenDrain, true );
    }

    // Never drive the throttle to anything other than Minimum when the Status is not OK.
    if ( IsInRange( output ) && ( Status == ErrorNo::ErrorOK ) )
    {
        _output = output;
    }
    else
    {
        _output = HJTypes::PercentageUnipolar::Error;
    }

    if ( _OutputHardware.Throttle1 != ( HWMap::DACChannel )HWMap::ChannelNone )
    {
        // Set the Output in terms of the Parameter points:
        T value = Convert::ScaleTo( _output, _MinimumOutputValue, _MaximumOutputValue,
                                    _IsInverted, ClosedThrottleValue() );
        uint16_t dacValue = Convert::ScaleToInteger<uint16_t>( value, _minimumAACValue, _maximumAACValue, 0, DACDriver::BaseFSD );
        HAL::SetDAC( _OutputHardware.Throttle1, dacValue );
        // Throttle 1 is the DAC Output selected by the Throttle Switch. Set Throttle 2 to be the same to remove
        // any chance of Throttle 'glitches' if the switch unexpectedly switches.
        // See #8780 (http://hamctl/trac/ticket/8780)
        if ( _OutputHardware.Throttle2 != ( HWMap::DACChannel )HWMap::ChannelNone )
        {
            HAL::SetDAC( _OutputHardware.Throttle2, dacValue );
        }
    }

    // Enable the output after setting the DAC value
    // This is so on reset we don't drive the Throttle until we've set the new value
    // The AAC can either be directly controlled by software or be hardware controlled
    // and have the mode and range set
    if ( _OutputHardware.OutputIsAAC &&
         _OutputHardware.AACThrottleOutput != HWMap::ChannelNone )
    {
        // Even though enabling the AAC can fail, and the AAC can in fact detect some faults,
        // we rely on our own Throttle Monitoring. Therefore ignore the AAC result.
        ( void )HAL::EnableAAC( _OutputHardware.AACThrottleOutput, true );
        // NOTE that there is no need to re-configure the AAC Output Range as the Driver
        // remembers it, and the 'Enable' command re-applies that same output configuration
        // to the device.
        // If this behaviour of the AACDriver ever changes, we should re-configure it here to
        // cope with the device resetting of its own accord.
        // For ThrottleActuatorAmplitude, we would have to do this through the particular
        // Current/Voltage specialisation...
    }

    // Turn OFF the bias so that we have control on the output driver.
    // This is done at the end to ensure we have bias up until throttle has been set.
    if ( _OutputHardware.ThrottleBiasOn != HWMap::ChannelNone )
    {
        (void) HamJet::Drivers::HAL::WritePin( _OutputHardware.ThrottleBiasOn, false, true );
    }
}

template<typename T>
T ThrottleActuatorAmplitude<T>::ClosedThrottleValue() const
{
    T actualMinimum = _IsInverted ? _MaximumOutputValue : _MinimumOutputValue;
    // ErrorInvalid is set when the constructor sees a bad configuration - In this case we can't trust ANYTHING so just set absolute Minimum
    // for the <T> Type and hope for the best...
    return ( Status == ErrorNo::ErrorOK ) ? actualMinimum : T( T::Minimum );
}


namespace AVX3
{
    // Explicit Instantiations:
    template class ThrottleActuatorAmplitude<HJTypes::Voltage>;
    template class ThrottleActuatorAmplitude<HJTypes::CurrentUltraLow>;
}
