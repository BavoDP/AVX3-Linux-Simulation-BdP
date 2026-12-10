/// Decoder for decoding a single line intel hex formated data
/// NOTE: currently checksum is not parsed and verified
///

#pragma once

// Includes
#include <stdint.h>

// Types
namespace HamJet {
namespace RTE {
namespace Utilities
{
    class IntelHexDecoder
    {
    public:

        enum class StandardRecordType
        {
            Data = 0,
            EndOfFile = 1,
            ExtendedSegmentAddress = 2,
            StartSegmentAddress = 3,
            ExtenedLinearAddress = 4,
            StartLinearAddress = 5,
            MaximumValue = StartLinearAddress
        };

        /// Construct/Destruct a new Intel Hex Decoder.
        ///
        IntelHexDecoder() = default;
        ~IntelHexDecoder() = default;

        // Only supports up to 16 bytes data!
        static constexpr uint_fast8_t MaximumSupportedDataBytes = 16;

        // Intel Hex format
        static constexpr uint_fast8_t StartCodeLength = 1;
        static constexpr uint_fast8_t ByteCountLength = 2;
        static constexpr uint_fast8_t AddressLength = 4;
        static constexpr uint_fast8_t RecordTypeLength = 2;
        static constexpr uint_fast8_t DigitPairLength = 2;
        static constexpr uint_fast8_t ChecksumLength = 2;
        // LF or CR or CR+LF
        static constexpr uint_fast8_t MaximumEndOfLineLength = 2;
        static constexpr uint_fast8_t MaximumRawDataLineLength = StartCodeLength +
                                                                 ByteCountLength +
                                                                 AddressLength +
                                                                 RecordTypeLength +
                                                                 ( MaximumSupportedDataBytes * DigitPairLength ) +
                                                                 ChecksumLength +
                                                                 MaximumEndOfLineLength;

        struct IntelHexData
        {
            uint8_t ByteCount = 0x00u;
            uint16_t Address = 0x0000u;
            StandardRecordType RecordType = StandardRecordType::EndOfFile;
            uint8_t Data[MaximumSupportedDataBytes] = {0xFF};
        };
        IntelHexData DecodedData;

        /// Decode one line of Intel Hex data.
        /// Return true if decode successful.
        ///
        bool DecodeLine( const char rawLine[MaximumRawDataLineLength], uint_fast8_t rawLineLength );

    private:
        // Intel Hex format
        static constexpr char _StartCode = ':';

        /// Parse a single line data.
        /// Return true if data is successfully decoded.
        ///
        bool ParseData( const char* prawData, uint_fast8_t rawDataLength );

    };
}
}
}
