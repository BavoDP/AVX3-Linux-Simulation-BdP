/// MemberMap for a specific node.
/// The Map data must either be loaded from the NodeDataStorage, or populated from a byte array (using one of the overloaded Load methods).
///

// Includes
#include <stddef.h>
#include "AVX3NodeDataStore/MemberMap.h"
#include "AVX3NodeDataStore/NodeDataStorage.h"
#include "HJTypes/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/CRC32STM.h"

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{

    // Local Functions

    // Zero-initialise the Member Map data so that any calls to Count will return zero, and all Flags are down.
    // Have to silence an annoying warning saying that the compiler is going to do what it is meant to
    // https://msdn.microsoft.com/en-us/library/1ywe7hcy.aspx
    #if defined(_MSC_VER)
    #pragma warning(push)
    #pragma warning(disable: 4351)
    #endif
    MemberMap::MemberMap() :
        _memberMapData{}, _dataLength(0),
        _pmemberMapReferences( nullptr )
    {}
    #if defined(_MSC_VER)
    #pragma warning(pop)
    #endif


    void MemberMap::Clear()
    {
        MemberMapData* pmap = reinterpret_cast<MemberMapData*>(_memberMapData);

        pmap->MemberCount = 0;
        pmap->Flags = 0;
        // Correct the CRC
        CRC32STM crc( pmap, MinMemberMapLength, sizeof( pmap->CRC32 ) );
        pmap->CRC32 = crc.Hash();
        // Set the Data Length
        _dataLength = MinMemberMapLength;
        _pmemberMapReferences = &_memberMapData[ offsetof( MemberMapData, MemberGUIDs ) +
                                                ( sizeof( pmap->MemberGUIDs[0] ) * pmap->MemberCount ) ];
    }

    ErrorNo MemberMap::Load( GUID28 guid, NodeNumber nodeNumber )
    {
        ErrorNo err = NodeDataStorage::RetrieveMemberMap( guid, nodeNumber, MaxMemberMapLength, _memberMapData, &_dataLength );
        if ( err != ErrorNo::ErrorOK )
        {
            _DEBUG_ASSERT_( false );
            return err;
        }

        if ( !IsValid( _dataLength, _memberMapData ) )
        {
            _DEBUG_ASSERT_( false );
            return ErrorNo::ErrorInvalid;
        }

        // Find where the MemberReferences start for easy access...
        MemberMapData* pmap = reinterpret_cast<MemberMapData*>(_memberMapData);
        _pmemberMapReferences = &_memberMapData[ offsetof( MemberMapData, MemberGUIDs) +
                                                ( sizeof( pmap->MemberGUIDs[0] ) * pmap->MemberCount ) ];
        return ErrorNo::ErrorOK;
    }

    ErrorNo MemberMap::Load( uint32_t length, const uint8_t* pdata)
    {
        _DEBUG_ASSERT_( (MinMemberMapLength <= length) && (length <= MaxMemberMapLength) );
        _DEBUG_ASSERT_( pdata != nullptr );
        if ( (length < MinMemberMapLength) || (MaxMemberMapLength < length) || (pdata == nullptr) )
        {
            // Too long, Too short, Or is nullptr
            return ErrorNo::ErrorInvalid;
        }
        memcpy( &_memberMapData, pdata, length );
        _dataLength = length;

        if ( !IsValid( _dataLength, _memberMapData ) )
        {
            _DEBUG_ASSERT_( false );
            return ErrorNo::ErrorInvalid;
        }

        // Find where the MemberReferences start for easy access...
        MemberMapData* pmap = reinterpret_cast<MemberMapData*>(_memberMapData);
        _pmemberMapReferences = &_memberMapData[ offsetof( MemberMapData, MemberGUIDs ) +
                                                ( sizeof( pmap->MemberGUIDs[0] ) * pmap->MemberCount ) ];
        return ErrorNo::ErrorOK;
    }

    uint_fast8_t MemberMap::Count() const
    {
        const MemberMapData* pmap = reinterpret_cast<const MemberMapData*>(_memberMapData);
        return pmap->MemberCount;
    }

    bool MemberMap::IsResponsibleForMembers() const
    {
        const MemberMapData* pmap = reinterpret_cast<const MemberMapData*>(_memberMapData);
        return ( (pmap->Flags & MemberMapData::IsResponsibleForMembersFlag) != 0 );
    }


    GUID28 MemberMap::GetUnitGUID( uint_fast8_t index ) const
    {
        return Convert::ToUnitGUID( GetNodeGUID( index ) );
    }

    NodeNumber MemberMap::GetNodeNumber( uint_fast8_t index ) const
    {
        return Convert::ToNodeNumber( GetNodeGUID( index ) );
    }

    AVX3Types::DesignReference MemberMap::GetDesignReference( uint_fast8_t index ) const
    {
        _DEBUG_ASSERT_( (_pmemberMapReferences != nullptr) && (index < Count()) );
        if ( (_pmemberMapReferences != nullptr) && (index < Count()) )
        {
            return _pmemberMapReferences[ index ];
        }
        return AVX3Types::DesignReference::Invalid;
    }

    AVX3Types::DesignReference MemberMap::GetDesignReference( GUID28 target ) const
    {
        AVX3Types::DesignReference result = AVX3Types::DesignReference::None;

        _DEBUG_ASSERT_( _pmemberMapReferences != nullptr );
        if ( _pmemberMapReferences != nullptr )
        {
            const MemberMapData* pmap = reinterpret_cast<const MemberMapData*>(_memberMapData);
            for ( uint_fast8_t i = 0; i < pmap->MemberCount; i++ )
            {
                if ( Convert::ToUnitGUID( pmap->MemberGUIDs[i] ) == target )
                {
                    result = _pmemberMapReferences[i];
                    break;
                }
            }
        }
        return result;
    }

    GUID28 MemberMap::GetUnitGUID( AVX3Types::DesignReference target ) const
    {
        GUID28 result = GUID28::None;

        _DEBUG_ASSERT_( _pmemberMapReferences != nullptr );
        if ( _pmemberMapReferences != nullptr )
        {
            const MemberMapData* pmap = reinterpret_cast<const MemberMapData*>(_memberMapData);
            for ( uint_fast8_t i = 0; i < pmap->MemberCount; i++ )
            {
                if ( _pmemberMapReferences[i] == target )
                {
                    result = Convert::ToUnitGUID( pmap->MemberGUIDs[i] );
                    break;
                }
            }
        }
        return result;
    }


    uint32_t MemberMap::GetNodeGUID( uint_fast8_t index ) const
    {
        _DEBUG_ASSERT_( index < Count() );
        uint32_t result = Convert::ToNodeGUID( GUID28::Invalid, NodeNumber::Invalid );
        if ( index < Count() )
        {
            const MemberMapData* pmap = reinterpret_cast<const MemberMapData*>(_memberMapData);

            memcpy( &result, &pmap->MemberGUIDs[index], sizeof( pmap->MemberGUIDs[0] ) );
        }
        return result;
    }


    bool MemberMap::IsValid() const
    {
        return IsValid( _dataLength, _memberMapData );
    }

    bool MemberMap::IsValid( uint32_t length, const uint8_t* pmemberMap )
    {
        const MemberMapData* pmap = reinterpret_cast<const MemberMapData*>(pmemberMap);
        uint32_t expectedLength = offsetof( MemberMapData, MemberGUIDs ) +
                                    (sizeof( pmap->MemberGUIDs[0] ) * pmap->MemberCount) + (sizeof( pmap->MemberReferences[0] ) * pmap->MemberCount);
        // Validate CRC
        CRC32STM crc( pmemberMap, length, sizeof( pmap->CRC32 ) );

        if ( (length != expectedLength) || (crc.Hash() != pmap->CRC32) )
        {
            Trace::WriteLine( "Invalid Member Map size or CRC - size for %u Members is %u, expected %u",
                              pmap->MemberCount, length, expectedLength );
            return false;
        }
        return true;
    }

}
}
}
}
// HamJet::Repositories::System::AVX3Node
