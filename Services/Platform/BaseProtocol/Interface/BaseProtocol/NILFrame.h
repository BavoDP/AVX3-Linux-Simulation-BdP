/// Provides definition of physical layer NIL Frame.
///
/// @file   NILFrame.h
/// @date   21/01/2016
///

#ifndef __NILFRAME_H__
#define __NILFRAME_H__

// Includes
#include <stdint.h>

// Defines & Macros

// Types

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
    /// A single NIL frame.
    ///
    struct NILFrame
    {
        /// Create a new NIL frame
        ///
        NILFrame() :
            Ident( 0 )
        { }
        
        /// The sync byte (0xAA)
        uint8_t Sync;
        /// The identifier with length, tunnel type, and parity. The length
        /// covers the body consisting of the arbitrator and data.
        uint8_t Ident;
        /// The sequence number of the frame.
        uint16_t SequenceNumber;
        /// The time stamp in ms.
        uint32_t TimeStamp;
        /// The four byte arbitrator with any other special bits set
        uint32_t Arbitrator;
        /// Up to 11 bytes of data.  Usually up to 8 bytes due to
        /// carrying CAN frames.
        uint8_t Data[11];
        /// The NILChecksum checksum across the ident and all bytes of
        /// data.
        uint8_t Checksum;
    };

// Global data

// Functions

}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet

#endif // __NILFRAME_H__
