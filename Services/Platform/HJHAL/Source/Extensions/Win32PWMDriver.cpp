/// Win32 implementation of PWM Driver.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32PWMDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;


// Defines

// Class Implementation

/// Win32PWMDriver Constructor
///
Win32PWMDriver::Win32PWMDriver( uint16_t port, Win32PWMDataHandler& dataHandler )
    : PWMDriver(),
    _frequency( 0 ), _port( port ), _dataHandler( dataHandler )
{
    for ( uint8_t i = 0; i < _MaxChannels; i++ )
    {
        _settings[i].Enabled = false;
        _settings[i].DutyCycle = 0;
    }
}

bool Win32PWMDriver::Enable( uint16_t channel, bool enable )
{
    _DEBUG_ASSERT_( channel < _MaxChannels );
    if ( channel < _MaxChannels )
    {
        _settings[channel].Enabled = enable;
        _dataHandler.Write( _port, channel, _settings[channel].Enabled, _frequency, _settings[channel].DutyCycle );
        _status = ErrorNo::ErrorOK;
        return true;
    }
    _status = ErrorNo::ErrorIllegal;
    return false;
}

bool Win32PWMDriver::SetFrequency( uint32_t hertz )
{
    if ( MinFrequencyLimit <= hertz && hertz <= MaxFrequencyLimit )
    {
        _frequency = hertz;
        // Same Frequency applies to ALL Channels - write out to a mythical catch-all channel
        _dataHandler.Write( _port, UINT16_MAX, false, _frequency, 0u );
        _status = ErrorNo::ErrorOK;
        return true;
    }
    _status = ErrorNo::ErrorIllegal;
    return false;
}

bool Win32PWMDriver::SetDutyCycle( uint16_t channel, uint16_t dutyCycle )
{
    _DEBUG_ASSERT_( channel < _MaxChannels );
    if ( channel < _MaxChannels )
    {
        uint16_t scaledDutyCycle = (uint16_t)((uint32_t)dutyCycle * (uint32_t)FSD() / (uint32_t)BaseFSD);
        _settings[channel].DutyCycle = scaledDutyCycle;
        _dataHandler.Write( _port, channel, _settings[channel].Enabled, _frequency, _settings[channel].DutyCycle );
        _status = ErrorNo::ErrorOK;
        return true;
    }
    _status = ErrorNo::ErrorIllegal;
    return false;
}

bool Win32PWMDriver::Frequency( uint16_t channel, uint32_t& frequency )
{
    return _dataHandler.ReadFrequency( _port, channel, (uint16_t&)frequency );
}

bool Win32PWMDriver::DutyCycle( uint16_t channel, uint16_t& dutyCycle )
{
    _DEBUG_ASSERT_( channel < _MaxChannels );
    bool readOK = false;
    if ( channel < _MaxChannels )
    {
        uint16_t reading = 0;
        readOK = _dataHandler.ReadDutyCycle( _port, channel, reading );

        if ( readOK && ( reading <= FSD() ) )
        {
            reading = (uint16_t)( (uint32_t)reading * PWMDriver::BaseFSD / FSD() );
        }
    }
    return false;
}
