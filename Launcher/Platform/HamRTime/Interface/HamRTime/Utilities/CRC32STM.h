/// Compute the CRC-32 CRC.
///
/// Note that this IS NOT the CRC-32 used in PPP/Ethernet as described by
/// RFC 1662, but the one used in the STM32 built-in CRC calculation unit,
/// which uses the same polynomial (0x04C11DB7) but the NON-reflected form
/// of the CRC algorithm.
/// See https://www.st.com/resource/en/application_note/an4187-using-the-crc-peripheral-in-the-stm32-family-stmicroelectronics.pdf
///
/// Equivalent behaviour (but different interface) to CRC<uint32_t, 0x04C11DB7, false, false, 0x00000000>,
/// which is also known as MPEG-2. https://reveng.sourceforge.io/crc-catalogue/all.htm
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet::RTE::Utilities
{

    /// Computes the CRC-32 (ST) CRC.
    ///
    /// As used in the STM32 built-in CRC unit.
    /// The polynomial is 0x04C11DB7 with an initial value of 0xFFFFFFFF.
    ///
    /// Note that this is not the CRC-32 used in PPP/Ethernet - the polynomial is
    /// the same but the algorithm is not.
    ///
    class CRC32STM
    {
    public:
        /// The initial seed.
        static const uint32_t Seed = 0xFFFFFFFF;
        // The Polynomial (according to the STM32 Reference Manual).
        static const uint32_t Poly = 0x04C11DB7;

        /// Create a new CRC instance.
        /// Update later using ComputeHash().
        ///
        CRC32STM();

        /// Create a new CRC instance and update using the given data.
        ///
        /// @param pdata   the data to CRC
        /// @param length  length of the data in bytes
        /// @param skip    number of bytes to skip at the start of the data
        //
        CRC32STM( const void* pdata, uint32_t  length, uint32_t  skip = 0 );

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
        uint32_t Hash() const { return _hash; }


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
