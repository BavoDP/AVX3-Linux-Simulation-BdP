/// Reduced XBus Frame structure definition. Analogous to CANFrame or NILFrame.
/// Note that XBus messages are sent with BIG Endian byte-order.
///
/// @file   XBusReducedFrame.h
/// @date   25/06/2018
///

#ifndef __XBUS_REDUCED_FRAME_H__
#define __XBUS_REDUCED_FRAME_H__

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace Drivers
{
    /// A single Reduced XBus frame.
    ///
    struct XBusReducedFrame
    {
        /// The capacity of the data byte array.
        ///
        static const uint32_t DataCapacity = 254;

        /// The length of the checksum
        ///
        static const uint32_t ChecksumLength = 1;

        /// Message Identifier
        ///
        uint8_t Identifier;

        /// Data Length which gives the number of data bytes
        /// with valid data.
        ///
        uint8_t DataLength;

        /// Data byte array.
        /// This is one larger than DataCapacity as we also need to store the checksum.
        ///
        uint8_t Data[DataCapacity + ChecksumLength];

        /// Set the CheckSum
        /// This is the last byte to be written, so it is placed in the Data
        /// array at DataLength to enable easy writing of this struct to a device
        ///
        void SetCheckSum();

        /// Is the CheckSum valid?
        ///
        bool CheckSumIsValid() const;

        /// The total lenth in bytes of this frame, including Identifier, DataLength and Checksum
        ///
        uint16_t TotalLength() const { return (uint16_t) ( ( (uint16_t) DataLength ) + sizeof(Identifier) + sizeof(DataLength) + ChecksumLength ); };
    };

// Global data

// Macros

// Functions

}   // namespace Drivers
}   // namespace HamJet

#endif // __XBUS_REDUCED_FRAME_H__
