/// NMEA0183 sentence codec. Decodes bytes into NMEA0183 Sentences.
/// Based off the NMEADecoder in the CTL JACM
///
/// PENDING: Only supports conventional Sentences (starting with $),
/// not special ones (starting with !)
///
/// @file   NMEA0183Codec.cpp
/// @date   21/11/2017
///

#include "BaseProtocol/NMEA0183Codec.h"
#include "HJDataUtilities/Packer.h"
#include "HamRTime/Utilities/StringHelper.h"

using HamJet::Protocols::BaseProtocol::NMEA0183Codec;
using HamJet::Protocols::BaseProtocol::NMEA0183Frame;

using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;

NMEA0183Codec::NMEA0183Codec() : _state( State::Sync ), _writeIndex( 0 )
{}

bool NMEA0183Codec::DecodeByte( uint8_t byte )
{
    if ( byte == _ConventionalStartCharacter )
    {
        if ( _state == State::Sentence )
        {
            Reset();
        }
        _state = State::Sentence;
    }
    else if ( _state == State::Sync )
    {
        // Skip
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

bool NMEA0183Codec::HasFrame()
{
    bool hasChecksum = false;
    uint8_t* pepilogue = Epilogue( hasChecksum );
    if ( pepilogue == nullptr )
    {
        return false;
    }
    if ( !hasChecksum )
    {
        return true;
    }

    uint8_t sum = ComputeChecksum( _buffer, pepilogue - _buffer );

    uint8_t expected = 0;

    // Convert each nibble in the check string to its numerical value
    // and add it to the expected sum
    for ( uint8_t i = 0; i < _CheckStringLength - 1; i++ )
    {
        uint8_t ch = pepilogue[i + 1];
        uint8_t value = 0;
        if ( ch >= '0' && ch <= '9' )
        {
            value = ch - '0';
        }
        else if ( ch >= 'A' && ch <= 'F' )
        {
            value = 10 + ch - 'A';
        }
        else
        {
            // checkString wasn't correctly formatted
            return false;
        }
        expected |= ( value << ( 4 * ( _CheckStringLength - 2 - i ) ) );
    }

    return ( expected == sum );
}

bool NMEA0183Codec::FetchFrame( NMEA0183Frame& into )
{
    if ( !HasFrame() )
    {
        return false;
    }
    else
    {
        // All good.
        // Go through and put each bit of the buffer into the correct part of the sentence frame
        bool success = true;
        // First, the talker
        uint32_t startIndex = 0;

        if ( _buffer[startIndex] == 'P' )
        {
            // The talker is Proprietary. The SentenceID will end up being the manufacturer code,
            // and the format of the data after that is completely up to the manufacturer.

            const char* pfirstComma = StringHelper::Locate( reinterpret_cast<char*>( _buffer ), ',' );
            if ( pfirstComma != nullptr )
            {
                // Must be 3 chars for sentence ID
                const char* pendOfTalkerID = pfirstComma - 3;

                // Maximum 4 chars long
                uint_fast8_t idLength = ( const uint8_t* )pendOfTalkerID - &_buffer[startIndex];
                if ( idLength <= NMEA0183Frame::MaximumTalkerLength )
                {
                    success = into.SetTalker( &_buffer[startIndex], idLength );
                    startIndex += idLength;
                }
                else
                {
                    success = false;
                }
            }
            else
            {
                success = false;
            }
        }
        else if ( _buffer[startIndex] == '>' )
        {
            success = into.SetTalker( &_buffer[startIndex], 1 );
            startIndex += 1;
        }
        else
        {
            // All other talkers are 2 characters
            success = into.SetTalker( &_buffer[startIndex], 2 );
            startIndex += 2;
        }
        if ( success )
        {
            // The identifier runs until the next comma and must be hit before the epilogue
            bool hasChecksum = false;
            uint8_t* pepilogue = Epilogue( hasChecksum );
            uint32_t endIndex = startIndex;
            while ( ( _buffer[endIndex] != _SentenceFieldDelimiter ) && ( &_buffer[endIndex] < pepilogue ) )
            {
                endIndex++;
            }
            success = into.SetID( &_buffer[startIndex], ( endIndex - startIndex ) );
            // Skip the terminator before continuing
            endIndex++;
            if ( success )
            {
                // The data is what's left, so load it into the sentence field by field
                into.ClearFields();
                startIndex = endIndex;
                while ( ( &_buffer[endIndex] < pepilogue ) && success )
                {
                    if ( _buffer[endIndex] == _SentenceFieldDelimiter )
                    {
                        // A new field. Load it in.
                        success = into.SetNextField( &_buffer[startIndex], ( endIndex - startIndex ), hasChecksum );
                        startIndex = endIndex + 1;
                    }
                    endIndex++;
                }
                if ( success )
                {
                    // Load in the final field
                    success = into.SetNextField( &_buffer[startIndex], ( endIndex - startIndex ), hasChecksum );
                }
            }
        }
        // Reset the decoder for the next Sentence
        Reset();
        return success;
    }
}


uint8_t NMEA0183Codec::ComputeChecksum( uint8_t* pdata, uint_fast8_t dataLength )
{
    // Checksum is the XOR of all data bytes in the body of the
    // sentence
    // I.e.: if the sentence is $FOO,bar,baz*CC<CR><LF> then
    // the checksum is done over FOO,bar,baz
    uint8_t sum = 0;
    for ( uint_fast8_t i = 0; i < dataLength; i++ )
    {
        sum ^= *( pdata + i );
    }

    return sum;
}

void NMEA0183Codec::EncodeFrame( NMEA0183Frame & frame, uint8_t * pinto, uint32_t & total )
{
    // $ + TalkerID + ID, + Fields, + checksum + * + <CR><LF>

    Packer packer( pinto, NMEA0183Frame::MaximumLength );
    packer.AddUInt8( _ConventionalStartCharacter );

    packer.AddRange( frame.Talker(), StringHelper::Length( (char *)frame.Talker(), NMEA0183Frame::MaximumTalkerLength ) );
    packer.AddRange( frame.ID(), StringHelper::Length( ( char * )frame.ID(), NMEA0183Frame::MaximumIDLength ) );

    frame.Rewind();
    const uint8_t* pdataField = frame.GetNextField();
    if ( pdataField != nullptr )
    {
        while ( pdataField != nullptr )
        {
            packer.AddUInt8( _SentenceFieldDelimiter );
            packer.AddRange( pdataField, StringHelper::Length( ( char * )pdataField, NMEA0183Frame::MaximumDataLength ) );
            pdataField = frame.GetNextField();
        }

        if ( packer.Size() <= NMEA0183Frame::MaximumLength - NMEA0183Frame::ChecksumLength )
        {
            uint8_t checksum = BaseProtocol::NMEA0183Codec::ComputeChecksum( &pinto[1], packer.Size() - 1 );
            packer.AddUInt8( _CheckStringStartCharacter );
            char checksumString[_CheckStringLength];
            int32_t checksumStringSize = StringHelper::Format( checksumString, _CheckStringLength, "%02X", checksum );
            packer.AddRange( checksumString, checksumStringSize );

            packer.AddUInt8( _CR );
            packer.AddUInt8( _LF );
            total = packer.Size();
        }
        else
        {
            // No space to fit the checksum!
            total = 0;
        }
    }
    else
    {
        // No data field!
        total = 0;
    }
}

void NMEA0183Codec::Reset()
{
    _state = State::Sync;
    _writeIndex = 0;
}

uint8_t* NMEA0183Codec::Epilogue( bool& hasChecksum )
{
    uint8_t* pepilogue = nullptr;
    hasChecksum = false;
    if ( _writeIndex >= _CRLFLength )
    {
        uint8_t* pcrlf = _buffer + _writeIndex - _CRLFLength;
        if ( pcrlf[_CRIndex] == _CR && pcrlf[_LFIndex] == _LF )
        {
            if ( _writeIndex >= ( _CRLFLength + _CheckStringLength ) )
            {
                uint8_t* pcheck = pcrlf - _CheckStringLength;
                if ( *pcheck == _CheckStringStartCharacter )
                {
                    hasChecksum = true;
                    pepilogue = pcheck;
                }
                else
                {
                    // No checksum
                    pepilogue = pcrlf;
                }
            }
            else
            {
                // No checksum possible
                pepilogue = pcrlf;
            }
        }
    }
    return pepilogue;
}
