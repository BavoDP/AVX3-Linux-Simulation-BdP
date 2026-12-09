/// A VesselControlUnit in the System Model
///
///

// Includes
#include "AVX3SystemModel/Physical/Units/VesselControlUnit.h"
#include "SystemModelBase/SetSourcesEnabledVisitor.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    VesselControlUnit::VCUControlNode* VesselControlUnit::_pleaderNodes[VesselControlUnit::_MaximumVesselLeaderNodes] = { nullptr, nullptr };
    uint8_t VesselControlUnit::_latchedIndex = VesselControlUnit::_MaximumVesselLeaderNodes;


    Node* VesselControlUnit::NodeByNumber( HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_controlNode;
        case 1:
            return &_gateKeeperNode;
        }
        return nullptr;
    }

    const Node* VesselControlUnit::NodeByNumber( HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_controlNode;
        case 1:
            return &_gateKeeperNode;
        }
        return nullptr;
    }


    void VesselControlUnit::SetSourcesEnabled( bool enabled )
    {
        // ALWAYS disable Sources, but only re-enable on change
        // This avoids any weirdness with Control-Method-dependent Sources
        if ( !enabled || !_sourcesAreEnabled )
        {
            if ( _premoteController != nullptr )
            {
                // Using the Visitor pattern as implemented in the system model
                HamJet::Models::System::SetSourcesEnabledVisitor visitor( enabled );

                // This will cascade through to Sources for any Linked Source Owners too!
                _premoteController->Host( visitor );
            }
            // NOTE: Ignore Control Method as that is irrelevant here. We're either disabling
            // EVERYTHING, or we're re-enabling - which means we don't actually know what the
            // current Control Method is as that Source was disabled...

            _sourcesAreEnabled = enabled;
        }
    }


    bool VesselControlUnit::NodeIsLatchedLeader( VCUControlNode* pnode )
    {
        // Find the current state of the nodes in this unit and see if this unit should stay latched to the node it is currently
        if ( _latchedIndex < _MaximumVesselLeaderNodes )
        {
            VCUControlNode* platchedNode = _pleaderNodes[_latchedIndex];
            _TRACE_ASSERT_( platchedNode->NetworkCount() == 2 );
            uint32_t lastSeenAge0 = ( platchedNode->NetworkInfo( 0 )->AgeInTicks) * NodeNetworkInfo::TickPeriod;
            uint32_t lastSeenAge1 = ( platchedNode->NetworkInfo( 1 )->AgeInTicks) * NodeNetworkInfo::TickPeriod;

            if ( ( platchedNode->LeadershipState() != LeadershipState::Active ) &&
                 ( platchedNode->LeadershipState() != LeadershipState::StandDown ) )
            {
                // This unit's latched node is no longer active
                _latchedIndex = _MaximumVesselLeaderNodes;
            }
            else if ( ( lastSeenAge0 > SystemConstraints::LeadershipExpiryTime ) && ( lastSeenAge1 > SystemConstraints::LeadershipExpiryTime ) )
            {
                // This unit's latched node hasn't been heard from for too long on either network
                // Set leadership state to 'Uninitialised' so we don't accidentally re-latch to it
                platchedNode->SetLeadershipState( LeadershipState::Uninitialised );
                _latchedIndex = _MaximumVesselLeaderNodes;
            }
            else
            {
                // We're fine where we are
            }
        }

        // If this unit is not latched to anything now, prefer the Active one, then the StandDown one
        if ( _latchedIndex == _MaximumVesselLeaderNodes )
        {
            for ( uint8_t i = 0; i < _MaximumVesselLeaderNodes; i++ )
            {
                if ( ( _pleaderNodes[i] != nullptr ) && ( _pleaderNodes[i]->LeadershipState() == LeadershipState::Active ) )
                {
                    _latchedIndex = i;
                }
            }
            if ( _latchedIndex == _MaximumVesselLeaderNodes )
            {
                // No Active Leader, try StandDown ones
                for ( uint8_t i = 0; i < _MaximumVesselLeaderNodes; i++ )
                {
                    if ( ( _pleaderNodes[i] != nullptr ) && ( _pleaderNodes[i]->LeadershipState() == LeadershipState::StandDown ) )
                    {
                        _latchedIndex = i;
                    }
                }
            }
        }

        if ( _latchedIndex > _MaximumVesselLeaderNodes )
        {
            // Should never happen
            _DEBUG_ASSERT_( false );
            _latchedIndex = _MaximumVesselLeaderNodes;
        }

        VCUControlNode* platchedNode = nullptr;
        if ( _latchedIndex != _MaximumVesselLeaderNodes )
        {
            platchedNode = _pleaderNodes[_latchedIndex];
        }
        // Note: NodeIsLatchedLeader(nullptr) will return true when we're not latched, false when we are
        return ( pnode == platchedNode );
    }


    void VesselControlUnit::ResetLeaderLatching()
    {
        // Reset Leader latching...
        _latchedIndex = _MaximumVesselLeaderNodes;
        for ( uint8_t i = 0; i < _MaximumVesselLeaderNodes; i++ )
        {
            _pleaderNodes[i] = nullptr;
        }
    }

    VesselControlUnit::VCUControlNode* VesselControlUnit::LatchedLeaderNode()
    {
        if ( _latchedIndex < _MaximumVesselLeaderNodes )
        {
            return _pleaderNodes[_latchedIndex];
        }
        else
        {
            return nullptr;
        }
    }

    void VesselControlUnit::RegisterLeaderNode( VCUControlNode& node )
    {
        bool nodeAddedOrExists = false;

        for ( uint8_t i = 0; i < _MaximumVesselLeaderNodes && !nodeAddedOrExists; i++ )
        {
            if ( _pleaderNodes[i] == nullptr )
            {
                _pleaderNodes[i] = &node;
                nodeAddedOrExists = true;
            }
            else if ( _pleaderNodes[i] == &node)
            {
                nodeAddedOrExists = true;
            }
            else
            {
                // Keep searching... Keep on searching... This search goes on...
            }
        }
        // Check for too many VCUControl Nodes registered!
        _DEBUG_ASSERT_( nodeAddedOrExists );
    }

}
