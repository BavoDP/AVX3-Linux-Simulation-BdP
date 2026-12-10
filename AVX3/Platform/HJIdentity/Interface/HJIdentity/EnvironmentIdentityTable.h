/// Environment Identity Table structure and Address definitions.
///

#pragma once

// Includes
#include <stdint.h>
#include <stddef.h>

#include "HamRTime/Compatibility.h"

// Defines & Macros
DECLARE_SECTION(.environment_identity_table, read)

// Types

namespace HamJet {
namespace Characteristics {
namespace Identity
{
    /// Number of characters in the Manufacturing Strings
    /// 26 characters fits into 4 NMEA Fast Packets with a string ID in the PGN
    /// PGN Payload:
    ///     [FPseqix:1 + FPlen:1 +pstr_id:1 + str:5],
    ///     [FPseqix:1 + str:7].
    ///     [FPseqix:1 + str:7],
    ///     [FPseqix:1 + str:7]
    ///
    static constexpr uint32_t LabelLength = 26;

    /// Environment Identity Data.
    /// Contains PCBA and Unit identification information generated during the
    /// production build process.
    /// This is separate from the Boot-Block so it can be erased and updated
    /// multiple times during production (or rework) without fear of bricking the
    /// unit.
    ///
    ///
    /// WARNING: This structure is controlled as it is used in Manufacturing.
    ///          Changes to this structure CAN lead to Engineering Change
    ///          Notices (ECNs) which effect part numbering.
    ///
    typedef struct EnvironmentIdentityTable
    {
        /// Current Build Identity Format number
#define ENVIRONMENT_IDENTITY_TABLE_FORMAT_MAJOR       0x01
#define ENVIRONMENT_IDENTITY_TABLE_FORMAT_MINOR       0x00
#ifdef __cplusplus
        static const uint16_t FormatMajor = ENVIRONMENT_IDENTITY_TABLE_FORMAT_MAJOR;
        static const uint16_t FormatMinor = ENVIRONMENT_IDENTITY_TABLE_FORMAT_MINOR;
#endif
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
        /// For this structure - there is no accompanying data, just this structure.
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
            /// For Win32 targets, this value is only useful for pointing at the
            /// Version Extended Data.
            uint32_t EndAddress;
        } CRCData;

        /// Base Address of this structure - useful when manipulating this as a
        /// binary file, and can be used to calculate address offsets from other
        /// addresses in this structure.
        /// For Win32 targets, this value is essentially useless.
        uint32_t BaseAddress;

        /// Unit GUID
        /// Uniquely identifies this Unit amongst ALL Units in this HJ Product
        /// Family.
        /// Used by Bootloader so DO NOT MOVE in later formats!
        uint32_t UnitGUID;

        /// Product Family
        /// This is used to show to what product family a Environment Descriptor
        /// belongs (e.g., AVX3, MECS2).
        uint8_t ProductFamily;

        /// Unit Type
        /// As manufactured Unit Type
        uint8_t UnitType;

        /// Production Application Type
        /// Expected as-manufactured application type.
        /// Used by Bootloader so DO NOT MOVE in later formats!
        uint16_t ProductionAppType;

        /// Bootloader Application Environment Descriptor
        /// Specifies an Application-Environment interface as required for bootloaders.
        /// Used by Bootloader so DO NOT MOVE in later formats!
        uint16_t BootAppEnvironment;

        /// Loaded Application Environment Descriptor
        /// Specifies the complete Application-Environment interface as required for
        /// loaded applications.
        /// Used by Bootloader so DO NOT MOVE in later formats!
        uint16_t LoadedAppEnvironment;

        /// Strings containing manufacturing information. The exact
        /// information is not used by the code and so we don't really care what
        /// information is stored.
        /// Strings less than the maximum length are stored NULL-terminated, and
        /// messages only contain the valid string (without any NULL-terminator).
        /// Unit Part Number
        uint8_t UnitPartNumber[LabelLength];

        /// Unit Serial Number
        uint8_t UnitSerialNumber[LabelLength];

        /// Unit Revision
        uint8_t UnitRevision[LabelLength];

        /// Sub-Assembly Part Number
        uint8_t SubAssemblyPartNumber[LabelLength];

        /// Sub-Assembly Serial Number
        uint8_t SubAssemblySerialNumber[LabelLength];

        /// Sub-Assembly Revision
        uint8_t SubAssemblyRevision[LabelLength];

        /// Unit Maturity
        /// Used to indicate if a Unit is OK to go on a real live vessel and actively
        /// participate in vessel control.
        uint8_t UnitMaturity;

        /// This structure must be a multiple of 4 bytes long (32 bits).
        /// This is a requirement of the STM32 built-in CRC.
        /// If you change this structure, be aware that you may need to
        /// adjust the padding...
        uint8_t Pad0;
        uint8_t Pad1[2];

        /// TOTAL number of BYTES the CRC covers (INCLUDES the "start offset")
        uint32_t CRCLength() const { return CRCData.EndAddress - BaseAddress; }

    } EnvironmentIdentityTable;

    /// Number of BYTES to skip from the start of this structure when calculating the CRC
    static constexpr uint32_t EnvironmentIdentityTableCRCStartOffset = offsetof(EnvironmentIdentityTable, CRCData.Value) +
                                                                       sizeof(EnvironmentIdentityTable::CRCData.Value);

    // Global Data

    /// The programmed Environment Identity Table sitting in FLASH
    extern const EnvironmentIdentityTable environmentIdentityTable;

}
}
}
// namespace HamJet::Characteristics::Identity


// Global data
// Provided by Linker - usage = &__environment_identity_table_start__
extern uint8_t __environment_identity_table_start__;
extern uint8_t __environment_identity_table_end__;


// Functions
