/// A simple 2D bitset with at most 64 items
///
/// @file   TwoDimensionalBitset.h
/// @date   22/02/2017
///

// Includes
#include "HamRTime/Collections/TwoDimensionalBitset.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::RTE::Collections;

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions
TwoDimensionalBitset::TwoDimensionalBitset( uint8_t iSize, uint8_t jSize )
{
    _bits = 0;
    const uint32_t bitcount = sizeof( _bits ) * 8;
    if ( ( iSize * jSize ) > bitcount )
    {
        // Not supported
        _DEBUG_ASSERT_( false );
        _iSize = 0;
        _jSize = 0;
    }
    else
    {
        _iSize = iSize;
        _jSize = jSize;
    }

}
void TwoDimensionalBitset::Set( uint32_t i, uint32_t j, bool value )
{
    if ( ( i >= _iSize ) || ( j >= _jSize ) )
    {
        // Invalid arguments
        _DEBUG_ASSERT_( false );
    }
    else
    {
        uint32_t shift = ( j * _iSize ) + i;
        if ( value )
        {
            _bits |= ( 1uLL << shift );
        }
        else
        {
            _bits &= ~( 1uLL << shift );
        }
    }
}

bool TwoDimensionalBitset::Get( uint32_t i, uint32_t j ) const
{
    if ( ( i >= _iSize ) || ( j >= _jSize ) )
    {
        // Invalid arguments
        _DEBUG_ASSERT_( false );
        return false;
    }
    else
    {
        uint32_t shift = ( j * _iSize ) + i;
        return ( ( _bits & ( 1uLL << shift ) ) != 0 );
    }
}

bool TwoDimensionalBitset::IncrementIndices( uint32_t& i, uint32_t& j )
{
    bool atEnd = false;
    if ( ( i >= _iSize ) || ( j >= _jSize ) )
    {
        // Invalid arguments
        _DEBUG_ASSERT_( false );
        atEnd = true;
    }
    else
    {
        // PENDING - What happens if _iSize=0 or _jSize=0?
        if ( i == static_cast<uint32_t>( _iSize - 1 ) )
        {
            if ( j == static_cast<uint32_t>( _jSize - 1 ) )
            {
                atEnd = true;
            }
            else
            {
                i = 0;
                j++;
            }
        }
        else
        {
            i++;
        }
    }

    return atEnd;
}
