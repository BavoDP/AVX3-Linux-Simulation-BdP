/// Handles commands to store, and requests to retrieve, Vessel Identity.
///
/// NOTE that this is a *static* class. So the Vessel Identifier/GUID support will disappear altogether if not required ('cos of Linker magic).
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Protocol/Protocol.h"
#include "HJFileSystem/FileSystem.h"


namespace AVX3
{
    class VesselIdentityManager
    {
    public:

        /// Initialise the class by tellling it where File System is
        ///
        /// @param fileSystem    A reference to the File System
        ///
        static void Init( HamJet::DataAccess::FileSystem& fileSystem );


        /// Read the current "Vessel Key" from NV Storage.
        /// Returns 'HJTypes::Key32::None' if no Key stored or file is invalid in some way.
        ///
        /// NOTE: Cache's the read locally to speed up access (and allow preserving the Key over Measurements erasure).
        ///
        static HamJet::Types::HJTypes::Key32 VesselKey();

        /// Store the "Vessel Key" into NV Storage.
        /// Returns true on success, false on failure
        ///
        static bool SetVesselKey( HamJet::Types::HJTypes::Key32 value );


        // Length in bytes of the Vessel GUID (as the string - which is how it gets delivered and saved)
        static const uint_fast8_t VesselGUIDLength = 36;
        using VesselGUID = char[VesselGUIDLength];
        // uint8_t and char are not strictly the same (neither are int8_t and char, it's messy).
        // The ParameterPair is of type uint8_t, so a reinterpret_cast is required for the Parameter Pair SetValue/CopyInto to compile.
        using VesselGUIDAsBytes = uint8_t[VesselGUIDLength];

        // Length in bytes of the Vessel GUID as a Byte Array
        // GUIDs actually go into 128-bit Byte Arrays as a packed struct of:
        //  uint32_t
        //  uint16_t
        //  uint16_t
        //  uint8_t[8]
        // However we use a pure array of bytes to avoid any possibility of struct packing causing problems
        // with the Hash generation...
        static const uint_fast8_t VesselGUIDByteArrayLength = 16;
        using VesselGUIDByteArray = uint8_t[VesselGUIDByteArrayLength];

        // Check the Vessel GUID in the message is the length we expect
        static_assert( decltype(HamJet::Protocols::AVX3Protocol::VesselIdentityParameterPairs::VesselGUID)::ValueWidth ==
                       sizeof( VesselIdentityManager::VesselGUID ) * 8,
                       "Vessel GUID Parameter Pair is incorrect Width!" );

        /// Read the current "Vessel Identifier" from NV Storage.
        /// Returns false if no Identifier stored or file is invalid in some way.
        ///
        /// NOTE: Re-reads from NV on each call - so not designed for heavy use
        ///
        static bool VesselIdentifier( VesselGUID& value );

        /// Store the "Vessel Identifier" into NV Storage.
        /// Returns true on success, false on failure
        ///
        /// NOTE: This action also ERASES the entire 'PersistentVariables' Directory. It is that drastic a thing to do.
        ///
        static bool SetVesselIdentifier( const VesselGUID& value );

        /// Attempt to convert a string representation of a GUID to its corresponding numerical 128-bit value.
        ///
        static bool ConvertGUIDToByteArray( const VesselGUID& value, VesselGUIDByteArray& result );

        /// Compute the Vessel Key from our stored Vessel Identifier
        ///
        static HamJet::Types::HJTypes::Key32 ComputeVesselKeyFromVesselIdentifier();

        /// Handle the entire 'PersistentVariables' Directory being erased (might be by this class, might be by something else).
        /// This is used to preserve the Vessel Key over Measurements erasures.
        ///
        /// @attribute Handler(DirectoryErased, Function)
        static void HandleDirectoryErased( HamJet::DataAccess::File::DirectoryID directoryID );

    private:
        /// True to turn debug/trace messages on.
        static const bool _Trace = false;

        // Directory to store the Vessel GUID in
        static const auto _NVDirectoryID = (HamJet::DataAccess::File::DirectoryID) HamJet::Types::AVX3Types::DirectoryID::PersistentVariables;

        // File ID for the Vessel GUID
        static const auto _NVVesselIdentifierFileID =
                                            HJ_FILEID_FROM_PGN_AND_QUALIFIER( (uint32_t)HamJet::Protocols::AVX3Protocol::PGNVesselIdentity, 0 );
        // File ID for the Vessel Key
        static const auto _NVVesselKeyFileID =
                                            HJ_FILEID_FROM_PGN_AND_QUALIFIER( (uint32_t)HamJet::Protocols::AVX3Protocol::PGNVesselIdentity, 0xFF );

        // The current version of the file this class will write
        static const uint_fast8_t _NVFileMajorVersion = 0;
        static const uint_fast8_t _NVFileMinorVersion = 0;

        // Private constructor 'cos this is a static class
        VesselIdentityManager() = delete;
        ~VesselIdentityManager() = default;

        static HamJet::DataAccess::FileSystem* _pfileSystem;
        static HamJet::Types::HJTypes::Key32 _vesselKeyCache;

    };

}
// namespace AVX3
