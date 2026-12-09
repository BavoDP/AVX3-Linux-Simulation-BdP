/// Base functions and constants used by all NIL (NIL isn't LIN) protocol
/// implementations.
///
/// @file   NIL.h
/// @date   24/09/2015
///

#ifndef __NIL_H__
#define __NIL_H__

// Includes
#include <stdint.h>
#include "BaseProtocol/NILFrame.h"
#include "BaseProtocol/CANFrame.h"

// Defines

// Types

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
    /// Base functions and constants used by all NIL (NIL isn't LIN) protocol
    /// implementations.
    /// NIL implementations inherit from this to tag them and to provide access to
    /// the common features.
    ///
    class NIL
    {
    public:
        enum TunnelType
        {
            TunnelNone = 0x00,
            TunnelA = 0x10,
            TunnelB = 0x20,
            TunnelAll = 0x30,
        };

        /// Returns -1 if ident is invalid, otherwise returns the value (without the parity bits)
        static int32_t IdentToValue(uint8_t ident);

        /// Convert NIL frame to CAN frame. Return false if NIL frame invalid
        static bool ConvertNILFrameToCANFrame(const NILFrame &nilFrame, CANFrame &canFrame);

        /// Convert CAN frame to NIL frame.
        static void ConvertCANFrameToNILFrame( const CANFrame &canFrame, NILFrame &nilFrame, uint16_t sequenceNumber, TunnelType tunnel );

    protected:
        // Maximum length of packets on the wire, including all framing (in bytes)
        static const uint32_t MaxPacketLength = 24;
        static const uint32_t MaxCANPacketLength = 21;
        /// Length of the arbitrator in bytes
        static const uint32_t ArbitratorLength = 4;
        /// Bit to set in the arbitrator to represent a remote request (RR)
        static const uint32_t RR = 0x10000000U;
        /// The synchronisation byte at the start of each frame
        /// This is the bit-inverted Sync byte from actual LIN as LIN uses a
        /// Sync that is also a valid Ident byte - and that's just silly.
        static const uint8_t SyncByte = 0xAA;
        /// Mask for the parity bits from the identifier byte
        static const uint8_t IdentParityMask = 0xC0;
        /// Mask for the identifier value (excluding parity bits) from the identifier byte
        static const uint8_t IdentValueMask = 0x3F;
        /// Masks for the length bits from the identifier byte
        /// Note that the SDU event log encoding uses the full identifier value for the length
        static const uint8_t IdentLengthMask = 0x0F;
        /// Masks for the tunnel type bits from the identifier byte
        static const uint8_t IdentTypeMask = 0x30;

        /// Parity table that maps the data bits to the corresponding bits
        /// with the parity added on
        static const uint8_t IdentParityTable[64];

        /// Generate a valid ident byte given a length and tunnel type.
        static uint8_t MakeIdent(uint32_t length, TunnelType tunnel = TunnelAll);

        /// Return true if given ident byte is valid and encoded length is at least
        /// minLength.
        static bool CheckIdent(uint8_t ident, uint32_t minLength);

        static const uint8_t BufferSize = sizeof( HamJet::Protocols::BaseProtocol::NILFrame );
        static const uint32_t BodyOffset = 1;
        static const uint32_t ArbitratorOffset = 8;
        static const uint32_t DataOffset = 12;

    private:

        /// NILEncoderDecoder needs access to protected members
        friend class NILEncoderDecoder;

    };

}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet


// Global data

// Macros

// Functions

#endif // __NIL_H__
