/// Common application header structure for AVX3 node apps
///

// Includes

#include "AppInfo.h"
#include "Generated/VersionNumber.h"
#include "HJIdentity/CodeBlockHeader.h"
#include "HJIdentity/Version.h"
#include "HJTypes/Types.h"


// Types

// External data

// Local data

// Constant data

// Global data

namespace HamJet::Characteristics::Identity
{

    LOCATE_IN_SECTION(const CodeBlockHeader appHeader, .app_header) =
    {
        CodeBlockHeader::FormatMinor,
        CodeBlockHeader::FormatMajor,

        sizeof(CodeBlockHeader),

        // CRC Value
        // For the embedded targets, this dummy value is filled in by a post-build script.
        0xFFFFFFFF,
        // End Address for CRC calculation.
        // Also points to the Application Version Extended Data.
        (uint32_t)&__app_code_end__,

        // Base Address of this structure
        (uint32_t)&appHeader,

        // Application Version :
        // Patch; Major; Minor;
        VERSION_PATCH,
        VERSION_MAJOR,
        VERSION_MINOR,

        // Product Family
        APP_PRODUCT_FAMILY,

        // Pad1
        0xFF,

        // Application Type
        APP_APP_TYPE,

        // Application Environment Compatibility
        ENVIRONMENT_COMPATIBILITY_0,
        ENVIRONMENT_COMPATIBILITY_1,
        ENVIRONMENT_COMPATIBILITY_2,
        ENVIRONMENT_COMPATIBILITY_3,
        ENVIRONMENT_COMPATIBILITY_4,
        ENVIRONMENT_COMPATIBILITY_5,
        ENVIRONMENT_COMPATIBILITY_6,
        ENVIRONMENT_COMPATIBILITY_7,
        ENVIRONMENT_COMPATIBILITY_8,
        ENVIRONMENT_COMPATIBILITY_9,
        ENVIRONMENT_COMPATIBILITY_10,
        ENVIRONMENT_COMPATIBILITY_11,
        ENVIRONMENT_COMPATIBILITY_12,
        ENVIRONMENT_COMPATIBILITY_13,
        ENVIRONMENT_COMPATIBILITY_14,
        ENVIRONMENT_COMPATIBILITY_15,

        // Application Part Number
        APP_PART_NUMBER,

        // Pad2
        0xFF, 0xFF,

        // Code Start Address
        (uint32_t)&__app_code_start__
    };

    LOCATE_IN_SECTION(const VersionExtendedData appVersionExtendedData, .app_version_extended_data) =
    {
        (uint32_t)VERSION_STAGE, (uint32_t)(~(uint32_t)VERSION_STAGE),
        VERSION_BUILD, ~(VERSION_BUILD)
    };

}
// namespace HamJet::Characteristics::Identity
