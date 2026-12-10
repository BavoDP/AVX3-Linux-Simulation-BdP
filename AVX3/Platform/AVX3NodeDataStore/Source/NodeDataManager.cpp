/// Manager class providing the main point of access to the node data store.
/// Used to advertises the current binding key and to initiate node data retrieval when the system key changes.
///

// Includes
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "AVX3NodeDataStore/NodeDataStorage.h"
#include "NodeDataRetrievalSTM.h"

#include "HJNetworkComms/NetworkService.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Protocols::NMEA2000Protocol;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::DataAccess;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::NMEA2000Types;
using namespace HamJet::Models::SystemModels::AVX3;


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{

    // Local Data

    Function<void> NodeDataManager::_retrievalSucceeded( NodeDataManager::RetrievalSucceeded );
    Function<void> NodeDataManager::_retrievalFailed( NodeDataManager::RetrievalFailed );
    NodeDataManager::GotValidNodeDataCallback NodeDataManager::_retrievedNodeRecord( NodeDataManager::NodeRecordRetrieved );
    NodeDataManager::GotValidNodeDataCallback NodeDataManager::_retrievedMemberMap( NodeDataManager::MemberMapRetrieved );

    IFunctor0<void>* NodeDataManager::_psuccessCallback = nullptr;
    IFunctor0<void>* NodeDataManager::_pfailureCallback = nullptr;
    NodeDataManager::GotNodeRecordICallback* NodeDataManager::_pgotNodeRecordCallback = nullptr;
    NodeDataManager::GotMemberMapICallback* NodeDataManager::_pgotMemberMapCallback = nullptr;

    NodeDataRetrievalSTM NodeDataManager::_retrievalSTM( &NodeDataManager::_retrievalSucceeded, &NodeDataManager::_retrievalFailed,
                                                         &NodeDataManager::_retrievedNodeRecord, &NodeDataManager::_retrievedMemberMap );

    bool NodeDataManager::_writeLock = true;
    bool NodeDataManager::_commitLock = true;
    DesignReference NodeDataManager::_myDesignReference = DesignReference::None;
    Key32 NodeDataManager::_myBindingKey = Key32::None;
    Key32 NodeDataManager::_systemKeyUnderRetrieval = Key32::None;
    uint32_t NodeDataManager::_retrievalStandoffTime = 0;
    ExpiryTimer NodeDataManager::_retrievalStandoffTimer;


    // Local Functions

    void NodeDataManager::Init( FileSystem* pfileSystem, PackageVersion packageVersion,
                                bool isRegistrationNode, uint32_t retrievalStandoffTime )
    {
        _retrievalSTM.Init( isRegistrationNode );
        _retrievalStandoffTime = retrievalStandoffTime;

        NodeDataStorage::Init( pfileSystem, packageVersion, isRegistrationNode );
    }


    Error NodeDataManager::LoadNodeRecord( GUID28 myGUID, NodeNumber myNodeNumber,
                                           uint8_t expectedVersion, IPackable& targetStructure )
    {
        NodeRecord myNodeRecord;

        // Load up our Member Map (if we have one)
        _retrievalSTM.LoadMemberMap( myGUID, myNodeNumber );

        // Try to load our Node Record (which we should ALWAYS have)
        Error result = myNodeRecord.Load( myGUID, myNodeNumber, expectedVersion );
        if ( result.IsOK() )
        {
            Trace::WriteLineIf( _Trace, "%s: Binding Key:Design Ref = %u:%u", __FUNCTION__,
                                        myNodeRecord.BindingKey().BaseValue(), myNodeRecord.DesignReference().BaseValue() );
            _myBindingKey = myNodeRecord.BindingKey();
            _myDesignReference = myNodeRecord.DesignReference();

            if ( myNodeRecord.UnpackIntoStructure( targetStructure ) )
            {
                // Pull the trigger...
                BindingKeyUpdated( _myBindingKey );
            }
            else
            {
                // Unpacking can only fail if the file is too small
                result = { ErrorInvalid, "Failed to Unpack Node Record Data" };
            }
        }
        else
        {
            _myBindingKey = Key32::None;
            _myDesignReference = DesignReference::None;
            // Don't assert - this can happen if we don't have a node record yet OR the size is too small (happens often during development)
            Trace::WriteLineIf( _Trace, "%s: Unable to load my node record: %s", __FUNCTION__, result.What() );
        }
        // DON'T pull any other Triggers - it is up to the caller to do that...
        return result;
    }


    void NodeDataManager::FetchAll( GUID28 targetGUID, NodeNumber targetNodeNumber,
                                    const Node* pproviderNode, Key32 providersSystemKey,
                                    IFunctor0<void>* psuccessCallback, IFunctor0<void>* pfailureCallback,
                                    GotNodeRecordICallback* pgotNodeRecordCallback /*= nullptr*/,
                                    GotMemberMapICallback* pgotMemberMapCallback /*= nullptr*/ )
    {
        if ( _writeLock )
        {
            // Write locked - cannot do retrieval
        }
        else if ( !IsValid( providersSystemKey ) )
        {
            // SystemKey !valid indicates the leader doesn't have a node record - so don't start retrieval
            Trace::WriteLineIf( _Trace, "%s - Cannot start node data retrieval as provider's System Key is Invalid", __FUNCTION__ );
        }
        else if ( pproviderNode == nullptr )
        {
            // No Leader!
            Trace::WriteLineIf( _Trace, "%s - Cannot start node data retrieval as NO LEADER!", __FUNCTION__ );
        }
        else
        {
            // If the request to start retrieval is for a different binding key than the one we're already retrieving,
            // stop the machine so we can start again.
            if ( providersSystemKey != _systemKeyUnderRetrieval )
            {
                _retrievalStandoffTimer.Stop();
                _retrievalSTM.Stop();
                _systemKeyUnderRetrieval = providersSystemKey;
            }

            if ( !_retrievalSTM.InIdle() )
            {
                // Do nothing - we're already running a retrieval for this binding key.
                Trace::WriteLineIf( _Trace, "%s - not starting node data retrieval as already running. State=0x%04X",
                                            __FUNCTION__, (uint32_t)_retrievalSTM.GetState() );
            }
            else if ( !_retrievalStandoffTimer.IsRunning() )
            {
                Trace::WriteLineIf( _Trace, "%s: Starting node data retrieval...", __FUNCTION__ );
                // We're going to do it! Set everything up...
                _psuccessCallback = psuccessCallback;
                _pfailureCallback = pfailureCallback;
                _pgotNodeRecordCallback = pgotNodeRecordCallback;
                _pgotMemberMapCallback = pgotMemberMapCallback;
                _retrievalSTM.Setup( targetGUID, targetNodeNumber, pproviderNode );
                // Start the Standoff so on a future call we'll start the retrieval
                _retrievalStandoffTimer.Start( _retrievalStandoffTime );
            }
            else
            {
                // Timer is already running. Wait for the Tick to sort it out.
            }
        }
    }

    PercentageShort NodeDataManager::FetchProgress()
    {
        if ( _retrievalStandoffTimer.IsRunning() )
        {
            return PercentageShort::Minimum;
        }
        return _retrievalSTM.Progress();
    }

    GUID28 NodeDataManager::MapToUnitGUID( DesignReference target )
    {
        return _retrievalSTM.MapToUnitGUID( target );
    }

    DesignReference NodeDataManager::MapToDesignReference( GUID28 target )
    {
        return _retrievalSTM.MapToDesignReference( target );
    }


    void NodeDataManager::Tick()
    {
        if ( _retrievalStandoffTimer.IsExpired() )
        {
            // Go!
            Trace::WriteLineIf( _Trace, "%s: Starting node data retrieval...", __FUNCTION__ );
            _retrievalSTM.Start();
            _retrievalStandoffTimer.Stop();
        }
    }

    bool NodeDataManager::RegistrationIsRequired()
    {
        return NodeDataStorage::RegistrationIsRequired();
    }

    bool NodeDataManager::CumulativeRegistrationUpdateDataIsAvailable()
    {
        return NodeDataStorage::CumulativeRegistrationUpdateDataIsAvailable();
    }

    void NodeDataManager::HandleOverrideActive()
    {
        SetWriteLock( false );
    }

    void NodeDataManager::HandleOverrideCancelled()
    {
        SetWriteLock( true );
    }

    void NodeDataManager::HandleStoppedActive()
    {
        SetCommitLock( false );
    }

    void NodeDataManager::HandleStoppedCancelled()
    {
        SetCommitLock( true );
    }

    void NodeDataManager::SetWriteLock( bool lock /*= true */ )
    {
        _writeLock = lock;
        if ( _writeLock && _retrievalSTM.InRunning() )
        {
            // Stop the running retrieval as we're now write-locked
            _retrievalSTM.Stop();
        }
    }

    void NodeDataManager::SetCommitLock( bool lock /*= true */ )
    {
        _commitLock = lock;
    }


    void NodeDataManager::HandleNodeRecordMessage( const AVX3Protocol::NodeRecord& received, const PDU& pdu, Address sourceAddress )
    {
        if ( _retrievalSTM.InRunning() )
        {
            _retrievalSTM.HandleNodeRecordMessage( received, pdu, sourceAddress );
        }
    }

    void NodeDataManager::HandleMemberMapMessage(const AVX3Protocol::MemberMap& received, const PDU& pdu, Address sourceAddress )
    {
        if ( _retrievalSTM.InRunning() )
        {
            _retrievalSTM.HandleMemberMapMessage( received, pdu, sourceAddress );
        }
    }

    void NodeDataManager::HandleCRUDMessage( const AVX3Protocol::CumulativeRegistrationUpdateData& received, const PDU& pdu, Address sourceAddress )
    {
        if ( _retrievalSTM.InRunning() )
        {
            _retrievalSTM.HandleCRUDMessage( received, pdu, sourceAddress );
        }
    }

    void NodeDataManager::HandleRegistrationMessage( const AVX3Protocol::Registration& received, const PDU& pdu, Address sourceAddress )
    {
        if ( _retrievalSTM.InRunning() )
        {
            _retrievalSTM.HandleRegistrationMessage( received, pdu, sourceAddress );
        }
    }

    void NodeDataManager::HandleRequestError( HamJet::Comms::NMEA2000::GroupFunction* pfailedRequest )
    {
        if ( _retrievalSTM.InRunning() )
        {
            _retrievalSTM.HandleRequestError( pfailedRequest );
        }
    }


    bool NodeDataManager::HandleRegistrationCommand( const RegistrationParameterPairs& fields, AcknowledgeGroupFunction& ack )
    {
        // We expect only the Registration Code to be relevant here:
        if ( ( fields.Number() > 1 ) ||
             ( fields.UnitGUIDDigest.IsRelevant() == true ) ||
             ( fields.RegistrationCode.IsRelevant() == false ) )
        {
            ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else
        {
            ErrorNo result = NodeDataStorage::ConfirmCurrentRegistrationData( fields.RegistrationCode.GetValue() );
            switch ( result )
            {
            case ErrorOK:
                // Confirmed!
                ack.PGNErrorCode = ErrorCodesAcknowledgement::NoErrorAckOK;
                break;
            case ErrorInvalid:
                // Returned by the NodeDataStorage if the Confirmation Code was out of range
                ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorInvalidParameter;
                break;
            case ErrorNoEntry:
                // Returned by the NodeDataStorage if there is no CurrentRegistration to confirm
                ack.PGNErrorCode = ErrorCodesAcknowledgement::CurrentlyUnavailable;
                break;
            case ErrorAccess:
                // Returned by the NodeDataStorage if the Confirmation Code is incorrect
                ack.PGNErrorCode = ErrorCodesAcknowledgement::AccessDenied;
                break;
            default:
                // Some other error with the FileSystem
                ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorUnknown;
                break;
            }
        }
        Trace::WriteLine( "%s: Attempting to confirm Registration => %s", __FUNCTION__, ToString( ack.PGNErrorCode ) );
        // This is a Command - we ALWAYS send an Ack
        return true;
    }


    bool NodeDataManager::HandleNodeRecordRequest( const NodeRecordParameterPairs& fields,
                                                   NetworkPortReference sourceNetwork, Address sourceAddress,
                                                   AcknowledgeGroupFunction& ack )
    {
        bool sendAck = true;

        if ( !fields.GUID.IsRelevant() || !fields.NodeNumber.IsRelevant() )
        {
            // Can't handle the request if they haven't told us what they want
            ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else
        {
            GUID28 guid = static_cast<GUID28>(fields.GUID.GetValue());
            NodeNumber nodeNumber = static_cast<NodeNumber>(fields.NodeNumber.GetValue());

            uint8_t nodeRecord[NodeRecord::MaxNodeRecordLength];
            uint32_t nodeRecordLength = 0;

            // PENDING - How do we know if the record is dirty?
            // I think we need to read this one from the record itself
            bool isDirty = true;

            // Retrieve node record
            ErrorNo err = NodeDataStorage::RetrieveNodeRecord( guid, nodeNumber, NodeRecord::MaxNodeRecordLength, nodeRecord, &nodeRecordLength ).Value();
            Trace::WriteLineIf( _Trace && (err != ErrorNoEntry), "%s: For %u.%u Error = %d", __FUNCTION__,
                                                                 guid.BaseValue(), nodeNumber.BaseValue(), err );

            if ( err == ErrorNoEntry )
            {
                // They have asked for a Node Record we don't appear to have!
                ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorInvalidParameter;
                Trace::WriteLineIf( _Trace, "%s: Don't have a node record for %u.%u", __FUNCTION__, guid.BaseValue(), nodeNumber.BaseValue() );
            }
            else if ( err != ErrorOK )
            {
                // Some unknown error...
                ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorUnknown;
            }
            else
            {
                // Hold Node Record in a blob
                HamJet::RTE::Collections::Blob blob;
                blob.Set( nodeRecord, nodeRecordLength );

                // Does this unit have a member map?
                // PENDING:(WLF:)-FIXME!!! This is wasteful - move the "Has Members" field into the Node Record Header itself...
                bool hasMembers = NodeDataStorage::HasMemberMap( guid, nodeNumber );

                // Create and send message
                AVX3Protocol::NodeRecord msg( guid, nodeNumber, hasMembers, isDirty, &blob );
                NetworkService::Send( &msg, sourceNetwork, sourceAddress );

                sendAck = false;
            }
        }
        return sendAck;
    }

    bool NodeDataManager::HandleMemberMapRequest( const MemberMapParameterPairs& fields,
                                                  NetworkPortReference sourceNetwork, Address sourceAddress,
                                                  AcknowledgeGroupFunction& ack )
    {
        bool sendAck = true;

        if (!fields.GUID.IsRelevant() || !fields.NodeNumber.IsRelevant())
        {
            // Can't handle the request if they haven't told us what they want
            ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        else
        {
            GUID28 guid = static_cast<GUID28>(fields.GUID.GetValue());
            NodeNumber nodeNumber = static_cast<NodeNumber>(fields.NodeNumber.GetValue());

            uint8_t memberMap[MemberMap::MaxMemberMapLength];
            uint32_t memberMapLength = 0;

            // PENDING - How do we know if the Member Map is dirty?
            // I think we need to read this one from the Member Map itself
            bool isDirty = true;

            // Retrieve member map
            ErrorNo err = NodeDataStorage::RetrieveMemberMap(guid, nodeNumber, MemberMap::MaxMemberMapLength, memberMap, &memberMapLength);
            Trace::WriteLineIf( _Trace && (err != ErrorNoEntry), "%s: For %u.%u Error = %d", __FUNCTION__, guid.BaseValue(), nodeNumber.BaseValue(), err );

            if (err == ErrorNoEntry)
            {
                // They have asked for a Member Map we don't appear to have!
                ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorInvalidParameter;
                Trace::WriteLineIf( _Trace, "%s: Don't have a member map for %u.%u", __FUNCTION__, guid.BaseValue(), nodeNumber.BaseValue() );
            }
            else if (err != ErrorOK)
            {
                ack.PGNErrorCode = ErrorCodesAcknowledgement::HJErrorUnknown;
            }
            else
            {
                // Hold Member Map in a blob
                HamJet::RTE::Collections::Blob blob;
                blob.Set( memberMap, memberMapLength );

                // Create and send message
                AVX3Protocol::MemberMap msg( guid, nodeNumber, isDirty, &blob );
                NetworkService::Send( &msg, sourceNetwork, sourceAddress );

                sendAck = false;
            }
        }
        return sendAck;
    }

    bool NodeDataManager::HandleCRUDRequest( NetworkPortReference sourceNetwork, Address sourceAddress, AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;
        bool sendNack = true;

        // Retrieve "Active" Cumulative Registration Update Data (CRUD)
        // If there is none - the file still exists but is empty
        AVX3Protocol::CumulativeRegistrationUpdateData response;
        ErrorNo err = NodeDataStorage::RetrieveCumulativeRegistrationUpdateData( response.RemovedUnitGUIDs,
                                                                                 response.AddedUnitGUIDs,
                                                                                 response.IsValid );
        Trace::WriteLineIf( _Trace, "%s: Error = %d", __FUNCTION__, err );

        if ( err == ErrorNoEntry )
        {
            // Don't have none - send the NACK - we should ALWAYS have one - even if it's empty
        }
        else if ( err != ErrorOK )
        {
            // Some other problem - send the NACK
        }
        else
        {
            // Send message
            if ( NetworkService::Send( &response, sourceNetwork, sourceAddress ) )
            {
                // Send it! Call off the NACK....
                sendNack = false;
            }
        }
        return sendNack;
    }

    bool NodeDataManager::HandleRegistrationRequest( NetworkPortReference sourceNetwork, Address sourceAddress, AcknowledgementMessage& ack )
    {
        // Set up the Acknowledgement to be a NACK in case the 'send' fails:
        ack.ControlByte = ISO11783Types::AcknowledgementType::NACK;
        bool sendNack = true;

        // Retrieve Registration Data (if we have any)
        RegistrationData data;
        ErrorNo err = NodeDataStorage::RetrieveCurrentRegistrationData( data );
        Trace::WriteLineIf( _Trace, "%s: Error = %d", __FUNCTION__, err );

        if ( err == ErrorNoEntry )
        {
            // Don't have none - send the NACK
        }
        else if ( err != ErrorOK )
        {
            // Some other problem - send the NACK
        }
        else
        {
            // Create and send message
            Registration response( data.UnitGUIDDigest(), FiveDigitPIN::NotFitted );

            if ( NetworkService::Send( &response, sourceNetwork, sourceAddress ) )
            {
                // Send it! Call off the NACK....
                sendNack = false;
            }
        }
        return sendNack;
    }


    void NodeDataManager::RetrievalSucceeded()
    {
        if ( _commitLock )
        {
            Trace::WriteLineIf( _Trace, "%s: Refusing to commit new node data as locked :-(", __FUNCTION__ );
            if ( _pfailureCallback != nullptr )
            {
                (*_pfailureCallback)();
            }
        }
        else if ( NodeDataStorage::CommitPending() != ErrorNo::ErrorOK )
        {
            Trace::WriteLineIf( _Trace, "%s: Failed to commit new node data :-(", __FUNCTION__ );
            if ( _pfailureCallback != nullptr )
            {
                (*_pfailureCallback)();
            }
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Committed new node data!", __FUNCTION__ );
            if ( _psuccessCallback != nullptr )
            {
                (*_psuccessCallback)();
            }
        }
    }

    void NodeDataManager::RetrievalFailed()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        if ( _pfailureCallback != nullptr )
        {
            (*_pfailureCallback)();
        }
    }


    void NodeDataManager::NodeRecordRetrieved( GUID28& ownerGUID, NodeNumber ownerNodeNumber, uint8_t* pdata, uint32_t length )
    {
        Trace::WriteLineIf( _Trace, "%s: For %u.%u", __FUNCTION__, ownerGUID.BaseValue(), ownerNodeNumber.BaseValue() );
        if ( _pgotNodeRecordCallback != nullptr )
        {
            // NOTE that the reference to the data is NON-const - mess with it at your own risk!!!
            // There is no re-validation or checksum re-calculation after the callback. It is up to the callback to maintain validity of the data.
            NodeRecord::NodeRecordHeader& header = reinterpret_cast<NodeRecord::NodeRecordHeader&>(*pdata);
            (*_pgotNodeRecordCallback)(ownerGUID, ownerNodeNumber, header, length);
        }
    }

    void NodeDataManager::MemberMapRetrieved( GUID28& ownerGUID, NodeNumber ownerNodeNumber, uint8_t* pdata, uint32_t length )
    {
        Trace::WriteLineIf( _Trace, "%s: For %u.%u", __FUNCTION__, ownerGUID.BaseValue(), ownerNodeNumber.BaseValue() );
        if ( _pgotMemberMapCallback != nullptr )
        {
            // NOTE that the reference to the data is NON-const - mess with it at your own risk!!!
            // There is no re-validation or checksum re-calculation after the callback. It is up to the callback to maintain validity of the data.
            MemberMap::MemberMapData& data = reinterpret_cast<MemberMap::MemberMapData&>(*pdata);
            (*_pgotMemberMapCallback)(ownerGUID, ownerNodeNumber, data, length);
        }
    }

}
}
}
}
