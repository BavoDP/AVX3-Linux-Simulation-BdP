/// A named pipe implementation that is shared between the client and
/// server pipes.
///
/// @file   Win32Pipe.cpp
/// @date   17/07/2007
///

// Includes
#include "HamRTime/Extensions/Comms/Win32Pipe.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

namespace HamJet {
namespace RTE {
namespace Comms
{
    // Constant data
    const char Pipe::BaseName[] = "\\\\.\\pipe\\HJ.";
    const char Pipe::RootName[] = "\\\\.\\pipe";
    const char Pipe::DefaultBase[] = "\\HJ.";

    // Global data

    // Macros

    // External Functions

    // Local Functions

    /// The pdataHandler parameter is the owner of this pipe and is passed in so that Pipe::Dispatch can
    /// call the owner's DataHandler::Dispatch routine as a callback.
    ///
    Pipe::Pipe( DataHandler* pdataHandler )
        : _connected( false ), _pdataHandler( pdataHandler ), _pipe( INVALID_HANDLE_VALUE ),
        _messageCount( 0 )
    {
        _rxEvent = CreateEvent( NULL, true, false, NULL );

        _overlappedRead.hEvent = _rxEvent;
        _overlappedRead.Offset = 0;
        _overlappedRead.OffsetHigh = 0;

        _overlappedWrite.hEvent = CreateEvent( NULL, false, false, NULL );
        _overlappedWrite.Offset = 0;
        _overlappedWrite.OffsetHigh = 0;
    }

    Pipe::~Pipe()
    {
        CloseHandle( _overlappedWrite.hEvent );
        CloseHandle( _rxEvent );
    }

    void Pipe::Read()
    {
        while ( true )
        {
            DWORD read = 0;
            BOOL success = ReadFile( _pipe, _readBuffer, sizeof( _readBuffer ), &read, &_overlappedRead );

            if ( success != 0 )
            {
                if ( read != 0 )
                {
                    Dispatch( _readBuffer, read );
                }
                else
                {
                    Restart();
                    break;
                }
            }
            else
            {
                _DEBUG_ASSERT_( read == 0 );

                DWORD err = GetLastError();

                if ( err == ERROR_IO_PENDING )
                {
                    // Waiting for data
                }
                else
                {
                    Restart();
                }

                break;
            }
        }
    }

    bool Pipe::Write( const uint8_t * pbuffer, uint32_t count )
    {
        DWORD wrote = 0;

        BOOL success = WriteFile( _pipe, pbuffer, count, &wrote, &_overlappedWrite );

        if ( success != 0 )
        {
            return true;
        }
        else
        {
            success = GetOverlappedResult( _pipe, &_overlappedWrite, &wrote, FALSE );

            return success != 0;
        }
    }

    void Pipe::Dispatch( uint8_t * pbuffer, uint32_t count )
    {
        _messageCount++;

        if ( _pdataHandler != NULL )
        {
            _pdataHandler->Dispatch( this, pbuffer, count );
        }
    }

}
}
}
