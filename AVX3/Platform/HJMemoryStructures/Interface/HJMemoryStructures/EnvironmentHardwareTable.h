/// Environment Hardware Table: header structure definition
/// and static helper methods for validating environment
/// hardware tables.
///
/// Each device type has a different Environment Hardware Table structure,
/// but they all use the common header structure defined here.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Compatibility.h"


// Defines & Macros
DECLARE_SECTION(.environment_hardware_table, read)

// Types

namespace HamJet::Structures::HJMemoryStructures
{
    class EnvironmentHardwareTable
    {

    public:
        /// Generic header for Environment Hardware Tables.
        /// Each device type ihas a different Environment Hardware Table
        /// structure, but all use this generic header.
        struct Header
        {
            /// Format identifier - Used to detect structure format changes.
            /// The first 8-bits (0-255) are the 'iteration' (minor),
            /// and the next 8-bits being the 'generation' (major).
            /// Fields will not move, change size, or be deleted within a
            /// generation - i.e. new iterations are backwards-compatible and the only
            /// changes are field additions.
            struct
            {
                uint8_t Minor;
                uint8_t Major;
            } Format;

            /// Length of this structure in bytes
            uint16_t Length;

            /// CRC across all following fields and any accompanying data.
            /// NOTE that this is checked by the Bootloader which uses the STM32
            /// internal CRC Calculation Unit. Therefore the CRC must be calculated over
            /// data that starts on a 32-bit boundary, and is a whole number of 32-bit
            /// values.
            struct
            {
                uint32_t Value;
                /// End Address of the data that the CRC is calculated over. This is an
                /// absolute address, aligned to a 32-bit boundary.
                /// This can be combined with 'BaseAddress' to get the length of the data
                /// the CRC is calculated over.
                /// E.g. If this Structure is at address 0x08002000 and the last CRC-ed byte
                /// (32-bit aligned) is 0x08010000, then the CRC is over
                /// 0x08010000 - 0x08002000 - 8 = 0xDFF8 (57336) bytes.
                /// For Win32 targets this value is not used.
                uint32_t EndAddress;
            } CRCData;

            /// Base Address of this structure - useful when manipulating this as a
            /// binary file, and can be used to calculate address offsets from other
            /// addresses in this structure.
            /// For Win32 targets, this value is essentially useless.
            uint32_t BaseAddress;
        };

        /// Check that an Environment Hardware Table is valid.
        /// Checks that the header and it's data is not too big, not too small,
        /// and that the CRC is correct. Does NOT check format.
        static bool IsValidData(const Header* ptable);

        /// Check that the format is as expected.
        /// This is split from IsValidData so that higher-up classes can
        /// provide better error codes for diagnosis.
        static bool IsValidFormat(const Header* ptable, uint8_t formatMajor);

    private:

        /// Private constructor as this is a static class
        //
        EnvironmentHardwareTable() = default;

        /// Check the Length of an EnvironmentHardwareTable by examining its header
        ///
        static bool IsLengthValid(const EnvironmentHardwareTable::Header* pheader);

        /// Check the CRC of an EnvironmentHardwareTable
        /// The header pointer is used to obtain the expected CRC and the range to calculate
        /// the CRC over, and is assumed to be the base address of the full EnvironmentHardwareTable
        /// over which the CRC is calculated.
        ///
        static bool IsCRCValid(const EnvironmentHardwareTable::Header* pheader);

    }; // class EnvironmentHardwareTable

}

// External data

/// Provided by Linker - usage = &__environment_hardware_table_start__
extern uint8_t __environment_hardware_table_start__;
extern uint8_t __environment_hardware_table_end__;

// Functions
