///
/// A Pipe driver that sends its data over a Socket.
///

// Includes


#include "HJHAL/Extensions/LinuxPipeOverSocketDriver.h"
#include "HJHAL/Extensions/LinuxIPCSignalHandler.h"
#include "HamRTime/Blocking/ISettable.h"


// Defines

// Types

// External data

// Local data

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Patterns;

namespace HamJet {
namespace Drivers
{
    // Local routines

    /// LinuxPipeOverSocketDriver Constructor
    ///
    /// Note that these pipe drivers configure the pipe for Byte ReadMode
    ///
    LinuxPipeOverSocketDriver::LinuxPipeOverSocketDriver( LinuxSocketDriver& socket, ISettable* prxEvent ) :
        _socket( socket ),
        _prxEvent( prxEvent )
    {
        _rxHolding = 0;
        _rxReadPos = 0;

        // Add ourselves as an event handler to the IPC signal handler
        LinuxIPCSignalHandler* psignalHandler = LinuxIPCSignalHandler::GetInstance();
        if ( psignalHandler != nullptr )
        {
            psignalHandler->Add( this );
        }
    }

    void LinuxPipeOverSocketDriver::RxEvent()
    {
        ISettable::SafeSet( _prxEvent );
    }

    void LinuxPipeOverSocketDriver::CheckRxBuffer()
    {
        // If there is nothing in the buffer, or if we've read everything then try to read something new
        if ( ( _rxHolding == 0 ) || ( _rxReadPos == _rxHolding ) )
        {
            // Give the socket the instructions for what to do after it strips the header.
            // In this case, do nothing more.
            auto processLambda = []( uint8_t* pdata, uint32_t fetched ) -> void
            {
                return;
            };
            FunctorLambda<decltype( processLambda ), void, uint8_t*, uint32_t> processFunctor( &processLambda );

            int32_t readCount = _socket.Fetch( _rxBuffer, _RxBuffSize, processFunctor );

            if ( readCount > 0 )
            {
                _rxHolding = readCount;
            }
            else
            {
                _rxHolding = 0;
            }

            _rxReadPos = 0;
        }
    }

    uint32_t LinuxPipeOverSocketDriver::Read( uint8_t* pbuffer, uint32_t count )
    {
        uint32_t got = 0;

        while ( ( got < count ) &&
                HasReceiveData() )
        {
            pbuffer[got] = _rxBuffer[_rxReadPos];
            _rxReadPos++;
            got++;
        }
        return got;
    }

    uint32_t LinuxPipeOverSocketDriver::Write( const uint8_t* pbuffer, uint32_t count )
    {
        _socket.Send( pbuffer, count );
        return count;
    }

    void LinuxPipeOverSocketDriver::Flush()
    {
        // Do nothing
    }

    bool LinuxPipeOverSocketDriver::HasReceiveData()
    {
        CheckRxBuffer();
        return ( _rxHolding > 0 ) && ( _rxReadPos < _rxHolding );
    }

    int32_t LinuxPipeOverSocketDriver::FileDescriptor() const
    {
        return _socket.FileDescriptor();
    }

    void LinuxPipeOverSocketDriver::HandleEvent()
    {
        RxEvent();
    }

}
}
