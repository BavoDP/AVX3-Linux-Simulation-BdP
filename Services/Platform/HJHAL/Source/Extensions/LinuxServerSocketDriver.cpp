///
/// An implementation of a Server Socket driver for Linux, used for sending and receiving raw bytes
/// over a socket.
///

// Includes

#include "HJHAL/Extensions/LinuxServerSocketDriver.h"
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

    /// LinuxServerSocketDriver Constructor
    ///
    LinuxServerSocketDriver::LinuxServerSocketDriver( const char* psocketName )
        : LinuxSocketDriver( psocketName )
    {
        // Connect the socket the first time
        ConnectSocket();
    }

    void LinuxServerSocketDriver::ConnectSocket()
    {
        struct sockaddr_un serverInfo;
        memset( &serverInfo, 0, sizeof( serverInfo ) );
        serverInfo.sun_family = AF_LOCAL;
        snprintf( serverInfo.sun_path, sizeof( serverInfo.sun_path ), "%s", _psocketName );

        if ( _psocketName == nullptr )
        {
            _DEBUG_ASSERT_( false );
        }
        else if ( _socketHandle < 0 )
        {
            _socketHandle = socket( serverInfo.sun_family, SOCK_STREAM | SOCK_NONBLOCK, 0 );
            if ( _socketHandle < 0 )
            {
                // failed to create socket
                perror( "Couldn't create socket" );
                _DEBUG_ASSERT_( false );
            }
            else
            {
                // If the connecting application crashes, the file descriptor won't be properly cleaned up.
                // Always try unlinking before binding to the socket will release the socket file
                // descriptor for reuse. Another method to achieve better 'cleanliness': Abstract Socket.
                // However, how well it will fit in our applications or any side effects are yet to be determined.
                if ( unlink( serverInfo.sun_path ) < 0 )
                {
                    perror( "Couldn't unlink socket" );
                }

                if ( bind( _socketHandle, ( const struct sockaddr* )&serverInfo, sizeof( serverInfo ) ) < 0 )
                {
                    // We must close the socket handle otherwise we'll leak a file descriptor every time we fail
                    perror( "Couldn't bind socket" );
                    close( _socketHandle );
                    _socketHandle = -1;
                }
                else
                {
                    listen( _socketHandle, 5 );
                    Trace::WriteLineIf( _Trace, "%s:%s socket opened: %s", __FILE__, __FUNCTION__, _psocketName );
                }
            }
        }
        else
        {
            // Carry on ...
        }

        // Set up all the stuff to get events from the IPCSignalHandler.
        if ( _socketHandle >= 0 )
        {
            if ( _socketFileDescriptor >= 0 )
            {
                // We must close the socket file otherwise we'll leak a file descriptor every time we reconnect
                close( _socketFileDescriptor );
            }

            struct sockaddr_un clientInfo;
            socklen_t clientLength;
            _socketFileDescriptor = accept( _socketHandle, ( struct sockaddr* )&clientInfo, &clientLength );
            if ( _socketFileDescriptor < 0 )
            {
                perror( "Accepting socket client" );
            }

            if ( fcntl( _socketFileDescriptor, F_SETOWN, getpid() ) != 0 )
            {
                // We must close the socket file otherwise we'll leak a file descriptor every time we fail
                close( _socketFileDescriptor );
                _socketFileDescriptor = -1;
                perror( "Setting socket owner" );
            }
            else
            {
                int32_t flags = fcntl( _socketFileDescriptor, F_GETFL );
                if ( (flags < 0) || (fcntl( _socketFileDescriptor, F_SETFL, flags | O_NONBLOCK ) < 0) )
                {
                    // We must close the socket file otherwise we'll leak a file descriptor every time we fail
                    perror( "Couldn't GET or SET socket file flags" );
                    close( _socketFileDescriptor );
                    _socketFileDescriptor = -1;
                }
                else
                {
                    LinuxIPCSignalHandler* psignalHandler = LinuxIPCSignalHandler::GetInstance();
                    if ( psignalHandler != nullptr )
                    {
                        if ( fcntl( _socketFileDescriptor, F_SETSIG, psignalHandler->Signal() ) != 0 )
                        {
                            // We must close the socket file otherwise we'll leak a file descriptor every time we fail
                            close( _socketFileDescriptor );
                            _socketFileDescriptor = -1;
                            perror( "Setting socket sigio" );
                        }
                        else
                        {
                            // Awl Dun!
                        }
                    }
                }
            }
        }
        else
        {
            // We must close the socket file otherwise we'll leak a file descriptor every time we fail
            close( _socketFileDescriptor );
            _socketFileDescriptor = -1;
        }
    }
}
}
