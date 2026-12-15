/// A pre-encoded CommandFields class for use when building the fields
/// by hand.
///
/// @file   EncodedFields.cpp
/// @date   29/07/2016
///

// Includes
#include "BaseProtocol/EncodedFields.h"


using namespace HamJet::Protocols::BaseProtocol;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

void EncodedFields::Add(uint_fast8_t fieldNo, int64_t value, uint_fast8_t width)
{
    _DEBUG_ASSERT_(width > 0 && width <= 64);

    // Add field number byte (does no checking for duplicate fields).
    _packer.AddUInt8(fieldNo);

    // Add value bytes (high byte padded with 0xFF).
    // PENDING - Is this still the best way to do this?
    value |= (int64_t)(0xFFFFFFFFFFFFFFFFLL << width);
    for (int32_t bitsLeft = width; bitsLeft > 0; bitsLeft -= 8)
    {
        _packer.AddUInt8((uint8_t)value);
        value >>= 8;
    }

    _number++;
}

void EncodedFields::Add(uint_fast8_t fieldNo, const uint8_t* pvalue, uint32_t count, bool addCount)
{
    _DEBUG_ASSERT_(count <= (_DataLength-_packer.Size()));

    // Add field number byte (does no checking for duplicate fields).
    _packer.AddUInt8(fieldNo);

    if (addCount)
    {
        _packer.AddUInt8((uint8_t)count);
    }

    AddBlob(pvalue, count);

    _number++;
}

void EncodedFields::AddBlob(const uint8_t* pvalue, uint32_t count)
{
    _DEBUG_ASSERT_(count <= (_DataLength-_packer.Size()));

    //PENDING: If addCount is false, we can't add any more fields after this.
    // We should really check for this and Assert or something...

    for (uint32_t i = 0; i < count; i++)
    {
        _packer.AddUInt8(pvalue[i]);
    }
}
