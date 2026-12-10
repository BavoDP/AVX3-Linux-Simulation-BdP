/// A DataHandler for Linux which uses a PipeDriver to send and receive SPI PipeMessages.
/// All LinuxSPIDrivers write to this to set SPI values.
///

// Includes
#include <stdint.h>
#include <string.h>

#include "HJHAL/Extensions/LinuxSPIDataHandler.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols;


namespace HamJet {
namespace Drivers
{
/// LinuxSPIDataHandler Constructor
///
LinuxSPIDataHandler::LinuxSPIDataHandler( LinuxIOHWDataHandler& ioDataHandler )
{
    _ppipeDriver = new FormattedPipeDriver<IPCProtocol::SPIMessage>( ioDataHandler.Pipe(), BaseProtocol::MessageFormat::SPI );

    ioDataHandler.Register( *this );
}

LinuxSPIDataHandler::~LinuxSPIDataHandler()
{
    delete _ppipeDriver;
}


/// Called by reactor when data received event is triggered
///
bool LinuxSPIDataHandler::Dispatch( EventHandler* psource, uint8_t* pbuffer, uint32_t count )
{
    if ( (_ppipeDriver != nullptr) && _ppipeDriver->Dispatch( psource, pbuffer, count ) )
    {
        // Grab the message and update our internal model of the SPI buffer
        IPCProtocol::SPIMessage Message;
        int readCount = _ppipeDriver->Read( &Message );

        if ( readCount > 0 )
        {
            WriteToBuffer( Message.Port, Message.Data, Message.DataLength );
        }
    }

    return true;
}


uint8_t LinuxSPIDataHandler::Rx( uint16_t port, uint8_t* pbuffer, uint32_t nvalues )
{
    SPIBuffer* pbuf = &_buffers[port];
    while ( pbuf->ReadPos == pbuf->WritePos )
    {
        // Blocking read until data is available.
    }

    uint8_t valuesRead = 0;
    while ( pbuf->ReadPos != pbuf->WritePos && valuesRead < nvalues )
    {
        pbuffer[valuesRead] = pbuf->RxBuffer[pbuf->ReadPos];
        valuesRead++;
        pbuf->ReadPos++;
        if ( pbuf->ReadPos >= _RxBufferSize )
        {
            pbuf->ReadPos = 0;
        }
    }
    return valuesRead;
}

uint8_t LinuxSPIDataHandler::Tx( uint16_t port, const uint8_t* pbuffer, uint32_t nvalues )
{
    int nwritten = 0;
    // Do a blocking write until everything has been written
    if ( _ppipeDriver != nullptr )
    {
        // send the message on the pipe
        IPCProtocol::SPIMessage message;
        message.Port = port;

        while ( nvalues >= message.DataCapacity )
        {
            message.DataLength = message.DataCapacity;
            memcpy( message.Data, pbuffer, message.DataCapacity );
            pbuffer += message.DataCapacity;
            nvalues -= message.DataCapacity;
            // PipeDriver::Write returns number of messages written, not bytes
            nwritten += _ppipeDriver->Write( &message ) * message.DataCapacity;
        }
        if ( nvalues > 0 )
        {
            message.DataLength = nvalues;
            memcpy( message.Data, pbuffer, nvalues );
            // PipeDriver::Write returns number of messages written, not bytes
            nwritten += _ppipeDriver->Write( &message ) * nvalues;
        }
    }
    return nwritten;
}

void LinuxSPIDataHandler::WriteToBuffer( uint16_t port, uint8_t* pvalue, uint32_t nvalues )
{
    SPIBuffer* pbuf = &_buffers[port];
    for ( uint8_t i = 0; i < nvalues; i++ )
    {
        if ( ( ( pbuf->WritePos == _RxBufferSize ) && ( pbuf->ReadPos == 0 ) ) ||
            ( pbuf->WritePos == ( pbuf->ReadPos - 1 ) ) )
        {
            // Advancing the write position would overrun the read position,
            // we're reading slower than we're receiving
            // Drop the rest of the bytes
            break;
        }
        pbuf->RxBuffer[pbuf->WritePos++] = pvalue[i];
        if ( pbuf->WritePos >= _RxBufferSize )
        {
            pbuf->WritePos = 0;
        }
    }
}

}
}
