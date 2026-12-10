/// A client pipe that automatically connects and maintains the
/// connection to a server pipe.
///

// Includes
#include "HamRTime/Extensions/Comms/Win32ClientPipe.h"
#include "HamRTime/Blocking/ISettable.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include <cstring>

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Diagnostics;

namespace HamJet::RTE::Comms
{
    ClientPipe::ClientPipe(const char* name, DataHandler* pdataHandler, ISettable* pupEvent, ReadMode mode/*=ReadMode::MessageMode*/ )
        : Pipe(pdataHandler), _connectFailureCount( 0 ), _pupEvent( pupEvent )
    {
        _name = _strdup(name);
        _mode = static_cast<uint32_t>(mode);
    }

    ClientPipe::~ClientPipe()
    {
        Close();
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
            CloseHandle(_pipe);
            _pipe = INVALID_HANDLE_VALUE;
        }

        _connected = false;
    }

    void ClientPipe::Connect()
    {
        Close();

        _pipe = CreateFile(_name, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_FLAG_OVERLAPPED, 0);

        if (_pipe != INVALID_HANDLE_VALUE)
        {

            BOOL success = SetNamedPipeHandleState( _pipe, &_mode, NULL, NULL );

            // Could not set ReadMode: check the mode is being configured correctly
            _DEBUG_ASSERT_(success != 0);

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
            Trace::WriteLineIf( ( _connectFailureCount % ConnectFailureReportRate ) == 1, "Failed to connect to pipe %s: (error = %u)\r\n", _name, GetLastError() );
        }
    }

    void ClientPipe::HandleEvent()
    {
        ResetEvent( _rxEvent );

        if ( _connected )
        {
            DWORD got;
            BOOL success = GetOverlappedResult(_pipe, &_overlappedRead, &got, FALSE);

            if ( success == 0 )
            {
                Restart();
            }
            else
            {
                if (got > 0)
                {
                    Dispatch( _readBuffer, got );
                }

                Read();
            }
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
