/// A DataHandler for Linux which uses a PipeDriver to send USART PipeMessages.
/// All LinuxUSARTDrivers read/write from/to this to get/set their value.
///

// Includes
#include <stdint.h>
#include <string.h>

#include "HJHAL/Extensions/LinuxUSARTDataHandler.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{
// Class Implementation

/// LinuxUSARTDataHandler Constructor
///
LinuxUSARTDataHandler::LinuxUSARTDataHandler( const char* ppipeName, HamJet::RTE::Blocking::ISettable* prxEvent, HamJet::RTE::Blocking::ISettable* pupEvent )
{
    _notConnected = true;
    _ppipe = nullptr;
    _ppipeDriver = nullptr;
    // Check that we're given good values for the pipe, if not, we just won't use a pipe!
    if ( ppipeName != nullptr && prxEvent != nullptr && pupEvent != nullptr )
    {
        _ppipe = new ClientPipe( ppipeName, this, pupEvent );

        _ppipeDriver = new FormattedPipeDriver<IPCProtocol::UARTMessage>( *_ppipe, BaseProtocol::MessageFormat::UART, prxEvent );
    }

    // init the list of buffers
    for ( uint8_t i = 0; i < _NumUSARTs; i++ )
    {
        _buffers[i].ReadPos = 0;
        _buffers[i].WritePos = 0;
    }
}

LinuxUSARTDataHandler::~LinuxUSARTDataHandler()
{
    delete _ppipeDriver;
    delete _ppipe;
}


/// Called by Reactor when data received event is triggered
///
bool LinuxUSARTDataHandler::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
{
    // This call to Dispatch causes the rxEvent passed into this object to
    // be set. This unblocks the consumer which can then call Fetch to fetch
    // frames to process.
    if ( (_ppipeDriver != nullptr) && _ppipeDriver->Dispatch( psource, pbuffer, count ) )
    {
        // Grab the message and update our internal model of the pins
        IPCProtocol::UARTMessage Message;
        int readCount = _ppipeDriver->Read( &Message );

        if ( readCount > 0 )
        {
            WriteToBuffer( Message.Port, Message.Data, Message.DataLength );
        }
    }

    return true;
}


uint8_t LinuxUSARTDataHandler::Read( uint16_t port, uint8_t* pbuffer, uint32_t nvalues )
{
    uint8_t valuesRead = 0;
    USARTBuffer* buf = &_buffers[port];
    while ( buf->ReadPos != buf->WritePos && valuesRead < nvalues )
    {
        pbuffer[valuesRead] = buf->RxBuffer[buf->ReadPos];
        valuesRead++;
        buf->ReadPos++;
        if ( buf->ReadPos >= _RxBufferSize )
        {
            buf->ReadPos = 0;
        }
    }
    return valuesRead;
}

uint8_t LinuxUSARTDataHandler::Write( uint16_t port, const uint8_t* pbuffer, uint32_t nvalues )
{
    int nwritten = 0;
    // Do a blocking write until everything has been written
    if ( _ppipeDriver != nullptr )
    {
        IPCProtocol::UARTMessage message;
        message.Port = port;
        while ( nvalues >= message.DataCapacity )
        {
            message.DataLength = message.DataCapacity;
            memcpy( message.Data, pbuffer, message.DataCapacity );
            pbuffer += message.DataCapacity;
            nvalues -= message.DataCapacity;
            _ppipeDriver->Write( &message );
            nwritten += message.DataCapacity;
        }
        if ( nvalues > 0 )
        {
            message.DataLength = nvalues;
            memcpy( message.Data, pbuffer, nvalues );
            _ppipeDriver->Write( &message );
            nwritten += nvalues;
        }
    }
    return nwritten;
}

void LinuxUSARTDataHandler::WriteToBuffer( uint16_t port, uint8_t* pvalue, uint32_t nvalues )
{
    USARTBuffer* buf = &_buffers[port];
    for ( uint8_t i = 0; i < nvalues; i++ )
    {
        if ( ( ( buf->WritePos == _RxBufferSize ) && ( buf->ReadPos == 0 ) ) ||
            ( buf->WritePos == ( buf->ReadPos - 1 ) ) )
        {
            // Advancing the write position would overrun the read position,
            // we're reading slower than we're receiving
            // Drop the rest of the bytes
            break;
        }
        buf->RxBuffer[buf->WritePos++] = pvalue[i];
        if ( buf->WritePos >= _RxBufferSize )
        {
                buf->WritePos = 0;
        }
    }
}

bool LinuxUSARTDataHandler::HasRxData( uint16_t port )
{
    USARTBuffer* pbuffer = &_buffers[port];

    return ( pbuffer->ReadPos != pbuffer->WritePos );
}

}
}
