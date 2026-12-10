/// Hemisphere GNSS Frame structure definition. Analogous to CANFrame or NILFrame.
/// Populated by the HemisphereGNSSCodec.
///
/// @file   HemisphereGNSSFrame.h
/// @date   21/11/2017
///

#ifndef __HEMISPHERE_GNSS_FRAME_H__
#define __HEMISPHERE_GNSS_FRAME_H__

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
class HemisphereGNSSFrame
{
public:
    /// PENDING: Check the actual maximum data length
    /// For now this is the same as the CTL JACM
    static const uint32_t MaximumLength = 200;
    /// Length of the BIN specifier ("BIN") in the Frame
    static const uint32_t BinSpecifierByteCount = 3;
    /// The BIN ID takes up two bytes
    static const uint32_t IDByteCount = 2;
    /// The Data Length takes up two bytes
    static const uint32_t LengthByteCount = 2;
    /// For the convienience of the codec, the offsets from the start of the Frame (excluding the sync byte):
    static const uint32_t IDOffset = BinSpecifierByteCount;
    static const uint32_t LengthOffset = IDOffset + IDByteCount;
    static const uint32_t DataOffset = LengthOffset + LengthByteCount;

    /// Construct a new, empty frame
    ///
    HemisphereGNSSFrame();

    /// @return the ID of this Frame.
    ///
    uint16_t ID() const;

    /// Set the ID of this Frame.
    ///
    void SetID( uint16_t id );

    /// @return a pointer to the data in this Frame
    ///
    const uint8_t* Data() const;

    /// @return the length of the data in this Frame
    ///
    uint32_t DataLength() const;

    /// Set the data and the length of this Frame.
    /// Copies the data buffer given.
    ///
    /// @return false if the length was too large to be copied.
    ///
    bool SetData( const uint8_t* pdata, uint32_t length );

private:
    static const uint32_t _MaximumDataLength = MaximumLength - BinSpecifierByteCount - IDByteCount - LengthByteCount;
    uint16_t _id;
    uint32_t _dataLength;
    uint8_t _data[_MaximumDataLength];
};

// Global data

// Macros

// Functions

}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet

#endif // __HEMISPHERE_GNSS_FRAME_H__
