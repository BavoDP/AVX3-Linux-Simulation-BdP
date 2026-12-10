/// HemisphereGNSS message codec. Decodes bytes into HemisphereGNSS Messages.
/// Based off the BINDecoder in the CTL JACM
///
/// PENDING: Only supports Decoding
///
/// @file   HemisphereGNSSCodec.cpp
/// @date   21/11/2017
///

#include "BaseProtocol/HemisphereGNSSCodec.h"
#include "HJDataUtilities/Unpacker.h"

using HamJet::Protocols::BaseProtocol::HemisphereGNSSCodec;
using HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame;

const char* HemisphereGNSSCodec::_BinSpecifier = "BIN";

HemisphereGNSSCodec::HemisphereGNSSCodec() : _state( State::Sync ), _writeIndex( 0 )
{}

bool HemisphereGNSSCodec::DecodeByte( uint8_t byte )
{
    if ( _state == State::Sync )
    {
        if ( byte == _MessageStartCharacter )
        {
            _state = State::Message;
        }
    }
    else
    {
        if ( _writeIndex < _BufferSize )
        {
            _buffer[_writeIndex++] = byte;
        }
        else
        {
            // Too big, drop the sentence
            Reset();
        }
    }
    return HasFrame();
}

bool HemisphereGNSSCodec::HasFrame()
{
    enum class MessageState
    {
        Unknown,
        Incomplete,
        Complete,
        Invalid
    };
    MessageState messageState = MessageState::Unknown;

    // Check for the presence of a bin specifier
    if ( _writeIndex < HemisphereGNSSFrame::BinSpecifierByteCount )
    {
        // Not enough information yet
        messageState = MessageState::Incomplete;
    }
    else
    {
        for ( uint8_t i = 0; i < HemisphereGNSSFrame::BinSpecifierByteCount; i++ )
        {
            if ( _buffer[i] != _BinSpecifier[i] )
            {
                // Definitely not a BIN message
                messageState = MessageState::Invalid;
                break;
            }
        }
    }

    // If it has a bin specifier, check the data length and the checksum
    if ( messageState == MessageState::Unknown )
    {
        if ( _writeIndex < HemisphereGNSSFrame::DataOffset )
        {
            // We don't have enough bytes to determine the dataLength yet
            messageState = MessageState::Incomplete;
        }
        else
        {
            HamJet::Data::Utilities::Unpacker unpacker( _buffer, _writeIndex );
            unpacker.Skip( HemisphereGNSSFrame::LengthOffset * 8 );
            uint16_t dataLength = unpacker.Get( HemisphereGNSSFrame::LengthByteCount * 8 );
            uint16_t totalRequiredLength = HemisphereGNSSFrame::DataOffset + dataLength + _ChecksumLength + _CRLFLength;
            if ( totalRequiredLength > _BufferSize )
            {
                // When complete this message will exceed the maximum length supported by the codec
                // Drop the rest of this message
                messageState = MessageState::Invalid;
            }
            else if ( _writeIndex < totalRequiredLength )
            {
                // We know the length and we can see we're not there yet
                messageState = MessageState::Incomplete;
            }
            else if ( _writeIndex == totalRequiredLength )
            {
                // We have all of the header, data, checksum and final CRLF.  Verify the
                // checksum and final CRLF

                uint16_t sum = 0;

                const uint8_t* p = _buffer + HemisphereGNSSFrame::DataOffset;
                const uint8_t* pend = _buffer + _writeIndex - _ChecksumLength - _CRLFLength;

                while ( p < pend )
                {
                    sum += *p++;
                }

                unpacker.Rewind();
                unpacker.Skip( ( HemisphereGNSSFrame::DataOffset + dataLength ) * 8 );
                uint16_t expect = unpacker.Get( _ChecksumLength * 8 );

                if ( sum != expect )
                {
                    // Invalid checksum
                    messageState = MessageState::Invalid;
                }
                else if ( pend[_ChecksumLength] != _CR || pend[_ChecksumLength + 1] != _LF )
                {
                    // Doesn't end in \r\n
                    messageState = MessageState::Invalid;
                }
                else
                {
                    // All OK
                    messageState = MessageState::Complete;
                }
            }
            else
            {
                // We've been given more data than expected
                messageState = MessageState::Invalid;
            }
        }
    }

    if ( messageState == MessageState::Invalid )
    {
        Reset();
    }
    return ( messageState == MessageState::Complete );
}

bool HemisphereGNSSCodec::FetchFrame( HemisphereGNSSFrame& into )
{
    bool success = false;
    if ( !HasFrame() )
    {
        return false;
    } 
    HamJet::Data::Utilities::Unpacker unpacker( _buffer, _writeIndex );
    unpacker.Skip( HemisphereGNSSFrame::IDOffset * 8 );
    uint16_t id = unpacker.Get( HemisphereGNSSFrame::IDByteCount * 8 );
    uint16_t length = unpacker.Get( HemisphereGNSSFrame::LengthByteCount * 8 );
    into.SetID( id );
    success = into.SetData(&_buffer[HemisphereGNSSFrame::DataOffset], length );
    // Reset the decoder for the next Message
    Reset();
    return success;
}

void HemisphereGNSSCodec::Reset()
{
    _state = State::Sync;
    _writeIndex = 0;
}
