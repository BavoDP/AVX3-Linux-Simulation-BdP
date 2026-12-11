/// Identity implementation for LinuxSim. Pulls the identity from configuration (while attempting sensible defaults).
///

// Includes
#include "HJIdentity/NodeIdentity.h"

#include "HJConsoleApp/LinuxConfiguration.h"

#include "HamRTime/Diagnostics/Trace.h"

#include <stdio.h>
#include <string.h>

using namespace HamJet::Characteristics::Identity;
using namespace HamJet::Types;

using namespace HamJet::RTE::Diagnostics;

// Defines & Macros

// Types

// External data

// Local data
HJTypes::NodeNumber _nodeNumber( HJTypes::NodeNumber::Invalid );

// Constant data

// Global data
// Provide the symbols required by Identity-related modules.
// Usually these are supplied by the Linker, but LinuxSim is a bit different...
uint8_t __boot_header_start__;
uint8_t __boot_header_end__;
uint8_t __boot_code_start__;
uint8_t __boot_code_end__;
uint8_t __app_header_start__;
uint8_t __app_header_end__;
uint8_t __app_code_start__;
uint8_t __app_code_end__;
uint8_t __package_record_start__;
uint8_t __package_record_end__;
uint8_t __environment_identity_table_start__;
uint8_t __environment_identity_table_end__;

// External Functions

// Local Functions

void NodeIdentity::TargetInit( HamJet::Types::HJTypes::UnitType defaultUnitType,
                               HamJet::Types::HJTypes::AppType defaultProductionAppType )
{
    //Trace::WriteLine("%s", "HJIdentity - LinuxSimNodeIdentity - TargetInit");
    // This will default to '0' if "deviceid" is not specified
    // Note that Configuration::GetUInt will call new (for a std::string) so do this here and store it as a local variable.
    // Otherwise we may end up hitting the SystemHeap assert if we try to get the NodeNumber after it's locked.
    _nodeNumber = static_cast<HJTypes::NodeNumber>( Configuration::GetUInt( "ID", "deviceid" ) );

    // Create our own Environment Identity Table from command line arguments...

    // Determine UnitMaturity
    HJTypes::UnitMaturity unitMaturity = HJTypes::UnitMaturity::Invalid;
    const char* maturityConfig = Configuration::Get( "ID", "unitmaturity", NULL, "Virgin" );
    if ( strcmp( maturityConfig, "Virgin" ) == 0 )
    {
        unitMaturity = HJTypes::UnitMaturity::Virgin;
    }
    else if ( strcmp( maturityConfig, "FieldReady" ) == 0 )
    {
        unitMaturity = HJTypes::UnitMaturity::FieldReady;
    }
    else if ( strcmp( maturityConfig, "ReturnedFromField" ) == 0 )
    {
        unitMaturity = HJTypes::UnitMaturity::ReturnedFromField;
    }
    else if ( strcmp( maturityConfig, "Unknown" ) == 0 )
    {
        unitMaturity = HJTypes::UnitMaturity::Unknown;
    }
    else
    {
        // Leave as Invalid
    }

    static const Identity::EnvironmentIdentityTable LinuxSimEnvironmentIdentityTable =
    {
        EnvironmentIdentityTable::FormatMinor,
        EnvironmentIdentityTable::FormatMajor,
        sizeof(EnvironmentIdentityTable),
        // CRC
        0xFFFFFFFF,
        (uint32_t)&__environment_identity_table_end__,
        // Base Address of this structure
        (uint32_t)&LinuxSimEnvironmentIdentityTable,
        // Unit GUID
        // The UnitGUID() function will return the default here as the AppHeader is still invalid at this point
        Configuration::GetUInt( "ID", "unitguid", NULL, static_cast<uint32_t>( UnitGUID() ) ) & 0x0FFFFFFF,
        // Product Family
        (uint8_t)HJTypes::ProductFamily::HJGeneric,
        // Unit Type
        (uint8_t)defaultUnitType,
        // Production Application Type
        (uint16_t)defaultProductionAppType,
        // Bootloader Application Environment Descriptor
        (uint16_t)HJTypes::EnvironmentDescriptor::Invalid,
        // Loaded Application Environment Descriptor
        (uint16_t)HJTypes::EnvironmentDescriptor::Invalid,
        // Unit Part Number
        "<Unit Part No.>",
        // Unit Serial Number
        "<Unit Serial No.>",
        /// Unit Revision
        "<Unit Revision>",
        /// Sub-Assembly Part Number
        "<PCBA Part No.>",
        /// Sub-Assembly Serial Number
        "<PCBA Serial No.>",
        /// Sub-Assembly Revision
        "<PCBA Revision>",
        /// Unit Maturity
        (uint8_t)unitMaturity,
    };

   // Trace::WriteLine("%s: %s", "LinuxSimNodeIdentity - TargetInit - appHeader", appHeader);
    // Use the compiled structures
    _penvironmentIdentityTable = &LinuxSimEnvironmentIdentityTable;
    _pappHeader = &appHeader;
    _pappVersionExtendedData = &appVersionExtendedData;
    _pbootHeader = &bootHeader;
    _pbootVersionExtendedData = &bootVersionExtendedData;
    _ppackageRecord = &packageRecord;
}


HJTypes::NodeNumber NodeIdentity::NodeNumber()
{
    return _nodeNumber;
}

/// Check the Length of the Environment Identity Table. Not implemented for LinuxSim
/// as the location of Structures is not implemented.
bool NodeIdentity::IsLengthValid(const EnvironmentIdentityTable* ptable)
{
    // Assume length is correct
    (void)ptable;
    return true;
}

/// Check CRC of the Environment Identity Table. Not implemented for LinuxSim as the
/// insertion of the CRC into the structure is not implemented.
bool NodeIdentity::IsCRCValid(const EnvironmentIdentityTable* ptable)
{
    // Assume data is valid
    (void)ptable;
    return true;
}

/// Check the Length of the CodeBlockHeader. Not implemented for LinuxSim
/// as the location of Structures is not implemented.
bool NodeIdentity::IsLengthValid(const CodeBlockHeader* pheader)
{
    // Assume length is correct
    (void)pheader;
    return true;
}

/// Check CRC of a CodeBlockHeader. Not implemented for LinuxSim as the
/// insertion of the CRC into the structure is not implemented.
bool NodeIdentity::IsCRCValid(const CodeBlockHeader* pheader)
{
    // Assume data is valid
    (void)pheader;
    return true;
}

/// Check the Length of the PackageRecord. Not implemented for LinuxSim
/// as the location of Structures is not implemented.
bool NodeIdentity::IsLengthValid(const PackageRecord* precord)
{
    // Assume length is correct
    (void)precord;
    return true;
}

/// Check CRC of a PackagRecord. Not implemented for LinuxSim as the
/// insertion of the CRC into the structure is not implemented.
bool NodeIdentity::IsCRCValid(const PackageRecord* precord)
{
    // Assume data is valid
    (void)precord;
    return true;
}
