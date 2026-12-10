/// A CombinedControlUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/CombinedControlUnit.h"
#include "SystemModelBase/SetSourcesEnabledVisitor.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

Node* CombinedControlUnit::NodeByNumber( NodeNumber nodeNumber )
{
    switch ( (uint8_t)nodeNumber )
    {
    case 0:
        return &_controlNodeA;
    case 1:
        return &_controlNodeB;
    }
    return nullptr;
}

const Node* CombinedControlUnit::NodeByNumber( NodeNumber nodeNumber ) const
{
    switch ( ( uint8_t )nodeNumber )
    {
    case 0:
        return &_controlNodeA;
    case 1:
        return &_controlNodeB;
    }
    return nullptr;
}


bool CombinedControlUnit::NodeIsLatchedPropulsionLineLeader( const CCUControlNode* pnode )
{
    // Find the current state of the nodes in this unit and see if this unit should stay latched to the node it is currently
    if ( _platchedPropulsionLineLeader != nullptr )
    {
        _TRACE_ASSERT_( _platchedPropulsionLineLeader->NetworkCount() == 2 );
        uint32_t lastSeenAge0 = ( _platchedPropulsionLineLeader->NetworkInfo( 0 )->AgeInTicks ) * NodeNetworkInfo::TickPeriod;
        uint32_t lastSeenAge1 = ( _platchedPropulsionLineLeader->NetworkInfo( 1 )->AgeInTicks ) * NodeNetworkInfo::TickPeriod;
        auto latchedState = _platchedPropulsionLineLeader->LeadershipState();

        if ( ( latchedState != LeadershipState::Active ) && ( latchedState != LeadershipState::StandDown ) &&
             ( latchedState != LeadershipState::Standby ) && ( latchedState != LeadershipState::StandDownReserve ) )
        {
            // This unit's latched node is no longer active
            _platchedPropulsionLineLeader = nullptr;
        }
        // NOTE that 'Standby' and 'Reserve' States are sent at slow-rate, whereas all others are sent at fast-rate.
        // See [Common] AVX3::Leadership::SendLeadershipStatus()
        // The 'Reserve' case has been caught above so we don't need to check for it here.
        else if ( (( latchedState != LeadershipState::Standby ) &&
                        ( lastSeenAge0 > SystemConstraints::LeadershipExpiryTime ) && ( lastSeenAge1 > SystemConstraints::LeadershipExpiryTime )) ||
                  (( lastSeenAge0 > SystemConstraints::SlowRateExpiryTime ) && ( lastSeenAge1 > SystemConstraints::SlowRateExpiryTime )) )
        {
            // This unit's latched node hasn't been heard from for too long on either network
            // Set leadership state to 'Uninitialised' so we don't accidentally re-latch to it
            _platchedPropulsionLineLeader->SetLeadershipState( AVX3Types::LeadershipState::Uninitialised );
            _platchedPropulsionLineLeader = nullptr;
        }
        else
        {
            // We're fine where we are
        }
    }

    // If this unit is not latched to anything now, prefer the Active Node, then the Standby, then the StandDown, and finally the StandDownReserve...
    if ( _platchedPropulsionLineLeader == nullptr )
    {
        if ( _controlNodeA.LeadershipState() == AVX3Types::LeadershipState::Active )
        {
            _platchedPropulsionLineLeader = &_controlNodeA;
        }
        else if ( _controlNodeB.LeadershipState() == AVX3Types::LeadershipState::Active )
        {
            _platchedPropulsionLineLeader = &_controlNodeB;
        }
        else if ( _controlNodeA.LeadershipState() == AVX3Types::LeadershipState::Standby )
        {
            _platchedPropulsionLineLeader = &_controlNodeA;
        }
        else if ( _controlNodeB.LeadershipState() == AVX3Types::LeadershipState::Standby )
        {
            _platchedPropulsionLineLeader = &_controlNodeB;
        }
        else if ( _controlNodeA.LeadershipState() == AVX3Types::LeadershipState::StandDown )
        {
            _platchedPropulsionLineLeader = &_controlNodeA;
        }
        else if ( _controlNodeB.LeadershipState() == AVX3Types::LeadershipState::StandDown )
        {
            _platchedPropulsionLineLeader = &_controlNodeB;
        }
        else if ( _controlNodeA.LeadershipState() == AVX3Types::LeadershipState::StandDownReserve )
        {
            _platchedPropulsionLineLeader = &_controlNodeA;
        }
        else if ( _controlNodeB.LeadershipState() == AVX3Types::LeadershipState::StandDownReserve )
        {
            _platchedPropulsionLineLeader = &_controlNodeB;
        }
        else
        {
            // Nothing good to latch to, leave it nullptr
        }
    }

    // NOTE: NodeIsLatchedPropulsionLineLeader( nullptr ) will return true when we're not latched, false when we are
    return ( pnode == _platchedPropulsionLineLeader );
}


void CombinedControlUnit::SetSourcesEnabled( bool enabled )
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


}
// namespace HamJet::Models::SystemModels::AVX3
