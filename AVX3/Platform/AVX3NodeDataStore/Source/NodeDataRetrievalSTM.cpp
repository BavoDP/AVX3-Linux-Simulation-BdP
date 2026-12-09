/// Implementation of the NodeDataRetrievalSTM. This class inherits from
/// BaseNodeDataRetrievalSTM which is generated from a MagicDraw diagram.
/// This state machine is responsible for managing the retrieval of the full set of
/// NodeRecords and MemberMaps for this node and all of its members (if any).
/// It uses IndividualNodeDataRetrievalSTM to handle the retrieval of the records for
/// an individual node
///

// Includes
#include "NodeDataRetrievalSTM.h"
#include "AVX3NodeDataStore/NodeDataStorage.h"

#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::ISO11783Protocol;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Comms::NMEA2000;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using HamJet::Models::SystemModels::AVX3::Node;


namespace HamJet {
namespace Repositories {
namespace System {
namespace AVX3Node
{

    // Local Functions

    NodeDataRetrievalSTM::NodeDataRetrievalSTM( IFunctor0<void>* psuccessCallback, IFunctor0<void>* pfailureCallback,
                                                IndividualNodeDataRetrievalSTM::GotValidNodeDataICallback* pgotNodeRecordCallback /*= nullptr*/,
                                                IndividualNodeDataRetrievalSTM::GotValidNodeDataICallback* pgotMemberMapCallback /*= nullptr*/ ) :
        _individualNodeDataRetrievalSTM( &_individualRetrievalSuccessFunctor, &_individualRetrievalFailureFunctor,
                                         &_individualGotNodeRecordFunctor, &_individualGotMemberMapFunctor ),
        _targetGUID( GUID28::None ),
        _targetNodeNumber( NodeNumber::Invalid ),
        _initialised( false ),
        _isRegistrationNode( false ),
        _hasMembers( false ),
        _memberMapIsValid( false ),
        _memberMap(),
        _individualRetrievalSuccessFunctor(this, &BaseNodeDataRetrievalSTM::RetrievalSucceeded),
        _individualRetrievalFailureFunctor(this, &BaseNodeDataRetrievalSTM::RetrievalFailed),
        _individualGotNodeRecordFunctor( this, &NodeDataRetrievalSTM::NodeRecordRetrieved ),
        _individualGotMemberMapFunctor( this, &NodeDataRetrievalSTM::MemberMapRetrieved ),
        _psuccessCallback( psuccessCallback ),
        _pfailureCallback( pfailureCallback ),
        _pgotNodeRecordCallback( pgotNodeRecordCallback ),
        _pgotMemberMapCallback( pgotMemberMapCallback )
    { }


    void NodeDataRetrievalSTM::Init( bool isRegistrationNode )
    {
        _isRegistrationNode = isRegistrationNode;
        StartMachine();
        _initialised = true;
    }

    void NodeDataRetrievalSTM::Setup( GUID28 startGUID, NodeNumber startNodeNumber, const Node* pleaderNode )
    {
        _targetGUID = startGUID;
        _targetNodeNumber = startNodeNumber;
        _individualNodeDataRetrievalSTM.SetLeader( pleaderNode );
    }

    PercentageShort NodeDataRetrievalSTM::Progress() const
    {
        if ( _state == State::RetrievingOwnNodeData )
        {
            return PercentageShort::Minimum;
        }
        else if ( _state == State::RetrievingNodeData )
        {
            return Convert::FractionTo<PercentageShort>( _nextMemberIndex * 100, _memberMap.Count() );
        }
        else
        {
            return PercentageShort::OK;
        }
    }

    void NodeDataRetrievalSTM::LoadMemberMap( GUID28 myGUID, NodeNumber myNodeNumber )
    {
        _memberMapIsValid = false;
        if ( NodeDataStorage::HasMemberMap( myGUID, myNodeNumber ) )
        {
            // Retrieve member map
            ErrorNo err = _memberMap.Load( myGUID, myNodeNumber );
            Trace::WriteLineIf( _Trace, "%s: For %u.%u Error = %d", __FUNCTION__, myGUID.BaseValue(), myNodeNumber.BaseValue(), err );
            if ( err == ErrorNo::ErrorOK )
            {
                _memberMapIsValid = true;
            }
            _nextMemberIndex = 0;
        }
    }

    GUID28 NodeDataRetrievalSTM::MapToUnitGUID( AVX3Types::DesignReference target )
    {
        // If no Member Map has been loaded or the target is not in the Map, 'GUID28::None' will be returned.
        GUID28 result = GUID28::None;

        if ( _memberMapIsValid )
        {
            result = _memberMap.GetUnitGUID( target );
        }
        return result;
    }

    AVX3Types::DesignReference NodeDataRetrievalSTM::MapToDesignReference( GUID28 target )
    {
        // If no Member Map has been loaded or the target is not in the Map, 'DesignReference::None' will be returned.
        AVX3Types::DesignReference result = AVX3Types::DesignReference::None;

        if ( _memberMapIsValid )
        {
            result = _memberMap.GetDesignReference( target );
        }
        return result;
    }


    void NodeDataRetrievalSTM::HandleNodeRecordMessage( const AVX3Protocol::NodeRecord& received, const PDU& pdu, Address source )
    {
        _individualNodeDataRetrievalSTM.HandleNodeRecordMessage( received, pdu, source );
    }

    void NodeDataRetrievalSTM::HandleMemberMapMessage( const AVX3Protocol::MemberMap& received, const PDU& pdu, Address source )
    {
        _individualNodeDataRetrievalSTM.HandleMemberMapMessage( received, pdu, source );
    }

    void NodeDataRetrievalSTM::HandleCRUDMessage( const AVX3Protocol::CumulativeRegistrationUpdateData& received, const PDU& pdu, Address source )
    {
        _individualNodeDataRetrievalSTM.HandleCRUDMessage( received, pdu, source );
    }

    void NodeDataRetrievalSTM::HandleRegistrationMessage( const AVX3Protocol::Registration& received, const PDU& pdu, Address source )
    {
        _individualNodeDataRetrievalSTM.HandleRegistrationMessage( received, pdu, source );
    }

    void NodeDataRetrievalSTM::HandleRequestError( GroupFunction* pfailedRequest )
    {
        _individualNodeDataRetrievalSTM.HandleRequestError( pfailedRequest );
    }


    void NodeDataRetrievalSTM::NodeRecordRetrieved( HJTypes::GUID28& ownerGUID, HJTypes::NodeNumber ownerNodeNumber,
                                                    uint8_t* pdata, uint32_t length )
    {
        // Notify the instigator (if they're interested)
        // They can also mess with the Node Record if they want - like update the Binding Key or similar...
        if ( _pgotNodeRecordCallback != nullptr )
        {
            (*_pgotNodeRecordCallback)(ownerGUID, ownerNodeNumber, pdata, length);
        }
        // NOTE that all NodeRecords are still stored & retrieved by Unit GUID!
        // This still works perfectly - the MemberMap is actually only required for mapping missing Units to their GUIDs...
        ErrorNo err = NodeDataStorage::StoreNodeRecord( ownerGUID, ownerNodeNumber, length, pdata );
        if ( err != ErrorOK )
        {
            Trace::WriteLineIf( _Trace, "%s: Failed to store for %u.%u - error %d", __FUNCTION__, ownerGUID.BaseValue(), ownerNodeNumber.BaseValue(), err );
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Successfully stored for %u.%u", __FUNCTION__, ownerGUID.BaseValue(), ownerNodeNumber.BaseValue() );
        }
    }

    void NodeDataRetrievalSTM::MemberMapRetrieved( HJTypes::GUID28& ownerGUID, HJTypes::NodeNumber ownerNodeNumber,
                                                   uint8_t* pdata, uint32_t length )
    {
        if ( ( GetState() == BaseNodeDataRetrievalSTM::State::RetrievingOwnNodeData ) &&
             ( ownerGUID == _targetGUID ) && ( ownerNodeNumber == _targetNodeNumber ) )
        {
            // This is THE MASTER Member Map - save it locally for iterating over and for exposure to external code
            _hasMembers = ( _memberMap.Load( length, pdata ) == ErrorNo::ErrorOK ) && ( _memberMap.Count() > 0 );
            _memberMapIsValid = _hasMembers;
            _nextMemberIndex = 0;
        }
        // Notify the instigator (if they're interested)
        // They are now free to fiddle with it as much as they want before we save it...
        if ( _pgotMemberMapCallback != nullptr )
        {
            (*_pgotMemberMapCallback)( ownerGUID, ownerNodeNumber, pdata, length );
        }
        ErrorNo err = NodeDataStorage::StoreMemberMap( ownerGUID, ownerNodeNumber, length, pdata );
        if ( err != ErrorOK )
        {
            Trace::WriteLineIf( _Trace, "%s: Failed to store for %u.%u - error %d", __FUNCTION__, ownerGUID.BaseValue(), ownerNodeNumber.BaseValue(), err );
        }
        else
        {
            Trace::WriteLineIf( _Trace, "%s: Successfully stored for %u.%u", __FUNCTION__, ownerGUID.BaseValue(), ownerNodeNumber.BaseValue() );
        }
    }


    void NodeDataRetrievalSTM::Changed( State previous, State current ) const
    {
        // Do nothing
    }

    void NodeDataRetrievalSTM::Emit( Signal signal ) const
    {
        // Do nothing
    }


    bool NodeDataRetrievalSTM::MoreToRetrieve()
    {
        return ( _hasMembers && _memberMap.IsResponsibleForMembers() && ( _nextMemberIndex < _memberMap.Count() ) );
    }

    void NodeDataRetrievalSTM::StartOwnDataRetrieval()
    {
        _DEBUG_ASSERT_( _individualNodeDataRetrievalSTM.InIdle() );
        _nextMemberIndex = 0;
        _memberMap.Clear();
        _individualNodeDataRetrievalSTM.Retrieve( _targetGUID, _targetNodeNumber, _isRegistrationNode );
    }

    void NodeDataRetrievalSTM::StartRetrieveData()
    {
        _DEBUG_ASSERT_( _individualNodeDataRetrievalSTM.InIdle() );
        GUID28 nextGUID = _memberMap.GetUnitGUID( _nextMemberIndex );
        NodeNumber nextNodeNumber = _memberMap.GetNodeNumber( _nextMemberIndex );
        _nextMemberIndex++;
        // Make sure we don't re-request ourselves by going straight to 'Succeeded'
        if ( (nextGUID != _targetGUID) || (nextNodeNumber != _targetNodeNumber) )
        {
            // We may or may not be the Registration Node, but we don't attempt to request Registration on anyone else's behalf.
            _individualNodeDataRetrievalSTM.Retrieve( nextGUID, nextNodeNumber, false );
        }
        else
        {
            RetrievalSucceeded();
        }
    }

    void NodeDataRetrievalSTM::StopRetrievals()
    {
        _individualNodeDataRetrievalSTM.Stop();
    }

    void NodeDataRetrievalSTM::DispatchFailure()
    {
        (*_pfailureCallback)();
    }

    void NodeDataRetrievalSTM::DispatchSuccess()
    {
        (*_psuccessCallback)();
    }

}
}
}
}
