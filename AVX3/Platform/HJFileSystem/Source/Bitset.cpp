/// A Bitset that stores information about the state of a storage device for HJFileSystem
///

// Includes
#include "Bitset.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/CRC32STM.h"
#include "HJDataUtilities/Packer.h"
#include "HJDataUtilities/Unpacker.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;

namespace HamJet::DataAccess
{

Bitset::Bitset() :
    _helper( _data.Bits, BitsetCount )
{
}

Bitset::Bitset(uint64_t sequenceNumber) :
    _helper( _data.Bits, BitsetCount )
{
    _data.Version = Version;
    _data.SequenceNumber = sequenceNumber;
    _helper.SetAll(false);
    for ( uint8_t i = 0; i < ReservedCount; i++ )
    {
        _data.Reserved[i] = 0;
    }
    _dataIsValid = true;
}

uint64_t Bitset::SequenceNumber()
{
    _DEBUG_ASSERT_( _dataIsValid );
    if ( !_dataIsValid )
    {
        return 0;
    }
    return _data.SequenceNumber;
}

void Bitset::IncrementSequenceNumber( )
{
    _DEBUG_ASSERT_( _dataIsValid );
    if ( _dataIsValid )
    {
        // We could do something to handle wrapping here
        // but uint64_t should be large enough
        _data.SequenceNumber += 1;
    }
}

bool Bitset::Get( uint32_t index )
{
    _DEBUG_ASSERT_( _dataIsValid );
    if ( !_dataIsValid )
    {
        return false;
    }
    return _helper.Get( index );
}

void Bitset::Set( uint32_t index, bool value )
{
    _DEBUG_ASSERT_( _dataIsValid );
    if ( _dataIsValid )
    {
        _helper.Set( index, value );
    }
}

uint8_t* Bitset::DataIn()
{
    // We're expecting some new data to come in so assume the worst
    _dataIsValid = false;
    // This pointer should just go straight into the read function
    return reinterpret_cast<uint8_t*>(&_data);
}

const uint8_t* Bitset::DataOut()
{
    if ( _dataIsValid )
    {
        // The data was valid when it came in, but may have been modified since
        _data.CRC = CalculateCRC();
        // This pointer should just go straight into the write function
        return reinterpret_cast<uint8_t*>( &_data );
    }
    else
    {
        // The data wasn't valid when it came in, we're not going to validate invalid data by
        // putting a good CRC on it and letting them write it out!
        _DEBUG_ASSERT_( false );
        return nullptr;
    }
}

uint32_t Bitset::DataSize()
{
    return BitsetDataSize;
}

bool Bitset::Validate()
{
    // Check the CRC
    uint32_t calculatedCRC = CalculateCRC();
    if ( _data.CRC == calculatedCRC )
    {
        // The data is good and ready to use
        _dataIsValid = true;
    }
    else
    {
        // the CRC was bad!
        // Let the user know not to try use this data, we'll assert and stop them if they do
        _dataIsValid = false;
        Trace::WriteLineIf( "%s: BadCRC Got %u Expected %u", __FUNCTION__, _data.CRC, calculatedCRC );
    }
    // Check for consistency of data
    if ( _dataIsValid )
    {
        if ( _data.Version != Version )
        {
            // File System versions are NOT backwards or forwards compatible
            _dataIsValid = false;
            Trace::WriteLine( "%s: Unexpected version %u (expected %u)", __FUNCTION__, _data.Version, Version );
        }
    }

    return _dataIsValid;
}

uint32_t Bitset::CalculateCRC()
{
    // CRC is over all the fields up to the BitsetCRC
    CRC32STM crc( reinterpret_cast<uint8_t*>( &_data ), BitsetCRCLength, BitsetCRCStart );
    return crc.Hash();
}

}
