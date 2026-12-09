/// MemberMap for a specific node.
/// The Map data must either be loaded from the NodeDataStorage, or populated from a byte array (using one of the overloaded Load methods).
///

#pragma once

// Includes
#include <stdint.h>
#include <stddef.h>
#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "HamRTime/ErrorNo.h"
#include "AVX3SystemModel/SystemConstraints.h"


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{
    // Types
    class MemberMap
    {

    public:

    #pragma pack(push, 1)
        // NOTE that this is not how this actually arrives over-the-wire. In a message, the MemberGUIDs and MemberReferences are only as big as
        // they need to be (i.e. 'MembersCount' number of elements). So the actual MemberReferences array is likely to start part-way through the
        // MemberGUIDs array.
        struct MemberMapData
        {
            uint32_t CRC32;
            uint8_t MemberCount;
            static_assert( UINT8_MAX >= HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodeRecordsPerSystem,
                            "Too many Node Records allowed! Need to use something bigger than a uint8_t to count them!" );
            uint8_t Flags;
            static constexpr uint8_t IsResponsibleForMembersFlag = (0x01 << 0);
            uint32_t MemberGUIDs[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodeRecordsPerSystem];
            uint8_t MemberReferences[HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumNodeRecordsPerSystem];
        };
    #pragma pack(pop)

        // Maximum Member Map length.
        // Each member consumes 4 + 1 bytes.
        //
        static const uint32_t MaxMemberMapLength = sizeof( MemberMapData );

        // Minimum Member Map length (empty).
        //
        static const uint32_t MinMemberMapLength = offsetof( MemberMapData, MemberGUIDs );


        /// Construct an initially empty Member Map
        ///
        MemberMap();

        /// Clear a Member Map (sets count to zero)
        ///
        void Clear();

        /// Populate this instance with the Member Map for a given Unit GUID and NodeNumber - as read from the active directory in
        /// the NodeDataStorage.
        ///
        /// @param guid         The Unit GUID of the node to load the Member Map for
        /// @param nodeNumber   The NodeNumber of the node to load the Member Map for
        ///
        /// @return Status of the load
        ///
        ErrorNo Load( HamJet::Types::HJTypes::GUID28 guid, HamJet::Types::HJTypes::NodeNumber nodeNumber );

        /// Populate this instance with a Member Map directly from a (packed) byte array.
        ///
        /// @param length   Length of the Member Map in bytes
        /// @param pdata    Pointer to a byte array containing the (packed) Member Map
        ///
        /// @return Status of the load
        ///
        ErrorNo Load( uint32_t length, const uint8_t* pdata );

        /// @return Number of entries in the Member Map
        ///
        uint_fast8_t Count() const;

        /// Should this Member Map be used to request all the Node Records for the Members?
        /// If this is false, the Member Map is for info only.
        ///
        bool IsResponsibleForMembers() const;

        /// Get the Unit GUID of an entry in the Member Map that matches the specified Design Reference.
        /// If no entry matches the Design Reference, 'GUID28::None' is returned.
        ///
        /// @param target  Design Reference to search the Member Map for
        ///
        /// @return Unit GUID of the entry with the specified Design Reference, or 'GUID28::None'.
        HamJet::Types::HJTypes::GUID28 GetUnitGUID( HamJet::Types::AVX3Types::DesignReference target ) const;

        /// Get the Unit GUID of an entry in the Member Map.
        /// Caller must ensure the requested index is less than Count().
        ///
        /// @param index  Index of the entry in the Member Map to get the GUID of
        ///
        /// @return Unit GUID of the entry with the specified index.
        HamJet::Types::HJTypes::GUID28 GetUnitGUID( uint_fast8_t index ) const;

        /// Get the NodeNumber of an entry in the Member Map.
        /// Caller must ensure the requested index is less than Count().
        ///
        /// @param index  Index of the entry in the Member Map to get the NodeNumber of
        ///
        /// @return NodeNumber of the entry with the specified index.
        HamJet::Types::HJTypes::NodeNumber GetNodeNumber( uint_fast8_t index ) const;

        /// Get the Design Reference of an entry in the Member Map that matches the specified Unit GUID.
        /// If no entry matches the Unit GUID, 'DesignReference::None' is returned.
        ///
        /// @param target  Unit GUID to search the Member Map for
        ///
        /// @return Design Reference of the entry with the specified Unit GUID, or 'DesignReference::None'.
        HamJet::Types::AVX3Types::DesignReference GetDesignReference( HamJet::Types::HJTypes::GUID28 target ) const;

        /// Get the Design Reference of an entry in the Member Map.
        /// Caller must ensure the requested index is less than Count().
        ///
        /// @param index  Index of the entry in the Member Map to get the Design Reference of
        ///
        /// @return Design Reference of the entry with the specified index.
        HamJet::Types::AVX3Types::DesignReference GetDesignReference( uint_fast8_t index ) const;

        /// Is this MemberMap valid?
        bool IsValid() const;

        /// Is this MemberMap valid?
        /// Static method to allow checking (packed) Member Map data before storing
        static bool IsValid( uint32_t length, const uint8_t* pmemberMap );

        /// Get the data
        /// NOTE that the reference to the data is NON-const - mess with it at your own risk!!!
        /// It is up to the caller to maintain validity of the data.
        ///
        MemberMapData& Data()
        {
            return reinterpret_cast<MemberMapData&>( _memberMapData );
        }

    private:
        uint32_t GetNodeGUID( uint_fast8_t index ) const;

        uint8_t _memberMapData[MaxMemberMapLength];
        uint32_t _dataLength;
        // Pointer to the location in the Data where the MemberReferences array actually starts
        uint8_t* _pmemberMapReferences;

    };

}
}
}
}
// HamJet::Repositories::System::AVX3Node
