/// Static class for managing all the FileSystems in use in this product.
///

#pragma once

// Includes
#include <stdint.h>

#include "ISO11783Comms/PDUBuffer.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJProtocol/Protocol.h"
#include "HJFileSystem/Extensions/NVFileSystem.h"


// Types

namespace HamJet::DataAccess
{
/// Static class for managing all the FileSystems in use in this product.
///
class FileSystemManager
{
public:
    /// Initialise the FileSystemManager
    static void Init( HamJet::Drivers::NVDriver* pdriver,
                      HamJet::RTE::Diagnostics::IntervalDiagnostic& fileSaveTimeDiagnostic );

    static HamJet::DataAccess::NVFileSystem* NVFileSystem();

    static void SetNVFileSystemEraseProtection( bool on )
    {
        _nvIsEraseProtected = on;
    }

    /// @return The total capacity of the NV File System in blocks, or obvious error if inaccessible
    ///
    static uint32_t BlockCount() { return ( NVFileSystem() != nullptr ) ? NVFileSystem()->BlockCount() : UINT32_MAX; }

    /// @return The NV File System's Unallocated Block Count, or obvious error if inaccessible
    ///
    static uint32_t FreeBlockCount() { return ( NVFileSystem() != nullptr ) ? NVFileSystem()->FreeBlockCount() : UINT32_MAX; }

    /// @return The size in bytes of NV File System Blocks, or obvious error if inaccessible
    ///
    static uint32_t BlockSize() { return ( NVFileSystem() != nullptr ) ? NVFileSystem()->BlockSize() : UINT32_MAX; }

    /// @return The number of times a failure has occurred when communicating with the storage device.
    //
    static uint32_t DeviceFailureCount() { return ( NVFileSystem() != nullptr ) ? NVFileSystem()->DeviceFailureCount() : UINT32_MAX; }

    /// This pattern is repeated often enough for it to be made public in the File System Manager.
    /// In most cases it will be wrapped with Store/LoadParameterGroup<>() but there are times when you already have
    /// the data in a Blob of bytes...
    ///
    /// @returns true on success, false on any kind of failure
    ///
    static bool WriteOrCreateFile( File::DirectoryID directory, File::FileID fileID, uint32_t size, const void* pdata );

    /// Saving and Loading Parameter Groups is something that is done commonly enough for this to be promoted to the File System Manager:
    template<typename ParameterGroup>
    static bool StoreParameterGroup( File::DirectoryID directory, const ParameterGroup& parameterGroup )
    {
        HamJet::DataAccess::File::FileID fileID = HJ_FILEID_FROM_PGN( ParameterGroup::ParameterGroupNumber );
        uint8_t data[parameterGroup.MaxEncodedSize]{};
        int32_t size = parameterGroup.PackIntoBytes( data, parameterGroup.MaxEncodedSize );

        return WriteOrCreateFile( directory, fileID, size, data );
    }

    template<typename ParameterGroup, typename Qualifier>
    static bool StoreParameterGroup( File::DirectoryID directory, const ParameterGroup& parameterGroup, Qualifier qualifier )
    {
        HamJet::DataAccess::File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( ParameterGroup::ParameterGroupNumber, qualifier );
        uint8_t data[parameterGroup.MaxEncodedSize]{};
        int32_t size = parameterGroup.PackIntoBytes( data, parameterGroup.MaxEncodedSize );

        return WriteOrCreateFile( directory, fileID, size, data );
    }

    /// Load a Parameter Group from the directory given.
    /// Returns true on success, false otherwise.
    /// On success, the passed in Parameter Group will have the contents of the file unpacked into it.
    /// In the case where a Parameter Group has been extended past the contents of the copy in the file,
    /// the new Fields that are not present in the file will not be modified.
    /// In the case where the copy of the Parameter Group in the file is extended past the definition for this application,
    /// such as after a downgrade, the operation will succeed however the extra data will be ignored.
    /// On failure to load the file, or unpack the Parameter Group, the passed in Parameter Group will not be modified.
    ///
    template<typename ParameterGroup>
    static bool LoadParameterGroup( File::DirectoryID directory, ParameterGroup& parameterGroup )
    {
        if ( !_nvIsGo )
        {
            return false;
        }

        uint8_t data[ParameterGroup::MaxEncodedSize];
        uint32_t size = 0;

        HamJet::DataAccess::File::FileID fileID = HJ_FILEID_FROM_PGN( ParameterGroup::ParameterGroupNumber );
        const auto result = _nvFileSystem.ReadFile( directory, fileID, ParameterGroup::MaxEncodedSize, data, &size );
        // Give ourselves full forwards/backwards compatibility by allowing for 'Truncated' files.
        // This allows for when OLD Code is running on a device with NEW (extended) Parameter Groups in the NV.
        // For compatibility in the other direction (NEW Code running on a device with OLD (non-extended) Parameter Groups in the NV),
        // any new Fields must have a default value, AND be marked as an "extension point" IF they extend past a byte-boundary.
        if ( ( ErrorOK != result ) && ( ErrorTruncated != result ) )
        {
            return false;
        }

        // UnpackFromBytes will not modify the parameterGroup if it fails.
        return parameterGroup.UnpackFromBytes( data, size );
    }

    /// Load a Parameter Group from the directory and qualifier given.
    /// Returns true on success, false otherwise.
    /// On success, the passed in Parameter Group will have the contents of the file unpacked into it.
    /// In the case where a Parameter Group has been extended past the contents of the copy in the file,
    /// the new Fields that are not present in the file will not be modified.
    /// In the case where the copy of the Parameter Group in the file is extended past the definition for this application,
    /// such as after a downgrade, the operation will succeed however the extra data will be ignored.
    /// On failure to load the file, or unpack the Parameter Group, the passed in Parameter Group will not be modified.
    ///
    template<typename ParameterGroup, typename Qualifier>
    static bool LoadParameterGroup( File::DirectoryID directory, ParameterGroup& parameterGroup, Qualifier qualifier )
    {
        if ( !_nvIsGo )
        {
            return false;
        }

        uint8_t data[ParameterGroup::MaxEncodedSize];
        uint32_t size = 0;

        HamJet::DataAccess::File::FileID fileID = HJ_FILEID_FROM_PGN_AND_QUALIFIER( ParameterGroup::ParameterGroupNumber, qualifier );
        const auto result = _nvFileSystem.ReadFile( directory, fileID, ParameterGroup::MaxEncodedSize, data, &size );
        // Give ourselves full forwards/backwards compatibility by allowing for 'Truncated' files.
        // This allows for when OLD Code is running on a device with NEW (extended) Parameter Groups in the NV.
        // For compatibility in the other direction (NEW Code running on a device with OLD (non-extended) Parameter Groups in the NV),
        // any new Fields must have a default value, AND be marked as an "extension point" IF they extend past a byte-boundary.
        if ( ( ErrorOK != result ) && ( ErrorTruncated != result ) )
        {
            return false;
        }

        // UnpackFromBytes will not modify the parameterGroup if it fails.
        return parameterGroup.UnpackFromBytes( data, size );
    }

private:
    static constexpr bool _Trace = true;

    /// Private constructor as this is a static class
    FileSystemManager() = delete;
    ~FileSystemManager() = default;

    /// @attribute Trigger(FileSystemReformatted, Function)
    ///
    static void FileSystemReformatted();

    static HamJet::DataAccess::NVFileSystem _nvFileSystem;

    static bool _nvIsGo;
    static bool _nvIsEraseProtected;

public:
    /// Handle a command to erase a directory in the NV File System.
    ///
    /// @param fields               reference to the Parameter Pairs defining the command
    /// @param destinationAddress   The Address the request was directed at
    /// @param ack                  acknowledgement message that can be filled out by the function
    ///
    /// @return         whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(ComplexCommand, HamJet::Protocols::HJProtocol::PGNumber::PGNNVEraseDirectory)
    ///
    static bool HandleNVEraseDirectoryCommand( const HamJet::Protocols::HJProtocol::NVEraseDirectoryParameterPairs& fields,
                                               HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                                               HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Reformat the NV File System.
    /// NOTE: This should only be called for a AVX node if its operating condition is Non Participating
    /// it is assumed that the caller of this function will check this first
    ///
    /// @return         whether or not formatting was successful.
    static bool ReformatNVFileSystem();

    /// Process a request for a file in the NV File System.
    /// This is a helper function for a NVFile ComplexRequest
    ///
    /// @param fields   reference to the Parameter Pairs defining the request
    /// @param ack      acknowledgement message that can be filled out by the function
    /// @param content  this is a working buffer used by this function - it should remain valid until after the response
    ///                 message has been sent (if there is one to be sent)
    /// @param msg      the message to be sent in response to the ComplexRequest, ack.PGNErrorCode is NoErrorAckOK
    ///
    /// @return         whether or not the caller should send something:
    ///                     false = no response should be sent
    ///                     true  = response should be as follows:
    ///                              ack.PGNErrorCode is NoErrorAckOK - send msg as built by this function
    ///                              otherwise, send the NMEA2000 Ack, as built by this function
    ///
    static bool ProcessNVFileRequest( const HamJet::Protocols::HJProtocol::NVFileParameterPairs& fields,
                                      HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack,
                                      uint8_t (&content)[HamJet::DataAccess::Block::BlockCapacity],
                                      HamJet::Protocols::HJProtocol::NVFile& msg );

};

}
// namespace HamJet::DataAccess
