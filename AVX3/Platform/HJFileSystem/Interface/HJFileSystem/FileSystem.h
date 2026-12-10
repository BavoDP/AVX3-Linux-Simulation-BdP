/// Generic File System Interface
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "HJFileSystem/File.h"
#include "HamRTime/Threading/Mutex.h"
#include "HamRTime/Diagnostics/IntervalDiagnostic.h"

// Types

namespace HamJet::DataAccess
{
/// A generic FileSystem Interface. The actual implementation
/// is made available elsewhere.
///
class FileSystem
{
public:
    /// Create a new file.
    ///
    /// @param directoryID          The ID of the directory in which to create the file.
    /// @param fileID               The ID of the file to create. Must be unique within the directory.
    /// @param size                 The size of the file, in bytes.
    /// @param pdata                The data to write into the file. The buffer must be as large as 'size' otherwise junk from memory will be written to the file.
    ///                             To reserve a file size larger than the data you currently have, set pdata to nullptr and write the data in after.
    /// @param majorVersion         The File's Major Version. Must be less than 0x0F. If not specified it will default to zero.
    /// @param minorVersion         The File's Minor Version. Must be less than 0x0F. If not specified it will default to zero.
    ///
    /// @return     The success or failure of the operation.
    ///
    virtual ErrorNo CreateFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t size, const void* pdata = nullptr,
        uint8_t majorVersion = 0, uint8_t minorVersion = 0 ) = 0;

    /// Write data to a file that already exists. Will overwrite data currently in the file and will also change the version to the one specified.
    ///
    /// @param directoryID          The ID of the directory in which the file exists.
    /// @param fileID               The ID of the file to write to. Must already exist.
    /// @param size                 The size of the input data to write, in bytes. If the size is greater than the current size of the file, the file will be expanded.
    ///                             If the size is less than the current size of the file, the file will be shrunk.
    /// @param pdata                The data to write into the file. The buffer must be as large as 'size' otherwise junk from memory will be written to the file.
    /// @param majorVersion         The File's Major Version. Must be less than 0x0F. If not specified it will default to zero.
    /// @param minorVersion         The File's Minor Version. Must be less than 0x0F. If not specified it will default to zero.
    ///
    /// @return     The success or failure of the operation.
    ///
    virtual ErrorNo WriteFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t size, const void* pdata,
        uint8_t majorVersion = 0, uint8_t minorVersion = 0 ) = 0;

    /// Read data from a file. If the given maxSize is smaller than the actual file size, maxSize bytes will be copied and ErrorTruncated will be returned.
    ///
    /// @param directoryID          The ID of the directory in which the file exists.
    /// @param fileID               The ID of the file to read from. Must already exist.
    /// @param maxSize              The maximum number of bytes to read.
    /// @param pdata                The buffer in which to store the read data.
    /// @param pbytesRead           Optional pointer to a uint32_t to store the number of bytes read.
    /// @param pmajorVersion        Optional pointer to a uint8_t to store the File's Major Version.
    /// @param pminorVersion        Optional pointer to a uint8_t to store the File's Minor Version.
    ///
    /// @return     The success or failure of the operation.
    ///
    virtual ErrorNo ReadFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t maxSize, void* pdata, uint32_t* pbytesRead = nullptr,
        uint8_t* pmajorVersion = nullptr, uint8_t* pminorVersion = nullptr ) = 0;

    /// Read data from the next file in the directory.
    /// If there are no more files will return ErrorNoEntry.
    /// If the given maxSize is smaller than the actual file size, maxSize bytes will be copied and ErrorTruncated will be returned.
    ///
    /// @param directoryID          The ID of the directory to read from.
    /// @param previousFileID       The ID of the previous file. Does not need to exist - to read the first file in the directory set to FileID::None.
    /// @param nextFileID           Following a successful read will be set to the read file's ID. If no more files in the directory will be
    ///                             set to to FileID::None.
    /// @param maxSize              The maximum number of bytes to read.
    /// @param pdata                The buffer in which to store the read data.
    /// @param pbytesRead           Optional pointer to a uint32_t to store the number of bytes read.
    /// @param pmajorVersion        Optional pointer to a uint8_t to store the File's Major Version.
    /// @param pminorVersion        Optional pointer to a uint8_t to store the File's Minor Version.
    ///
    /// @return     The success or failure of the operation.
    ///
    virtual ErrorNo ReadNextFile( File::DirectoryID directoryID, File::FileID previousFileID, File::FileID& nextFileID, uint32_t maxSize,
        void* pdata, uint32_t* pbytesRead = nullptr, uint8_t* pmajorVersion = nullptr, uint8_t* pminorVersion = nullptr ) = 0;

    /// Delete a file.
    ///
    /// @param directoryID          The ID of the directory in which the file exists.
    /// @param fileID               The ID of the file to delete.
    ///
    /// @return     The success or failure of the operation.
    ///
    virtual ErrorNo DeleteFile( File::DirectoryID directoryID, File::FileID fileID ) = 0;

    /// Erase all the contents of a directory.
    ///
    /// @param directoryID          The ID of the directory in which the file exists.
    ///
    /// @return     The success or failure of the operation.
    ///
    virtual ErrorNo EraseDirectory( File::DirectoryID directoryID ) = 0;

    /// Format all the contents of the file system.
    ///
    /// @return     The success or failure of the operation.
    ///
    virtual ErrorNo FormatFileSystem( ) = 0;

    /// Lock/Unlock a directory. It is only possible to read from a locked directory.
    /// Locking Root will lock all directories on the FileSystem.
    ///
    /// @param directoryID          The ID of the directory to lock.
    /// @param lock                 Whether to lock or unlock the directory.
    ///
    virtual void LockDirectory( File::DirectoryID directoryID, bool lock ) = 0;

    /// Check whether a directory is locked.
    ///
    /// @param directoryID          The ID of the directory to check.
    ///
    /// @return     Whether the directory is locked.
    ///
    virtual bool IsDirectoryLocked( File::DirectoryID directoryID ) = 0;

    /// Check whether a file exists. Does not check for the version of the file.
    ///
    /// @param directoryID          The ID of the directory to check.
    /// @param fileID               The ID of the file to check.
    ///
    /// @return     Whether the file exists.
    ///
    virtual bool FileExists( File::DirectoryID directoryID, File::FileID fileID ) = 0;

    /// Check whether the file system is operating properly.
    ///
    /// @return     The current status of the File System
    ///
    virtual ErrorNo Status() = 0;

    /// Check whether the file system has a storage device fault.
    ///
    /// @return    True if a storage device fault has occurred. This latches
    ///            for the life-cycle of the file system.
    ///
    virtual bool HasDeviceFault() = 0;

    /// @return    The number of times a failure has occurred when 
    ///            communicating with the storage device.
    ///
    virtual uint32_t DeviceFailureCount() = 0;

    /// Provide the file system mutex, so that higher level code can take a
    /// lock, before performing multiple operation
    ///
    HamJet::RTE::Threading::Mutex& FileSystemMutex() { return _fileSystemMutex; }

    /// @return The total count of blocks in the file system
    ///
    virtual uint32_t BlockCount() = 0;

    /// Note that this will not be the entire BlockCount even with no
    /// blocks allocated as we require some blocks free to perform copy on write for power safety.
    ///
    /// @return The number of blocks able to be used on the storage device.
    ///
    virtual uint32_t FreeBlockCount() = 0;

    ///  @return The defined size of a Block in Bytes
    ///
    virtual uint32_t BlockSize() = 0;

protected:
    FileSystem() :
        _pfileSaveTime( nullptr )
    { }

    FileSystem( HamJet::RTE::Diagnostics::IntervalDiagnostic& fileSaveTime )
        : _pfileSaveTime( &fileSaveTime )
    { }

    HamJet::RTE::Threading::Mutex _fileSystemMutex;

    // Diagnostic for monitoring file save times (provided by the Application)
    HamJet::RTE::Diagnostics::IntervalDiagnostic* _pfileSaveTime;
};
}
