/// Base class for managing Adjustments Backup for the other classes in this Node.
///

// Includes
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "AdjustmentsBackup.h"

#include "HamRTime/Collections/Blob.h"
#include "HamRTime/Macros.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::DataAccess;
using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;


namespace AVX3
{

// Local Data
AdjustmentsRecordHeader* const* AdjustmentsBackup::_pprecords;
uint8_t AdjustmentsBackup::_nrecords;

NMEA2000::Requestor AdjustmentsBackup::_requestor;
AVX3Protocol::AdjustmentItemParameterPairs AdjustmentsBackup::_fields;

AdjustmentsBackup::RecordOwnerData* AdjustmentsBackup::_precordOwnerData;


// Class Implementation

void AdjustmentsBackup::Init( AdjustmentsRecordHeader* const* pprecords, uint_fast8_t nrecords )
{
    _TRACE_ASSERT_( (pprecords != nullptr) && (nrecords > 0) );
    _pprecords = pprecords;
    _nrecords = nrecords;

    // Create an array of RecordOwnerData for tracking who the current Owner 'Master' is
    _precordOwnerData = new RecordOwnerData[nrecords];
    _TRACE_ASSERT_( _precordOwnerData != nullptr );
    for ( uint_fast8_t i = 0; i < _nrecords; i++ )
    {
        if ( _pprecords[i] != nullptr )
        {
            _precordOwnerData[i].RecordID = _pprecords[i]->RecordID;
        }
        else
        {
            _precordOwnerData[i].RecordID = AdjustmentsRecordID::None;
        }
        _precordOwnerData[i].CountOut = 0;
        _precordOwnerData[i].Reset();
    }

    Adjustments::Init();
}


ErrorNo AdjustmentsBackup::Load()
{
    _TRACE_ASSERT_( _pprecords != nullptr );

    _status = ErrorOK;

    for ( uint_fast8_t i = 0; i < _nrecords; i++ )
    {
        if ( _pprecords[i] == nullptr )
        {
            continue;
        }
        AdjustmentsRecordHeader* precord = _pprecords[i];
        uint_fast8_t expectedItemCount = precord->ItemCount;

        if ( ReadFile( precord ) )
        {
            if ( expectedItemCount != precord->ItemCount )
            {
                // There were OLD Items in the NV (which are now lost)
                // OR we have new Items in the Adjustments (which will be at their default).
                // Either way, update ItemCount, CRC, and save file to NV...
                precord->ItemCount = expectedItemCount;
                UpdateCRC( *precord );
                SaveFile( precord );
            }
            else if ( precord->RecordCRC != DetermineCRC( *precord ) )
            {
                // CRC is bad - this should actually never happen
                // BUT just in case it does - invalidate the Generation
                // The inheriting subclass must detect the error and restore it to it's default values
                Trace::WriteLine("%s: BAD CRC!!! Restore %d to defaults...", __FUNCTION__, precord->RecordID);
                precord->Generation = AdjustmentsRecordHeader::DefaultGeneration;
                _status = ErrorInvalid;
            }
            else
            {
                // Everything is awesome! Nothing more to do
            }
        }
        else
        {
            // We don't have a file - everything is at default - including the Generation and Checksum
            UpdateCRC( *precord );
            // Something being invalid takes priority!
            if ( _status != ErrorInvalid )
            {
                _status = ErrorDefaulted;
            }
        }
    }

    // Next step is to start looking for an Owner to sync with...

    return _status;
}


bool AdjustmentsBackup::IncrementItem( AdjustmentItemID itemID, AdjustmentsRecordID recordID )
{
    Trace::WriteLineIf( _Trace, "%s: 0x%02X:%d", __FUNCTION__, recordID, itemID );
    return StartRequestor( itemID, recordID, IncDec::Increment );
}

bool AdjustmentsBackup::DecrementItem( AdjustmentItemID itemID, AdjustmentsRecordID recordID )
{
    Trace::WriteLineIf( _Trace, "%s: 0x%02X:%d", __FUNCTION__, recordID, itemID );
    return StartRequestor( itemID, recordID, IncDec::Decrement );
}

void AdjustmentsBackup::Tick()
{
    // Count-Down our 'latched' Record Owner addressing data
    for ( uint_fast8_t i = 0; i < _nrecords; i++ )
    {
        _precordOwnerData[i].CountDown( 1 );
    }
}


/// Handle a notification of a new value for an AdjustmentItem.
/// Expected from AdjustmentsOwner 'Masters' when they change a value.
void AdjustmentsBackup::HandleAdjustmentItem( const AVX3Protocol::AdjustmentItem& message,
        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    // Check that:
    //  - This is for one of our Records
    //  - We are Operational
    //  - We trust the Sender
    uint_fast8_t index;
    AdjustmentsRecordHeader* precord = FindRecord( message.RecordID, &index );
    if ( (precord != nullptr) &&
         OperatingConditionManager::IsOperational() &&
         NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
    {
        // Update our record of the current Owner - this is who we will request a change from...
        // NOTE that we don't change Network unless the existing one expires, but we will change Address immediately.
        // This means if the Owner changes Address we will follow instantly, and we rely on the AdjustmentsOwner to
        // ensure that only one instance is 'Master' at any one time.
        if ( _precordOwnerData[index].Network != sourceNetwork )
        {
            // This is a Node we trust, but on the other Network (or we have No Network yet).
            // Do some extra decrement of the Count-Out so that if we lose one Network only this expires quicker and
            // so we will change over to the good Network quicker. If we don't have a Network yet this has no effect.
            _precordOwnerData[index].CountDown( RecordOwnerData::NetworkSwapTickEquivalent );
        }
        if ( (_precordOwnerData[index].Network == sourceNetwork) || (_precordOwnerData[index].Network == NoNetwork) )
        {
            _precordOwnerData[index].CountOut = RecordOwnerData::CountOutTicks;
            _precordOwnerData[index].Network = sourceNetwork;
            _precordOwnerData[index].Address = sourceAddress;

            // The rest of this block may result in a new Request - so we ONLY go through it if we are going to make that
            // Request on the same Network we just got this on - 'cos we know someone is there to answer...

            // Is this a response to a running Request???
            if ( (_requestor.State() == NMEA2000::GroupFunction::StateType::Running) &&
                 (_fields.RecordID.GetValue() == message.RecordID) &&
                 (_fields.ItemID.GetValue() == message.ItemID) )
            {
                _requestor.Done();
            }

            bool updateRequired = precord->Generation != message.Generation;

            if ( Hermit<AdjustmentsBackup>::Instance().SyncItem( message.RecordID, message.ItemID, message.Value ) )
            {
                // Notify any local code that uses this Item...
                AdjustmentItemUpdated( message.RecordID, message.ItemID, message.Value );
                updateRequired = true;
                Trace::WriteLineIf( _Trace, "%s: %d:%d = %u (Gen=%u)", __FUNCTION__,
                                        message.RecordID, message.ItemID, message.Value, message.Generation );
            }
            if ( updateRequired )
            {
                if ( message.Generation == NextGeneration( precord->Generation ) )
                {
                    // Update our Generation - Make it so...
                    precord->Generation = message.Generation;
                }
                else
                {
                    // We're WAY out-of-sync - trigger a full update
                    // Deliberately go to a different-but-slightly-older Generation - Engage!
                    // This ensures that we are invalidating THIS copy, and it won't get
                    // mistakenly used if we reset right now...
                    precord->Generation = PreviousGeneration( message.Generation );

                    ISO11783Protocol::Request request( AVX3Protocol::PGNAdjustmentsRecord );
                    NetworkService::Send( &request, sourceNetwork, sourceAddress );
                }
                // Update our Record, update the CRC, and save the file
                UpdateCRC( *precord );
                SaveFile( precord );
            }
        }
    }
}

/// Handle a regular periodic AdjustmentsRecordPage.
/// Expected from AdjustmentsOwner 'Masters' when things are stable.
void AdjustmentsBackup::HandleAdjustmentsRecordPage( const AVX3Protocol::AdjustmentsRecordPage& message,
        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    // Check that:
    //  - This is for one of our Records
    //  - We are Operational
    //  - We trust the Sender
    uint_fast8_t index;
    AdjustmentsRecordHeader* precord = FindRecord( message.RecordID, &index );
    if ( (precord != nullptr) &&
         OperatingConditionManager::IsOperational() &&
         NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
    {
        // Update our record of the current Owner - this is who we will request a change from...
        // NOTE that we don't change Network unless the existing one expires, but we will change Address immediately.
        // This means if the Owner changes Address we will follow instantly, and we rely on the AdjustmentsOwner to
        // ensure that only one instance is 'Master' at any one time.
        if ( _precordOwnerData[index].Network != sourceNetwork )
        {
            // This is a Node we trust, but on the other Network (or we have No Network yet).
            // Do some extra decrement of the Count-Out so that if we lose one Network only this expires quicker and
            // so we will change over to the good Network quicker. If we don't have a Network yet this has no effect.
            _precordOwnerData[index].CountDown( RecordOwnerData::NetworkSwapTickEquivalent );
        }
        if ( (_precordOwnerData[index].Network == sourceNetwork) || (_precordOwnerData[index].Network == NoNetwork) )
        {
            _precordOwnerData[index].CountOut = RecordOwnerData::CountOutTicks;
            _precordOwnerData[index].Network = sourceNetwork;
            _precordOwnerData[index].Address = sourceAddress;

            // The rest of this block may result in a new Request - so we ONLY go through it if we are going to make that
            // Request on the same Network we just got this on - 'cos we know someone is there to answer...

            if ( precord->Generation == AdjustmentsRecordHeader::DefaultGeneration )
            {
                // We are defaulted - request the full record...
                ISO11783Protocol::Request request( AVX3Protocol::PGNAdjustmentsRecord );
                NetworkService::Send( &request, sourceNetwork, sourceAddress );
            }
            else
            {
                // PENDING:(WLF:) Is this a good idea? Should we just Request the entire record
                // if we detect we are out-of-sync? Given that Backups are used for the User HMI
                // I tend to think we should keep them fully updated...
                bool updateRequired = precord->Generation != message.Generation;

                for ( uint_fast8_t i = 0; i < AVX3Protocol::AdjustmentsRecordPage::ItemIDsCapacity; i++ )
                {
                    if ( Hermit<AdjustmentsBackup>::Instance().SyncItem( message.RecordID, message.ItemIDs[i], message.Values[i] ) )
                    {
                        // Notify any local code that uses this Item...
                        AdjustmentItemUpdated( message.RecordID, message.ItemIDs[i], message.Values[i] );
                        updateRequired = true;
                    }
                }
                if ( updateRequired )
                {
                    // Update our Record, update the CRC, and save the file
                    precord->Generation = message.Generation;
                    UpdateCRC( *precord );
                    SaveFile( precord );
                }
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
}

/// Handle an AdjustmentsRecord.
/// Expected from:
///  - AdjustmentsOwners when we have requested it from them
void AdjustmentsBackup::HandleAdjustmentsRecord( const AVX3Protocol::AdjustmentsRecord& message,
        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    // Check that:
    //  - This is for one of our Records
    //  (No need to check Trust as either we have requested this Record from the other Master,
    //  OR the Sender has checked that they Trust Us - which is good enuff...)
    AdjustmentsRecordHeader* precord = FindRecord( message.RecordID );
    if ( precord != nullptr )
    {
        if ( message.IsMaster )
        {
            // This is from the Master!
            Trace::WriteLineIf( _Trace, "%s: Updating from %u:%d (from Master)...", __FUNCTION__, sourceNetwork, sourceAddress );

            precord->Generation = message.Generation;

            const uint8_t* pdata = message.Items.Data();
            for ( uint_fast8_t i = 0; i < precord->ItemCount; i++, pdata += sizeof( AdjustmentItem ) )
            {
                if ( Hermit<AdjustmentsBackup>::Instance().SyncItem( message.RecordID, static_cast<AdjustmentItemID>(pdata[0]), pdata[1] ) )
                {
                    // Notify any local code that uses this Item...
                    AdjustmentItemUpdated( message.RecordID, static_cast<AdjustmentItemID>(pdata[0]), pdata[1] );
                }
            }
            UpdateCRC( *precord );
            SaveFile( precord );
        }
    }
}

/// Handle a AdjustmentsRecordStatus.
/// Expected from:
///  - AdjustmentsOwner Peer when it is seeking a Peer
void AdjustmentsBackup::HandleAdjustmentsRecordStatus( const AVX3Protocol::AdjustmentsRecordStatus& message,
        NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress )
{
    // Check that:
    //  - This is for one of our Records
    //  - We trust the Sender
    AdjustmentsRecordHeader* precord = FindRecord( message.RecordID );
    if ( (precord != nullptr) &&
        NodeTracker::IsTrusted( sourceAddress, sourceNetwork ) )
    {
        // This is from an AdjustmentsOwner as it is starting up
        if ( (_status == ErrorOK) &&
             (GenYIsNewerThanGenX( precord->Generation, message.Generation )) )
        {
            Trace::WriteLineIf( _Trace, "%s: Sending Record to %u:%d 'cos I'm Newer", __FUNCTION__, sourceNetwork, sourceAddress );
            // We have a newer Generation than the Owner! Time to behave like a backup...
            AdjustmentItem* pitems = FindFirstItem( *precord );
            if ( pitems != nullptr )
            {
                HamJet::RTE::Collections::Blob blob;
                blob.Set( (uint8_t*)pitems, precord->ItemCount * sizeof( AdjustmentItem ) );
                AVX3Protocol::AdjustmentsRecord response( precord->RecordID,
                precord->Generation,
                precord->ItemCount,
                false,
                &blob );

                // Directly address the response - will use Destination-Addressable Fast Packet
                NetworkService::Send( &response, sourceNetwork, sourceAddress );
            }
        }
    }
}


void AdjustmentsBackup::HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfunction )
{
    if ( pfunction == &_requestor )
    {
        // FAILED! Woe!
        _requestor.Cancel();
    }
}


AdjustmentItem* AdjustmentsBackup::FindItem( AdjustmentsRecordID recordID, AdjustmentItemID itemID ) const
{
    AdjustmentItem* presult = nullptr;
    for ( uint_fast8_t i = 0; (i < _nrecords) && (presult == nullptr); i++ )
    {
        if ( _pprecords[i] == nullptr )
        {
            continue;
        }
        AdjustmentsRecordHeader* precord = _pprecords[i];
        if ( (recordID != AdjustmentsRecordID::None) && (recordID != precord->RecordID) )
        {
            continue;
        }
        AdjustmentItem* pitem = FindFirstItem( *precord );
        if ( pitem != nullptr )
        {
            for ( uint_fast8_t j = 0; (j < precord->ItemCount) && (presult == nullptr); j++, pitem++ )
            {
                if ( pitem->ItemID == itemID )
                {
                    presult = pitem;
                }
            }
        }
    }
    return presult;
}


AdjustmentsRecordHeader* AdjustmentsBackup::FindRecord( AdjustmentsRecordID recordID, uint_fast8_t* pindex /*=nullptr*/ )
{
    AdjustmentsRecordHeader* presult = nullptr;
    for ( uint_fast8_t i = 0; (i < _nrecords) && (presult == nullptr); i++ )
    {
        if ( (_pprecords[i] != nullptr) && (recordID == _pprecords[i]->RecordID) )
        {
            presult = _pprecords[i];
            if ( pindex != nullptr )
            {
                *pindex = i;
            }
        }
    }
    return presult;
}

bool AdjustmentsBackup::StartRequestor( AdjustmentItemID itemID, AdjustmentsRecordID recordID, IncDec requestedChange )
{
    uint_fast8_t index;
    AdjustmentsRecordHeader* precord = FindRecord( recordID, &index );
    if ( (precord != nullptr) &&
         (_requestor.State() != NMEA2000::GroupFunction::StateType::Running) &&
         (_precordOwnerData[index].CountOut != 0) &&
         (_precordOwnerData[index].Network != NoNetwork) )
    {
        _fields.Clear();
        _fields.RecordID.SetValue( recordID );
        _fields.ItemID.SetValue( itemID );
        _fields.Change.SetValue( requestedChange );
        auto* pport = NetworkService::Port( _precordOwnerData[index].Network );

        Trace::WriteLineIf( _Trace, "%s: %u:%d", __FUNCTION__, _precordOwnerData[index].Network, _precordOwnerData[index].Address );
        _requestor.Start( AVX3Protocol::PGNAdjustmentItem, *pport, _precordOwnerData[index].Network, _precordOwnerData[index].Address, &_fields );
        return true;
    }
    return false;
}

}
// namespace AVX3
