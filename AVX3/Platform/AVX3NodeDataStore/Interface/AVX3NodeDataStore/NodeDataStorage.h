/// Static class providing a mechanism to store and retrieve Node Records
/// and Member Maps non-volatile-like. Node Records and Member Maps are stored
/// indexed by the Unit GUID and Node Number of the Node that they relate to.
///
/// New Node Records and Member Maps are stored without modifying the records
/// that are currently in use by adding them to a 'pending' store. Once all the
/// pending records have been added they must be 'committed' to make them active.
///
/// Behind the scenes the class stores records in four directories - two of which
/// are currently active (one for node records and another for member maps), and two
/// of which are pending.
/// The class keeps track of which set is active using a flag stored in a file in the
/// root directory.
///

#pragma once

// Includes
#include <stdint.h>
#include "AVX3NodeDataStore/RegistrationData.h"
#include "AVX3NodeDataStore/CumulativeRegistrationUpdateData.h"
#include "AVX3Types/Types.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"
#include "HamRTime/Diagnostics/Error.h"
#include "HJFileSystem/FileSystem.h"


// Defines
class TestNodeDataStorage;

namespace HamJet::Repositories::System::AVX3Node
{

// Types
class NodeDataStorage
{

public:
    // PENDING: This is a somewhat arbitrary number, it could be reduced if needed.
    // The maximum file size is 484, so this is 2* that (for 2 chunks).
    static constexpr uint32_t MaximumRecordSize = 968;

    /// Initialise the class. Initialises the NVStorage, and loads the active directory flag.
    ///
    /// @param  pfileSystem           Pointer to the NVDriver to use.
    /// @param  packageVersion        The Package Version of the currently running application.
    /// @param  isRegistrationNode    Whether this Node is the Registration Node for the System.
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo Init( HamJet::DataAccess::FileSystem* pfileSystem, PackageVersion packageVersion, bool isRegistrationNode );

    /// Store a Node Record into the "Pending" Directory.
    ///
    /// @param guid         Unit GUID which the record relates to.
    /// @param node         Node number which the record relates to.
    /// @param size         Size of the record in bytes.
    /// @param pdata        Pointer to the node record data. Must be at least size bytes long.
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo StoreNodeRecord( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node,
                                    uint32_t size, const uint8_t* pdata );

    /// Store a Member Map into the "Pending" Directory.
    ///
    /// @param guid         Unit GUID which the member map relates to.
    /// @param node         Node number which the member map relates to.
    /// @param size         Size of the member map in bytes.
    /// @param pdata        Pointer to the member map data. Must be at least size bytes long.
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo StoreMemberMap( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node,
                                    uint32_t size, const uint8_t* pdata );

    /// Store Cumulative Registration Update Data (CRUD) into the "Pending" Directory.
    ///
    /// @param data         Reference to the data.
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo StoreCRUD( const CumulativeRegistrationUpdateData& data );

    /// Store the Registration Data into the "Pending" or "Active" Directory as the 'Current' data, given the Unit GUID Digest.
    /// If saving into the "Pending" Directory and this matches the existing "Active" 'Last Valid' data, this will also get saved as 'Last Valid'
    /// data into the "Pending" Directory.
    /// If saving into the "Active" Directory and this doesn't match the existing "Active" 'Last Valid' data, the "Active" 'Last Valid' data will
    /// get cleared.
    ///
    /// @param unitGUIDDigest   The Unit GUID Digest of the currently configured system.
    /// @param toActive         Flag indicating if this should actually update the "Active" Directory
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo StoreCurrentRegistrationData( HamJet::Types::HJTypes::Key32 unitGUIDDigest, bool toActive = false );

    /// Confirm the Current Registration Data as the Last Valid Registration Data in the "Active" Directory, if the Registration Code matches.
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo ConfirmCurrentRegistrationData( HamJet::Types::HJTypes::FiveDigitPIN registrationCode );

    /// Get whether Registration is required, that is whether the Current Registration Code matches
    /// the Last Valid Registration Code (the latter having been set at some point via ConfirmCurrentRegistrationCode)
    ///
    static bool RegistrationIsRequired() { return _registrationIsRequired; }

    /// Get whether the Cumulative Registration Update Data has content or is empty.
    ///
    static bool CumulativeRegistrationUpdateDataIsAvailable();

    /// Merge this Registration Update Data into the Cumulative Registration Update Data.
    /// NOTE that this merges into the "Active" version of the Data.
    ///
    /// @param removedUnitGUID     The Unit GUID of the removed unit.
    /// @param addedUnitGUID       The Unit GUID of the added unit.
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo MergeRegistrationUpdateData( HamJet::Types::HJTypes::GUID28 removedUnitGUID,
                                                HamJet::Types::HJTypes::GUID28 addedUnitGUID );

    /// Retrieve the "Active" Cumulative Registration Update Data (CRUD).
    ///
    /// @param removedUnitGUIDs      Reference for the array of Removed Unit GUIDs from the CRUD.
    /// @param addedUnitGUIDs        Reference for the array of Added Unit GUIDs from the CRUD.
    /// @param isValid               Reference for the validity flag of the CRUD.
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo RetrieveCumulativeRegistrationUpdateData( CumulativeRegistrationUpdateData::UnitGUIDArray& removedUnitGUIDs,
                                                             CumulativeRegistrationUpdateData::UnitGUIDArray& addedUnitGUIDs,
                                                             bool& isValid );

    /// Retrieve an "Active" Node Record.
    ///
    /// @param guid         Unit GUID to retrieve the node record for.
    /// @param node         Node number to retrieve the node record for.
    /// @param size         Maximum size to read. If this is less than the record size, ErrorTruncated will be returned.
    /// @param pdata        Pointer to memory location to read the node record data to.
    /// @param pdataLength  Pointer a uint32_t to store the retrieved record length.
    ///
    /// @return     The success or failure of the operation.
    ///
    static HamJet::RTE::Diagnostics::Error RetrieveNodeRecord( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node,
                                                               uint32_t size, uint8_t* pdata, uint32_t* pdataLength );

    /// Retrieve an "Active" Member Map.
    ///
    /// @param guid         Unit GUID to retrieve the Member Map for.
    /// @param node         Node number to retrieve the Member Map for.
    /// @param size         Maximum size to read. If this is less than the Member Map size, ErrorTruncated will be returned.
    /// @param pdata        Pointer to memory location to read the Member Map data to.
    /// @param pdataLength  Pointer a uint32_t to store the retrieved record length.
    ///
    /// @return     The success or failure of the operation.
    ///
    static ErrorNo RetrieveMemberMap( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node,
                                      uint32_t size, uint8_t* pdata, uint32_t* pdataLength );

    /// Retrieve the next "Active" Node Record. Can be used to iterate through the active node records by making the first
    /// call with previousGuid=0 and previousNode=0, and on subsequent calls passing the guid and node number
    /// returned from the previous call, and iterating until the function returns ErrorNoEntry.
    ///
    /// @param previousGuid     Unit guid of the previous node record. To retreieve the first node record,
    ///                         set to GUID28(0).
    /// @param previousNode     Node number of the previous node record. To retreieve the first node record,
    ///                         set to NodeNumber(0).
    /// @param nextGuid         On success, set to the unit guid of the retrieved node record.
    /// @param nextNode         On success, set to the node number of the retrieved node record.
    /// @param size             Maximum size to read. If this is less than the record size, ErrorTruncated will be returned.
    /// @param pdata            Pointer to memory location to read the node record data to.
    /// @param pdataLength  Pointer a uint32_t to store the retrieved record length.
    ///
    /// @return     The success or failure of the operation. Returns ErrorNoEntry if there are no more files in the directory.
    ///
    static ErrorNo RetrieveNextNodeRecord( HamJet::Types::HJTypes::GUID28 previousGuid, HamJet::Types::HJTypes::NodeNumber previousNode,
                                           HamJet::Types::HJTypes::GUID28& nextGuid, HamJet::Types::HJTypes::NodeNumber& nextNode,
                                           uint32_t size, uint8_t* pdata, uint32_t* pdataLength );

    /// Retrieve the next "Active" Member Map. Can be used to iterate through the active member maps by making the first
    /// call with previousGuid=0 and previousNode=0, and on subsequent calls passing the guid and node number
    /// returned from the previous call, and iterating until the function returns ErrorNoEntry.
    ///
    /// @param previousGuid     Unit guid of the previous member maps To retreieve the first member maps
    ///                         set to GUID28(0).
    /// @param previousNode     Node number of the previous member maps To retreieve the first member maps
    ///                         set to NodeNumber(0).
    /// @param nextGuid         On success, set to the unit guid of the retrieved member maps
    /// @param nextNode         On success, set to the node number of the retrieved member maps.
    /// @param size             Maximum size to read. If this is less than the record size, ErrorTruncated will be returned.
    /// @param pdata            Pointer to memory location to read the member map's data to.
    /// @param pdataLength  Pointer a uint32_t to store the retrieved record length.
    ///
    /// @return     The success or failure of the operation. Returns ErrorNoEntry if there are no more files in the directory.
    ///
    static ErrorNo RetrieveNextMemberMap( HamJet::Types::HJTypes::GUID28 previousGuid, HamJet::Types::HJTypes::NodeNumber previousNode,
                                           HamJet::Types::HJTypes::GUID28& nextGuid, HamJet::Types::HJTypes::NodeNumber& nextNode,
                                           uint32_t size, uint8_t* pdata, uint32_t* pdataLength );

    /// Retrieve the current "Active" Registration Data (if we have any)
    ///
    static ErrorNo RetrieveCurrentRegistrationData( RegistrationData& registrationData );

    /// Atomically commit the pending node records and member maps, making them the active set that will
    /// be returned by the retrieve methods. Note that node records and member maps need to be re-retrieved
    /// by the client code following a commit. The former active records will be erased during this call.
    ///
    static ErrorNo CommitPending();

    /// Returns true if the active set of node records contains a node record matching guid and node.
    ///
    /// @param guid         Unit guid to check for.
    /// @param node         Node number to check for.
    ///
    /// @return     True if there is a node record for the specified unit.
    static bool HasNodeRecord( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node );

    /// Returns true if the active set of member maps contains a member map matching guid and node.
    ///
    /// @param guid         Unit guid to check for.
    /// @param node         Node number to check for.
    ///
    /// @return     True if there is a member map for the specified unit.
    static bool HasMemberMap( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node );

private:

    /// Private constructor as this is a static class
    NodeDataStorage() = delete;

    // As Node Records are the ONLY file that pushes the limit of the File System, we implement chunking at this level to avoid
    // needing to solve this problem with a general approach in the file system. This can only work because we do not utilise the
    // full span of Node Numbers, and only one or two Nodes actually need chunking.
    // As soon as Node Records are reduced in size by CAP S2, this workaround can be safely removed, as the First Chunk FileId is
    // equivalent to the non-Chunked FileId, so Software without Chunking support will still load the incomplete but not supported anyway
    // Node Record (there may be an old Second chunk left on the File System if it's not Cleared first). Of course this also means that
    // earlier Node Records will be correctly loaded even by Software with Chunking support.
    // Note that "Records" cover both Node Records and Member Maps, but not RUD or CRUD.
    // Member Maps are not likely to ever need chunking, but they share a common implementation so it will be supported if ever needed.
    static constexpr uint32_t MaximumChunkSize = MaximumRecordSize / 2;
    enum class RecordChunk
    {
        First = 0,
        Second = 1
    };
    static HamJet::DataAccess::File::FileID GetRecordFileId( HamJet::Types::HJTypes::GUID28 guid,
                                                             HamJet::Types::HJTypes::NodeNumber node,
                                                             RecordChunk chunk );

    struct RecordFileInformation
    {
        HamJet::Types::HJTypes::GUID28 GUID;
        HamJet::Types::HJTypes::NodeNumber Node;
        RecordChunk Chunk;
    };

    static RecordFileInformation GetRecordFileInformation( HamJet::DataAccess::File::FileID fileID );

    static ErrorNo StoreRecord(HamJet::DataAccess::File::DirectoryID directory,
                                HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node, uint32_t size, const uint8_t* pdata );

    static ErrorNo Store( HamJet::DataAccess::File::DirectoryID directory, HamJet::DataAccess::File::FileID file,
                          uint32_t size, const uint8_t* pdata );

    static ErrorNo Delete( HamJet::DataAccess::File::DirectoryID directory, HamJet::DataAccess::File::FileID file );

    static ErrorNo RetrieveLastValidRegistrationData( RegistrationData& registrationData );

    static ErrorNo RetrieveCumulativeRegistrationUpdateData( CumulativeRegistrationUpdateData& crud );

    static HamJet::RTE::Diagnostics::Error RetrieveRecord( HamJet::DataAccess::File::DirectoryID directory,
                                                           HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node,
                                                           uint32_t size, uint8_t* pdata, uint32_t* pdataLength);

    static ErrorNo RetrieveNextRecord( HamJet::DataAccess::File::DirectoryID directory,
                                       HamJet::Types::HJTypes::GUID28 previousGuid, HamJet::Types::HJTypes::NodeNumber previousNode,
                                       HamJet::Types::HJTypes::GUID28& nextGuid, HamJet::Types::HJTypes::NodeNumber& nextNode,
                                       uint32_t size, uint8_t* pdata, uint32_t* pdataLength );

    static bool HasRecord(HamJet::DataAccess::File::DirectoryID directory,
                           HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber node );

    static ErrorNo LoadActiveAndClearPending();

    static void CheckRegistration();

    static void SetRegistrationIsRequired( bool isRequired );

    struct NodeDataDirectorySet
    {
        HamJet::DataAccess::File::DirectoryID NodeRecordDirectory;
        HamJet::DataAccess::File::DirectoryID MemberMapDirectory;
        HamJet::DataAccess::File::DirectoryID RegistrationDirectory;
    };

    // Registration Files (Registration Node only)
    enum class RegistrationFiles : uint32_t
    {
        CurrentRegistration = 0,
        LastValidRegistration = 1,
        CumulativeRegistrationUpdateData = 2
    };
    static constexpr auto _CurrentRegistrationFileID =
        HJ_FILEID_FROM_PGN_AND_QUALIFIER( HamJet::Protocols::AVX3Protocol::PGNRegistration, RegistrationFiles::CurrentRegistration );
    static constexpr auto _LastValidRegistrationFileID =
        HJ_FILEID_FROM_PGN_AND_QUALIFIER( HamJet::Protocols::AVX3Protocol::PGNRegistration, RegistrationFiles::LastValidRegistration );
    static constexpr auto _CumulativeRegistrationUpdateDataFileID =
        HJ_FILEID_FROM_PGN_AND_QUALIFIER( HamJet::Protocols::AVX3Protocol::PGNRegistration, RegistrationFiles::CumulativeRegistrationUpdateData );

    // Directory IDs for storing the active and pending node records
    static const NodeDataDirectorySet _Instance0Directories;
    static const NodeDataDirectorySet _Instance1Directories;

    // Directory and file ID for persisting the active directory
    static constexpr HamJet::DataAccess::File::DirectoryID _ActiveSetFlagDirectory = HamJet::DataAccess::File::DirectoryID::Root;
    static constexpr HamJet::DataAccess::File::FileID _ActiveSetFlagFileID = (uint32_t)HamJet::Types::AVX3Types::RootFileID::ActiveSetFlag;

    static const uint8_t _Instance0ActiveFlag;
    static const uint8_t _Instance1ActiveFlag;

    static HamJet::DataAccess::FileSystem* _pfileSystem;
    static PackageVersion _packageVersion;

    // Store which directory is currently active and which is pending
    static NodeDataDirectorySet _activeDirectories;
    static NodeDataDirectorySet _pendingDirectories;

    static bool _isRegistrationNode;
    // A flag checked on startup and when the current Registration Code is stored or confirmed
    static bool _registrationIsRequired;
    static HamJet::Types::HJTypes::Discrete _crudAvailability;

    // Allow the unit test deeper access
    friend class ::TestNodeDataStorage;
};

}
