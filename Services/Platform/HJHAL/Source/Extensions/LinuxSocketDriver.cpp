///
/// An implementation of a socket driver for Linux, used for sending and receiving raw bytes
/// over a socket.
///

// Includes

#include "HJHAL/Extensions/LinuxSocketDriver.h"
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

using HamJet::Drivers::LinuxSocketDriver;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Diagnostics;

namespace HamJet {
    namespace Drivers
    {
        // Local routines

        /// LinuxSocketDriver Constructor
        ///
        LinuxSocketDriver::LinuxSocketDriver( const char* psocketName )
        {
            _socketHandle = -1;
            _socketFileDescriptor = -1;
            _psocketName = strdup( psocketName );
        }
        
        uint32_t LinuxSocketDriver::Fetch( uint8_t* pbuffer, uint32_t bufferSize, IFetchProcessFunctor& process )
        {
            if ( _socketFileDescriptor < 0 )
            {
                // No socket, so create it if required and open it.
                ConnectSocket();
            }

            int32_t count = 0;

            if ( _socketFileDescriptor >= 0 )
            {
                count = read( _socketFileDescriptor, pbuffer, bufferSize );
                if ( count == 0 )
                {
                    // End of file
                    CloseSocket();
                }
                else if ( count > 0 )
                {
                    process( pbuffer, count );
                }
                else
                {
                    // read returns -1 on error. We've opened in non-blocking mode, so it will set errno to EAGAIN indicating
                    // that the buffer is empty.
                    if ( errno != EAGAIN )
                    {
                        Trace::WriteLineIf( _Trace, "%s:%s unexpected read error %d", __FILE__, __FUNCTION__, errno );
                        CloseSocket();
                    }
                }
            }

            return count;
        }

        void LinuxSocketDriver::Send( uint8_t* pbuffer, uint32_t bufferSize, ISendProcessFunctor& process )
        {
            if ( _socketFileDescriptor < 0 )
            {
                ConnectSocket();
            }
            if ( _socketFileDescriptor >= 0 )
            {
                uint32_t count = process( pbuffer, bufferSize );

                int write_count = write( _socketFileDescriptor, pbuffer, count );
                if ( write_count == -1 )
                {
                    if ( errno != EAGAIN )
                    {
                        Trace::WriteLineIf( _Trace, "%s:%s unexpected write error %d", __FILE__, __FUNCTION__, errno );
                        CloseSocket();
                    }
                }
            }
        }

        void LinuxSocketDriver::Send( const uint8_t* pbuffer, uint32_t bufferSize )
        {
            if ( _socketFileDescriptor < 0 )
            {
                ConnectSocket();
            }
            if ( _socketFileDescriptor >= 0 )
            {
                int count = write( _socketFileDescriptor, pbuffer, bufferSize );
                if ( count == -1 )
                {
                    if ( errno != EAGAIN )
                    {
                        Trace::WriteLineIf( _Trace, "%s:%s unexpected write error %d", __FILE__, __FUNCTION__, errno );
                        CloseSocket();
                    }
                }
            }
        }

        bool LinuxSocketDriver::HasDataToFetch()
        {
            int n = 0;
            int32_t result = ioctl( _socketFileDescriptor, FIONREAD, &n );
            return ( ( result >= 0 ) && ( n > 0 ) );
        }

        int32_t LinuxSocketDriver::FileDescriptor() const
        {
            return _socketFileDescriptor;
        }

        void LinuxSocketDriver::CloseSocket()
        {
            Trace::WriteLineIf( _Trace, "%s:%s closing socket", __FILE__, __FUNCTION__ );

            close( _socketFileDescriptor );
            _socketFileDescriptor = -1;
        }
    }
}
