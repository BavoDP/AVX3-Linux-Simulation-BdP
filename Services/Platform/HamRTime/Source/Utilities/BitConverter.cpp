/// Helpers for accessing bits and bytes.
/// Converts base data types to an array of bytes, and an array of bytes to
/// base data types.
/// Based on .NET BitConverter class.
///
/// @file   BitConverter.cpp
/// @author MLH
/// @date   18/09/2008
///

// Includes
#include <stdint.h>

#include "HamRTime/Utilities/BitConverter.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

uint32_t BitConverter::GetVariant(void* pitem, uint32_t  size)
{
    switch (size)
    {
    case 1:
        return *(uint8_t *)pitem;
    case 2:
        return *(uint16_t *)pitem;
    case 4:
        return *(uint32_t *)pitem;
    default:
        _DEBUG_ASSERT_(false);
        return 0;
    }
}

int32_t BitConverter::GetSignedVariant(void* pitem, uint32_t  size)
{
    switch (size)
    {
    case 1:
        return *(int8_t *)pitem;
    case 2:
        return *(int16_t *)pitem;
    case 4:
        return *(int32_t *)pitem;
    default:
        _DEBUG_ASSERT_(false);
        return 0;
    }
}

void BitConverter::SetVariant(void* pitem, uint32_t  size, uint32_t value)
{
    switch (size)
    {
    case 1:
        *(uint8_t *)pitem = (uint8_t )value;
        break;
    case 2:
        *(uint16_t *)pitem = (uint16_t )value;
        break;
    case 4:
        *(uint32_t *)pitem = (uint32_t )value;
        break;
    default:
        _DEBUG_ASSERT_(false);
        break;
    }
}

void BitConverter::SetVariant(void* pitem, uint32_t  size, void* pvalue)
{
    switch (size)
    {
    case 1:
        *(uint8_t *)pitem = *(uint8_t *)pvalue;
        break;
    case 2:
        *(uint16_t *)pitem = *(uint16_t *)pvalue;
        break;
    case 4:
        *(uint32_t *)pitem = *(uint32_t *)pvalue;
        break;
    default:
        _DEBUG_ASSERT_(false);
        break;
    }
}


void BitConverter::ReadUInt32s(const uint32_t * pwords, uint32_t  offset, uint8_t * buffer, uint32_t  len)
{
    if (len == 0)
    {
        // Don't read anything if length is zero.
        return;
    }

    // Read first 32-bit value.
    pwords += offset >> 2;
    uint32_t word = *pwords++;
    word >>= ((offset & 3) * 8);

    // Loop through byte at a time, fetching a word whenever we're aligned
    uint32_t  i = 0;
    for (;;)
    {
        buffer[i++] = (uint8_t )word;
        if (i >= len)
        {
            // Break early if we're done so we don't fetch more words
            // than we're allowed to
            break;
        }

        offset++;
        if ((offset & 3) == 0)
        {
            word = *pwords++;
        }
        else
        {
            word >>= 8;
        }
    }
}

void BitConverter::WriteUInt32s(uint32_t * pwords, uint32_t  offset, const uint8_t * buffer, uint32_t  len)
{
    if (len == 0)
    {
        // Don't write anything if length is zero.
        return;
    }

    pwords += offset >> 2;
    uint32_t word;

    // Write any (0-3) initial bytes via a read-modify-write so we're only
    // ever accessing 32-bit words
    if ((offset & 3) != 0)
    {
        word = *pwords;

        uint32_t  start = offset & 3;
        uint32_t  end = start + len;
        if (end > 4)
        {
            end = 4;
        }

        for (uint32_t  i = start; i < end; i++)
        {
            uint32_t  shift = i * 8;
            uint32_t mask = 0xFFFFFFFF ^ (0xFF << shift);
            word = (word & mask) | (uint32_t )(*buffer++) << shift;
            len--;
        }
        *pwords++ = word;
    }

    // Copy main chunk of 32-bit words straight across
    while (len >= 4)
    {
        *pwords++ = BitConverter::ToUInt32(buffer);
        buffer += 4;
        len -= 4;
    }

    // Write any (0-3) remaining bytes via a read-modify-write so we're only
    // ever accessing 32-bit words
    if (len > 0)
    {
        word = *pwords;
        for (uint32_t  i = 0; i < len; i++)
        {
            uint32_t  shift = i * 8;
            uint32_t mask = 0xFFFFFFFF ^ (0xFF << shift);
            word = (word & mask) | (uint32_t )(*buffer++) << shift;
        }
        *pwords = word;
    }
}

uint8_t BitConverter::ReverseUInt8(uint8_t value)
{
    static const uint8_t NibbleReverse[16] = {0, 8, 4, 12, 2, 10, 6, 14, 1, 9, 5, 13, 3, 11, 7, 15};
    uint8_t result;

    result = NibbleReverse[value & 0x0F] << 4;
    result |= NibbleReverse[value >> 4];
    return result;
}

int32_t  BitConverter::MSBIndexUInt8(uint8_t value)
{
    static const int8_t NibbleMSBindex[16] = {-1, 0, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3};

    if (value & 0xF0)
    {
        return 4 + NibbleMSBindex[value >> 4];
    }
    return NibbleMSBindex[value];
}
