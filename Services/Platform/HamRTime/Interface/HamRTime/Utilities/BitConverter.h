/// Helpers for accessing bits and bytes.
/// Converts base data types to an array of bytes, and an array of bytes to
/// base data types.
/// Based on .NET BitConverter class.
///
/// @file   BitConverter.h
/// @author MLH
/// @date   18/09/2008
///

#ifndef __BITCONVERTER_H__
#define __BITCONVERTER_H__

// Includes
#include <stdint.h>

// Defines

// Types

/// Helpers for accessing bits and bytes.
/// Converts base data types to an array of bytes, and an array of bytes to
/// base data types.
/// Based on .NET BitConverter class.
///
class BitConverter
{
public:
    /// Gets a variable sized field at the given address as an unsigned integer
    static uint32_t GetVariant(void* pitem, uint32_t  size);

    /// Gets a variable sized field at the given address as a signed integer
    static int32_t GetSignedVariant(void* pitem, uint32_t  size);

    /// Sets a variable sized field from the given unsigned integer
    static void SetVariant(void* pitem, uint32_t  size, uint32_t value);

    /// Sets a variable sized field from the given pointer
    static void SetVariant(void* pitem, uint32_t  size, void* pvalue);

    /// NOTE: we hereby define the following functions to be little endian.
    /// The .NET BitConverter API doesn't actually specify the byte order of
    /// ToUInt16 etc; in other words, .NET does "system byte order". This is
    /// a bit nasty, and since we always want little-endian (least significant
    /// byte first) and that's what our processors are anyway, we've gone
    /// ahead and specified these are little endian.

    /// Convert the two bytes stored at pbytes to a uint16_t .
    static uint16_t ToUInt16(const uint8_t * pbytes);

    /// Convert the four bytes stored at pbytes to a uint32_t .
    static uint32_t ToUInt32(const uint8_t * pbytes);

    /// Convert the eight bytes stored at pbytes to a uint64_t .
    static uint64_t ToUInt64(const uint8_t * pbytes);

    /// Convert the given value from a uint16_t to two bytes at pinto.
    static void FromUInt16(uint8_t * pinto, uint16_t value);

    /// Convert the given value from a uint32_t to four bytes at pinto.
    static void FromUInt32(uint8_t * pinto, uint32_t value);

    /// Convert the given value from a uint64_t to eight bytes at pinto.
    static void FromUInt64(uint8_t * pinto, uint64_t value);

    /// Fill byte buffer by reading from a uint32_t array at given address, used
    /// for reading from memory which must be accessed as 32-bit values.
    ///
    static void ReadUInt32s(const uint32_t * address, uint32_t  offset, uint8_t * buffer, uint32_t  len);

    /// Write from byte buffer to uint32_t array at given address, used for
    /// writing to memory which must be accessed as 32-bit values.
    ///
    static void WriteUInt32s(uint32_t * address, uint32_t  offset, const uint8_t * buffer, uint32_t  len);

    /// Reverse the order of bits in an 8 bit byte.
    static uint8_t ReverseUInt8(uint8_t value);

    /// Return the index (log2) of the most significant bit in the byte
    /// returns -1 if no bits set
    static int32_t  MSBIndexUInt8(uint8_t value);
};

// Global data

// Macros

// Functions

inline uint16_t BitConverter::ToUInt16(const uint8_t * pbytes)
{
    return (uint16_t )pbytes[0] | ((uint16_t )pbytes[1] << 8);
}

inline uint32_t BitConverter::ToUInt32(const uint8_t * pbytes)
{
    return (uint32_t )pbytes[0] | ((uint32_t )pbytes[1] << 8) |
          ((uint32_t )pbytes[2] << 16) | ((uint32_t )pbytes[3] << 24);
}

inline uint64_t BitConverter::ToUInt64(const uint8_t * pbytes)
{
    return ToUInt32(pbytes) | ((uint64_t )ToUInt32(pbytes + sizeof(uint32_t )) << 32);
}

inline void BitConverter::FromUInt16(uint8_t * pinto, uint16_t value)
{
    pinto[0] = (uint8_t )(value >> 0);
    pinto[1] = (uint8_t )(value >> 8);
}

inline void BitConverter::FromUInt32(uint8_t * pinto, uint32_t value)
{
    pinto[0] = (uint8_t )(value >> 0);
    pinto[1] = (uint8_t )(value >> 8);
    pinto[2] = (uint8_t )(value >> 16);
    pinto[3] = (uint8_t )(value >> 24);
}

inline void BitConverter::FromUInt64(uint8_t * pinto, uint64_t value)
{
    FromUInt32(pinto, (uint32_t )value);
    FromUInt32(pinto + sizeof(uint32_t ), (uint32_t )(value >> 32));
}

inline uint8_t ToUInt8(const uint8_t * p)
{
    return p[0];
}

inline void FromUInt8(uint8_t * pinto, uint32_t v)
{
    pinto[0] = (uint8_t )v;
}

inline uint32_t ToUInt24(const uint8_t * p)
{
    return p[0] | ((uint32_t )p[1] << 8) | ((uint32_t )p[2] << 16);
}

inline void FromUInt24(uint8_t * pinto, uint32_t v)
{
    pinto[0] = (uint8_t )(v >> 0);
    pinto[1] = (uint8_t )(v >> 8);
    pinto[2] = (uint8_t )(v >> 16);
}

inline uint64_t ToUInt48(const uint8_t * p)
{
    return p[0] | ((uint64_t )p[1] << 8) | ((uint64_t )p[2] << 16) | ((uint64_t )p[3] << 24) | ((uint64_t )p[4] << 32) | ((uint64_t )p[5] << 40);
}

inline void FromUInt48(uint8_t * pinto, uint64_t v)
{
    pinto[0] = (uint8_t )(v >> 0);
    pinto[1] = (uint8_t )(v >> 8);
    pinto[2] = (uint8_t )(v >> 16);
    pinto[3] = (uint8_t )(v >> 24);
    pinto[4] = (uint8_t )(v >> 32);
    pinto[5] = (uint8_t )(v >> 40);
}

inline uint64_t ToUInt44(const uint8_t * p)
{
    return ToUInt48(p) & ((1uLL << 44) - 1);
}

inline void FromUInt44(uint8_t * pinto, uint64_t v)
{
    FromUInt48(pinto, v);
    pinto[5] &= 0x0F;
}

inline uint32_t ToUInt19(const uint8_t * p)
{
    return ToUInt24(p) & ((1U << 19) - 1);
}

inline void FromUInt19(uint8_t * pinto, uint32_t v)
{
    FromUInt24(pinto, v);
    pinto[2] &= 0x07;
}
#endif // __BITCONVERTER_H__
