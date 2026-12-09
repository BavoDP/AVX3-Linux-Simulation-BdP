/// Executable-Code-Block Header structure and Address definitions.
///

#pragma once

// Includes
#include <stdint.h>
#include <stddef.h>

#include "EnvironmentIdentityTable.h"


// Defines & Macros
DECLARE_SECTION(.boot_header, read)
DECLARE_SECTION(.boot_version_extended_data, read)
DECLARE_SECTION(.app_header, read)
DECLARE_SECTION(.app_version_extended_data, read)

// The Warm-RESET-Safe Area is an un-initialised 'safe' RAM area for warm-reset
// communication between Bootloader and main Application.
// It is Presented as an array of uint16's, with specific indexes reserved for
// specific items.
// These are all used by BOTH Bootloader AND Application - DO NOT MUCK WITH THEM!!!
#define SAFE_AREA_BOOT_RESET_IX         0
#define SAFE_AREA_BOOT_RESET_COUNT_IX   1
#define SAFE_AREA_M3_RESET_VECTOR_IX    2
#define SAFE_AREA_RUN_REASON_IX         3

#define BOOT_RESET_MAGIC_NUMBER         0x6969
#define BOOT_RESET_MAX_MULTIPLIER       20


#define MAX_APP_COMPATIBILITY_ENTRIES   16


// Types

namespace HamJet {
namespace Characteristics {
namespace Identity
{
    /// Structure of Executable-Code-Block header. Prefixes any executable-code
    /// memory block (such as Boot and Application).
    /// Used by Bootloader to check CRC, type of Unit, hardware compatibility, etc.
    /// Arranged for convenient struct packing (with no gaps).
    ///
    typedef struct CodeBlockHeader
    {
        /// Current Code-Block Header Format number
#define CODEBLOCK_HEADER_FORMAT_MAJOR     0x01
#define CODEBLOCK_HEADER_FORMAT_MINOR     0x00
#ifdef __cplusplus
        static const uint8_t FormatMajor = CODEBLOCK_HEADER_FORMAT_MAJOR;
        static const uint8_t FormatMinor = CODEBLOCK_HEADER_FORMAT_MINOR;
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
        /// For this structure - accompanying data is the Application image.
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
            /// This is also expected to point at the Version Extended Data (which
            /// follows directly after the Application).
            /// For Win32 targets, this value is only useful for pointing at the
            /// Version Extended Data.
            uint32_t EndAddress;
        } CRCData;

        /// Base Address of this structure - useful when manipulating this as a
        /// binary file, and can be used to calculate address offsets from other
        /// addresses in this structure.
        /// For Win32 targets, this value is essentially useless.
        uint32_t BaseAddress;

        /// Software Version of this Application
        struct
        {
            /// Software Version Patch Number
            uint8_t Patch;
            /// Software Version Major Version Number
            uint8_t Major;
            /// Software Version Minor Version Number
            uint16_t Minor;
            // NOTE: The Build and Stage numbers are held at the end of the App as
            // these need to be able to change without changing the CRCValue.
            // They are in a 'VersionExtendedData' structure.
        } Version;

        /// Product Family
        /// This is used to show to what product family this belongs to (e.g. AVX3, MECS2).
        /// It also separates the Environment Descriptor and App Type variables.
        uint8_t ProductFamily;

        /// Multibyte fields in structures must be 16-bit aligned, explicitly pad the
        /// structure out so that the 16-bit AppType aligns.
        uint8_t Pad1[1];

        /// Application Type
        /// Identifying number of this specific Application
        uint16_t AppType;

        /// Environment Compatibility
        /// Table of Environment compatibility. Application software will be allowed to
        /// run if ANY of these match the current environment.
        /// Used by BootLoader to determine if the application software can run on the environment.
        uint16_t EnvironmentCompatibility[MAX_APP_COMPATIBILITY_ENTRIES];

        /// Strings containing manufacturing information. The exact
        /// information is not used by the code and so we don't really care what
        /// information is stored.
        /// Strings less than the maximum length are stored NULL-terminated, and
        /// messages only contain the valid string (without any NULL-terminator).
        /// Application Part Number
        uint8_t AppPartNumber[LabelLength];

        uint8_t Pad2[2];

        /// Code Start Address
        /// Starting address for running actual code (which may be a RESET vector)
        /// as an absolute address. Note that this may point to a location BEFORE
        /// the Base Address.
        /// For Win32 targets, this value is meaningless.
        uint32_t CodeStartAddress;

        /// Structures must be 32-bit aligned, explicitly pad the structure out
        /// so that sizeof(structure) results in the correct number.
        // uint8_t Fill[0];

        /// TOTAL number of BYTES the CRC covers (INCLUDES the "start offset")
        uint32_t CRCLength() const { return CRCData.EndAddress - BaseAddress; }

    } CodeBlockHeader;

    /// Number of BYTES to skip from the start of this structure when calculating the CRC
    static constexpr uint32_t CodeBlockHeaderCRCStartOffset = offsetof(CodeBlockHeader, CRCData.Value) +
                                                              sizeof(CodeBlockHeader::CRCData.Value);


    /// Extended Application Version information.
    /// This is the Traceability and Maturity parts of the Version. They are kept
    /// outside the other fields so that they can be changed without changing the
    /// Application CRC (as this would essentially trigger a re-test).
    /// Integrity is maintained by "mirror-storage" - storing each value twice
    /// with one of them being bit-inverted.
    ///
    typedef struct VersionExtendedData
    {
        /// Software Version Stage - actually an enum of type HamJet::Identity::VersionStage
        uint32_t VersionStage;

        /// Mirrored copy of the Software Version Stage - to ensure integrity
        uint32_t VersionStageMirror;

        /// Software Version Build Number
        uint32_t VersionBuild;

        /// Mirrored copy of the Software Version Build Number - to ensure integrity
        uint32_t VersionBuildMirror;
    } VersionExtendedData;


    // Global data
    /// The programmed Bootloader Code-Block Header sitting in FLASH
    extern const CodeBlockHeader bootHeader;
    /// The programmed Bootloader Extended Version Data sitting in FLASH
    extern const VersionExtendedData bootVersionExtendedData;
    /// The programmed Application Code-Block Header sitting in FLASH
    extern const CodeBlockHeader appHeader;
    /// The programmed Extended Version Data sitting in FLASH.
    extern const VersionExtendedData appVersionExtendedData;

}
}
}
// namespace HamJet::Characteristics::Identity


// Global data
// These symbols are provided by Linker
// Usage = &__(symbol-name)__ (e.g. &__boot_header_start__)
extern uint8_t __boot_header_start__;
extern uint8_t __boot_header_end__;
extern uint8_t __boot_code_start__;
extern uint8_t __boot_code_end__;
extern uint8_t __boot_version_extended_data_start__;
extern uint8_t __boot_version_extended_data_end__;

extern uint8_t __app_header_start__;
extern uint8_t __app_header_end__;
extern uint8_t __app_code_start__;
extern uint8_t __app_code_end__;
extern uint8_t __app_version_extended_data_start__;
extern uint8_t __app_version_extended_data_end__;

extern uint16_t __warm_reset_safe_start__;
extern uint16_t __warm_reset_safe_end__;


// Functions
