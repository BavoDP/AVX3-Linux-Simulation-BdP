/// Base functions and constants used by all NIL (NIL isn't LIN) protocol
/// implementations.
///
/// @file   NIL.cpp
/// @date   24/09/2015
///

// Includes
#include <cstring>

#include "BaseProtocol/NIL.h"
#include "BaseProtocol/NILChecksum.h"
#include "HamRTime/Utilities/BitConverter.h"
#include "HamRTime/Math/Math.h"


using HamJet::Protocols::BaseProtocol::NILChecksum;
using namespace HamJet::RTE::Math;

// Defines

// Types

// External data

// Local data

// Constant data

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{

    // Maps data bits to data bits with parity
    const uint8_t NIL::IdentParityTable[64] =
    {
    //  0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x80, 0xC1, 0x42, 0x03, 0xC4, 0x85, 0x06, 0x47,
    //  0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
        0x08, 0x49, 0xCA, 0x8B, 0x4C, 0x0D, 0x8E, 0xCF,
    //  0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
        0x50, 0x11, 0x92, 0xD3, 0x14, 0x55, 0xD6, 0x97,
    //  0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
        0xD8, 0x99, 0x1A, 0x5B, 0x9C, 0xDD, 0x5E, 0x1F,
    //  0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
        0x20, 0x61, 0xE2, 0xA3, 0x64, 0x25, 0xA6, 0xE7,
    //  0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
        0xA8, 0xE9, 0x6A, 0x2B, 0xEC, 0xAD, 0x2E, 0x6F,
    //  0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
        0xF0, 0xB1, 0x32, 0x73, 0xB4, 0xF5, 0x76, 0x37,
    //  0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F
        0x78, 0x39, 0xBA, 0xFB, 0x3C, 0x7D, 0xFE, 0xBF
    };


    // Global data

    // Macros

    // External Functions

    // Local Functions

    uint8_t NIL::MakeIdent(uint32_t length, TunnelType tunnel /*=TunnelCANAll*/)
    {
        return IdentParityTable[tunnel | (length & IdentLengthMask)];
    }

    int32_t NIL::IdentToValue(uint8_t ident)
    {
        int32_t val = ident & ~IdentParityMask;
        if (ident != IdentParityTable[val])
        {
            // Parity is wrong
            return -1;
        }
        return val;
    }

    bool NIL::CheckIdent(uint8_t ident, uint32_t minLength)
    {
        if (ident != IdentParityTable[ident & ~IdentParityMask])
        {
            // Parity is wrong
            return false;
        }
        else if ((ident & IdentTypeMask) == TunnelNone)
        {
            // Invalid frame type
            return false;
        }
        else if ((uint32_t)(ident & IdentLengthMask) < minLength)
        {
            // Too short
            return false;
        }
        else
        {
            // Ident byte valid
            return true;
        }
    }

    bool NIL::ConvertNILFrameToCANFrame(const NILFrame &nilFrame, CANFrame &canFrame)
    {
        // Convert the NILFrame to a CANFrame.
        canFrame.SetIdentifier( nilFrame.Arbitrator );

        if ((nilFrame.Ident & IdentLengthMask) < ArbitratorLength)
        {
            // Valid NIL frames have a length of at least 4 bytes
            return false;
        }

        uint8_t dlc = (nilFrame.Ident & IdentLengthMask) - ArbitratorLength;

        canFrame.SetData( nilFrame.Data, dlc);

        canFrame.SetTimeStamp( nilFrame.TimeStamp );

        canFrame.SetReceivedPortIndex( 0 );

        return true;
    }


    void NIL::ConvertCANFrameToNILFrame(const CANFrame &canFrame, NILFrame &nilFrame, uint16_t sequenceNumber, TunnelType tunnel)
    {
        // CAN allows the DLC to be more than 8, but our CAN-over-stream DOESN'T!!!
        // PENDING: MLH: Higher DLC codes are used in NMEA 2000 to detect
        // redundant messages.  We may want this as well.
        uint32_t length = canFrame.DLC();

        length = Min(length, 8U);

        // Sync + Ident + SequenceNumber + TimeStamp + Arbitrator + Data + Checksum
        uint32_t total = 1 + 1 + 2 + 4 + 4 + length + 1;

        nilFrame.Sync = SyncByte;

        nilFrame.Ident = MakeIdent(ArbitratorLength + length, tunnel /*=TunnelNone*/);

        nilFrame.SequenceNumber = sequenceNumber;

        nilFrame.TimeStamp = canFrame.TimeStamp();

        nilFrame.Arbitrator = canFrame.Identifier();

        memcpy(nilFrame.Data, canFrame.PeekData(), length);

        // NILChecksum over Ident, SequenceNumber, TimeStamp, Arbitrator and Data
        NILChecksum checksum((uint8_t*)&nilFrame + 1, total - 1 - 1);

        // Slap checksum on end of data - needed in Bootloaders where we convert NILFrame to a uint8_t*
        nilFrame.Data[length] = checksum.Hash();

        nilFrame.Checksum = checksum.Hash();
    }

}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet
