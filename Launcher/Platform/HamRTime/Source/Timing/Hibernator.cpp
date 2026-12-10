/// A class to handle a boolean state, that allows it to be active for a certain time,
/// then hibernate for a certain time, then become active again.
///

#include "HamRTime/Timing/Hibernator.h"

using namespace HamJet::RTE::Timing;

Hibernator::Hibernator( uint32_t msActive, uint32_t msHibernate ) :
    _msActive( msActive ),
    _msHibernate( msHibernate )
{}

bool Hibernator::Tick( bool value )
{
    if ( value )
    {
        if ( !_activeTimer.IsRunning() && !_hibernateTimer.IsActive() )
        {
            _activeTimer.Start( _msActive );
            _hibernateTimer.Stop();
        }
        else if ( !_hibernateTimer.IsRunning() && !_activeTimer.IsActive() )
        {
            _hibernateTimer.Start( _msHibernate );
            _activeTimer.Stop();
        }
        else
        {
            // Active Timer Is Running and not Hibernating, or
            // Hibernating and not Active, do nothing
        }
    }
    else
    {
        // Reset both timers so that we report not active, and when it becomes active again wake up immediately
        _activeTimer.Stop();
        _hibernateTimer.Stop();
    }

    return ( _activeTimer.IsActive() &&
             !_hibernateTimer.IsActive() );
}
