/// NMEA0183 Frame structure definition. Analogous to CANFrame or NILFrame.
/// Populated by the NMEA0183Codec.
///
/// @file   NMEA0183Frame.h
/// @date   21/11/2017
///

#ifndef __NMEA0183_FRAME_H__
#define __NMEA0183_FRAME_H__

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{
class NMEA0183Frame
{
public:
    /// NMEA0183 Section 5.3, the maximum length of a Frame is 82 characters
    /// including the starting deliminator ($ or !) and the terminating <CR><LF>
    static const uint32_t MaximumLength = 82;

    // There are 3 bytes of guaranteed framing overhead ($...\r\n), plus a single comma after the ID we don't need to store.
    // Some Frames also have checksums but not all, so we must size our data buffer for the worst case that all other bytes are data.
    static const uint32_t OverheadByteCount = 4;
    // //HAMCTL/Information Libraries/Resources Library/Knowledge/Technology/Protocols/NMEA 0183 - Ver 4.11/
    //   Hamilton Jet 20181112 NMEA 0183 Release Version 4 11 FINAL.PDF
    static const uint32_t MaximumTalkerLength = 4;
    static const uint32_t MinimumTalkerLength = 1;
    static const uint32_t MaximumIDLength = 4;
    static const uint32_t MinimumIDLength = 2;
    static const uint32_t ChecksumLength = 3;
    // Subtract the framing and talker/ID bytes and we get the maximum
    // data length, for a Frame with no checksum.
    static const uint32_t MaximumDataLength = ( MaximumLength - OverheadByteCount - MinimumTalkerLength - MinimumIDLength );

    /// Construct a new Frame with everything initialised to 0 or '\0'.
    ///
    NMEA0183Frame();

    /// @return the Talker of this Frame as a null terminated byte array
    ///
    const uint8_t* Talker() const;

    /// Set the Talker of this Frame.
    ///
    /// @return false if the length is invalid.
    ///
    bool SetTalker( const uint8_t* pdata, uint32_t length );

    /// @return the ID of this Frame as a null terminated byte array
    ///
    const uint8_t* ID() const;

    /// Set the ID of this Frame.
    ///
    /// @return false if the length is invalid.
    ///
    bool SetID( const uint8_t* pdata, uint32_t length );

    /// Get the next field of this Frame as a null terminated string.
    /// Use Rewind to start from the beginning again.
    ///
    /// @return     A null terminated string containing the value of the field
    ///             A single null terminator if the field is empty
    ///             nullptr if there are no more fields.
    ///
    const uint8_t* GetNextField();

    /// Rewind the Frame so that GetNextField returns the first field again.
    ///
    void Rewind();

    /// Set the next field of this Frame to the supplied data.
    /// Empty fields must be set with a length of 0.
    /// Use ClearFields to clear all fields.
    ///
    /// @return false if the length was too large to be copied.
    ///         If this occurs all fields will be Cleared.
    ///
    bool SetNextField( const uint8_t* pdata, uint32_t length, bool hasChecksum=true );

    /// Clear all fields of this Frame.
    ///
    void ClearFields();

private:
    /// Copy data from one byte array into another, then null terminate.
    ///
    /// @return false if the length was too large to be copied.
    ///
    bool CopyInto( uint8_t* pinto, uint32_t maximumLength, const uint8_t* pfrom, uint32_t length );

    // Note the + 1 for null terminators where required
    static const uint32_t _TalkerBufferSize = MaximumTalkerLength + 1;
    static const uint32_t _IDBufferSize = MaximumIDLength + 1;
    static const uint32_t _DataBufferSize = MaximumDataLength + 1;
    uint8_t _talker[_TalkerBufferSize];
    uint8_t _id[_IDBufferSize];
    uint8_t _data[_DataBufferSize];
    uint32_t _dataLength;
    uint8_t* _pnextField;
};

// Global data

// Macros

// Functions

}   // namespace BaseProtocol
}   // namespace Protocols
}   // namespace HamJet

#endif // __NMEA0183_FRAME_H__

