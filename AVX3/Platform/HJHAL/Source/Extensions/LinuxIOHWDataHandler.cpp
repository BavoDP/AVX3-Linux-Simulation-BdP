/// A DataHandler for Linux which uses a Pipe to send and receive Pipe Messages, and a list
/// of specific DataHandlers to notify of received Pipe Messages.
///
/// This is intended to multiplex several specific DataHandlers onto ONE Pipe with ONE Reactor
/// and ONE Thread for the Reactor.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/LinuxIOHWDataHandler.h"
#include "HamRTime/Extensions/Blocking/LinuxReactor.h"
#include "HamRTime/Extensions/Comms/LinuxClientPipe.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


// Local routines
namespace
{
    /// Run the reactor
    ///
    void RunIOHWReactor( void* arg )
    {
        Reactor* preactor = (Reactor*)arg;
        preactor->Run();
    }
}


namespace HamJet {
namespace Drivers
{

/// LinuxIOHWDataHandler Constructor
///
LinuxIOHWDataHandler::LinuxIOHWDataHandler( const char* ppipeName, ISettable& upEvent ) :
    _ppipe( nullptr ),
    _reactor(),
    _notConnected( true )
{
    // Check that we're given good values for the pipe, if not, we just won't use a pipe!
    if ( ppipeName != nullptr )
    {
        // Create Pipe and connect to Reactor
        _ppipe = new ClientPipe( ppipeName, this, &upEvent );
        _reactor.Add( _ppipe );

        // Start thread for the reactor
        uint32_t reactorThreadId;
        _reactorThread = CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)RunIOHWReactor, &_reactor, 0, &reactorThreadId );
    }
    _TRACE_ASSERT_( _ppipe != nullptr );
}

LinuxIOHWDataHandler::~LinuxIOHWDataHandler()
{
    // Stop the reactor thread
    _reactor.WaitStopped();
    CloseHandle( _reactorThread );
    delete _ppipe;
}


/// Called by Reactor when data received event is triggered
///
bool LinuxIOHWDataHandler::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
{
    for ( uint32_t i=0; i < _dataHandlers.Count(); i++ )
    {
        _dataHandlers.Item(i).Dispatch( psource, pbuffer, count );
    }

    return true;
}

void LinuxIOHWDataHandler::Connected( EventHandler* psource )
{
    for ( uint32_t i=0; i < _dataHandlers.Count(); i++ )
    {
        _dataHandlers.Item(i).Connected( psource );
    }
}

}
}
