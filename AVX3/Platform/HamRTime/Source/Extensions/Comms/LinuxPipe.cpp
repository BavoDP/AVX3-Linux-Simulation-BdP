/// A named pipe implementation that is shared between the client and
/// server pipes. On Linux a pipe is a non-blocking AF_UNIX SOCK_STREAM socket (as used by .NET named pipes),
/// with each message prefixed by a 4 byte little-endian length.
///

// Includes
#include "HamRTime/Extensions/Comms/LinuxPipe.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <errno.h>
#include <sys/socket.h>

namespace HamJet {
namespace RTE {
namespace Comms
{
    // Constant data
    bool Pipe::Verbose = false;
    const char Pipe::BaseName[] = "\\\\.\\pipe\\HJ.";
    const char Pipe::RootName[] = "\\\\.\\pipe";
    const char Pipe::DefaultBase[] = "\\HJ.";

    // Length-prefix framing; must match HamJet.IPC PipeFraming on the .NET side.
    static const uint32_t HeaderSize = 4;
    static const uint32_t MaxFrameSize = 1024 * 1024;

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

        ssize_t sent = send( FileDescriptor(), frame.data(), frame.size(), MSG_NOSIGNAL | MSG_DONTWAIT );
        return sent == static_cast<ssize_t>( frame.size() );
    }

    void Pipe::Dispatch( uint8_t * pbuffer, uint32_t count )
    {
        _messageCount++;

        if ( _pdataHandler != nullptr )
        {
            _pdataHandler->Dispatch( this, pbuffer, count );
        }
    }

}
}
}
