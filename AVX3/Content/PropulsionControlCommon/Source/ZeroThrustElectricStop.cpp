/// State and logic for Zero Thrust Electric Stop.
/// Pulled out from the Hybrid Output Controller for unit testability.
///

#include "ZeroThrustElectricStop.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

using HamJet::Types::HJTypes::TimeInterval;

void ZeroThrustElectricStop::Update( AtZeroThrust atZeroThrust, TimeInterval delay, TimeInterval grace )
{
    if ( !IsInRange( delay ) ||
         ( atZeroThrust == AtZeroThrust::NotApplicable ) ||
         ( atZeroThrust == AtZeroThrust::No ) ||
         ( atZeroThrust == AtZeroThrust::FeedbackOnly ) )
    {
        // Restart, either because the Output is no longer at zero speed, or because we need to turn this feature off.
        // Note that we don't restart if the feedback is disturbed.
        // Always start the restart timer in case we are still in Electric but not in Remote/Direct Surface etc.
        if ( _stopped )
        {
            _stopped = false;
            if ( IsInRange( grace ) )
            {
                _recentlyActiveTimer.Start( Convert::ToInteger( grace, 1000 ) );
            }
        }

        // Cancel any outstanding delay
        _delayTimer.Stop();

    }
    else if ( ( atZeroThrust == AtZeroThrust::Yes ) &&
              !_stopped &&
              !_delayTimer.IsRunning() )
    {
        // We should go to stopped after a delay. Note that even the Feedback must be at Zero Speed to stop.
        _delayTimer.Start( Convert::ToInteger( delay, 1000 ) );
        // Don't cancel any outstanding grace here, we could be at zero-thrust while spinning back up again.
        // Only cancel the grace once we actually stop.
    }
    else
    {
        // We don't need to start or stop, just stay where we are and let whatever timers are running keep ticking
    }

    if ( _delayTimer.IsExpired() )
    {
        _delayTimer.Stop();
        _stopped = true;

        // Cancel any outstanding grace
        _recentlyActiveTimer.Stop();
    }

    if ( _recentlyActiveTimer.IsExpired() )
    {
        _recentlyActiveTimer.Stop();
    }
}
