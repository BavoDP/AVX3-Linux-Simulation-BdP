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
    }

    Pipe::~Pipe()
    {
    }

    void Pipe::Read()
    {
    }

    bool Pipe::Write( const uint8_t * pbuffer, uint32_t count )
    {
        // Avoid unused-parameter warning.
        (void)pbuffer;
        (void)count;
        return true;
    }

    void Pipe::Dispatch( uint8_t * pbuffer, uint32_t count )
    {
        // Avoid unused-parameter warning.
        (void)pbuffer;
        (void)count;
    }

} // namespace Comms
} // namespace RTE
} // namespace HamJet

