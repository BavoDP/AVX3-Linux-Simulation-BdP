/// An interface to an object which can be packed into and unpacked from a Buffer
///

#pragma once

#include <stdint.h>

namespace HamJet {
namespace Data {
namespace Utilities
{

class IPackable
{
public:
    /// @return  The total encoded size of the object's data in bytes.
    ///
    virtual uint32_t EncodedSize() const = 0;

    /// Encode the object's data fields into a buffer.
    ///
    /// @param pbuffer          The buffer to encode the object's data into
    /// @param bufferCapacity   The maximum number of encoded bytes that can be written
    ///
    /// @return  The number of bytes encoded into the buffer
    ///
    virtual int32_t PackIntoBytes( uint8_t* pbuffer, uint32_t bufferCapacity ) const = 0;

    /// Decode the object's data fields from the bytes of a buffer.
    ///
    /// @param pbuffer          The buffer to decode the object's data from
    /// @param bufferLength     The number of encoded bytes stored in the buffer
    ///
    /// @return  'true' if the object's data was successfully unpacked, otherwise 'false'
    ///
    virtual bool UnpackFromBytes( const uint8_t* pbuffer, uint32_t bufferLength ) = 0;
};


}
}
}
// namespace HamJet::Data::Utilities
