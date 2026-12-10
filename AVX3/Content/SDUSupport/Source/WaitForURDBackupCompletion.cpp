/// The Support Operation to wait for URD backup completion on all SDUs
///

// Includes
#include "WaitForURDBackupCompletion.h"
#include "MembershipManager.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Diagnostics;


// Class Implementation

WaitForURDBackupCompletion::WaitForURDBackupCompletion( ManualMembership* pmembership ) :
    _pmembership( pmembership )
{
    Trace::WriteLine( __FUNCTION__ );

    // Keep Overridden and Stopped
    if ( ( _pmembership != nullptr ) &&
         ( _pmembership->LeaderNode() != nullptr ) &&
         ( _pmembership->LeaderNode()->FirstPresentNetworkInfo() != nullptr ) )
    {
        _pmembership->Override();
        _pmembership->Stop();
    }
}

WaitForURDBackupCompletion::~WaitForURDBackupCompletion()
{
    Trace::WriteLine( __FUNCTION__ );
    // All done
    if ( _pmembership != nullptr )
    {
        _pmembership->Relinquish();
    }
}

PercentageShort WaitForURDBackupCompletion::Poll()
{
    PercentageShort progress = PercentageShort::Minimum;
    if ( ( _pmembership == nullptr ) || !_pmembership->IsStopped() ||
         ( _pmembership->LeaderNode() == nullptr ) || ( _pmembership->LeaderNode()->FirstPresentNetworkInfo() == nullptr ) )
    {
        progress = PercentageShort::Error;
    }
    else
    {
        // Keep Overridden and Stopped
        _pmembership->Override();
        _pmembership->Stop();

        NodeTracker::FindNodeCriteria *findURDFaultSDUDisplay =
            [] ( const Node& node )
        {
            return ( ( node.Type() == AVX3Types::AppType::SDUDisplayNode ) &&
                     node.FaultIsPresent( AVX3Types::SDUDisplayFaultFlagID::InvalidUnitReplacementData ) );
        };

        // All clear
        if ( auto* pnode = NodeTracker::Find( findURDFaultSDUDisplay );
             pnode == nullptr )
        {
            progress = PercentageShort::OK;
        }
    }

    Trace::WriteLineIf( _Trace || !IsInRange( progress ), "%s: %u %s", __FUNCTION__, progress.BaseValue(), PercentageShort::ToString( progress ) );
    return progress;
}