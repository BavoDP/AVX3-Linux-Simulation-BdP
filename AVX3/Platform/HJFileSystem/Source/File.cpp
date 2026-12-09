/// A File in HJFileSystem
/// @file   File.h
/// @date   16/08/2016
///

// Includes
#include "HJFileSystem/File.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/Enum.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

namespace HamJet {
namespace DataAccess
{
File::File( DirectoryID directoryID, FileID fileID, uint32_t size/*=0*/, const void* pdata/*=nullptr*/, uint8_t majorVersion /*=0*/, uint8_t minorVersion /*=0*/ )
{
    _header.DataLength = size;
    _header.Directory = directoryID;
    _header.File =  fileID;

    _pdata = (uint8_t*)pdata;

    _header.Version = CalculateVersion( majorVersion, minorVersion );
}

uint64_t File::FileKey( DirectoryID directoryID, FileID fileID )
{
    // The fileKey (from the little end) is 32 bits for the fileID, and 4 for the directory
    uint64_t key = HamJet::Data::Utilities::Enum::Value(directoryID);
    key = (key << 32);
    key |= static_cast<uint32_t>( fileID );
    return key;
}

File::DirectoryID File::DirectoryIDFromKey( uint64_t fileKey )
{
    // DirectoryID is the next 4 bits after the 32 bit fileID
    return static_cast<File::DirectoryID>((fileKey >> 32) & 0xF);
}

File::FileID File::FileIDFromKey( uint64_t fileKey )
{
    // FileID is the first 32 bits
    return static_cast<File::FileID>( fileKey & 0xFFFFFFFF );
}

uint64_t File::Key() const
{
    return FileKey( _header.Directory, _header.File );
}

uint8_t File::MajorVersion( uint8_t version )
{
    return ( ( version & (uint8_t)Version::MajorMask ) >> BIT_POSN8( (uint8_t)Version::MajorMask ) );
}

uint8_t File::MinorVersion( uint8_t version )
{
    return ( ( version & (uint8_t)Version::MinorMask ) >> BIT_POSN8( (uint8_t)Version::MinorMask ) );
}

uint8_t File::CalculateVersion( uint8_t major, uint8_t minor )
{
    return ( ( ( major << BIT_POSN8( (uint8_t)Version::MajorMask ) ) & (uint8_t)Version::MajorMask ) |
        ( ( minor << BIT_POSN8( (uint8_t)Version::MinorMask ) ) & (uint8_t)Version::MinorMask ) );
}

} // namespace DataAccess
} // namespace HamJet
