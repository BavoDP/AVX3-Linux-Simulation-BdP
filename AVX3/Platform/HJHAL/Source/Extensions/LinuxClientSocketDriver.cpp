///
/// An implementation of a Client Socket driver for Linux, used for sending and receiving raw bytes
/// over a socket.
///

// Includes

#include "HJHAL/Extensions/LinuxClientSocketDriver.h"
#include "HJHAL/Extensions/LinuxIPCSignalHandler.h"
#include "HamRTime/Compatibility.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include <stdio.h>
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <sys/un.h>
#include <fcntl.h>
#include <signal.h>

// Defines

// Types

// External data

// Local data

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
namespace Drivers
{
    // Local routines

    /// LinuxClientSocketDriver Constructor
    ///
    LinuxClientSocketDriver::LinuxClientSocketDriver( const char* psocketName )
        : LinuxSocketDriver( psocketName )
    {
        // Connect the socket the first time
        ConnectSocket();
    }

    void LinuxClientSocketDriver::ConnectSocket()
    {
        if ( _psocketName == nullptr )
        {
            _DEBUG_ASSERT_( false );
        }
        else
        {
            struct sockaddr_un serverInfo;
            memset( &serverInfo, 0, sizeof( serverInfo ) );
            serverInfo.sun_family = AF_LOCAL;
            snprintf( serverInfo.sun_path, sizeof( serverInfo.sun_path ), "%s", _psocketName );
            _socketHandle = socket( AF_LOCAL, SOCK_STREAM | SOCK_NONBLOCK, 0 );
            if ( _socketHandle < 0 )
            {
                // failed to create socket
                perror( "Couldn't create socket" );
                _DEBUG_ASSERT_( false );
            }
            else
            {
                if ( connect( _socketHandle, ( const struct sockaddr* )&serverInfo, sizeof( serverInfo ) ) < 0 )
                {
                    // We must close the socket handle otherwise we'll leak a file descriptor every time we fail
                    close( _socketHandle );
                    _socketHandle = -1;
                }
                else
                {
                    Trace::WriteLineIf( _Trace, "%s:%s socket opened: %s", __FILE__, __FUNCTION__, _psocketName );
                }
            }
        }

        // Set up all the stuff to get events from the IPCSignalHandler.
        if ( _socketHandle >= 0 )
        {
            if ( _socketFileDescriptor >= 0 )
            {
                // We must close the socket file otherwise we'll leak a file descriptor every time we reconnect
                close( _socketFileDescriptor );
            }

            _socketFileDescriptor = _socketHandle;

            int32_t fcntlResult = fcntl( _socketFileDescriptor, F_SETOWN, getpid() );
            if ( fcntlResult != 0 )
            {
                // We must close the socket file otherwise we'll leak a file descriptor every time we fail
                close( _socketFileDescriptor );
                _socketFileDescriptor = -1;
                perror( "Setting socket owner" );
            }

            LinuxIPCSignalHandler* psignalHandler = LinuxIPCSignalHandler::GetInstance();
            if ( psignalHandler != nullptr )
            {
                fcntlResult = fcntl( _socketFileDescriptor, F_SETSIG, psignalHandler->Signal() );
                if ( fcntlResult != 0 )
                {
                    // We must close the socket file otherwise we'll leak a file descriptor every time we fail
                    close( _socketFileDescriptor );
                    _socketFileDescriptor = -1;
                    perror( "Setting socket sigio" );
                }
            }
        }
    }
}
}
