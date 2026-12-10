/// Tracks whether the control-set this SDUDisplay is part of is in-control
///

#include "SDUDisplayInControlTracker.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "Context.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;

bool SDUDisplayInControlTracker::_inControl = false;

void SDUDisplayInControlTracker::HandleInControlSetUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }
    bool priorInControl = _inControl;

    if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
         inControlSet.has_value() )
    {
        _DEBUG_ASSERT_( !eventFlags.LatchedSourceUpdated || OperatingConditionManager::IsOperational() );

        _inControl = Context::Matches( inControlSet.value() );
    }
    else
    {
        _inControl = false;
    }

    if ( _inControl != priorInControl )
    {
        InControlStateChanged( _inControl );
    }
}
