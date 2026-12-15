/// Win32 implementation of a Win32ConstantCurrent Driver.
/// Currently just prints the current demand to the console
///

// Includes
#include "HJHAL/Extensions/Win32ConstantCurrentDriver.h"

#include <HamRTime/Diagnostics/Trace.h>

#include <stdint.h>
#include <cstring>

using namespace HamJet::RTE::Diagnostics;


// Functions

namespace HamJet::Drivers
{

Win32ConstantCurrentDriver::Win32ConstantCurrentDriver( const char* name, uint16_t port, Win32ConstantCurrentDataHandler& dataHandler ) :
    _callback( this, &Win32ConstantCurrentDriver::DisplayDemand ),
    _timer( _callback ),
    _port( port ),
    _dataHandler( dataHandler )
{
    for ( uint8_t iChan = 0; iChan < _NumChannels; iChan++ )
    {
        _demands[iChan].CurrentDemand = _MinCurrent;
        _demands[iChan].DitherEnabled = false;
        _demands[iChan].DitherAmplitude = 0;
    }
    _name = _strdup( name );
    _timer.StartPeriodic( _displayInterval );
}

/// Set the current demand
///
/// @param  iX     Current demand on X solenoid
/// @param  iY     Current demand on Y solenoid
///
/// PENDING (NE) - these should be Current type
ErrorNo Win32ConstantCurrentDriver::SetCurrentDemand( uint16_t channel, uint16_t milliAmps )
{
    _TRACE_ASSERT_( channel < _NumChannels );
    _demands[channel].CurrentDemand = milliAmps;
    _dataHandler.Write( _port, channel, milliAmps );

    return ErrorOK;
}

void Win32ConstantCurrentDriver::SetDitherEnabled( uint16_t channel, bool enable )
{
    _TRACE_ASSERT_( channel < _NumChannels );
    _demands[channel].DitherEnabled = enable;
}

void Win32ConstantCurrentDriver::SetDitherAmplitude( uint16_t channel, uint16_t peakToPeakMilliAmps )
{
    _TRACE_ASSERT_( channel < _NumChannels );
    _demands[channel].DitherAmplitude = peakToPeakMilliAmps;
}

ErrorNo Win32ConstantCurrentDriver::GetChannelProperty( uint16_t channel, ChannelProperty property, uint16_t& out )
{
    _TRACE_ASSERT_( channel < _NumChannels );
    ErrorNo error = ErrorOK;

    if ( property == ChannelProperty::MeasuredCurrent )
    {
        out = _demands[channel].CurrentDemand;
    }
    else if ( property == ChannelProperty::DitherEnabled )
    {
        out = _demands[channel].DitherEnabled;
    }
    else if ( property == ChannelProperty::DitherAmplitude )
    {
        out = _demands[channel].DitherAmplitude;
    }
    else if ( property == ChannelProperty::MinimumCurrent )
    {
        out = _MinCurrent;
    }
    else if ( property == ChannelProperty::MaximumCurrent )
    {
        out = _MaxCurrent;
    }
    else
    {
        // Not implemented
        _TRACE_ASSERT_( false );
    }
    return error;
}


void Win32ConstantCurrentDriver::DisplayDemand()
{
    if ( _Trace )
    {
        Trace::Print( "ConstantCurrentDemand %s:", _name );
        for ( uint_fast8_t iChan = 0; iChan < _NumChannels; iChan++ )
        {
            Trace::Print( " Chan %u:", iChan );
            Trace::Print( "  Current = %u mA", _demands[iChan].CurrentDemand );
            Trace::Print( "  Dither Enabled = %s", _demands[iChan].DitherEnabled ? "True" : "False" );
            Trace::Print( "  Dither Ampl. = %u mA", _demands[iChan].DitherAmplitude );
        }
        Trace::WriteLine( "" );
    }
}

}
// namespace HamJet::Drivers
