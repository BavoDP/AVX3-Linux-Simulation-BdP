/// Definition of a 'Blob' of data.
/// Allows management of a free-form array of bytes of an unknown structure.
///

#pragma once

// Includes
#include <stdint.h>


// Types

namespace HamJet {
namespace RTE {
namespace Collections
{
/// A Blob of data.
/// Holds a pointer to an array of bytes and a count of how many bytes it is holding.
/// It is up to you to allocate and manage the memory correctly - this does not copy the bytes you give it!
/// Does do bounds checking when getting and setting individual bytes.
///
class Blob
{
public:
    /// Create a new Blob - currently holding NOTHING
    ///
    Blob() :
        _ndata( 0 ),
        _pdata( nullptr )
    { }

    /// The number of bytes currently held in this Blob
    ///
    uint32_t Count() const
    {
        return _ndata;
    }

    /// Find out if the Blob is holding anything or not
    ///
    bool IsEmpty() const
    {
        return (_pdata == nullptr) || (_ndata == 0);
    }

    /// Store a pointer to some bytes in this Blob.
    /// It's safest if you don't manipulate the content of these bytes directly.
    /// If 'count' is 0 OR 'pbytes' is nullptr, the Blob will be set as EMPTY.
    ///
    /// @param pbytes   A pointer to some bytes
    /// @param count    The number of bytes Blob pointed to
    ///
    void Set( uint8_t* pbytes, uint32_t count );

    /// Empty the Blob, while getting whatever the Blob was holding back out.
    ///
    /// @return     The original pointer to some bytes that was stored in this Blob
    ///
    uint8_t* Clear();

    /// Truncate the end of the Blob so that it only holds as many bytes as you have set.
    /// The new Count must be less than the existing Count. Useful when unpacking data into a Blob that you then want to act as if it was always
    /// like that.
    ///
    void Truncate( uint32_t newCount );

    /// Set the value of a single byte in the array pointed to by the pointer stored in this Blob.
    /// Does bounds checking.
    ///
    /// @param index    The index of the byte to set
    /// @param value    The value to set
    ///
    void SetByte( uint32_t index, uint8_t value );

    /// Get the value of a single byte in the array pointed to by the pointer stored in this Blob.
    /// Does bounds checking.
    ///
    uint8_t Byte( uint32_t index ) const;

    /// Get the pointer to the byte array held by this Blob for read-only access.
    ///
    /// @return     A pointer to the data held by the Blob
    ///
    const uint8_t* Data() const
    {
        return _pdata;
    }

    /// Get the pointer to the byte array held by this Blob for read/write access.
    ///
    /// @return     A mutable pointer to the data held by the Blob
    ///
    uint8_t* WritableData() const
    {
        return _pdata;
    }

private:
    uint32_t _ndata;
    uint8_t* _pdata;
};

}
}
}
// namespace HamJet::RTE::Collections
