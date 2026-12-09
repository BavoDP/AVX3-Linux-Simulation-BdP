/// The Support Operation to Override the System
///

// Includes
#include "OverrideSystem.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::SystemAccess::AVX3;

// Class Implementation
OverrideSystem::OverrideSystem( ManualMembership* pmembership ) :
    _pmembership( pmembership ),
    _skip( false )
{
    Trace::WriteLine( __FUNCTION__ );

    if ( _pmembership != nullptr )
    {
        if ( _pmembership->LeaderNode() != nullptr )
        {
            _pmembership->MimicActiveSystemKey();
            // Start overriding the system
            _pmembership->Override();
        }
        else
        {
            // No leader, skip.
            _skip = true;
        }
    }
}

OverrideSystem::~OverrideSystem()
{
    Trace::WriteLine( __FUNCTION__ );
}

PercentageShort OverrideSystem::Poll()
{
    if ( _pmembership == nullptr )
    {
        return PercentageShort::Error;
    }

    PercentageShort progress;
    if ( !_skip )
    {
        // Keep overridden
        _pmembership->Override();

        // Not checking validity of System Key here as we might have a brand new leader
        // which normally has the Key::None.
        auto nodeIsOverriddenLambda = [] ( const Node& node ) -> bool
        {
            return ( ( node.FirstPresentNetworkInfo() == nullptr ) || node.IsOverridden() );
        };

        Function<bool, const Node&> nodeIsOverridden( nodeIsOverriddenLambda );
        uint32_t overriddenNodeCount = NodeTracker::Count( nodeIsOverridden );

        progress = Progress( overriddenNodeCount, NodeTracker::NodeCount() );
    }
    else
    {
        progress = PercentageShort::OK;
    }

    Trace::WriteLineIf( _Trace || !IsInRange( progress ), "%s: %u %s", __FUNCTION__, progress.BaseValue(), PercentageShort::ToString( progress ) );
    return progress;
}
