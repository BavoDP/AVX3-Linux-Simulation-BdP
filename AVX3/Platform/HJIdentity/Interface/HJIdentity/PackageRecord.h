/// Package Record structure.
///

#pragma once

// Includes
#include <stdint.h>
#include <stddef.h>

#include "HamRTime/Compatibility.h"
#include "EnvironmentIdentityTable.h"


// Defines & Macros
DECLARE_SECTION(.package_record, read)


// Types

namespace HamJet {
namespace Characteristics {
namespace Identity
{
    /// Structure that holds the Package Record (including Version).
    /// Usually stored at the start of the next free page of Flash memory.
    ///
    /// Used by Bootloader so DO NOT MOVE anything in later formats!
    ///
    typedef struct PackageRecord
    {
        /// Current Package Record Format number
#define PACKAGE_RECORD_FORMAT_MAJOR     0x01
#define PACKAGE_RECORD_FORMAT_MINOR     0x00
#ifdef __cplusplus
        static const uint8_t FormatMajor = PACKAGE_RECORD_FORMAT_MAJOR;
        static const uint8_t FormatMinor = PACKAGE_RECORD_FORMAT_MINOR;
#endif
        /// Format identifier - Used to detect structure format changes.
        /// This is a 16-bit number, with the bottom 8-bits (0-255) being the
        /// 'iteration' (minor), and the top 8-bits being the 'generation' (major).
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
        /// For this structure - there is no accompanying data.
        struct
        {
            uint32_t Value;
            /// End Address of the data that the CRC is calculated over. This is an
            /// absolute address, aligned to a 32-bit boundary.
            /// This can be combined with 'BaseAddress' to get the length of the data
            /// the CRC is calculated over.
            /// E.g. If this Structure is at address 0x08002000 and the last CRC-ed byte
            /// (32-bit aligned) is 0x08002020, then the CRC is over
            /// 0x08002020 - 0x08002000 - 8 = 0x18 (24) bytes.
            uint32_t EndAddress;
        } CRCData;

        /// Base Address of this structure - useful when manipulating this as a
        /// binary file, and can be used to calculate address offsets from other
        /// addresses in this structure.
        uint32_t BaseAddress;

        /// CRC of Application this Package Version is for.
        /// Must match the CRCValue in the Application CodeBlockHeader.
        /// Used to help detect an old Package Version on a new Application.
        uint32_t AppCRC;

        /// Version of the Package.
        /// Arranged for convenient struct packing (with no gaps).
        struct
        {
            /// Package Version Build number.
            uint32_t Build;
            /// Package Version Set number.
            uint16_t Set;
            /// Package Version Stage.
            uint8_t Stage;
            /// Package Version Patch level (used to be just Pad[1] = FILL)
            uint8_t Patch;
        } Version;

        /// Labels are strings containing manufacturing information. In this case
        /// the information is the part number of the package.
        /// Strings less than the maximum length are stored NULL-terminated, and
        /// messages only contain the valid string (without any NULL-terminator).
        /// Package PartNumber
        char PackagePartNumber[LabelLength];

        /// This structure must be a multiple of 4 bytes long (32 bits).
        /// This is a requirement of the STM32 built-in CRC.
        /// If you change this structure, be aware that you may need to
        /// adjust the padding...
        uint8_t Fill[2];

        /// TOTAL number of BYTES the CRC covers (INCLUDES the "start offset")
        uint32_t CRCLength() const { return CRCData.EndAddress - BaseAddress; }

    } PackageRecord;

    /// Number of BYTES to skip from the start of this structure when calculating the CRC
    static constexpr uint32_t PackageRecordCRCStartOffset = offsetof(PackageRecord, CRCData.Value) +
                                                            sizeof(PackageRecord::CRCData.Value);

    // Global data
    /// The programmed Package Record sitting in FLASH
    extern const PackageRecord packageRecord;

}
}
}
// namespace HamJet::Characteristics::Identity


// Global data
// These symbols are provided by Linker
// Usage = &__(symbol-name)__ (e.g. &__package_record_start__)
extern uint8_t __package_record_start__;
extern uint8_t __package_record_end__;


// Functions
