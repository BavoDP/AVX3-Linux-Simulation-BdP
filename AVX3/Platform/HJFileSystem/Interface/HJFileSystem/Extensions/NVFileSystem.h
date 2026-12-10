/// A Non-Volatile FileSystem. Implements the FileSystem Interface with an NVDriver.
///

#pragma once

// Includes
#include <stdint.h>
#include <optional>
#include "HJFileSystem/FileSystem.h"
#include "HJHAL/NVDriver.h"
#include "HJFileSystem/Extensions/NVStorage.h"
#include "HJFileSystem/Block.h"


// Types

namespace HamJet::DataAccess
{

    /// A Non-Volatile FileSystem. Implements the FileSystem Interface with an NVDriver.
    ///
    class NVFileSystem : public FileSystem
    {
    public:

        /// Default constructor
        NVFileSystem() = default;

        /// Constructor with initialisation
        NVFileSystem( HamJet::Drivers::NVDriver* pdriver,
                      HamJet::RTE::Diagnostics::IntervalDiagnostic& fileSaveTimeDiagnostic );

        /// Initialise an NVFileSystem on a Non-Volatile device.
        ///
        void Init( HamJet::Drivers::NVDriver* pdriver,
                   HamJet::RTE::Diagnostics::IntervalDiagnostic& fileSaveTimeDiagnostic );


        /// Create a new file.
        ///
        /// @see FileSystem::CreateFile.
        ///
        ErrorNo CreateFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t size, const void* pdata = nullptr,
                            uint8_t majorVersion = 0, uint8_t minorVersion = 0 ) override;

        /// Write data to a file that already exists. Will overwrite data currently in the file.
        ///
        /// @see FileSystem::WriteFile.
        ///
        ErrorNo WriteFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t size, const void* pdata,
                           uint8_t majorVersion = 0, uint8_t minorVersion = 0 ) override;

        /// Read data from a file.
        ///
        /// @see FileSystem::ReadFile.
        ///
        ErrorNo ReadFile( File::DirectoryID directoryID, File::FileID fileID, uint32_t maxSize, void* pdata, uint32_t* pybytesRead = nullptr,
                          uint8_t* pmajorVersion = nullptr, uint8_t* pminorVersion = nullptr ) override;

        /// Read data from the next file in the directory
        ///
        /// @see FileSystem::ReadNextFile.
        ///
        ErrorNo ReadNextFile( File::DirectoryID directoryID, File::FileID previousFileID, File::FileID& nextFileID, uint32_t maxSize,
                              void* pdata, uint32_t* pybytesRead = nullptr, uint8_t* pmajorVersion = nullptr, uint8_t* pminorVersion = nullptr ) override;

        /// Delete a file.
        ///
        /// @see FileSystem::DeleteFile.
        ///
        ErrorNo DeleteFile( File::DirectoryID directoryID, File::FileID fileID ) override;

        /// Erase a directory
        ///
        /// @see FileSystem::EraseDirectory.
        ///
        ErrorNo EraseDirectory( File::DirectoryID directoryID ) override;


        /// Format the entire file system,
        ///
        /// @see FileSystem::FormatFileSystem.
        ///
        ErrorNo FormatFileSystem() override;

        /// Lock/Unlock a directory. It is only possible to read from a locked directory.
        /// Locking Root will lock all directories on the FileSystem.
        ///
        /// @see FileSystem::LockDirectory.
        ///
        void LockDirectory( File::DirectoryID directoryID, bool lock ) override;

        /// Check whether a directory is locked.
        ///
        /// @see FileSystem::IsDirectoryLocked.
        ///
        bool IsDirectoryLocked( File::DirectoryID directoryID ) override;

        /// Check whether a file exists
        ///
        /// @param directoryID          The ID of the directory to check.
        /// @param fileID               The ID of the file to check.
        ///
        bool FileExists( File::DirectoryID directoryID, File::FileID fileID ) override;

        /// Check whether the file system is operating properly.
        ///
        /// @return     The current status of the File System
        ///
        ErrorNo Status() override;

        /// @see FileSystem::HasDeviceFault()
        ///
        /// Note that in the current implementation this fault latches the first time
        /// a device fault occurs and will not clear until the device is reset.
        ///
        bool HasDeviceFault() override { return DeviceFailureCount() > 0; }

        /// @see FileSystem::DeviceFailureCount
        ///
        uint32_t DeviceFailureCount() override { return _storage.DeviceFailureCount(); }

        /// @see FileSystem::BlockCount
        ///
        uint32_t BlockCount() override { return _storage.BlockCount(); }

        /// @see FileSystem::FreeBlockCount
        ///
        uint32_t FreeBlockCount() override { return _storage.FreeBlockCount(); }

        /// @see FileSystem::BlockSize
        ///
        uint32_t BlockSize() override { return _storage.BlockSize(); }


    private:
        static constexpr bool _Trace = false;

        /// @attribute Trigger(DirectoryErased, Function)
        ///
        void DirectoryErased( File::DirectoryID directoryID );

        NVStorage _storage;
        // These should only be used for local operations but are here as they are large to keep them off the stack.
        // To use the working memory it should first be wrapped in a WorkingBlock RAII object to ensure no stale state re-use.
        // If done correctly this should allow the ergonomics and safety of stack-based lifetime management with static memory management.
        std::optional<Block> _inputWorkingMemory;
        std::optional<Block> _outputWorkingMemory;

        ErrorNo GetFileFromBlock( BlockHeader& header, File& fileToRead, bool getNext = false );
    };
}
