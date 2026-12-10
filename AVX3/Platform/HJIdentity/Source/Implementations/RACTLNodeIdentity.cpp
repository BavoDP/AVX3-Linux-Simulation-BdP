/// Identity implementation for RACTL.
/// Sets up the identity from constant data in known locations.
///

// Includes
#include <stddef.h>

#include "HJIdentity/NodeIdentity.h"

#include "HamRTime/Utilities/CRC32STM.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Characteristics::Identity;
using namespace HamJet::RTE::Utilities;


// Defines & Macros
// This needs to check to see that these structures are a multiple of 32 bits
// (4 bytes) for the CRC calculation...
static_assert((sizeof(PackageVersion) % 4) == 0,
    "PackageVersion struct is not correct size - add or subtract 'Fill' padding!");
static_assert((sizeof(EnvironmentIdentityTable) % 4) == 0,
    "EnvironmentIdentity struct is not correct size - add or subtract 'Fill' padding!");


// Types

// External data

// Local data

// Constant data

// Global data

// External Functions

// Local Functions

void NodeIdentity::TargetInit( HamJet::Types::HJTypes::UnitType defaultUnitType,
                               HamJet::Types::HJTypes::AppType defaultProductionAppType )
{
    // Unused except for Win32:
    (void)defaultUnitType;
    (void)defaultProductionAppType;

    // Set-up the Target-specific pointers...
    _penvironmentIdentityTable = (const EnvironmentIdentityTable*)&__environment_identity_table_start__;
    _pappHeader = (const CodeBlockHeader*)&appHeader;
    _pappVersionExtendedData = (const VersionExtendedData*)&appVersionExtendedData;
    _pbootHeader = (const CodeBlockHeader*)&bootHeader;
    // Bootloaders Version Extended Data structure resides at the end of the bootloader code. In Debug build
    // there is no bootloader so use the dummy structure, otherwise point to the end of the boot headers
    // end of CRC address.
#if defined DEBUG
    _pbootVersionExtendedData = (const VersionExtendedData*)&bootVersionExtendedData;
#else
    _pbootVersionExtendedData = (const VersionExtendedData*)bootHeader.CRCData.EndAddress;
#endif
    _ppackageRecord = &packageRecord;
}


HamJet::Types::HJTypes::NodeNumber NodeIdentity::NodeNumber()
{
    // Read the node number using the function implemented in Custom.cpp:
    return ReadNodeNumber();
}


/// Check the Length of the EnvironmentIdentityTable.
///
bool NodeIdentity::IsLengthValid(const EnvironmentIdentityTable* ptable)
{
    _DEBUG_ASSERT_(ptable != nullptr);

    return ( ptable->Length <= (&__environment_identity_table_end__ - &__environment_identity_table_start__) );
}

/// Check CRC of the EnvironmentIdentityTable. Note this calculates a CRC over the
/// whole block so can be slow...
///
bool NodeIdentity::IsCRCValid(const EnvironmentIdentityTable* ptable)
{
    _DEBUG_ASSERT_(ptable != nullptr);

#if defined DEBUG
    return true;
#else
    CRC32STM crc( (void*)ptable, ptable->CRCLength(), EnvironmentIdentityTableCRCStartOffset );

    return crc.Hash() == ptable->CRCData.Value;
#endif
}

/// Check the Length of the CodeBlockHeader.
///
bool NodeIdentity::IsLengthValid(const CodeBlockHeader* pheader)
{
    _DEBUG_ASSERT_(pheader != nullptr);

    return ( pheader->BaseAddress < pheader->CRCData.EndAddress ) &&
           ( pheader->Length <= pheader->CRCLength() );
}

/// Check CRC of a CodeBlockHeader. Note this calculates a CRC over the
/// whole block so can be slow...
///
bool NodeIdentity::IsCRCValid(const CodeBlockHeader* pheader)
{
    _DEBUG_ASSERT_(pheader != nullptr);

#if defined DEBUG
    return true;
#else
    CRC32STM crc( (void*)pheader, pheader->CRCLength(), CodeBlockHeaderCRCStartOffset );

    return crc.Hash() == pheader->CRCData.Value;
#endif
}

/// Check the Length of the PackageRecord.
///
bool NodeIdentity::IsLengthValid(const PackageRecord* precord)
{
    _DEBUG_ASSERT_(precord != nullptr);

    return ( precord->Length <= (__package_record_end__ - __package_record_start__) );
}

/// Check CRC of a PackageRecord.
///
bool NodeIdentity::IsCRCValid(const PackageRecord* precord)
{
    _DEBUG_ASSERT_(precord != nullptr);

#if defined DEBUG
    return true;
#else
    _DEBUG_ASSERT_(_pappHeader != nullptr);

    CRC32STM crc( (void*)precord, precord->CRCLength(), PackageRecordCRCStartOffset );

    return ((precord->CRCData.Value == crc.Hash()) &&
            (precord->AppCRC == _pappHeader->CRCData.Value));
#endif
}
