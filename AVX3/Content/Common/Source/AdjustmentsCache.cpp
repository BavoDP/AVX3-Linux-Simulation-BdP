/// Base class for managing Adjustments Caching for the other classes in this Node.
///
/// @file   AdjustmentsCache.cpp
/// @date   20/08/2018
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"

#include "AdjustmentsCache.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::DataAccess;
using namespace HamJet::Comms::Network;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{

// Local Data
// Actual Cache Data is defined in the concrete Adjustments Cache implementation
CachedAdjustmentsDataHeader* AdjustmentsCache::_pcacheData;


// Class Implementation

void AdjustmentsCache::Init( CachedAdjustmentsDataHeader& cacheData )
{
    _pcacheData = &cacheData;
    Adjustments::Init();
}

ErrorNo AdjustmentsCache::Load()
{
    _TRACE_ASSERT_( _pcacheData != nullptr );

    _status = ErrorOK;

    uint_fast8_t expectedItemCount = _pcacheData->ItemCount;

    if ( ReadFile( _pcacheData ) )
    {
        if ( expectedItemCount != _pcacheData->ItemCount )
        {
            // There were OLD Items in the NV (which are now lost)
            // OR we have new Items in the Cache Data (which will be at their default).
            // Either way, update ItemCount, CRC, and save file to NV...
            _pcacheData->ItemCount = expectedItemCount;
            UpdateCRC( *_pcacheData );
            SaveFile( _pcacheData );
        }
        else if ( _pcacheData->CacheCRC != DetermineCRC( *_pcacheData ) )
        {
            // CRC is bad - this should actually never happen
            // BUT just in case it does - the inheriting subclass must detect the error and restore it to it's default values
            Trace::WriteLine( "%s: BAD CRC!!! Restore Cache to defaults...", __FUNCTION__ );
            _status = ErrorInvalid;
        }
        else
        {
            // Everything is awesome! Nothing more to do...
        }
    }
    else
    {
        // We don't have a file - everything is at default - including the Generation and Checksum
        UpdateCRC( *_pcacheData );
        SaveFile( _pcacheData );

        // Abort and start re-reading ALL Cache Data Items
        _status = ErrorDefaulted;
    }
    return _status;
}


/// Handle a notification of a new value for an AdjustmentItem.
/// Expected from AdjustmentsOwner 'Masters' when they change a value.
void AdjustmentsCache::HandleAdjustmentItem( const AVX3Protocol::AdjustmentItem& message,
        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    _TRACE_ASSERT_( _pcacheData != nullptr );
    // Check that:
    //  - We trust the Sender
    if ( !NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
    {
        return;
    }

    bool saveRequired = false;
    CachedAdjustmentItem* pitem = FindFirstItem( *_pcacheData );
    if ( pitem != nullptr )
    {
        for ( uint_fast8_t i = 0; i < _pcacheData->ItemCount; i++, pitem++ )
        {
            if ( pitem->RecordID == message.RecordID )
            {
                if ( pitem->Item.ItemID == message.ItemID )
                {
                    // This is one of our Cached Items
                    saveRequired = saveRequired || (pitem->Generation != message.Generation);
                    pitem->Generation = message.Generation;
                    if ( Hermit<AdjustmentsCache>::Instance().SyncItem( message.RecordID, message.ItemID, message.Value ) )
                    {
                        // Notify any local code that uses this Item...
                        AdjustmentItemUpdated( message.RecordID, message.ItemID, message.Value );
                        Trace::WriteLineIf( _Trace, "%s: %d:%d = %u (Gen=%u)", __FUNCTION__, message.RecordID, message.ItemID, message.Value, message.Generation );
                        saveRequired = true;
                    }
                }
                else if ( (pitem->Generation != AdjustmentsRecordHeader::DefaultGeneration)
                        && (message.Generation == NextGeneration( pitem->Generation )) )
                {
                    // This is The NEXT Generation - so something other than our Cached Item
                    // got updated - refresh the Generation ONLY! Make it so...
                    pitem->Generation = message.Generation;
                    saveRequired = true;
                }
                else
                {
                    //WLF:-TODO:===> Need to re-read the Cached Item from the Owner!!!
                    // Use 'sourceNetwork':'sourceAddress'
                }
            }
        }
    }
    if ( saveRequired )
    {
        UpdateCRC( *_pcacheData );
        SaveFile( _pcacheData );
    }
}

/// Handle a regular periodic AdjustmentsRecordPage.
/// Expected from AdjustmentsOwner 'Masters' when things are stable.
void AdjustmentsCache::HandleAdjustmentsRecordPage( const AVX3Protocol::AdjustmentsRecordPage& message,
        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    _TRACE_ASSERT_( _pcacheData != nullptr );
    // Check that:
    //  - We trust the Sender
    if ( !NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
    {
        return;
    }

    bool saveRequired = false;
    for ( uint_fast8_t i = 0; i < AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity; i++ )
    {
        CachedAdjustmentItem* pitem = FindFirstItem( *_pcacheData );
        if ( pitem != nullptr )
        {
            for ( uint_fast8_t j = 0; j < _pcacheData->ItemCount; j++, pitem++ )
            {
                if ( pitem->RecordID == message.RecordID )
                {
                    if ( pitem->Item.ItemID == message.ItemIDs[i] )
                    {
                        // This is one of our Cached Items
                        saveRequired = saveRequired || (pitem->Generation != message.Generation);
                        pitem->Generation = message.Generation;
                        if ( Hermit<AdjustmentsCache>::Instance().SyncItem( message.RecordID, message.ItemIDs[i], message.Values[i] ) )
                        {
                            // Notify any local code that uses this Item...
                            AdjustmentItemUpdated( message.RecordID, message.ItemIDs[i], message.Values[i] );
                            saveRequired = true;
                        }
                    }
                    else if ( message.Generation == pitem->Generation )
                    {
                        // All up to date! Nothing to do here...
                    }
                    else
                    {
                        //WLF:-TODO:===> Need to re-read the Cached Item from the Owner!!!
                        // Use 'sourceNetwork':'sourceAddress'
                    }
                }
            }
        }
    }
    if ( saveRequired )
    {
        UpdateCRC( *_pcacheData );
        SaveFile( _pcacheData );
    }
}


AdjustmentItem* AdjustmentsCache::FindItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID ) const
{
    AdjustmentItem* presult = nullptr;
    CachedAdjustmentItem* pitem = FindFirstItem( *_pcacheData );
    if ( pitem != nullptr )
    {
        for ( uint_fast8_t i = 0; (i < _pcacheData->ItemCount) && (presult == nullptr); i++, pitem++ )
        {
            if ( (pitem->Item.ItemID == itemID) &&
                    ( (recordID == pitem->RecordID) || (recordID == AdjustmentsRecordID::None) ) )
            {
                presult = &pitem->Item;
            }
        }
    }
    return presult;
}


} // namespace AVX3
