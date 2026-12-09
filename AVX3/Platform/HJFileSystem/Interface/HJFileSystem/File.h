/// A File in HJFileSystem
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Diagnostics/Debug.h"
#include "HJTypes/Types.h"


// Defines & Macros

// Conventions for generating File IDs
// Beware when changing these, as file IDs are required to be:
//     - unique (which is particularly important when we compare FileIDs generated from the different macros)
//     - consistent across software versions (as some files carry information across an upgrade - measurements
//       and Vessel Identity being two examples)
// We _could_ choose to relax the uniqueness constraint in the future (as the FileSystem supports having the same
// FileID in multiple directories) - but we will push for uniqueness for as long as is practical ...
// Points to Note :
//     - No PGNs are currently greater than 17-bits (though NMEA2000 now allows 18-bit PGNs)
//     - No Qualifiers currently in use are greater than 3 bits EXCEPT for the storage of the Vessel Identity where
//       we use 0x00 and 0xFF to distinguish between 2 files of the same PGN( PGNumber::PGNVesselIdentity ),
//       and storing ElectricalSystemCounters in the ESIUControlInterface where the qualifier is the 4-bit scope
//     - The xxx_CLASSIFIER macro is used by the measurements backup/restore infrastructure. The Classifiers we are
//       using for Measurements Backup are ALL nonzero and the upper 4 bits are currently 0x1 - 0x6 - this means
//       they CANNOT clash with any actual Measurements Files
#define HJ_FILEID_FROM_PGN(pgn)                                 HJ_FILEID_FROM_PGN_AND_QUALIFIER((pgn), 0)
#define HJ_FILEID_FROM_QUALIFIER(qualifier)                     HJ_FILEID_FROM_PGN_AND_QUALIFIER(0, (qualifier))
#define HJ_FILEID_FROM_PGN_AND_QUALIFIER(pgn, qualifier)        ( ((uint32_t)(pgn) << 8) + \
                                                                  ((uint32_t)(qualifier) & 0xFF) )
#define HJ_FILEID_FROM_PGN_AND_QUALIFIER_AND_CLASSIFIER(pgn, qualifier, classifier)     \
                                                                ( (((uint32_t)(qualifier) & 0x3F) << 26) + \
                                                                  (((uint32_t)(pgn) & 0x3FFFF) << 8) + \
                                                                   ((uint32_t)(classifier) & 0xFF) )
#define PGN_FROM_HJFILEID(id)                                   ( ((uint32_t)(id) >> 8) & 0x3FFFF )
#define QUALIFIER_FROM_HJFILEID(id)                             (  (uint32_t)(id) & 0xFF )
#define QUALIFIER_FROM_HJFILEID_WITH_CLASSIFIER(id)             ( ((uint32_t)(id) >> 26) & 0x3F )
#define CLASSIFIER_FROM_HJFILEID(id)                            (  (uint32_t)(id) & 0xFF )


// Types
namespace HamJet::DataAccess
{
    class File
    {
    public:
        using DirectoryID = HamJet::Types::HJTypes::DirectoryID;
        using FileID = HamJet::Types::HJTypes::FileID;

        enum class Version : uint8_t
        {
            // Sanity checking
            MinorMaximum = 0x0F,
            MajorMaximum = 0x0F,
            // Masks
            MinorMask = 0x0F,
            MajorMask = 0xF0,
        };

        static const uint32_t FileKeyNone = 0;
        // We want to read this struct directly with no padding
        // NOTE - pragma pack is NOT portable in general, but IS supported in all
        // MSVC and GCC versions that we use. This may not be the case in the future.
        // https://msdn.microsoft.com/en-us/library/2e70t5y1(v=vs.120).aspx
        // https://gcc.gnu.org/onlinedocs/gcc-5.3.0/gcc/Structure-Packing-Pragmas.html#Structure-Packing-Pragmas
#pragma pack(push, 1)
        struct FileHeader
        {
        public:
            DirectoryID Directory;
            FileID File;
            uint32_t DataLength;
            // Note: The Version field was added in Bitset version 0x02
            uint8_t Version;
        };
#pragma pack(pop)

        static const uint32_t HeaderSize = sizeof( FileHeader );
        static_assert( HeaderSize == ( sizeof( DirectoryID ) + sizeof( FileID ) + sizeof( uint32_t ) + sizeof( uint8_t ) ), "Struct has padding." );

        /// The minimum file size is a header and one byte of data
        static const uint32_t MinimumFileSize = HeaderSize + 1;

    public:
        /// Construct a file from known info which can then be written to a block
        /// Note the file doesn't copy the data, it only stores the pointer you give it.
        /// A File may be created with only a directoryID and a fileID to create an empty, header only file
        /// This kind of file may be used to read just the header from a block
        ///
        File( DirectoryID directoryID, FileID fileID, uint32_t size = 0, const void* pdata = nullptr, uint8_t majorVersion = 0, uint8_t minorVersion = 0 );

        const FileHeader& Header() const { return _header; }
        FileHeader& Header() { return _header; }
        const uint8_t* Data() const { return _pdata; }
        uint8_t* Data() { return _pdata; }

        /// Get the FileKey of a file with a given directoryID and fileID.
        ///
        static uint64_t FileKey( DirectoryID directoryID, FileID fileID );

        /// Get the DirectoryID from a fileKey
        ///
        static DirectoryID DirectoryIDFromKey( uint64_t fileKey );

        /// Get the FileID from a fileKey
        ///
        static FileID FileIDFromKey( uint64_t fileKey );

        /// Get the FileKey of this file.
        /// Equivalent to calling File::FileKey with the directoryID and fileID of this file.
        ///
        uint64_t Key() const;

        /// Calculate the Major version from a compiled version number
        ///
        static uint8_t MajorVersion( uint8_t version );

        /// Calculate the Minor version from a compiled version number
        ///
        static uint8_t MinorVersion( uint8_t version );

    private:
        FileHeader _header;
        uint8_t* _pdata;

        /// Calculate the compiled version number from a major and minor version number
        ///
        static uint8_t CalculateVersion( uint8_t major, uint8_t minor );
    };

}
// namespace HamJet::DataAccess
