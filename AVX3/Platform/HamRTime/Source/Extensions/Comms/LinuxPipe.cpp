/// A named pipe implementation that is shared between the client and
/// server pipes. On Linux a pipe is a non-blocking AF_UNIX SOCK_SEQPACKET socket,
/// which (like a Windows message-mode pipe) preserves message boundaries.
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
    const char Pipe::BaseName[] = "\\\\.\\pipe\\HJ.";
    const char Pipe::RootName[] = "\\\\.\\pipe";
    const char Pipe::DefaultBase[] = "\\HJ.";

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

        // Drain every pending message; the socket is non-blocking.
        while ( true )
        {
            ssize_t got = recv( FileDescriptor(), _readBuffer, sizeof( _readBuffer ), MSG_DONTWAIT );

            if ( got > 0 )
            {
                Dispatch( _readBuffer, static_cast<uint32_t>( got ) );
            }
            else if ( got == 0 )
            {
                // Peer closed the connection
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

        ssize_t sent = send( FileDescriptor(), pbuffer, count, MSG_NOSIGNAL | MSG_DONTWAIT );
        return sent == static_cast<ssize_t>( count );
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
