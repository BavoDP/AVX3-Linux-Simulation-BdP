/// A helper class for uP Internal Flash Layout.
/// NOTE: currently only support STM32F3xx and STM32F4xx.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HamRTime/Diagnostics/Debug.h"

// Types
namespace HamJet {
namespace Drivers
{
    class uPInternalFlashLayout
    {
    public:
        // STM32F3xx
        static constexpr uint32_t STM32F3xxFlashStartAddress = 0x08000000u;
        // Sector/page size is the same for all sectors: [2048] * 256
        static constexpr uint32_t STM32F3xxPageSize = 2048u;
        static constexpr uint32_t STM32F3xxFlashCapacity = STM32F3xxPageSize * 256u;
        // The number of bytes that will be programmed in one 'Go'
        static constexpr uint32_t STM32F3xxWriteSize = 4096;

        // STM32F4xx
        static constexpr uint32_t STM32F4xxFlashStartAddress = 0x08000000u;
        // Sectors type 1: [16 * 1024] * 4
        // Sectors type 2: [64 * 1024] * 1
        // Sectors type 3: [128 * 1024] * 7
        static constexpr uint32_t STM32F4xxSectorType1Size = 16u * 1024u;
        static constexpr uint32_t STM32F4xxSectors2Start = STM32F4xxSectorType1Size * 4u;
        static constexpr uint32_t STM32F4xxSectorType2Size = 64u * 1024u;
        static constexpr uint32_t STM32F4xxSectors3Start = STM32F4xxSectors2Start + ( STM32F4xxSectorType2Size * 1u );
        static constexpr uint32_t STM32F4xxSectorType3Size = 128u * 1024u;
        static constexpr uint32_t STM32F4xxFlashCapacity = STM32F4xxSectors3Start + ( STM32F4xxSectorType3Size * 7u );

        // The number of bytes that will be programmed in one 'Go'
        static constexpr uint32_t STM32F4xxWriteSize = 8192;

        /// Finds the flash start address
        /// Return true if calculation succeed
        ///
        static bool FlashStartAddress( HamJet::Types::HJTypes::uPType type, uint32_t& flashStartAddress );

        /// Calculate the offset from the start of the page that address resides within.
        /// Return true if calculation succeed
        ///
        static bool CalculateOffset( HamJet::Types::HJTypes::uPType type, uint32_t address, uint32_t& offset );

        /// Calculate the page number.
        /// Return true if calculation succeed
        ///
        static bool CalculatePage( HamJet::Types::HJTypes::uPType type, uint32_t address, uint32_t& page );

    };

}
}