/// HemisphereGNSS message codec. Decodes bytes into HemisphereGNSS Messages.
/// Based off the BINDecoder in the CTL JACM
///
/// PENDING: Only supports Decoding
///
/// @file   HemisphereGNSSCodec.h
/// @date   21/11/2017
///

#ifndef __HEMISPHEREGNSS_CODEC_H__
#define __HEMISPHEREGNSS_CODEC_H__

// Includes
#include "BaseProtocol/HemisphereGNSSFrame.h"

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
class HemisphereGNSSCodec
{
public:
    /// Create a codec which can be fed with bytes until it has a whole Message.
    ///
    HemisphereGNSSCodec();

    /// Decode HemisphereGNSSMessage from a stream of bytes by receiving one
    /// byte at a time.
    /// Will return true once a valid Message has been built.
    /// FetchMessage must be called once a valid Message has been built before the next call to Decode,
    /// otherwise the Message will be lost.
    ///
    /// @param byte             next byte in the stream
    ///
    bool DecodeByte( uint8_t byte );

    /// Check whether the data currently decoded is a complete message.
    /// Includes checking for a valid Header, valid data length and a CRLF at the end.
    ///
    /// @return     false if the codec does not currently have a valid Message.
    ///             true if it does.
    ///
    bool HasFrame();

    /// Fetch a decoded Message Frame
    ///
    /// @param into     reference to HemisphereGNSSMessage to write to
    ///
    bool FetchFrame( HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame& into );

private:
    /// Current state of the decoder
    enum class State
    {
        /// Looking for the sync byte
        Sync,
        /// Looking to complete the message
        Message
    };

    static const char* _BinSpecifier;
    /// Length of the checksum in bytes
    static const uint32_t _ChecksumLength = 2;
    /// Length of the ending CRLF in bytes
    static const uint32_t _CRLFLength = 2;
    // Carriage Return Character
    static const uint8_t _CR = 0x0D;
    // Line Feed Character
    static const uint8_t _LF = 0x0A;

    static const uint8_t _MessageStartCharacter = '$';

    /// The receive buffer size.  Must hold the largest sentence we want to support.
    /// Any message that ends up being longer than this will be discarded.
    static const uint16_t _BufferSize = HemisphereGNSSFrame::MaximumLength;

    /// Reset the decoder after a Sentence has been Fetched or dropped.
    ///
    void Reset();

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
} // namespace BaseProtocol
} // namespace Protocols
} // namespace HamJet

#endif // __HEMISPHEREGNSS_CODEC_H__
