/// A named pipe implementation that is shared between the client and
/// server pipes. On Linux a pipe is a non-blocking AF_UNIX SOCK_STREAM socket (as used by .NET named pipes),
/// with each message prefixed by a 4 byte little-endian length.
///

// Includes
#include "HamRTime/Extensions/Comms/LinuxPipe.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <errno.h>
#include <stdio.h>
#include <string>
#include <time.h>
#include <sys/socket.h>

namespace HamJet {
namespace RTE {
namespace Comms
{
    // Constant data
    bool Pipe::Verbose = false;
    bool Pipe::VerboseMessages = false;
    const char Pipe::BaseName[] = "\\\\.\\pipe\\HJ.";
    const char Pipe::RootName[] = "\\\\.\\pipe";
    const char Pipe::DefaultBase[] = "\\HJ.";

    // Length-prefix framing; must match HamJet.IPC PipeFraming on the .NET side.
    static const uint32_t HeaderSize = 4;
    static const uint32_t MaxFrameSize = 1024 * 1024;

    // Logs a message sent (TX) or received (RX) on the pipe, as hex. Only used when VerboseMessages is set.
    static void LogMessage( const char* direction, const char* pipeName, const uint8_t* pbuffer, uint32_t count )
    {
        static const uint32_t MaxBytesLogged = 256;
        const uint32_t shown = count < MaxBytesLogged ? count : MaxBytesLogged;

        std::string hex;
        char byteText[4];
        for ( uint32_t i = 0; i < shown; i++ )
        {
            snprintf( byteText, sizeof( byteText ), "%02X ", pbuffer[i] );
            hex += byteText;
        }

        timespec now;
        clock_gettime( CLOCK_REALTIME, &now );
        tm local;
        localtime_r( &now.tv_sec, &local );

        printf( "%02d:%02d:%02d.%03d %s '%s' %u bytes: %s%s\n", local.tm_hour, local.tm_min, local.tm_sec,
                static_cast<int>( now.tv_nsec / 1000000 ), direction, pipeName != nullptr ? pipeName : "", count, hex.c_str(),
                count > shown ? "..." : "" );
    }

    /// The pdataHandler parameter is the owner of this pipe and is passed in so that Pipe::Dispatch can
    /// call the owner's DataHandler::Dispatch routine as a callback.
    ///
    Pipe::Pipe( DataHandler* pdataHandler )
        : _connected( false ), _pdataHandler( pdataHandler ), _rxEvent( nullptr ), _pipe( INVALID_HANDLE_VALUE ),
        _messageCount( 0 ), _readBuffer()
    {
    }

    Pipe::~Pipe()
    {
    }

    void Pipe::Read()
    {
        if ( _pipe == INVALID_HANDLE_VALUE )
        {
            return;
        }

        // Drain every pending chunk; the socket is non-blocking. Messages are length-prefixed
        // (4 byte little-endian), matching the .NET pipes (PipeFraming), as the socket is a byte stream.
        while ( true )
        {
            ssize_t got = recv( FileDescriptor(), _readBuffer, sizeof( _readBuffer ), MSG_DONTWAIT );

            if ( got > 0 )
            {
                _rxPending.insert( _rxPending.end(), _readBuffer, _readBuffer + got );

                size_t offset = 0;
                while ( _rxPending.size() - offset >= HeaderSize )
                {
                    uint32_t length = static_cast<uint32_t>( _rxPending[offset] ) |
                                      ( static_cast<uint32_t>( _rxPending[offset + 1] ) << 8 ) |
                                      ( static_cast<uint32_t>( _rxPending[offset + 2] ) << 16 ) |
                                      ( static_cast<uint32_t>( _rxPending[offset + 3] ) << 24 );
                    if ( length > MaxFrameSize )
                    {
                        // Corrupt stream
                        _rxPending.clear();
                        Restart();
                        return;
                    }
                    if ( _rxPending.size() - offset - HeaderSize < length )
                    {
                        break;
                    }

                    Dispatch( _rxPending.data() + offset + HeaderSize, length );
                    offset += HeaderSize + length;
                }
                _rxPending.erase( _rxPending.begin(), _rxPending.begin() + offset );
            }
            else if ( got == 0 )
            {
                // Peer closed the connection
                _rxPending.clear();
                Restart();
                break;
            }
            else
            {
                if ( errno == EINTR )
                {
                    continue;
                }
                if ( errno != EAGAIN && errno != EWOULDBLOCK )
                {
                    _rxPending.clear();
                    Restart();
                }
                break;
            }
        }
    }

    bool Pipe::Write( const uint8_t * pbuffer, uint32_t count )
    {
        if ( _pipe == INVALID_HANDLE_VALUE )
        {
            return false;
        }

        std::vector<uint8_t> frame( HeaderSize + count );
        frame[0] = static_cast<uint8_t>( count );
        frame[1] = static_cast<uint8_t>( count >> 8 );
        frame[2] = static_cast<uint8_t>( count >> 16 );
        frame[3] = static_cast<uint8_t>( count >> 24 );
        if ( count > 0 )
        {
            memcpy( frame.data() + HeaderSize, pbuffer, count );
        }

        if ( VerboseMessages )
        {
            LogMessage( "TX", PipeName(), pbuffer, count );
        }

        ssize_t sent = send( FileDescriptor(), frame.data(), frame.size(), MSG_NOSIGNAL | MSG_DONTWAIT );
        return sent == static_cast<ssize_t>( frame.size() );
    }

    void Pipe::Dispatch( uint8_t * pbuffer, uint32_t count )
    {
        _messageCount++;

        if ( VerboseMessages )
        {
            LogMessage( "RX", PipeName(), pbuffer, count );
        }

        if ( _pdataHandler != nullptr )
        {
            _pdataHandler->Dispatch( this, pbuffer, count );
        }
    }

}
}
}
