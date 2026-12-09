/// Heartbeat pacemaker
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "LeadershipManager.h"
#include "Node.h"
#include "MuxManager.h"
#include "Pacemaker.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Types;


// Class Implementation
namespace AVX3
{
    HJTypes::GUID28 Pacemaker::_unitGUID = (HJTypes::GUID28)0;
    HJTypes::NodeNumber Pacemaker::_nodeNumber = (HJTypes::NodeNumber)0;
    AVX3Types::NodeType Pacemaker::_nodeType;
    Pacemaker::MuxStateFunction* Pacemaker::_pmuxState = nullptr;

    RateLimitedSender Pacemaker::_heartbeatSender;
    HamJet::RTE::Utilities::ChangeDetector<HJTypes::Discrete> Pacemaker::_muxState( HJTypes::Discrete::NotFitted );


    void Pacemaker::Init( HJTypes::GUID28 unitGUID, HJTypes::NodeNumber nodeNumber,
                          AVX3Types::NodeType nodeType )
    {
        _unitGUID = unitGUID;
        _nodeNumber = nodeNumber;
        _nodeType = nodeType;

        Tick();
    }

    void Pacemaker::Tick()
    {
        SendNextHeartbeat( false, MembershipManager::MembershipTxNetwork() );
    }

    void Pacemaker::SendNextHeartbeat( bool immediately, Network::NetworkPortReference networkReference )
    {
        if ( ( _nodeType == AVX3Types::NodeType::SDUSupport ) && !MembershipManager::MembershipActivitiesAreEnabled() )
        {
            return;
        }

        bool muxSwitched = false;
        _muxState.DetectChange( muxSwitched, ( _pmuxState != nullptr ) ? ( *_pmuxState )() : MuxManager::MuxState() );
        // LeadershipManager::State() will return LeadershipState::Invalid if the Node is not a Leader
        HamJet::Protocols::AVX3Protocol::Heartbeat heartbeat( _unitGUID, _nodeNumber, _nodeType,
                                                              OperatingConditionManager::OperatingCondition(),
                                                              MembershipManager::IsOverridden(),
                                                              MembershipManager::IsStopped(),
                                                              MembershipManager::IsOverrideable(),
                                                              LeadershipManager::State(),
                                                              _muxState,
                                                              Node::GetBindingDesignReference() );

        // Currently the *ONLY* thing that can cause the Pacemaker to skip a beat is a change of the Mux state
        // See HLDM:1034 (20 Nov 2024)
        if ( _heartbeatSender.SendAsRequired( &heartbeat, immediately, muxSwitched, networkReference ) )
        {
            NodeTracker::HandleHeartbeat( heartbeat, NodeTracker::LocalNetworkPortReference, NodeTracker::LocalAddress );
            // PENDING: Count success
        }
    }

    void Pacemaker::HandleAddressClaimStateChanged( const ISO11783::AddressClaimSTM* psignallingClaim,
                                                    ISO11783::AddressClaimSTM::State previous,
                                                    ISO11783::AddressClaimSTM::State current )
    {
        /// HLDM #1042: Select which network to send a heartbeat on based on the network the signalling claim belongs to,
        /// but only if that claim is on a Network that is part of our MembershipTxNetwork.
        /// This may result in heartbeats being out of sync on different networks. This hopefully does not matter.
        /// It is important that this is sent immediately after we claim an address as NodeTracker only tracks
        /// heartbeats, not address claims.
        /// This will also spread out heartbeats based on address claim success time
        const auto networkReference = psignallingClaim->NetworkID();
        if ( ( current == ISO11783::AddressClaimSTM::State::Active ) &&
             ( ( networkReference & MembershipManager::MembershipTxNetwork() ) != 0 ) )
        {
            SendNextHeartbeat( true, networkReference );
        }
    }

}
