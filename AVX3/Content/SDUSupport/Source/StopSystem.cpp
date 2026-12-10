/// The Support Operation to Stop the System
///

// Includes
#include "StopSystem.h"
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
StopSystem::StopSystem( ManualMembership* pmembership ) :
    _pmembership( pmembership ),
    _skip( false )
{
    Trace::WriteLine( __FUNCTION__ );
    if ( _pmembership != nullptr )
    {
        if ( _pmembership->LeaderNode() != nullptr )
        {
            // Keep Overridden
            _pmembership->Override();
            // Try to stop the System
            _pmembership->Stop();
        }
        else
        {
            // No leader, skip.
            _skip = true;
        }
    }
}

StopSystem::~StopSystem()
{
    Trace::WriteLine( __FUNCTION__ );
}

PercentageShort StopSystem::Poll()
{
    if ( _pmembership == nullptr )
    {
        return PercentageShort::Error;
    }

    PercentageShort progress;
    if ( !_skip )
    {
        // Keep Overridden and Stopped
        _pmembership->Override();
        _pmembership->Stop();

        auto nodeIsStoppedLambda = []( const Node& node ) -> bool
        {
            return ( ( node.FirstPresentNetworkInfo() == nullptr ) || node.IsStopped() );
        };
        Function<bool, const Node&> nodeIsStopped( nodeIsStoppedLambda );

        progress = Progress( NodeTracker::Count( nodeIsStopped ), NodeTracker::NodeCount() );
    }
    else
    {
        progress = PercentageShort::OK;
    }

    Trace::WriteLineIf( _Trace || !IsInRange( progress ), "%s: %u %s", __FUNCTION__, progress.BaseValue(), PercentageShort::ToString( progress ) );
    return progress;
}
