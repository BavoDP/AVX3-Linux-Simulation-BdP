/// Implementation of the IndividualNodeDataRetrievalSTM.
/// This class inherits from  BaseIndividualNodeDataRetrievalSTM which is generated from a MagicDraw diagram.
/// This state machine is responsible for managing the retrieval of the NodeRecords and MemberMaps for an inidividual node.
///
/// Retrieved NodeRecords and MemberMaps are checked for validity and then notified back to the owner via Callbacks.
/// It is expected that the Callbacks will write these into the 'Pending' directories of the NodeDataStorage.
/// Retrieved Registration Data is checked for validity and then automagically written into the NodeDataStorage.
/// This STM will call a 'Success' callback or a 'Failure' callback on completion or timeout.
///

// Includes
#include "IndividualNodeDataRetrievalSTM.h"
#include "AVX3NodeDataStore/NodeDataStorage.h"
#include "AVX3NodeDataStore/NodeRecord.h"
#include "AVX3NodeDataStore/MemberMap.h"

#include "HamRTime/Utilities/CRC32STM.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Comms::Network;
using namespace HamJet::Models::SystemModels::AVX3;

using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Diagnostics;


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{

    // Class Implementation

    IndividualNodeDataRetrievalSTM::IndividualNodeDataRetrievalSTM( IFunctor0<void>* psuccessCallback,
                                                                    IFunctor0<void>* pfailureCallback,
                                                                    GotValidNodeDataICallback* pgotNodeRecordCallback /*= nullptr*/,
                                                                    GotValidNodeDataICallback* pgotMemberMapCallback /*= nullptr*/ ) :
        _pleaderNode( nullptr ),
        _psuccessCallback( psuccessCallback ),
        _pfailureCallback( pfailureCallback ),
        _pgotNodeRecordCallback( pgotNodeRecordCallback ),
        _pgotMemberMapCallback( pgotMemberMapCallback )
    {
        StartMachine();
    }

    void IndividualNodeDataRetrievalSTM::SetLeader( const Node* pleaderNode )
    {
        Trace::WriteLineIf( _Trace, "%s: Leader set to %u (0x%08X)", __FUNCTION__,
                          pleaderNode == nullptr ? 0uL : pleaderNode->BaseUnit().UnitGUID().BaseValue(),
                          pleaderNode == nullptr ? 0uL : pleaderNode->BaseUnit().UnitGUID().BaseValue() );
        _pleaderNode = pleaderNode;
    }

    void IndividualNodeDataRetrievalSTM::Retrieve( GUID28 targetGUID, NodeNumber targetNodeNumber, bool isRegistrationNode )
    {
        // If we're not in idle the Base STM won't do anything when we call Start()
        _DEBUG_ASSERT_( InIdle() );
        _targetGUID = targetGUID;
        _targetNodeNumber = targetNodeNumber;
        _isRegistrationNode = isRegistrationNode;
        Trace::WriteLineIf( _Trace, "%s: Retrieving Node Data for %u.%u", __FUNCTION__, targetGUID.BaseValue(), targetNodeNumber.BaseValue() );
        Start();
    }

    void IndividualNodeDataRetrievalSTM::HandleNodeRecordMessage( const AVX3Protocol::NodeRecord& received, const PDU& pdu,
                                                                  Address source )
    {
        // PENDING - Also check the message came from our assigned provider ("Leader")
        (void)source;
        Trace::WriteLineIf( _Trace, "%s: Got Node Record for %u.%u", __FUNCTION__, received.GUID.BaseValue(), received.NodeNumber.BaseValue() );
        if ( ( GetState() == State::RetrievingNodeRecord ) && ( received.GUID == _targetGUID ) && ( received.NodeNumber == _targetNodeNumber ) )
        {
            // Mark the request as Done
            _requestor.Done();
            _hasMembers = received.HasMembers;

            // Validate the Node Record
            if ( ReceivedNodeRecordIsValid( received ) )
            {
                // Success!!!
                Trace::WriteLineIf( _Trace, "%s: Node Record Valid!!!", __FUNCTION__ );
                if ( _pgotNodeRecordCallback != nullptr )
                {
                    // Make a COPY of the Target GUID in case the callback messes with it - we mustn't let it change our target mid-operation!
                    GUID28 guidCopy = _targetGUID;

                    // Notify the caller with a callback.
                    // NOTE that we provide writeable access to the received data! This is purely so that Unit Replacement can correct Binding Keys.
                    // Mess with the data at your own peril! We do not re-calculate checksums or anything after this point. It is up to the
                    // callback to maintain validity of the data...
                    (*_pgotNodeRecordCallback)( guidCopy, _targetNodeNumber,
                                                received.NodeRecordData.WritableData(), received.NodeRecordData.Count());
                }
                RequestSucceeded();
            }
            else
            {
                // Node Record invalid, restart the request
                _invalidCRCRetryCount++;
                Trace::WriteLineIf( _Trace, "Invalid Node Record for %u.%u, try %u/%u", _targetGUID.BaseValue(), _targetNodeNumber.BaseValue(),
                                  _invalidCRCRetryCount, _MaxDownloadRetryCount );

                if ( _invalidCRCRetryCount < _MaxDownloadRetryCount )
                {
                    Retry();
                }
                else
                {
                    // Exceeded retry count
                    Trace::WriteLineIf( _Trace, "Retry count exceeded, failing request" );
                    RequestFailed();
                }
            }
        }
    }

    bool IndividualNodeDataRetrievalSTM::ReceivedNodeRecordIsValid( const AVX3Protocol::NodeRecord& received )
    {
        CRC32STM crc;
        // Check the Node Record Data
        uint32_t dataLength = received.NodeRecordData.Count();
        const auto* pnodeRecord = reinterpret_cast<const NodeRecord::NodeRecordHeader*>( received.NodeRecordData.Data() );

        crc.ComputeHash( pnodeRecord, dataLength, sizeof( pnodeRecord->CRC32 ) );

        return ( crc.Hash() == pnodeRecord->CRC32 );
    }


    void IndividualNodeDataRetrievalSTM::HandleMemberMapMessage( const AVX3Protocol::MemberMap& received, const PDU& pdu,
                                                                 Address sourceAddress )
    {
        // PENDING - Also check the message came from our assigned provider ("Leader")
        (void)sourceAddress;
        Trace::WriteLineIf( _Trace, "%s: Got Member Map for %u.%u", __FUNCTION__, received.GUID.BaseValue(), received.NodeNumber.BaseValue() );
        if ( ( GetState() == State::RetrievingMemberMap ) && ( received.GUID == _targetGUID ) && ( received.NodeNumber == _targetNodeNumber ) )
        {
            // Mark the request as Done
            _requestor.Done();

            // Validate the Member Map
            if ( ReceivedMemberMapIsValid( received ) )
            {
                // Success!!!
                Trace::WriteLineIf( _Trace, "%s: Member Map Valid!!!", __FUNCTION__ );
                if ( _pgotMemberMapCallback != nullptr )
                {
                    // Make a COPY of the Target GUID in case the callback messes with it - we mustn't let it change our target mid-operation!
                    GUID28 guidCopy = _targetGUID;

                    // Notify the caller with a callback.
                    // NOTE that we provide writeable access to the received data! This is purely so that Unit Replacement can correct Member Maps.
                    // Mess with the data at your own peril! We do not re-calculate checksums or anything after this point. It is up to the
                    // callback to maintain validity of the data...
                    (*_pgotMemberMapCallback)( guidCopy, _targetNodeNumber,
                                               received.MemberMapData.WritableData(), received.MemberMapData.Count() );
                }
                RequestSucceeded();
            }
            else
            {
                // Member Map invalid, restart the request
                _invalidCRCRetryCount++;
                Trace::WriteLineIf( _Trace, "Invalid Member Map for %u.%u, try %u/%u", _targetGUID.BaseValue(), _targetNodeNumber.BaseValue(),
                                  _invalidCRCRetryCount, _MaxDownloadRetryCount );

                if ( _invalidCRCRetryCount < _MaxDownloadRetryCount )
                {
                    Retry();
                }
                else
                {
                    // Exceeded retry count
                    Trace::WriteLineIf( _Trace, "Retry count exceeded, failing request" );
                    RequestFailed();
                }
            }
        }
    }

    bool IndividualNodeDataRetrievalSTM::ReceivedMemberMapIsValid( const AVX3Protocol::MemberMap& received )
    {
        // Check the Member Map Data
        uint32_t datalength = received.MemberMapData.Count();
        return MemberMap::IsValid( datalength, received.MemberMapData.Data() );
    }


    void IndividualNodeDataRetrievalSTM::HandleCRUDMessage( const AVX3Protocol::CumulativeRegistrationUpdateData& received, const PDU& pdu,
                                                            Address sourceAddress )
    {
        // PENDING - Also check the message came from our leader
        (void)sourceAddress;
        Trace::WriteLineIf( _Trace, "%s: Got Cumulative Registration Update Data", __FUNCTION__ );
        if ( GetState() == State::RetrievingCRUD )
        {
            // Mark the request as Done
            _requestor.Done();

            // Store the CRUD
            if ( StoreCRUD( received ) )
            {
                RequestSucceeded();
            }
            else
            {
                RequestFailed();
            }
        }
    }

    void IndividualNodeDataRetrievalSTM::HandleRegistrationMessage( const AVX3Protocol::Registration& received, const PDU& pdu,
                                                                    Address sourceAddress )
    {
        // PENDING - Also check the message came from our leader
        (void)sourceAddress;
        Trace::WriteLineIf( _Trace, "%s: Got Current Registration", __FUNCTION__ );
        if ( GetState() == State::RetrievingRegistration )
        {
            // Mark the request as Done
            _requestor.Done();

            // Validate & Store the message: We expect to see an InRange Unit GUID Digest and a NotFitted Registration Code.
            // Note that Key32::None is not InRange, even if this vessel is Exempt from Registration we still expect
            // to have the Unit GUID Digest delivered as per usual (the Exemption happens at a higher level).
            // Store
            if ( IsInRange( received.UnitGUIDDigest ) &&
                 ( received.RegistrationCode == FiveDigitPIN::NotFitted ) )
            {
                Trace::WriteLineIf( _Trace, "Received Registration valid" );
                if ( StoreRegistration( received ) )
                {
                    RequestSucceeded();
                }
                else
                {
                    RequestFailed();
                }
            }
            else
            {
                // We could Retry (the STM supports it) but we don't think there's any point.
                Trace::WriteLineIf( _Trace, "Received Registration invalid" );
                RequestFailed();
            }
        }
    }


    void IndividualNodeDataRetrievalSTM::HandleRequestError( GroupFunction* pfailedRequest )
    {
        if ( pfailedRequest == &_requestor )
        {
            Trace::WriteLineIf( _Trace, "%s: Error = %u", __FUNCTION__, _requestor.LastError() );
            RequestFailed();
        }
    }

    void IndividualNodeDataRetrievalSTM::Changed( State previous, State current ) const
    {
        // Do nothing
    }

    void IndividualNodeDataRetrievalSTM::Emit( Signal signal ) const
    {
        // Do nothing
    }


    bool IndividualNodeDataRetrievalSTM::HasMemberMap()
    {
        return _hasMembers;
    }

    bool IndividualNodeDataRetrievalSTM::IsRegistrationNode()
    {
        return _isRegistrationNode;
    }


    void IndividualNodeDataRetrievalSTM::RequestNodeRecord()
    {
        if ( _requestor.State() == GroupFunction::StateType::Running )
        {
            _DEBUG_ASSERT_( _requestor.State() != GroupFunction::StateType::Running );
            Trace::WriteLineIf( _Trace, "%s: DANGER! Requesting NodeRecord whilst already running", __FUNCTION__ );
            RequestFailed();
        }
        // Figure out the best Network:Address to contact the leader on
        else if ( const auto* ppreferredNetwork = PreferredNetwork( _pleaderNode );
                  ppreferredNetwork != nullptr )
        {
            // All good to go!!!
            NetworkPortReference network = ppreferredNetwork->NetworkID;
            Address address = ppreferredNetwork->Address;

            // The Requestor saves a pointer to the ParameterPairs so this needs to hang around...
            static AVX3Protocol::NodeRecordParameterPairs fields;
            fields.Clear();
            fields.GUID.SetValue( _targetGUID );
            fields.NodeNumber.SetValue( _targetNodeNumber );

            auto* pport = NetworkService::Port( network );
            _requestor.Start( AVX3Protocol::PGNNodeRecord, *pport, network, address, &fields, _RequestorNodeRecordRequestRetransmitTimeout );
        }
        else
        {
            // Don't assert here - if this happens it could well be a network error,
            // not a programming error
            Trace::WriteLineIf( _Trace, "%s: Cannot find leader!", __FUNCTION__ );
            RequestFailed();
        }
    }

    void IndividualNodeDataRetrievalSTM::RequestMemberMap()
    {
        if ( _requestor.State() == GroupFunction::StateType::Running )
        {
            _DEBUG_ASSERT_( _requestor.State() != GroupFunction::StateType::Running );
            Trace::WriteLineIf( _Trace, "%s: DANGER! Requesting MemberMap whilst already running", __FUNCTION__ );
            RequestFailed();
        }
        // Figure out the best Network:Address to contact the leader on
        else if ( const auto* ppreferredNetwork = PreferredNetwork( _pleaderNode );
                  ppreferredNetwork != nullptr )
        {
            // All good to go!!!
            NetworkPortReference network = ppreferredNetwork->NetworkID;
            Address address = ppreferredNetwork->Address;

            // The Requestor saves a pointer to the ParameterPairs so this needs to hang around...
            static AVX3Protocol::MemberMapParameterPairs fields;
            fields.Clear();
            fields.GUID.SetValue( _targetGUID );
            fields.NodeNumber.SetValue( _targetNodeNumber );

            auto* pport = NetworkService::Port( network );
            _requestor.Start( AVX3Protocol::PGNMemberMap, *pport, network, address, &fields, _RequestorRetransmitTimeout );
        }
        else
        {
            // Don't assert here - if this happens it could well be a network error,
            // not a programming error
            Trace::WriteLineIf( _Trace, "%s: Cannot find leader!", __FUNCTION__ );
            RequestFailed();
        }
    }

    void IndividualNodeDataRetrievalSTM::RequestCRUD()
    {
        if ( _requestor.State() == GroupFunction::StateType::Running )
        {
            _DEBUG_ASSERT_( _requestor.State() != GroupFunction::StateType::Running );
            Trace::WriteLineIf( _Trace, "%s: DANGER! Requesting CRUD whilst already running", __FUNCTION__ );
            RequestFailed();
        }
        // Figure out the best Network:Address to contact the leader on
        else if ( const auto* ppreferredNetwork = PreferredNetwork( _pleaderNode );
                  ppreferredNetwork != nullptr )
        {
            // All good to go!!!
            NetworkPortReference network = ppreferredNetwork->NetworkID;
            Address address = ppreferredNetwork->Address;

            NetworkPort* port = NetworkService::Port( network );
            _requestor.Start( AVX3Protocol::PGNCumulativeRegistrationUpdateData, *port, network, address, nullptr );
        }
        else
        {
            // Don't assert here - if this happens it could well be a network error,
            // not a programming error
            Trace::WriteLineIf( _Trace, "%s: Cannot find leader!", __FUNCTION__ );
            RequestFailed();
        }
    }

    void IndividualNodeDataRetrievalSTM::RequestRegistration()
    {
        if ( _requestor.State() == GroupFunction::StateType::Running )
        {
            _DEBUG_ASSERT_( _requestor.State() != GroupFunction::StateType::Running );
            Trace::WriteLineIf( _Trace, "%s: DANGER! Requesting Registration whilst already running", __FUNCTION__ );
            RequestFailed();
        }
        // Figure out the best Network:Address to contact the leader on
        else if ( const auto* ppreferredNetwork = PreferredNetwork( _pleaderNode );
                  ppreferredNetwork != nullptr )
        {
            // All good to go!!!
            NetworkPortReference network = ppreferredNetwork->NetworkID;
            Address address = ppreferredNetwork->Address;

            NetworkPort* port = NetworkService::Port( network );
            _requestor.Start( AVX3Protocol::PGNRegistration, *port, network, address, nullptr, _RequestorRetransmitTimeout );
        }
        else
        {
            // Don't assert here - if this happens it could well be a network error,
            // not a programming error
            Trace::WriteLineIf( _Trace, "%s: Cannot find leader!", __FUNCTION__ );
            RequestFailed();
        }
    }

    void IndividualNodeDataRetrievalSTM::ResetRetryCount()
    {
        _invalidCRCRetryCount = 0;
    }


    bool IndividualNodeDataRetrievalSTM::StoreCRUD( const AVX3Protocol::CumulativeRegistrationUpdateData& received )
    {
        // Store
        CumulativeRegistrationUpdateData crud;
        crud.Load( received );
        ErrorNo err = NodeDataStorage::StoreCRUD( crud );
        if ( err != ErrorOK )
        {
            Trace::WriteLineIf( _Trace, "%s: Failed for %u.%u - error %d", __FUNCTION__, _targetGUID.BaseValue(), _targetNodeNumber.BaseValue(), err );
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Success for %u.%u", __FUNCTION__, _targetGUID.BaseValue(), _targetNodeNumber.BaseValue() );
        }
        return (err == ErrorOK);
    }

    bool IndividualNodeDataRetrievalSTM::StoreRegistration( const AVX3Protocol::Registration& received )
    {
        // Store
        ErrorNo err = NodeDataStorage::StoreCurrentRegistrationData( received.UnitGUIDDigest );
        if (err != ErrorOK)
        {
            Trace::WriteLineIf( _Trace, "%s: Failed for %u.%u - error %d", __FUNCTION__, _targetGUID.BaseValue(), _targetNodeNumber.BaseValue(), err );
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Success for %u.%u", __FUNCTION__, _targetGUID.BaseValue(), _targetNodeNumber.BaseValue() );
        }
        return ( err == ErrorOK );
    }

    const NodeNetworkInfo* IndividualNodeDataRetrievalSTM::PreferredNetwork( const Node* pnode )
    {
        const NodeNetworkInfo* pnetworkInfo = nullptr;
        if ( pnode != nullptr )
        {
            for ( uint8_t i = 0; ( i < pnode->NetworkCount() ) && ( pnetworkInfo == nullptr ); i++ )
            {
                // We always go for our Network ID ZERO if available.
                // This means for symmetric nodes (outside or inside one unit),
                // the preferred networks are different.
                // In theory, this should reduce traffic congestion on the target node.
                if ( const auto* pnetworkToCheck = pnode->NetworkInfo( i );
                     ( pnetworkToCheck != nullptr ) &&
                     ( pnetworkToCheck->NetworkID == 0 ) &&
                     ( pnetworkToCheck->Present ) )
                {
                    pnetworkInfo = pnetworkToCheck;
                }
            }

            if ( pnetworkInfo == nullptr )
            {
                // Fall back
                pnetworkInfo = pnode->FirstPresentNetworkInfo();
            }
        }

        return pnetworkInfo;
    }

    void IndividualNodeDataRetrievalSTM::DispatchFailure()
    {
        if (_pfailureCallback != nullptr)
        {
            (*_pfailureCallback)();
        }
    }

    void IndividualNodeDataRetrievalSTM::DispatchSuccess()
    {
        if ( _psuccessCallback != nullptr )
        {
            (*_psuccessCallback)();
        }
    }

    void IndividualNodeDataRetrievalSTM::StopRequests()
    {
        Trace::WriteLineIf( _Trace, "%s", __FUNCTION__ );
        _requestor.Cancel();
    }

}
}
}
}
