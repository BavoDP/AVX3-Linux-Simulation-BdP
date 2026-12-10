/// Identity implementation for Linux.
///
/// This reads the identity info from the eMMC and stores it in RAM
/// Pointers to this RAM are then used for higher level code.
///

// Includes
#include "HJIdentity/NodeIdentity.h"

#include "HamRTime/Utilities/CRC32STM.h"
#include "HamRTime/Diagnostics/Debug.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include <iostream>

using namespace HamJet::RTE::Utilities;


// Defines & Macros
constexpr auto& EnvironmentFileName = "/dev/mmcblk0";
constexpr uint32_t EnvironmentFileOffset = 0x100000;
constexpr auto& PackageFileName = "/dev/mmcblk0";
constexpr uint32_t PackageFileOffset = 0x200000;
constexpr uint32_t IdentitySize = 0x1000;
constexpr uint32_t EnvironmentSize = (16 * 1024);

// Types
// Structure for caching environment data aka manufacturing data
static struct
{
    uint8_t envData[EnvironmentSize];
} envCache;

// Structure for caching package identity data
static struct
{
    uint8_t idPackage[IdentitySize];
    uint8_t idVersion[IdentitySize];
    uint8_t idCodeBlock[IdentitySize];
} packageCache;


// External data

// Local data

// Constant data

// Global data
// Provide the symbols required by Identity-related modules.
// PENDING: The actual values should be got from somewhere, this is just to allow things to link for now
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

namespace HamJet {
namespace Characteristics {
namespace Identity
{
    // Function to do a memory mapped read from a file into a buffer.
    static bool MemMapRead(const char *pfname,
                           uint32_t offset,
                           void *pout,
                           uint32_t size)
    {
        int fd;
        uint8_t *pmap;
        uint32_t delta;
        uint32_t map_size;
        uint32_t page_size = sysconf(_SC_PAGESIZE);

        fd = open(pfname, O_RDONLY);

        if (fd < 0)
        {
            std::cout << "Failed to open identity file\n";
            return false;
        }

        // The mapping must be page aligned, so figure out the offset to page align it.
        delta = offset & (page_size -1 );

        // Now we have the offset, tweak the map settings.
        offset = offset - delta;
        map_size = size + delta;
        // Align map_size to integer number of pages
        map_size = ((map_size + (page_size -1 ))/page_size) * page_size;

        pmap = (uint8_t *)mmap(NULL,
                        map_size,
                        PROT_READ,
                        MAP_SHARED,
                        fd,
                        offset);

        if (pmap == MAP_FAILED)
        {
            std::cout << "Failed to open identity file mapping\n";
            return false;
        }
        // Now read the data.
        memcpy(pout, pmap + delta, size);

        // Clean up
        munmap(pmap, map_size);
        close(fd);
        return true;
    }


    void NodeIdentity::TargetInit( HamJet::Types::HJTypes::UnitType defaultUnitType,
                                   HamJet::Types::HJTypes::AppType defaultProductionAppType )
    {
        // Unused except for Win32:
        (void)defaultUnitType;
        (void)defaultProductionAppType;

        MemMapRead(EnvironmentFileName, EnvironmentFileOffset,
                    (void *)&envCache, sizeof(envCache));

        MemMapRead(PackageFileName, PackageFileOffset,
                    (void *)&packageCache, sizeof(packageCache));


        // Manufacturing data
        _penvironmentIdentityTable = (EnvironmentIdentityTable*)&envCache;

        // IMPORTANT: Take the value from the actual compiled in AppHeader for the currently running app,
        // not the AppHeader in flash, which is for the distro as a whole.
        _pappHeader = &appHeader;
        _pappVersionExtendedData = (VersionExtendedData*)&packageCache.idVersion[0];

        _ppackageRecord = (PackageRecord*)&packageCache.idPackage[0];
        // If this isn't a valid Package Record...
        if ( !IsLengthValid( _ppackageRecord ) || !IsCRCValid( _ppackageRecord ) )
        {
            // ...Fall-back to the hard-coded default
            // It will also be bung - but may have a "default" Package Version
            _ppackageRecord = &packageRecord;
        }

        // No boot data
        _pbootHeader = nullptr;
        _pbootVersionExtendedData =nullptr;
    }

    HamJet::Types::HJTypes::NodeNumber NodeIdentity::NodeNumber()
    {
        // Read the node number using the function implemented in Custom.cpp:
        return ReadNodeNumber();
    }


    /// Check the Length of the Environment Identity Table.
    /// PENDING Complete once figured out.
    bool NodeIdentity::IsLengthValid(const EnvironmentIdentityTable* ptable)
    {
        // Assume length is correct
        (void)ptable;
        return true;
    }

    /// Check CRC of the Environment Identity Table.
    /// PENDING Complete once figured out.
    bool NodeIdentity::IsCRCValid(const EnvironmentIdentityTable* ptable)
    {
        // Assume data is valid
        (void)ptable;
        return true;
    }

    /// Check the Length of the CodeBlockHeader.
    /// Our AppHeader is always valid as we're using the compiled in version.
    bool NodeIdentity::IsLengthValid(const CodeBlockHeader* pheader)
    {
        // Assume length is correct
        (void)pheader;
        return true;
    }

    /// Check CRC of a CodeBlockHeader.
    /// Our AppHeader is always valid as we're using the compiled in version.
    /// We rely on this not being implemented, it would always fail as we only CRC the
    /// distro AppHeader, not the actual one in use here.
    bool NodeIdentity::IsCRCValid(const CodeBlockHeader* pheader)
    {
        // Assume data is valid
        (void)pheader;
        return true;
    }

    /// Check the Length of the PackageRecord.
    bool NodeIdentity::IsLengthValid(const PackageRecord* precord)
    {
        _DEBUG_ASSERT_(precord != nullptr);

        return ( PackageRecordCRCStartOffset <= precord->CRCLength() ) &&
               ( precord->CRCLength() <= IdentitySize );
    }

    /// Check CRC of a PackagRecord.
    bool NodeIdentity::IsCRCValid(const PackageRecord* precord)
    {
        _DEBUG_ASSERT_(precord != nullptr);

        CRC32STM crc( (void*)precord, precord->CRCLength(), PackageRecordCRCStartOffset );

        return (precord->CRCData.Value == crc.Hash());
    }

}
}
}
// namespace HamJet::Characteristics::Identity
