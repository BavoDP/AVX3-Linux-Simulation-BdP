/// Decoder for decoding a single line intel hex formated data
/// NOTE: currently checksum is not parsed and verified
///

// Includes
#include "HamRTime/Utilities/IntelHexDecoder.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace HamJet::RTE::Utilities;

// Class Implementation

bool IntelHexDecoder::DecodeLine( const char rawLine[MaximumRawDataLineLength], uint_fast8_t rawLineLength )
{
    bool success = false;
    uint_fast8_t parsingIndex = 0;

    // Parse Start Code
    if ( rawLine[parsingIndex] == _StartCode )
    {
        parsingIndex += StartCodeLength;
        // Parse Byte Count
        uint32_t byteCount = 0;
        if ( StringHelper::ParseHexDigits( &rawLine[parsingIndex], byteCount, 0u, UINT8_MAX, ByteCountLength ) )
        {
            DecodedData.ByteCount = (uint8_t)byteCount;
            // Only supports up to 16 bytes data!
            if ( DecodedData.ByteCount <= MaximumSupportedDataBytes )
            {
                parsingIndex += ByteCountLength;
                // Parse Address
                uint32_t address = 0;
                if ( StringHelper::ParseHexDigits( &rawLine[parsingIndex], address, 0u, UINT16_MAX, AddressLength ) )
                {
                    DecodedData.Address = (uint16_t)address;
                    parsingIndex += AddressLength;
                    // Parse Record Type
                    uint32_t recordType = 0;
                    if ( StringHelper::ParseHexDigits( &rawLine[parsingIndex], recordType,
                                                       0u, (uint32_t)StandardRecordType::MaximumValue, RecordTypeLength ) )
                    {
                        DecodedData.RecordType = (StandardRecordType) recordType;
                        parsingIndex += RecordTypeLength;

                        // Check end of line
                        uint_fast8_t endOfLineCount = 0;
                        if ( rawLine[rawLineLength -1] == '\n' )
                        {
                            endOfLineCount++;
                            if ( rawLine[rawLineLength - 2] == '\r' )
                            {
                                endOfLineCount++;
                            }
                        }

                        if ( endOfLineCount > 0 )
                        {
                            // Check how many digits are left for data.
                            uint_fast8_t dataDigitCount = rawLineLength - parsingIndex - endOfLineCount - ChecksumLength;
                            // Check the bytecount specified in the record matches our remaining length for data.
                            if ( dataDigitCount == ( DecodedData.ByteCount * DigitPairLength ) )
                            {
                                // Parse Data if applicable
                                if ( ( dataDigitCount == 0 ) ||
                                    ( ( dataDigitCount > 0 ) && ParseData( &rawLine[parsingIndex], dataDigitCount ) ) )
                                {
                                    // PENDING: Do we need to parse the checksum as well???
                                    // Yay!
                                    success = true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return success;
}

bool IntelHexDecoder::ParseData( const char* prawData, uint_fast8_t rawDataLength )
{
    if ( rawDataLength % DigitPairLength != 0 )
    {
        // Not an even number!
        return false;
    }
    else if ( rawDataLength > DigitPairLength * MaximumSupportedDataBytes )
    {
        // Not supported!
        return false;
    }
    else
    {
        bool success = true;
        uint32_t data = 0;
        for ( uint_fast8_t i = 0; ( ( i * DigitPairLength ) < rawDataLength ) && success; i++ )
        {
            // Parse the digit pair into one hex number.
            success &= StringHelper::ParseHexDigits( prawData + ( i * DigitPairLength ), data, 0u, UINT8_MAX, DigitPairLength );
            DecodedData.Data[i] = ( uint8_t )data;
        }

        return success;
    }
}
