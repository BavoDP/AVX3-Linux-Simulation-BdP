/// Compute the CRC-32 CRC.
///
/// Note that this IS NOT the CRC-32 used in STM32 built-in CRC calculation unit,
/// but the one used in the PPP/Ethernet as described by RFC 1662,
/// which uses the same polynomial (0x04C11DB7) but the reflected form
/// of the CRC algorithm.
///
/// Equivalent behaviour (but different interface) to CRC<uint32_t, 0x04C11DB7, true, true, 0x00000000>,
/// which is also known as JAMCRC: https://reveng.sourceforge.io/crc-catalogue/all.htm
/// https://web.archive.org/web/20070221144121/http://www.msc.rl.ac.uk/europractice/vendors/dscrc.pdf
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Math/Binary.h"

// Defines

// Types
namespace HamJet::RTE::Utilities
{

    /// Computes the CRC-32 CRC.
    /// The polynomial is 0xEDB88320 with an initial value of 0xFFFFFFFF.
    ///
    class CRC32
    {
    public:
        /// The initial seed.
        static const uint32_t Seed = 0xFFFFFFFF;
        // The Polynomial.
        // This has been left as-is as I'm not sure who's using it.
        // This is the reflected form of the polynomial, which is actually the same as the CRC32-STM Polynomial.
        // The difference is that we are using the ReflectIn=true form of the algorithm.
        static constexpr uint32_t Poly = 0xEDB88320;
        static constexpr uint32_t UnreflectedPoly = 0x04C11DB7;
        static_assert( HamJet::RTE::Math::ReverseBits( UnreflectedPoly ) == Poly );

        /// Create a new CRC instance.
        /// Update later using ComputeHash().
        ///
        CRC32();

        /// Create a new CRC instance and update using the given data.
        ///
        /// @param pdata   the data to CRC
        /// @param length  length of the data in bytes
        /// @param skip    number of bytes to skip at the start of the data
        //
        CRC32( const void* pdata, uint32_t  length, uint32_t  skip = 0 );

        /// Clear the accumulated CRC.
        ///
        void Clear();

        /// Update the CRC with new data.
        ///
        /// @param pdata   the data to CRC
        /// @param length  length of the data in bytes
        /// @param skip    number of bytes to skip at the start of the data
        //
        void ComputeHash( const void* pdata, uint32_t  length, uint32_t  skip = 0 );

        /// Update the CRC with new data.
        ///
        /// @param pdata   the data to CRC
        /// @param length  length of the data in bytes
        /// @param skip    number of bytes to skip at the start of the data
        //
        void ComputeHash( const uint8_t* pdata, uint32_t  length, uint32_t  skip = 0 );

        /// The current computed CRC value.
        /// Note that as we are reflecting the input, but we don't reflect here, this means that this CRC
        /// has parameters ReflectIn = ReflectOut = true and XOROutput = 0x00.
        uint32_t Hash() const { return _hash; }
        uint16_t Hash16() const { return (uint16_t)_hash; }
        uint8_t Hash8() const { return (uint8_t)_hash; }


        /// Update the CRC with a 64-bit value.
        /// Use of this function means smaller data types are 0-padded to match
        /// the size of a uint64_t .
        /// Designed to be SWIG-friendly.
        ///
        /// @param value    The 64-bit value to update with
        ///
        void Add( uint64_t value ) { ComputeHash( &value, sizeof( value ) ); }

        /// Update the CRC with a 32-bit value.
        /// Use of this function means smaller data types are 0-padded to match
        /// the size of a uint32_t .
        /// Designed to be SWIG-friendly.
        ///
        /// @param value    The 32-bit value to update with
        ///
        void Add( uint32_t value ) { ComputeHash( &value, sizeof( value ) ); }

    private:
        uint32_t _hash;
    };
}
