/// Base class for managing Adjustments Ownership for the other classes in this Node.
///
///

// Includes
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "AdjustmentsOwner.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::DataAccess;
using namespace HamJet::Comms::Network;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{

// Local Data
// Actual data is defined in the concrete Adjustments Owner implementation
AdjustmentsOwner::DataVector AdjustmentsOwner::_data;


// Class Implementation

void AdjustmentsOwner::Init( const AdjustmentsOwner::DataVector& data )
{
    _data = data;
    Adjustments::Init();
}


ErrorNo AdjustmentsOwner::Load()
{
    _TRACE_ASSERT_( _data.Count() > 0 );

    _status = ErrorStarted;

    bool allFileExists = true;
    for ( auto& iterator : _data )
    {
        auto& record = iterator.Item().Record;
        uint_fast8_t expectedItemCount = record.ItemCount;

        if ( ReadFile( &record ) )
        {
            if ( expectedItemCount != record.ItemCount )
            {
                // There were OLD Items in the NV (probably from a newer code version - which are now lost)
                // OR we have new Items in the Adjustments (which will be at their default).
                // Either way, correct ItemCount, CRC, and save file to NV...
                Trace::WriteLine( "%s: UNEXPECTED ITEM COUNT!!! Corrected %d to %u...", __FUNCTION__, record.RecordID, expectedItemCount );
                record.ItemCount = expectedItemCount;
                UpdateCRC( record );
                SaveFile( &record );
                // Everything SHOULD now be hunky-dory...
                // We will start looking for a Peer/Backup-Leader in case they are newer than us...
            }
            else if ( record.RecordCRC != DetermineCRC( record ) )
            {
                // CRC is bad - this should actually never happen
                // BUT just in case it does - invalidate the Generation
                // The inheriting subclass must detect the error and restore it to it's default values
                Trace::WriteLine( "%s: BAD CRC!!! Restore %d to defaults...", __FUNCTION__, record.RecordID );
                record.Generation = AdjustmentsRecordHeader::DefaultGeneration;
                _status = ErrorInvalid;
            }
            else
            {
                // Everything is awesome! Nothing more to do
                // We will start looking for a Peer/Backup-Leader in case they are newer than us...
            }
        }
        else
        {
            // We don't have a file - everything is at default - including the Generation and Checksum
            UpdateCRC( record );
            allFileExists = false;
        }
    }

    if ( !allFileExists )
    {
        // Start looking for a Peer/Backup-Leader to sync with...
        _status = ErrorDefaulted;
    }

    // Next step is to start looking for our Peer to sync with...
    for ( auto& iterator : _data )
    {
        iterator.Item().SendCount = _SendOnInitCount;
        iterator.Item().Initialised = false;
    }

    return _status;
}


void AdjustmentsOwner::Tick()
{
    _TRACE_ASSERT_( _data.Count() > 0 );

    if ( !OperatingConditionManager::IsOperational() )
    {
        // Don't do nuffink if we're not Operational
        return;
    }

    for ( auto& iterator : _data )
    {
        auto& initialised = iterator.Item().Initialised;
        auto& record = iterator.Item().Record;
        auto& recordPage = iterator.Item().RecordPage;
        auto& recordPageNumber = iterator.Item().RecordPageNumber;
        auto& changedItem = iterator.Item().ChangedItem;
        auto& sendCount = iterator.Item().SendCount;
        auto& sender = iterator.Item().AdjustmentSender;

        if ( !initialised )
        {
            // We are Operational, but still looking for a Peer or Backup-Leader to sync with...
            // Send out our Status probe...
            if ( sendCount == 0 )
            {
                // Finished looking for Peer/Backup-Leader - we are good to go! Synchronisation is resolved!
                Trace::WriteLineIf( _Trace, "%s: Sync Complete! Status = ErrorNo::ErrorOK ID = %u", __FUNCTION__, record.RecordID );
                if ( record.Generation == AdjustmentsRecordHeader::DefaultGeneration )
                {
                    // Make it so...
                    SaveAsGeneration( record, NextGeneration( record.Generation ) );
                }

                initialised = true;
                sendCount = 0;
                // Make sure the RecordPage message gets updated
                recordPage.Generation = AdjustmentsRecordHeader::DefaultGeneration;
            }
            else
            {
                AVX3Protocol::AdjustmentsRecordStatus message( record.RecordID, record.Generation );

                if ( sender.Send( &message, sendCount == _SendOnInitCount ) )
                {
                    Trace::WriteLineIf( _Trace, "%s: Searching for Sync...", __FUNCTION__ );
                    sendCount--;
                }
            }
        }

        // Check if we have resolved synchronisation on all adjustments we own
        // before flicking the switch.
        if ( ( _status != ErrorNo::ErrorNotInitialised ) && ( _status != ErrorNo::ErrorOK ) )
        {
            if ( _data.Find( [] ( const AdjustmentsOwnerData& data ) { return !data.Initialised; } ) == nullptr )
            {
                // All good!
                _status = ErrorNo::ErrorOK;
            }
        }

        // NOTE that only the Master can send messages
        if ( (_status == ErrorNo::ErrorOK) && IsMasterForRecord( record.RecordID ) )
        {
            // We are the Adjustments Master!!!
            if ( sendCount != 0 )
            {
                // Something changed recently - re-send to notify as many users as possible
                AdjustmentItem* pitem = Hermit<AdjustmentsOwner>::Instance().Adjustments::FindItem( changedItem );
                if ( pitem != nullptr )
                {
                    AVX3Protocol::AdjustmentItem message( record.RecordID, record.Generation,
                                                          IncDec::None, changedItem, pitem->Value );

                    if ( sender.Send( &message, true ) )
                    {
                        sendCount--;
                    }
                }
                else
                {
                    changedItem = AdjustmentItemID::None;
                    sendCount = 0;
                }
            }
            else
            {
                // Changes have been notified - look to see if we need to update our buffer of the
                // Record Page, and if we've just finished notifying, start re-sending Record Pages
                // straight away
                bool pageNeedsUpdate = recordPage.Generation != record.Generation;
                if ( pageNeedsUpdate )
                {
                    UpdatePageToSend();
                }
                // Send the Adjustment Record Page, and advance to the next page if it has gone out
                if ( sender.Send( &recordPage, pageNeedsUpdate ) )
                {
                    if ( (++recordPageNumber * AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity) >= record.ItemCount )
                    {
                        recordPageNumber = 0;
                    }
                    UpdatePageToSend();
                }
            }
        }
    }
}


/// Handle a request for an AdjustmentItem from another node.
/// Expected from:
///  - AdjustmentsCaches to update themselves at first-ever start-up, and if they detect they
///     have fallen out-of-sync with us.
///  - AdjustmentBackup 'Adjusters' to change a value
bool AdjustmentsOwner::HandleAdjustmentItemRequest( const AVX3Protocol::AdjustmentItemParameterPairs& fields,
                                                    NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                    NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    _TRACE_ASSERT_( _data.Count() > 0 );

    bool sendAck = true;

    if ( fields.RecordID.IsRelevant() &&
         fields.ItemID.IsRelevant() )
    {
        AdjustmentsRecordID recordID = fields.RecordID.GetValue();
        AdjustmentItem* pitem = Hermit<AdjustmentsOwner>::Instance().FindItem( recordID, fields.ItemID.GetValue() );
        if ( pitem != nullptr )
        {
            auto* pdata = _data.Find( RecordIDMatch, recordID );
            // NOTE that only the Master can change values...
            if ( fields.Change.IsRelevant() &&
                 Hermit<AdjustmentsOwner>::Instance().IncDecItem( fields.RecordID.GetValue(),
                                                                  fields.ItemID.GetValue(),
                                                                  fields.Change.GetValue() ) )
            {
                // We've sent the Response - DON'T send the Ack
                sendAck = false;
            }
            else if ( pdata != nullptr )
            {
                AVX3Protocol::AdjustmentItem response( recordID,
                                                       pdata->Record.Generation,
                                                       IncDec::None,
                                                       fields.ItemID.GetValue(),
                                                       pitem->Value );

                // Send out the value requested to just the Requestor
                NetworkService::Send( &response, sourceNetwork, sourceAddress );

                // We've sent the Response - DON'T send the Ack
                sendAck = false;
            }
            else
            {
                // What!? We found the Adjustment Item but not the Record which contains it?
                _DEBUG_ASSERT_INFO_( false, "Broken adjustments record!" );
            }
        }
        else
        {
            // Must be an invalid Item ID
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
    }
    else
    {
        // Leave the ack as whatever the default was - other handlers may want to set
        // something specific...
    }
    return sendAck;
}

/// Handle a notification of a new value for an AdjustmentItem.
/// Expected from:
///  - AdjustmentsOwner 'Masters' when they change a value.
void AdjustmentsOwner::HandleAdjustmentItem( const AVX3Protocol::AdjustmentItem& message,
                                             NetworkPortReference sourceNetwork,
                                             ISO11783Protocol::Address sourceAddress )
{
    _TRACE_ASSERT_( _data.Count() > 0 );
    // Check that:
    //  - This is for OUR Record
    //  - We are Operational BUT NOT a Master for this record
    //  - We trust the Sender
    auto* pdata = _data.Find( RecordIDMatch, message.RecordID );
    if ( ( pdata != nullptr ) &&
         OperatingConditionManager::IsOperational() && !IsMasterForRecord( pdata->Record.RecordID ) &&
         NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
    {
        auto& record = pdata->Record;
        bool updateRequired = record.Generation != message.Generation;

        if ( Hermit<AdjustmentsOwner>::Instance().SyncItem( message.RecordID, message.ItemID, message.Value ) )
        {
            // Notify any local code that uses this Item...
            AdjustmentItemUpdated( message.RecordID, message.ItemID, message.Value );
            updateRequired = true;
            Trace::WriteLineIf( _Trace, "%s: %d:%d = %u (Gen=%u)", __FUNCTION__, message.RecordID,
                                message.ItemID, message.Value, message.Generation );
        }
        if ( updateRequired )
        {
            if ( message.Generation == NextGeneration( record.Generation ) )
            {
                // Update our Generation - Make it so...
                SaveAsGeneration( record, message.Generation );
            }
            else
            {
                // We're way out-of-sync - trigger a full update
                // Deliberately go to a different-but-slightly-older Generation - Engage!
                // This ensures that we are invalidating THIS copy, and it won't get
                // mistakenly used if we reset right now...
                SaveAsGeneration( record, PreviousGeneration( message.Generation ) );

                ISO11783Protocol::Request request( AVX3Protocol::PGNAdjustmentsRecord );
                NetworkService::Send( &request, sourceNetwork, sourceAddress );

            }
        }
    }
}

/// Handle a regular periodic AdjustmentsRecordPage.
/// Expected from:
///  - AdjustmentsOwner 'Masters' when things are stable.
void AdjustmentsOwner::HandleAdjustmentsRecordPage( const AVX3Protocol::AdjustmentsRecordPage& message,
                                                    NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    _TRACE_ASSERT_( _data.Count() > 0 );
    // Check that:
    //  - This is for OUR Record
    //  - We are Operational BUT NOT a Master for this record
    //  - We trust the Sender
    auto* pdata = _data.Find( RecordIDMatch, message.RecordID );
    if ( ( pdata != nullptr ) &&
         OperatingConditionManager::IsOperational() &&
         !IsMasterForRecord( pdata->Record.RecordID ) &&
         NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
    {
        auto& record = pdata->Record;
        bool updateRequired = record.Generation != message.Generation;

        for ( uint_fast8_t i = 0; i < AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity; i++ )
        {
            if ( Hermit<AdjustmentsOwner>::Instance().SyncItem( message.RecordID, message.ItemIDs[i], message.Values[i] ) )
            {
                // Notify any local code that uses this Item...
                AdjustmentItemUpdated( message.RecordID, message.ItemIDs[i], message.Values[i] );
                updateRequired = true;
            }
        }
        if ( updateRequired )
        {
            // Update our Record, update the CRC, and save the file
            SaveAsGeneration( record, message.Generation );
        }
        // PENDING:(WLF:) Should we still use the RecordCRC here to detect if we're way out
        // of sync and need a full update???? Code as below...
        // if ( RecordCRC doesn't match )
        // {
        //     ISO11783Protocol::Request request( AVX3Protocol::PGNAdjustmentsRecord );
        //     NetworkService::Send( &request, sourceNetwork, sourceAddress );
        // }
    }
}

/// Handle a AdjustmentsRecordStatus.
/// Expected from:
///  - AdjustmentsOwner Peer when it is seeking a Peer
///  - AdjustmentsOwner Peer if it has determined it has the definitive Record AND it matches
///     our own Status
void AdjustmentsOwner::HandleAdjustmentsRecordStatus( const AVX3Protocol::AdjustmentsRecordStatus& message,
        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    _TRACE_ASSERT_( _data.Count() > 0 );
    // Check that:
    //  - This is for OUR Record
    //  - We trust the Sender
    auto* pdata = _data.Find( RecordIDMatch, message.RecordID );
    if ( ( pdata != nullptr ) &&
        NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
    {
        auto& record = pdata->Record;
        // This is from our Peer AdjustmentsOwner as it is starting up
        if ( ( IsMasterForRecord( record.RecordID ) && ( _status == ErrorNo::ErrorOK ) ) ||
             ( GenYIsNewerThanGenX( record.Generation, message.Generation ) ) )
        {
            Trace::WriteLineIf( _Trace, "%s: Sending Record to %u:%d 'cos %s", __FUNCTION__,
                                sourceNetwork, sourceAddress,
                                ( IsMasterForRecord( record.RecordID ) && ( _status == ErrorNo::ErrorOK ) )
                                  ? "I'm Master"
                                  : "I'm Newer" );

            // EITHER our record is OK to use and we are the Master,
            // OR our Peer has an older Generation than us.
            AdjustmentItem* pitems = FindFirstItem( record );
            if ( pitems != nullptr )
            {
                HamJet::RTE::Collections::Blob blob;
                blob.Set( (uint8_t*)pitems, record.ItemCount * sizeof( AdjustmentItem ) );
                AVX3Protocol::AdjustmentsRecord response( record.RecordID,
                                                         record.Generation,
                                                         record.ItemCount,
                                                         // We've checked this already. See conditions above.
                                                         true,
                                                         &blob );

                // Directly address the response - will use Destination-Addressable Fast Packet
                NetworkService::Send( &response, sourceNetwork, sourceAddress );
            }
        }
    }
}

/// Handle an AdjustmentsRecord.
/// Expected from:
///  - AdjustmentsOwners when they have detected they have a newer version than us, or the definitive one
///  - AdjustmentsOwners when we have requested it from them
///  - AdjustmentsBackups when they have detected they have a newer version than us
void AdjustmentsOwner::HandleAdjustmentsRecord( const AVX3Protocol::AdjustmentsRecord& message,
        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    _TRACE_ASSERT_( _data.Count() > 0 );
    // Check that:
    //  - This is for OUR Record
    //  (No need to check Trust as either we have requested this Record from the other Master,
    //  OR the Sender has checked that they Trust Us - which is good enuff...)
    auto* precordData = _data.Find( RecordIDMatch, message.RecordID );
    if ( precordData != nullptr )
    {
        auto& record = precordData->Record;

        if ( message.IsMaster ||
            ( GenYIsNewerThanGenX( message.Generation, record.Generation ) && ( _status != ErrorNo::ErrorOK ) ) )
        {
            // Either This is from the Master - or it's a newer Generation than us
            Trace::WriteLineIf( _Trace, "%s: Updating from %u:%d (%s)...", __FUNCTION__,
                                sourceNetwork, sourceAddress, message.IsMaster ? "from Master" : "is Newer" );

            bool updateRequired = ( record.Generation != message.Generation);

            const uint8_t* pitemData = message.Items.Data();
            for ( uint_fast8_t i = 0; i < record.ItemCount; i++, pitemData += sizeof( AdjustmentItem ) )
            {
                if ( Hermit<AdjustmentsOwner>::Instance().SyncItem( message.RecordID, static_cast<AdjustmentItemID>(pitemData[0]), pitemData[1] ) )
                {
                    // Notify any local code that uses this Item...
                    AdjustmentItemUpdated( message.RecordID, static_cast<AdjustmentItemID>(pitemData[0]), pitemData[1] );
                    updateRequired = true;
                }
            }
            if ( updateRequired )
            {
                SaveAsGeneration( record, message.Generation );
            }

            if ( message.IsMaster )
            {
                // We can now exit the synchronisation phase...
                _status = ErrorNo::ErrorOK;
                precordData->SendCount = 0;
            }
            else if ( _status != ErrorNo::ErrorOK )
            {
                // Extend the synchronisation phase by 1...
                precordData->SendCount++;
            }
            else
            {
            }
        }
    }
}

/// Handle a request for an AdjustmentsRecord.
/// Expected from:
///  - AdjustmentsOwners when they have detected need to match to us - Peer sees us as Master
///  - AdjustmentBackups if they detect they have fallen out-of-sync with us - Backup sees us as Master
bool AdjustmentsOwner::HandleAdjustmentsRecordRequest( NetworkPortReference sourceNetwork,
                                                       ISO11783Protocol::Address sourceAddress,
                                                       ISO11783Protocol::AcknowledgementMessage& ack )
{
    _TRACE_ASSERT_( _data.Count() > 0 );

    // Set up the Acknowledgement to be a NACK in case the 'send' fails:
    ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;

    Trace::WriteLineIf( _Trace, "%s: Sending Record to %u:%d 'cos they asked for it...", __FUNCTION__, sourceNetwork, sourceAddress );

    static_assert( AdjustmentsOwner::AdjustmentsOwnerDataCapacity == 2,
                   "The for-loop below is probably OK for sending out 2 records. \
                    To support more than that, we might need complex request." );

    uint32_t sent = 0;
    for ( auto& iterator : _data )
    {
        auto& record = iterator.Item().Record;
        // Encode into a response message
        AdjustmentItem* pitems = FindFirstItem( record );
        if ( pitems != nullptr )
        {
            HamJet::RTE::Collections::Blob blob;
            blob.Set( (uint8_t*)pitems, record.ItemCount * sizeof( AdjustmentItem ) );
            AVX3Protocol::AdjustmentsRecord message( record.RecordID,
                                                     record.Generation,
                                                     record.ItemCount,
                                                     // Declare we are the Master only when we are
                                                     // stable and not fighting for Master with Peer.
                                                     IsMasterForRecord( record.RecordID ) && ( _status == ErrorNo::ErrorOK ),
                                                     &blob );

            // Directly address the response - will use Destination-Addressable Fast Packet
            if ( NetworkService::Send( &message, sourceNetwork, sourceAddress ) )
            {
                sent++;
            }
        }
    }

    // Sent all ? don't need N/ACK : send NACK
    return ( sent >= _data.Count() ) ? false : true;
}


void AdjustmentsOwner::UpdatePageToSend()
{
    _TRACE_ASSERT_( _data.Count() > 0 );

    for ( auto& iterator : _data )
    {
        auto& record = iterator.Item().Record;
        auto& recordPageNumber = iterator.Item().RecordPageNumber;
        auto& recordPage = iterator.Item().RecordPage;

        AdjustmentItemID itemIDs[AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity] = { AdjustmentItemID::None };
        uint8_t values[AVX3Protocol::AdjustmentsRecordPage::ValuesCapacity] = { 0 };
        AdjustmentItem* pitemToSend = FindFirstItem( record );
        if ( pitemToSend != nullptr )
        {
            pitemToSend += ( recordPageNumber * AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity );
            for ( uint_fast8_t i = 0; i < AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity; i++, pitemToSend++ )
            {
                if ( ( ( recordPageNumber * AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity ) + i ) >= record.ItemCount )
                {
                    break;
                }
                itemIDs[i] = pitemToSend->ItemID;
                values[i] = pitemToSend->Value;
            }
            recordPage.RecordID = record.RecordID;
            recordPage.Generation = record.Generation;
            for ( uint_fast8_t i = 0; i < AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity; i++ )
            {
                recordPage.ItemIDs[i] = itemIDs[i];
                recordPage.Values[i] = values[i];
            }
        }
    }
}


void AdjustmentsOwner::ItemChanged( IncDec change, AdjustmentsRecordID recordID, AdjustmentItemID itemID, uint8_t newValue )
{
    _TRACE_ASSERT_( _data.Count() > 0 );

    auto* pdata = _data.Find( RecordIDMatch, recordID );
    if ( pdata != nullptr )
    {
        auto& record = pdata->Record;
        auto& changedItem = pdata->ChangedItem;
        auto& sendCount = pdata->SendCount;
        auto& sender = pdata->AdjustmentSender;

        SaveAsGeneration( record, NextGeneration( record.Generation ) );

        changedItem = itemID;
        sendCount = _SendOnChangeCount;

        AVX3Protocol::AdjustmentItem message( record.RecordID, record.Generation,
                                              change, itemID, newValue );

        // A change has happened - Tell the world!!!
        sender.SendImmediately( &message );
        // Notify any local code that uses this Item...
        AdjustmentItemUpdated( record.RecordID, itemID, newValue );
    }
}

void AdjustmentsOwner::SaveAsGeneration( AdjustmentsRecordHeader& record, uint16_t generation )
{
    record.Generation = generation;
    Trace::WriteLine( "%s: Gen => %u", __FUNCTION__, record.Generation);
    UpdateCRC( record );
    SaveFile( &record );
}


AdjustmentItem* AdjustmentsOwner::FindItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID ) const
{
    _TRACE_ASSERT_( _data.Count() > 0 );

    auto* pdata = _data.Find( RecordIDMatch, recordID );
    if ( ( pdata == nullptr ) || ( itemID == AdjustmentItemID::None ) )
    {
        return nullptr;
    }

    AdjustmentItem* presult = nullptr;

    auto& record = pdata->Record;
    AdjustmentItem* pitem = FindFirstItem( record );
    if ( pitem != nullptr )
    {
        for ( uint_fast8_t i = 0; (i < record.ItemCount) && (presult == nullptr); i++, pitem++ )
        {
            if ( pitem->ItemID == itemID )
            {
                presult = pitem;
            }
        }
    }
    return presult;
}


bool AdjustmentsOwner::DoIncDec( IncDec change, AdjustmentItem& item, ISteppable<uint8_t>& steppable )
{
    if ( change == IncDec::Increment )
    {
        steppable.Increment();
    }
    else if ( change == IncDec::Decrement )
    {
        steppable.Decrement();
    }
    else
    {
    }
    bool changed = (item.Value != steppable.Value());
    item.Value = steppable.Value();

    return changed;
}

bool AdjustmentsOwner::DoIncDec( IncDec change, AdjustmentItem& item, ISteppable<int8_t>& steppable )
{
    if ( change == IncDec::Increment )
    {
        steppable.Increment();
    }
    else if ( change == IncDec::Decrement )
    {
        steppable.Decrement();
    }
    else
    {
    }
    bool changed = (item.Value != steppable.Value());
    item.Value = steppable.Value();

    return changed;
}

}
// namespace AVX3
