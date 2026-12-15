/// Implementation of USART Driver over a Socket.
///

// Includes
#include "HJHAL/USARTOverSocketDriver.h"
#include "HamRTime/Math/Arithmetic.h"
#include "HamRTime/Diagnostics/Debug.h"
#include <string>

using namespace HamJet::RTE::Patterns;
// Defines

// Types

// External data

// Local data

namespace HamJet {
namespace Drivers
{
    /// USARTOverSocketDriver Constructor
    ///
    USARTOverSocketDriver::USARTOverSocketDriver( SocketDriver& socket ) :
        USARTDriver(nullptr),
        _socket( socket ),
        _writeIndex( 0 ),
        _readIndex( 0 )
    {
    }

    int32_t USARTOverSocketDriver::Read( uint8_t* pbuffer, uint32_t count )
    {
        if ( !HasReceiveData() )
        {
            return 0;
        }

        int32_t available = _writeIndex - _readIndex;
        int32_t consumed = HamJet::RTE::Math::Min( available, (int)count );

        memcpy( pbuffer, &_buffer[_readIndex], consumed );

        _readIndex += consumed;
        ReceivedBytes += consumed;

        return consumed;
    }

    int32_t USARTOverSocketDriver::Write( const uint8_t* pbuffer, uint32_t count )
    {
        // Give the socket the instructions for what to do after it populates the header.
        // In this case, copy the data from the buffer we're given
        auto processLambda = [&pbuffer, count]( uint8_t* pdata, uint32_t capacity ) -> uint32_t
        {
            if ( count > capacity )
            {
                _DEBUG_ASSERT_( false );
                return 0;
            }
            else
            {
                memcpy( pdata, pbuffer, count );
                return count;
            }
        };
        FunctorLambda<decltype( processLambda ), uint32_t, uint8_t*, uint32_t> processFunctor( &processLambda );

        uint8_t buffer[_BufferSize];
        _socket.Send( buffer, _BufferSize, processFunctor );

        SentBytes += count;

        return count;
    }

    /// Check the receive data buffer for available bytes to read.
    bool USARTOverSocketDriver::HasReceiveData()
    {
        if ( _writeIndex > _readIndex )
        {
            // Still unread data waiting
            return true;
        }

        if ( !_socket.HasDataToFetch() )
        {
            // Nothing there
            return false;
        }

        // Try to fetch next datagram. Only one at a time, but allow the user to read from the buffer
        // in as small a size as it needs to.
        // Give the socket the instructions for what to do after it strips the header.
        // In this case, unpack the data it gives us into our buffer:

        // Just because lambda captures must be function scope we can't use _buffer directly:
        uint8_t* pbuffer = _buffer;
        auto processLambda = [&pbuffer]( uint8_t* pdata, uint32_t fetched ) -> void
        {
            if ( fetched > _BufferSize - SocketDriver::MaximumHeaderSize )
            {
                _DEBUG_ASSERT_( false );
            }
            else
            {
                memcpy( pbuffer, pdata, fetched );
            }
        };
        FunctorLambda<decltype( processLambda ), void, uint8_t*, uint32_t> processFunctor( &processLambda );

        uint8_t temporaryBuffer[_BufferSize];
        _writeIndex = _socket.Fetch( temporaryBuffer, _BufferSize, processFunctor );
        _readIndex = 0;

        return ( _writeIndex > _readIndex );
    }
}
}
