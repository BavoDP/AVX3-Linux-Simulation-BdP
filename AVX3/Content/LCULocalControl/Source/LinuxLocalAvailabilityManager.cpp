/// Local Availability Manager
///
/// Analogous to the Backup Availability Manager, but much simpler as Local is always available.
/// It requires 2-step activation.
///
/// @file LocalAvailabilityManager.cpp
/// @date 14/12/2018
///

// Includes
#include "LinuxLocalAvailabilityManager.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
//#include "LocalDisplayManager.h"

#include "HamRTime/Diagnostics/Debug.h"

using AVX3::LocalAvailabilityManager;
using HamJet::Types::HJTypes::ButtonEvent;

bool LocalAvailabilityManager::_requestingLocal = false;
HamJet::RTE::Timing::ExpiryTimer LocalAvailabilityManager::_awaitingConfirmationTimer;

void LocalAvailabilityManager::HandleOnOffButtonEvent( ButtonEvent buttonEvent )
{
    if ( !OperatingConditionManager::IsOperational() )
    {
        // Never turn on local when not operational, and turn it off if it's on somehow
        if ( _requestingLocal )
        {
            SetRequestingLocal( false );
        }
        return;
    }

    if ( ( buttonEvent == ButtonEvent::ShortPress ) ||
         ( buttonEvent == ButtonEvent::LongPress ) )
    {
        if ( RequestingLocal() )
        {
            // Turn off immediately
            SetRequestingLocal( false );
        }
        else
        {
            // Start waiting for confirmation.
            RequestLocalConfirmation();
        }
    }
}

void LocalAvailabilityManager::HandleSelectButtonPress()
{
    if ( !OperatingConditionManager::IsOperational() )
    {
        // Never turn on local when not operational, and turn it off if it's on somehow
        if ( _requestingLocal )
        {
            SetRequestingLocal( false );
        }
        return;
    }

    if ( _awaitingConfirmationTimer.IsRunning() )
    {
        // We got confirmation
        SetRequestingLocal( true );
        StopAwaitingConfirmation();
    }
    else
    {
        // Ignore, we weren't waiting for confirmation.
        // In fact, this button press shouldn't reach here when
        // we are not waiting for confirmation.
        _DEBUG_ASSERT_( false );
    }
}

void LocalAvailabilityManager::HandleEscapeButtonPress()
{
    if ( _awaitingConfirmationTimer.IsRunning() )
    {
        // Cancel the wait for confirmation
        StopAwaitingConfirmation();
    }
    else
    {
        // Ignore, we weren't waiting for confirmation.
        // In fact, this button press shouldn't reach here when
        // we are not waiting for confirmation.
        _DEBUG_ASSERT_( false );
    }
}

void LocalAvailabilityManager::CheckUserConfirmationExpiry()
{
    if ( _awaitingConfirmationTimer.IsExpired() )
    {
        StopAwaitingConfirmation();
    }
}

void LocalAvailabilityManager::RequestLocalConfirmation()
{
    // Start waiting for confirmation.

    // Reset the timer even if it's already running
    _awaitingConfirmationTimer.Start( _ConfirmationWaitTime );
    //LocalDisplayManager::SetActiveConfirmation( "Entering Local", "Press ENTER to confirm",
    //                                            HandleSelectButtonPress, HandleEscapeButtonPress );
}

void LocalAvailabilityManager::StopAwaitingConfirmation()
{
    // Stop the timer and clear the confirmation display
    _awaitingConfirmationTimer.Stop();
    //LocalDisplayManager::ClearActiveConfirmation();
}

void LocalAvailabilityManager::SetRequestingLocal( bool request )
{
    _requestingLocal = request;

    // When in 'Local' the PCU follows the LCU's overridden and stopped states ... so we shouldn't follow the PCU's!
    MembershipManager::SetIsFollowingLeader( !_requestingLocal );

    RequestingLocalChanged();
}
