/// A pre-encoded Parameter-Pairs class for use when building 
/// fields by hand (useful in managed code).
///

#pragma once

// Includes
#include "BaseProtocol/BaseParameterPairs.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Packer.h"


// Types

/// A pre-encoded Parameter-Pairs class for use when building the fields
/// by hand, such as when building them from data or from inside C#.
///
/// If you already have the field metadata and can encode it more
/// easily on the C# end, use this. 
///
/// NOTE: This supports strings or blobs by packing them direct
/// into the data, including the length byte. So make sure you
/// have room!
///

namespace HamJet {
namespace Protocols {
namespace BaseProtocol
{

class EncodedFields : public BaseParameterPairs
{
public:
    EncodedFields() :
        BaseParameterPairs( _data, _DataLength ),
        _length( 0 ),
        _packer( _data, _DataLength )
    { }

    HamJet::RTE::Collections::Blob* Pack() override
    {
        _blob.Set( _data, _packer.Size() );
        return &_blob;
    };

    void Unpack( uint32_t numParamPairs ) override
    {
        (void)numParamPairs;
        // Does nothing - we don't know how to unpack
    };

    void Clear() override
    {
        // Does nothing
    }

    /// Maximum number is determined by the '_data' array size.
    /// One byte for each field number - minimum of One byte for each field value.
    uint32_t MaxNumber() const override { return _DataLength / 2; };

    uint32_t Length() const { return _length; };

    void SetNumber(uint32_t number) { _number = number; };

    /// Add a new field to the command.
    ///
    /// @param fieldNo  the field number to add
    /// @param value    the value as a generic type
    /// @param width    the width of the field in bits.  Will be
    ///                 rounded up to the next byte.  The resulting
    ///                 first 'n' bytes of value will be used.
    ///
    void Add(uint_fast8_t fieldNo, int64_t value, uint_fast8_t width);

    /// Add a new variable length field to the command.
    ///
    /// @param fieldNo  the field number to add
    /// @param pvalue   the value as a generic type
    /// @param count    the count of the field in bytes.
    /// @param addCount if true, a 'count' byte will prefix
    ///                 the data in the assembled payload.
    ///
    void Add(uint_fast8_t fieldNo, const uint8_t* pvalue, uint32_t count, bool addCount);

    /// Adds a blob of data.  Used to help SWIG write strings.
    void AddBlob(const uint8_t* pvalue, uint32_t count);

    /// Return single data byte at given index.
    uint_fast8_t DataByte(uint32_t index) const { _DEBUG_ASSERT_(index < _length); return _data[index]; }

private:
    // The biggest set of Parameter Pairs required is 223 - 6 = 217.
    // 223 is the maximum size of a NMEA2000 Fast-Packet, and 6 is how much of
    // that is used for other data.
    static const uint32_t _DataLength = 217;
    uint8_t _data[_DataLength];
    uint32_t _length;
    HamJet::Data::Utilities::Packer _packer;
};

}
}
}
// namespace HamJet::Protocols::BaseProtocol


// Global data

// Macros

// Functions
