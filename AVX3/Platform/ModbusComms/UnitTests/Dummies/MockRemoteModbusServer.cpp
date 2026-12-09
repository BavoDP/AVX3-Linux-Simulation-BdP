#include "ModbusComms/Dummies/MockRemoteModbusServer.h"
#include "ModbusComms/FunctionCode.h"

#include "HamRTime/Diagnostics/Trace.h"


using namespace HamJet::Comms::Modbus;
using namespace HamJet::Comms::Internet;

void MockRemoteModbusServer::HandleMessage( MockTCPClient* pclient, uint32_t delayTicks /*=0*/ )
{
    if ( pclient == nullptr || pclient->pLastSent == nullptr )
    {
        return;
    }

    if ( delayTicks == 0 )
    {
        HandleMessage( pclient->pLastSent, pclient->LastSentLength, pclient );
        return;
    }

    const uint8_t* pbegin = pclient->pLastSent;
    const uint8_t* pend = pclient->pLastSent + pclient->LastSentLength;
    _delayedMessages.push_back( { pclient, { pbegin, pend }, delayTicks } );
}

void MockRemoteModbusServer::Tick()
{
    for ( auto& delayedMessage : _delayedMessages )
    {
        if ( delayedMessage.RemainingTicks > 0 )
        {
            delayedMessage.RemainingTicks--;
            if ( delayedMessage.RemainingTicks == 0 )
            {
                HandleMessage( delayedMessage.Data.data(), delayedMessage.Data.size(), delayedMessage.pClient );
            }
        }
    }

    std::erase_if( _delayedMessages,
                   []( const DelayedMessage& msg )
                   { return msg.RemainingTicks == 0; } );
}

void MockRemoteModbusServer::SendReadResponse( uint16_t transactionId, uint8_t code, const uint8_t* pdata, uint32_t length, MockTCPClient* pclient )
{
    if ( length != 4 )
    {
        // The protocol isn't too clear about what to do in this case,
        // but sending ExceptionCode::IllegalFunction seems reasonable
        SendException( transactionId, code, 0x1, pclient );
    }
    else
    {
        uint16_t startingAddress = ( (uint16_t)pdata[0] << 8 ) | pdata[1];
        uint16_t quantity = ( (uint16_t)pdata[2] << 8 ) | pdata[3];
        LastReadRequestCount = quantity;

        uint16_t maxAddress = 0;
        uint16_t maxQuantity = 0;
        bool isBool = false;
        switch ( code )
        {
        case 0x1:
            maxAddress = _coilCount-1;
            maxQuantity = 2000;
            isBool = true;
            break;
        case 0x2:
            maxAddress = _discreteInputCount-1;
            maxQuantity = 2000;
            isBool = true;
            break;
        case 0x3:
            maxAddress = _holdingRegisterCount-1;
            maxQuantity = 125;
            break;
        case 0x4:
            maxAddress = _inputRegisterCount-1;
            maxQuantity = 125;
            break;
        default:
            _TRACE_ASSERT_( false );
            break;
        }

        if ( quantity < 1 || quantity > maxQuantity )
        {
            SendException( transactionId, code, 0x3, pclient );
        }
        else if ( (startingAddress + quantity - 1) > maxAddress )
        {
            SendException( transactionId, code, 0x2, pclient );
        }
        else
        {
            uint8_t data[HeaderLength + 252];
            uint32_t pduLength = ( isBool ) ? 2 + ( quantity + 7 ) / 8 : 2 + quantity * 2;
            WriteHeader( data, transactionId, pduLength );
            uint32_t next = HeaderLength;
            data[next++] = code;
            data[next++] = pduLength - 2;
            if ( isBool )
            {
                for ( uint32_t i = 0; i < quantity; i++ )
                {
                    uint32_t index = next + i / 8;
                    uint32_t bit = i % 8;
                    if ( bit == 0 )
                    {
                        data[index] = 0;
                    }
                    bool value = ( code == 0x1 ) ? *( _pfirstCoil + startingAddress + i ) : * (_pfirstDiscreteInput + startingAddress + i );
                    data[index] |= ( value << bit );
                }
            }
            else
            {
                for ( uint32_t i = 0; i < quantity; i++ )
                {
                    uint16_t value = ( code == 0x3 ) ? *( _pfirstHoldingRegister + startingAddress + i ) : *( _pfirstInputRegister + startingAddress + i );
                    WriteUInt16( data, next + i*2, value );
                }
            }
            pclient->CallDataReceived( data, pduLength + 7 );
        }
    }
}

void MockRemoteModbusServer::WriteAndSendResponse( uint16_t transactionId, uint8_t function, const uint8_t* pdata, uint32_t length, MockTCPClient* pclient )
{
    if ( length < 5 )
    {
        // The protocol isn't too clear about what to do in this case,
        // but sending ExceptionCode::IllegalFunction seems reasonable
        SendException( transactionId, function, 0x1, pclient );
    }
    else
    {
        uint16_t startingAddress = ( (uint16_t)pdata[0] << 8 ) | pdata[1];
        uint16_t quantity = ( (uint16_t)pdata[2] << 8 ) | pdata[3];
        uint16_t byteCount = pdata[4];
        LastWriteRequestCount = quantity;

        uint16_t maxAddress = 0;
        uint16_t maxQuantity = 0;
        bool isBool = false;
        bool byteCountValid = false;
        switch ( function )
        {
        case 0x0F:
            maxAddress = _coilCount - 1;
            maxQuantity = 2000;
            isBool = true;
            byteCountValid = ( byteCount == ( quantity + 7 ) / 8 );
            break;
        case 0x10:
            maxAddress = _holdingRegisterCount - 1;
            maxQuantity = 125;
            byteCountValid = ( byteCount == ( quantity * 2 ) );
            break;
        default:
            _TRACE_ASSERT_( false );
            break;
        }

        if ( ( quantity < 1 ) || ( quantity > maxQuantity ) || ( !byteCountValid ) )
        {
            SendException( transactionId, function, 0x3, pclient );
        }
        else if ( ( startingAddress + quantity - 1 ) > maxAddress )
        {
            SendException( transactionId, function, 0x2, pclient );
        }
        else
        {
            // Do the write
            uint32_t index = 5;
            if ( isBool )
            {
                for ( uint32_t i = 0; i < quantity; i++ )
                {

                    uint32_t bit = i % 8;
                    bool value = ( pdata[index] >> bit ) & 0x1;
                    *( _pfirstCoil + startingAddress + i ) = value;
                    if ( bit == 7 )
                    {
                        index++;
                    }
                }
            }
            else
            {
                for ( uint32_t i = 0; i < quantity; i++ )
                {
                    uint16_t value = ( ((uint16_t) pdata[index] ) << 8 ) | pdata[index+1];
                    index += 2;
                    *( _pfirstHoldingRegister + startingAddress + i ) = value;
                }
            }

            static constexpr uint32_t pduLength = 5;
            uint8_t data[HeaderLength + pduLength];
            WriteHeader( data, transactionId, pduLength );
            uint32_t next = HeaderLength;
            data[next++] = function;
            WriteUInt16(data, next, startingAddress);
            next += 2;
            WriteUInt16(data, next, quantity);
            pclient->CallDataReceived( data, sizeof(data) );
        }
    }
}

void MockRemoteModbusServer::SendException( uint16_t transactionId, uint8_t function, uint8_t exception, MockTCPClient* pclient )
{
    uint8_t data[HeaderLength + 2];
    WriteHeader( data, transactionId, 2 );
    data[HeaderLength] = function | 0x80;
    data[HeaderLength + 1] = exception;
    pclient->CallDataReceived( data, sizeof( data ) );
}

void MockRemoteModbusServer::SendGarbageResponse( MockTCPClient * pclient )
{
    constexpr uint32_t maxLen = 4096;
    uint8_t buffer[maxLen];
    uint32_t length = _rng.Next( maxLen );
    for ( uint32_t i = 0; i < length; i++ )
    {
        buffer[i] = _rng.Next( 0x100 );
    }
    pclient->CallDataReceived( buffer, length );
}

void MockRemoteModbusServer::WriteUInt16( uint8_t * pdata, uint32_t index, uint16_t value )
{
    pdata[index] = ( value & 0xFF00 ) >> 8;
    pdata[index + 1] = (value & 0x00FF );
}

void MockRemoteModbusServer::WriteHeader( uint8_t* pdata, uint16_t transactionId, uint16_t pduLength )
{
    WriteUInt16( pdata, 0, transactionId );
    WriteUInt16( pdata, 2, 0 );
    WriteUInt16( pdata, 4, pduLength + 1);
    pdata[6] = 0;
}

void MockRemoteModbusServer::HandleMessage( const uint8_t* pdata, uint32_t length, HamJet::Comms::Internet::MockTCPClient* pclient )
{
    // Just ignore request if invalid header
    if ( length < 7 )
    {
        return;
    }
    uint16_t transactionId = ( (uint16_t)pdata[0] << 8 ) | pdata[1];
    uint16_t protocolId = ( (uint16_t)pdata[2] << 8 ) | pdata[3];
    uint16_t dataLength = ( (uint16_t)pdata[4] << 8 ) | pdata[5];
    uint8_t unitId = pdata[6];
    // Just ignore request if invalid protocol
    if ( protocolId != 0 )
    {
        return;
    }
    uint16_t remaining = dataLength - 1;
    if ( ( remaining > ( length - 7 ) ) || ( remaining < 1 ) )
    {
        return;
    }
    uint8_t functionCode = pdata[7];
    remaining--;

    LastFunctionCode = functionCode;
    LastReadRequestCount = RequestCountInvalid;
    if ( functionCode <= 0x4 )
    {
        ReadCount++;
        SendReadResponse( transactionId, functionCode, pdata + HeaderLength + 1, remaining, pclient );
    }
    else if ( ( functionCode == 0x0F ) || ( functionCode == 0x10 ) )
    {
        WriteCount++;
        WriteAndSendResponse( transactionId, functionCode, pdata + HeaderLength + 1, remaining, pclient );
    }
    else
    {
        SendException( transactionId, functionCode, 0x1, pclient );
    }
}
