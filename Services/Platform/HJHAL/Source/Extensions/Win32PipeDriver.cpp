///
/// An implementation of a pipe driver for Win32, used for sending and receiving raw bytes
/// over a named pipe.
///
/// @file   Win32PipeDriver.cpp
/// @date   18/08/2016
///

// Includes
#include <windows.h>

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJHAL/Extensions/Win32PipeDriver.h"

// Defines

// Types

// External data

// Local data

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace Drivers
{
// Local routines
void RunPipeReactor( void * arg );

/// Win32PipeDriver Constructor
///
/// Note that these pipe drivers configure the pipe for Byte ReadMode
///
Win32PipeDriver::Win32PipeDriver( const char* ppipeName,
    ISettable* prxEvent,
    HamJet::RTE::Comms::ClientPipe::ReadMode mode ) :
    _pipe( ppipeName, this, nullptr, mode ),
    _prxEvent(prxEvent)

{
    // Create pipe driver and reactor
    _preactor = new Reactor();

    _preactor->Add( &_pipe );

    StartReactor();

} // Win32PipeDriver

Win32PipeDriver::~Win32PipeDriver()
{
    // Stop the reactor thread
    _preactor->WaitStopped();

    CloseHandle( _reactorThread );

} // ~Win32PipeDriver

uint32_t Win32PipeDriver::Read( uint8_t* pbuffer, uint32_t count )
{
    uint8_t got = 0;
    while ( _rxReadPos != _rxWritePos && got < count )
    {
        pbuffer[got] = _rxBuffer[_rxReadPos];
        got++;
        _rxReadPos++;
        if ( _rxReadPos >= _RxBuffSize )
        {
            _rxReadPos = 0;
        }
    }
    return got;
}

uint32_t Win32PipeDriver::Write( const uint8_t* pbuffer, uint32_t count )
{
    return _pipe.Write( pbuffer, count );
}

void Win32PipeDriver::Flush()
{
    // Do nothing
}

bool Win32PipeDriver::HasReceiveData()
{
    return ( _rxReadPos != _rxWritePos );
}

bool Win32PipeDriver::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
{
    // Write the bytes into our local buffer
    for ( uint8_t i = 0; i < count; i++ )
    {
        if ( ( ( _rxWritePos == _RxBuffSize ) && ( _rxReadPos == 0 ) ) ||
            ( _rxWritePos == ( _rxReadPos - 1 ) ) )
        {
            // Advancing the write position would overrun the read position,
            // we're reading slower than we're receiving.
            // Drop the rest of the bytes
            break;
        }
        _rxBuffer[_rxWritePos++] = pbuffer[i];
        if ( _rxWritePos >= _RxBuffSize )
        {
            _rxWritePos = 0;
        }
    }
    // Set the event to notify that we've received data
    ISettable::SafeSet( _prxEvent );
    return true;

}

void Win32PipeDriver::StartReactor()
{
    // Start thread for the reactor
    DWORD reactorThreadId;
    _reactorThread = CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)RunPipeReactor, _preactor, 0, &reactorThreadId );
}

void RunPipeReactor( void * arg )
{
    Reactor * preactor = (Reactor *)arg;

    preactor->Run();

}

} // namespace Drivers
} // namespace HamJet
