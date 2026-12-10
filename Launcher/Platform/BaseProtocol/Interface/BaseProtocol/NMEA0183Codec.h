/// NMEA0183 sentence codec. Decodes bytes into NMEA0183 Sentences.
/// Based off the NMEADecoder in the CTL JACM
///
/// PENDING: Only supports Decoding, and only supports conventional Sentences (starting with $),
/// not special ones (starting with !)
///
/// @file   NMEA0183Codec.h
/// @date   21/11/2017
///

#ifndef __NMEA0183_CODEC_H__
#define __NMEA0183_CODEC_H__

// Includes
#include <stdint.h>
#include "BaseProtocol/NMEA0183Frame.h"

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
class NMEA0183Codec
{
public:
    /// Create a codec which can be fed with bytes until it has a whole Sentence.
    ///
    NMEA0183Codec();

    /// Decode NMEA0183Sentences from a stream of bytes by receiving one
    /// byte at a time.
    /// Will return true once a valid Sentence has been built.
    /// FetchMessage must be called once a valid Message has been built before the next call to Decode,
    /// otherwise the Message will be lost.
    ///
    /// @param byte             next byte in the stream
    ///
    bool DecodeByte( uint8_t byte );

    /// Check whether the data currently decoded is a complete sentence.
    /// Includes checking for CRLF at the end, and the checksum if required.
    ///
    /// @return     false if the codec does not currently have a valid Sentence.
    ///             true if it does.
    ///
    bool HasFrame();

    /// Fetch a decoded Sentence
    ///
    /// @param into     reference to NMEA0183Sentence to write to
    ///
    bool FetchFrame( HamJet::Protocols::BaseProtocol::NMEA0183Frame& into );

    /// Calculates the checksum
    ///
    /// @param pdata        data of an NMEA0183 frame
    /// @param dataLength   length of the data
    ///
    static uint8_t ComputeChecksum( uint8_t* pdata, uint_fast8_t dataLength );

    /// Encode NMEA0183Frame into a byte array
    ///
    /// @param frame     NMEA0183Frame to encode
    /// @param pinto     pointer to byte array to write into. Must be length NMEA0183::BufferSize
    /// @param total     total length of the encoded frame
    ///
    static void EncodeFrame( NMEA0183Frame& frame, uint8_t* pinto, uint32_t& total );

private:
    /// Current state of the decoder
    enum class State
    {
        /// Looking for the sync byte
        Sync,
        /// Looking to complete the sentence
        Sentence
    };

    // The length of the check string, including the initial ChecksumStart character
    static const uint8_t _CheckStringLength = 3;
    static const uint8_t _CRIndex = 0;
    static const uint8_t _LFIndex = 1;
    static const uint8_t _CRLFLength = 2;
    // Carriage Return Character
    static const uint8_t _CR = 0x0D;
    // Line Feed Character
    static const uint8_t _LF = 0x0A;

    static const uint8_t _ConventionalStartCharacter = '$';
    static const uint8_t _CheckStringStartCharacter = '*';
    static const uint8_t _SentenceFieldDelimiter = ',';

    /// The receive buffer size.  Must hold the largest sentence we want to support.
    /// Any message that ends up being longer than this will be discarded.
    static const uint16_t _BufferSize = NMEA0183Frame::MaximumLength;

    /// Reset the decoder after a Sentence has been Fetched or dropped.
    ///
    void Reset();

    /// Return a pointer to the epilogue and sets the provided hasChecksum flag.
    /// This will be of the format *FF\r\n, or \r\n.
    /// If there's no epilogue present yet, it will return nullptr.
    ///
    uint8_t* Epilogue( bool& hasChecksum );

    State _state;
    /// The message buffer will be populated with a single message at a time
    /// The message will always start from 0 and be written to at the write index
    /// Once the write index hits the end of the message, one of the message handlers will be called.
    uint8_t _buffer[_BufferSize];
    uint8_t _writeIndex;
};

// Global data

// Macros

// Functions

}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet

#endif // __NMEA0183_CODEC_H__

