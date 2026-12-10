/// A client pipe that automatically connects and maintains the
/// connection to a server pipe.
///

// Includes
#include "HamRTime/Extensions/Comms/LinuxClientPipe.h"
#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include <errno.h>
#include <string.h>
#include <string>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Diagnostics;

namespace
{
    /// Maps a Windows-style pipe name (\\.\pipe\HJ.xyz) to a Unix domain socket path.
    std::string SocketPathFor( const char* name )
    {
        const char* pleaf = strrchr( name, '\\' );
        return std::string( "/tmp/" ) + ( pleaf != nullptr ? pleaf + 1 : name ); //TODO make sure this is OK, AI chose this
    }
}

namespace HamJet::RTE::Comms
{
    ClientPipe::ClientPipe(const char* name, DataHandler* pdataHandler, ISettable* pupEvent, ReadMode mode/*=ReadMode::MessageMode*/ )
        : Pipe(pdataHandler), _connectFailureCount( 0 ), _pupEvent( pupEvent )
    {
        _name = strdup(name);
        _mode = static_cast<uint32_t>(mode);
    }

    ClientPipe::~ClientPipe()
    {
        Close();
        free( _name );
    }

    void ClientPipe::Restart()
    {
        Close();
        Connect();
    }

    void ClientPipe::Close()
    {
        if ( _pipe != INVALID_HANDLE_VALUE )
        {
            close( FileDescriptor() );
            _pipe = INVALID_HANDLE_VALUE;
        }

        _connected = false;
    }

    void ClientPipe::Connect()
    {
        Close();

        int fd = socket( AF_UNIX, SOCK_SEQPACKET | SOCK_NONBLOCK | SOCK_CLOEXEC, 0 );
        int error = errno;
        if ( fd >= 0 )
        {
            sockaddr_un addr = {};
            addr.sun_family = AF_UNIX;
            strncpy( addr.sun_path, SocketPathFor( _name ).c_str(), sizeof( addr.sun_path ) - 1 );

            if ( connect( fd, reinterpret_cast<sockaddr*>( &addr ), sizeof( addr ) ) == 0 )
            {
                _pipe = reinterpret_cast<void*>( static_cast<intptr_t>( fd ) );
            }
            else
            {
                error = errno;
                close( fd );
            }
        }

        if ( _pipe != INVALID_HANDLE_VALUE )
        {
            Trace::WriteLineIf( _TraceOn, "Connected to pipe %s\r\n", _name );

            if ( _pupEvent != nullptr )
            {
                _pupEvent->Set();
            }

            _connected = true;
            if ( _pdataHandler != nullptr )
            {
                // Tell the data handler we've connected
                _pdataHandler->Connected( this );
            }

            Read();
        }
        else
        {
            ++_connectFailureCount;

            // Write first failure, and each ConnectFailureReportRate time after that
            Trace::WriteLineIf( ( _connectFailureCount % ConnectFailureReportRate ) == 1, "Failed to connect to pipe %s: (error = %d)\r\n", _name, error );
        }
    }

    void ClientPipe::HandleEvent()
    {
        if ( _connected )
        {
            Read();
        }
    }

    void ClientPipe::Tick()
    {
        if ( !_connected )
        {
            Connect();
        }
    }

}
