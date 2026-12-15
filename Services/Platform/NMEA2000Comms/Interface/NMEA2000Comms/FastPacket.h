/// A helper to manage the complexities of NMEA2000 Fast Packet Sequence and Frame Numbers.
/// Designed to handle both HJ "special" Fast Packets, as well as NMEA2000 compliant Fast Packets.
///

#pragma once

// Includes
#include "HamRTime/Utilities/WrapCounter.h"

// Defines

// Types
namespace HamJet {
namespace Comms {
namespace NMEA2000
{

    // Because we made an error with an earlier implementation, we need
    // to support that error forever on our internal networks.
    // The true NMEA2000 Format needs to be used to communicate to other
    // NMEA2000 devices on external networks.
    enum class FastPacketFormat
    {
        HJ,
        NMEA2000,
        Disabled
    };

    // When receiving a Fast Packet Frame,
    // It may either be the start of a new Fast Packet PDU,
    // the continuation of an existing PDU, or something completely
    // unexpected.
    enum class FastPacketStatus
    {
        FirstFrame,
        ExpectedFrame,
        UnexpectedFrame
    };

    class FastPacket
    {
    public:
        FastPacket( FastPacketFormat format );

        /// Get the first byte to put into a Fast Packet Frame, depending on the current
        /// Sequence and Frame numbers.
        ///
        uint8_t GetFirstByte() const;

        /// Check the first byte of an incoming frame to see what its status is.
        ///
        FastPacketStatus CheckIncomingFrame( uint8_t receivedFirstByte ) const;

        /// Get whether this is the first frame of a Fast Packet message.
        ///
        bool IsFirstFrameOfMessage() const;

        /// Reset the FastPacket to get it ready for sending a new message.
        /// Resets the Frame Number but leaves the Sequence Number alone.
        ///
        void Reset();

        /// Reset the FastPacket to get it ready for receiving a new message.
        /// Resets the Frame Number and sets the Sequence Number to match that
        /// of the first byte given.
        ///
        void Reset( uint8_t receivedFirstByte );

        /// Register that a frame has been processed (either sent or received).
        ///
        void FrameProcessed();

        /// Register that a Message has been completed (either sent or received).
        ///
        void MessageCompleted();

        /// Get the Frame Number
        /// Intended only to be used for Logging.
        ///
        uint8_t FrameNumber() const;

        /// Get the Sequence Number
        /// Intended only to be used for Logging.
        ///
        uint8_t SequenceNumber() const;

        /// Report the Format in use
        ///
        FastPacketFormat Format() const { return _Format; }

    private:
        uint8_t UnpackFrameNumber( uint8_t firstByte ) const;

        uint8_t UnpackSequenceNumber( uint8_t firstByte ) const;

        // 3 bit sequence number
        static constexpr uint8_t _SequenceNumberWidth = 3;
        static constexpr uint8_t _MaximumSequenceNumber = 7;
        // 5-bit frame number
        static constexpr uint8_t _FrameNumberWidth = 5;
        static constexpr uint8_t _MaximumFrameNumber = 31;

        const FastPacketFormat _Format;
        // Sequence number is incremented each packet of the same PGN,
        // to distinguish separate fast-packet messages of the same PGN
        HamJet::RTE::Utilities::WrapCounter<uint8_t> _sequenceNumber;
        // Frame number is incremented each frame to determine the order
        // of the frame in the packet. Reset each new PDU.
        HamJet::RTE::Utilities::WrapCounter<uint8_t> _frameNumber;
    };
}
}
}