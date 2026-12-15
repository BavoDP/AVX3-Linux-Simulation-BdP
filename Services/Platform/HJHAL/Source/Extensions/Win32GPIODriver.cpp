/// Win32 implementation of GPIO Driver.
///
/// @file   Win32GPIODriver.cpp
/// @date   02/11/2015
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/Win32GPIODriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Diagnostics;


// Defines

// Class Implementation

/// Win32GPIODriver Constructor
///
Win32GPIODriver::Win32GPIODriver( uint16_t port, Win32Config* pconfigs, uint32_t nconfigs, Win32GPIODataHandler& dataHandler )
    : GPIODriver(),
    _nconfigs( nconfigs ), _port( port ), _dataHandler( dataHandler )
{
    _TRACE_ASSERT_( nconfigs < MaxPinsPerPort );
    memcpy( _configs, pconfigs, nconfigs * sizeof( Win32Config ) );
    memset( _activeStates, 0, sizeof( _activeStates ) );
    for ( uint32_t i = 0; i < _nconfigs; i++ )
    {
        if ( (pconfigs[i].Config & (Config::Type + Config::Initial)) == (Config::TypeOutput + Config::InitialHigh) )
        {
            _activeStates[i] = true;
        }
    }
}

///
/// @see    GPIODriver::Read()
///
bool Win32GPIODriver::Read( uint32_t pin, bool& reading )
{
    _DEBUG_ASSERT_( pin < _nconfigs );
    bool success = false;
    if ( pin < _nconfigs )
    {
        success = _dataHandler.Read( _port, pin, reading );
        _status = ErrorNo::ErrorOK;
    }
    else
    {
        _status = ErrorNo::ErrorIllegal;
    }
    return success;
}

///
/// @see    GPIODriver::Write()
///
bool Win32GPIODriver::Write( uint32_t pin, bool active )
{
    _DEBUG_ASSERT_( pin < _nconfigs );
    if ( pin < _nconfigs )
    {
        // Only write to Output Pins
        if ( (_configs[pin].Config & Config::Type) == Config::TypeOutput )
        {
            _activeStates[pin] = active;
            _dataHandler.Write( _port, pin, _activeStates[pin] );
            _status = ErrorNo::ErrorOK;
            return true;
        }
    }
    _status = ErrorNo::ErrorIllegal;
    return false;
}

bool Win32GPIODriver::WriteMultiple( const uint32_t* ppins, const bool* pstates, uint32_t count )
{
    bool success = true;
    for ( uint32_t i = 0; i < count; i++ )
    {
        if ( !Write( ppins[i], pstates[i] ) )
        {
            success = false;
        }
    }
    return success;
}

///
/// @see    GPIODriver::Toggle()
///
bool Win32GPIODriver::Toggle( uint32_t pin )
{
    _DEBUG_ASSERT_( pin < _nconfigs );
    if ( pin < _nconfigs )
    {
        // Only Toggle Output Pins
        if ( (_configs[pin].Config & Config::Type) == Config::TypeOutput )
        {
            _activeStates[pin] = !_activeStates[pin];
            _dataHandler.Write( _port, pin, _activeStates[pin] );
            _status = ErrorNo::ErrorOK;
            return true;
        }
    }
    _status = ErrorNo::ErrorIllegal;
    return false;
}
