/// A PropulsionControlUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/PropulsionControlUnit.h"
#include "AVX3SystemModel/Layout/Area/Area.h"

using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    Node* PropulsionControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_propulsionLineNodeA;
        case 1:
            return &_propulsionLineNodeB;
        case 2:
            return &_backupControlNode;
        }
        return nullptr;
    }

    const Node* PropulsionControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_propulsionLineNodeA;
        case 1:
            return &_propulsionLineNodeB;
        case 2:
            return &_backupControlNode;
        }
        return nullptr;
    }

    AVX3::SharedGearboxInput* PropulsionControlUnit::SharedGearboxInput( HJTypes::AreaIndex areaIndex,
                                                                         HJTypes::ControlStationIndex controlStationIndex ) const
    {
        AVX3::SharedGearboxInput* pmatchingInput = nullptr;

        for ( uint_fast8_t i = 0; ( i < _sharedGearboxInputs.Count() ) && ( pmatchingInput == nullptr ); i++ )
        {
            const AVX3::SharedGearboxInput& sharedGearboxInput = _sharedGearboxInputs.Item( i );

            if ( ( sharedGearboxInput.ParentControlStation()->Index() == controlStationIndex ) &&
                 ( sharedGearboxInput.ParentControlStation()->AreaIndex() == areaIndex) )
            {
                // Cast-away the 'const' at the last moment - the key thing is that the this* of this PropulsionControlUnit is 'const' - not
                // the resulting SharedGearboxInput...
                pmatchingInput = const_cast<AVX3::SharedGearboxInput*>( &sharedGearboxInput );
            }
        }
        return pmatchingInput;
    }


    bool PropulsionControlUnit::NodeIsLatchedLeader( const PCUPropulsionLineNode* pnode )
    {
        // Find the current state of the nodes in this unit and see if this unit should stay latched to the node it is currently
        if ( _platchedPropulsionLineNode != nullptr )
        {
            _TRACE_ASSERT_( _platchedPropulsionLineNode->NetworkCount() == 2 );
            uint32_t lastSeenAge0 = ( _platchedPropulsionLineNode->NetworkInfo( 0 )->AgeInTicks ) * NodeNetworkInfo::TickPeriod;
            uint32_t lastSeenAge1 = ( _platchedPropulsionLineNode->NetworkInfo( 1 )->AgeInTicks ) * NodeNetworkInfo::TickPeriod;

            if ( ( _platchedPropulsionLineNode->LeadershipState() != AVX3Types::LeadershipState::Active ) &&
                 ( _platchedPropulsionLineNode->LeadershipState() != AVX3Types::LeadershipState::StandDown ) )
            {
                // This unit's latched node is no longer active
                _platchedPropulsionLineNode = nullptr;
            }
            else if ( lastSeenAge0 > SystemConstraints::LeadershipExpiryTime &&
                      lastSeenAge1 > SystemConstraints::LeadershipExpiryTime )
            {
                // This unit's latched node hasn't been heard from for too long on either network
                // Set leadership state to 'Uninitialised' so we don't accidentally re-latch to it
                _platchedPropulsionLineNode->SetLeadershipState( AVX3Types::LeadershipState::Uninitialised );
                _platchedPropulsionLineNode = nullptr;
            }
            else
            {
                // We're fine where we are
            }
        }

        // If this unit is not latched to anything now, prefer the active one, then the StandDown one
        if ( _platchedPropulsionLineNode == nullptr )
        {
            if ( _propulsionLineNodeA.LeadershipState() == AVX3Types::LeadershipState::Active )
            {
                _platchedPropulsionLineNode = &_propulsionLineNodeA;
            }
            else if ( _propulsionLineNodeB.LeadershipState() == AVX3Types::LeadershipState::Active )
            {
                _platchedPropulsionLineNode = &_propulsionLineNodeB;
            }
            else if ( _propulsionLineNodeA.LeadershipState() == AVX3Types::LeadershipState::StandDown )
            {
                _platchedPropulsionLineNode = &_propulsionLineNodeA;
            }
            else if ( _propulsionLineNodeB.LeadershipState() == AVX3Types::LeadershipState::StandDown )
            {
                _platchedPropulsionLineNode = &_propulsionLineNodeB;
            }
            else
            {
                // Nothing good to latch to, leave it nullptr
            }
        }

        // Note: NodeIsLatchedLeader(nullptr) will return true when we're not latched, false when we are
        return ( pnode == _platchedPropulsionLineNode );
    }

}
// namespace HamJet::Models::SystemModels::AVX3
