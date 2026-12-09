/// Display Notification Manager
///
/// Maintains the NotificationScheduler for the SDUDisplay Node.
/// Keeps classes up to date with the current state of Notifications.
/// Sends messages to control the SDUConsole node.
/// Handles source updates from the RemoteNotificationController and the DisplayInputController.

// Includes
#include "DisplayNotificationManager.h"

#include "DisplayModelManager.h"
#include "MembershipManager.h"
#include "DisplayButtonManager.h"
#include "SDUDisplay.h"
#include "SDUDisplayInControlTracker.h"

#include "AVX3SystemModel/Layout/Source/ListSource.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;

namespace AVX3
{

// Local data
DisplayNotificationDatabase DisplayNotificationManager::_notificationDatabase;
NotificationScheduler DisplayNotificationManager::_scheduler( _notificationDatabase, true );
NotificationData::NotificationLevel DisplayNotificationManager::_highestActiveLevel = NotificationData::NotificationLevel::None;
bool DisplayNotificationManager::_sendingAcknowledgements = false;
bool DisplayNotificationManager::_sendingFirstAcknowledgement = false;
HamJet::RTE::Timing::ExpiryTimer DisplayNotificationManager::_leaderLostTimer;

// Class Implementation
void DisplayNotificationManager::Init()
{
    // Nothing to do
}

void DisplayNotificationManager::Tick()
{
    // Always tick and update buttons / triggers, because if there is an
    // alarm on when we become non-Operational we still need to turn it off
    // when it expires.
    bool change = _scheduler.Tick();
    if ( change )
    {
        UpdateButtons();
        // Pull the trigger so that the StatusReporter sends the new indicated notification and any changes to the buttons
        IndicatedNotificationChanged();
    }

    if ( _sendingAcknowledgements )
    {
        // Send the next Acknowledgement, unless it's nullptr or we've lost control mid-send
        // In any of these cases, and if this is the first Tick of the new cycle, send None
        const ScheduledNotification* pnotification = _scheduler.NextSilencedNotification( _sendingFirstAcknowledgement );
        if ( ( pnotification == nullptr ) || ( SDUDisplayInControlTracker::IsInControl() == false ) )
        {
            _sendingAcknowledgements = false;
            if ( _sendingFirstAcknowledgement )
            {
                // We can't acknowledge anything but we've been told to start sending
                // Just send NotificationID::None to keep the source from expiring
                SendAcknowledgement( nullptr );
            }
        }
        else
        {
            SendAcknowledgement( pnotification );
        }
        _sendingFirstAcknowledgement = false;
    }

    if ( _leaderLostTimer.IsExpired() )
    {
        // Only trigger this action if we're Operational.
        // Leave the timer expired so if we become Operational without a VCU we'll still trigger it
        // PENDING: Is this possible?
        if ( OperatingConditionManager::IsOperational() )
        {
            _leaderLostTimer.Stop();
            _scheduler.HandleNotificationSourceLost();
            _highestActiveLevel = NotificationData::NotificationLevel::Alarm;
        }
    }
}

void DisplayNotificationManager::StartSendingAcknowledgements()
{
    if ( _sendingAcknowledgements || _sendingFirstAcknowledgement )
    {
        // We shouldn't be still sending Acks when we start the next round!
        _DEBUG_ASSERT_( false );
    }
    else if ( OperatingConditionManager::IsOperational() )
    {
        // Let the 50ms tick handle things
        _sendingAcknowledgements = true;
        _sendingFirstAcknowledgement = true;
    }
    else
    {
        // Not operational. Do nothing.
    }
}

const DisplayNotificationData* DisplayNotificationManager::IndicatedNotification()
{
    return static_cast<const DisplayNotificationData*>( _scheduler.IndicatedNotification() );
}

uint32_t DisplayNotificationManager::ScheduledAlarmCount()
{
    return _scheduler.ScheduledAlarmCount();
}

HamJet::Models::SystemModels::AVX3::NotificationSubCode DisplayNotificationManager::IndicatedNotificationSubCode()
{
    return _scheduler.IndicatedNotificationSubCode();
}

NotificationData::NotificationLevel DisplayNotificationManager::HighestActiveLevel()
{
    return _highestActiveLevel;
}

void DisplayNotificationManager::HandleRemoteNotificationListUpdated( RemoteNotificationController& remoteNotificationController,
                                                                      const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    // Don't check status because a single item in the list could have expired.
    if ( !MembershipManager::IsLastSeenLeader( *remoteNotificationController.BoundUnit() ) )
    {
        return;
    }

    // Only update notifications when Operational
    if ( OperatingConditionManager::IsOperational() )
    {
        // PENDING: This is inefficient, if the interface provided only the changed/removed item it could have the same functionality
        // with less overhead
        for ( uint_fast8_t i = 0; i < remoteNotificationController.NotificationList().Value().Count(); i++ )
        {
            NotificationListItem* pitem = remoteNotificationController.NotificationList().Value().Item( i );
            if ( pitem != nullptr )
            {
                _scheduler.UpdateNotification( *pitem );
            }
        }
    }
}

void DisplayNotificationManager::HandleRemoteNotificationLevelUpdated( RemoteController& remoteController,
                                                                       const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }
    // We don't want to turn the alarm lamp off when this Source Expires as we'll probably
    // be setting _highestActiveLevel to Alarm manually when we handle the loss of our leader.

    if ( remoteController.AlarmPresent().Equals( true ) )
    {
        _highestActiveLevel = NotificationData::NotificationLevel::Alarm;
    }
    else if ( remoteController.WarningPresent().Equals( true ) )
    {
        _highestActiveLevel = NotificationData::NotificationLevel::Warning;
    }
    else
    {
        _highestActiveLevel = NotificationData::NotificationLevel::None;
    }

}

void DisplayNotificationManager::HandleAlarmButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    // Don't process Button Events when not Operational.
    // PENDING - this will mean you can't silence an alarm if you lose comms - you just have
    // to wait a few seconds for it to expire.
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }
    bool pressed = false;
    switch ( buttonEvent )
    {
        case HamJet::Types::HJTypes::ButtonEvent::ShortPress:
        case HamJet::Types::HJTypes::ButtonEvent::LongPress:
            // Count a short or a long press as a press
            pressed = true;
            break;
        case HamJet::Types::HJTypes::ButtonEvent::Held:
        case HamJet::Types::HJTypes::ButtonEvent::None:
        case HamJet::Types::HJTypes::ButtonEvent::Pressed:
        case HamJet::Types::HJTypes::ButtonEvent::Stuck:
        case HamJet::Types::HJTypes::ButtonEvent::Unstuck:
        case HamJet::Types::HJTypes::ButtonEvent::Invalid:
        default:
            // Do nothing
            pressed = false;
            break;
    }
    if ( pressed )
    {
        const DisplayNotificationData* pnotification = IndicatedNotification();
        if ( pnotification == nullptr )
        {
            // Nothing on screen, shouldn't have gotten this event!
            _DEBUG_ASSERT_( false );
        }
        else if ( pnotification->Level() != NotificationData::NotificationLevel::Alarm )
        {
            // Notification isn't an Alarm, shouldn't have gotten this event!
            _DEBUG_ASSERT_( false );
        }
        else
        {
            // All valid, Silence the Notification
            _scheduler.SilenceIndicatedNotification();
        }
    }
}

void DisplayNotificationManager::HandleInControlStateChanged( bool inControl )
{
    // If we just took control reactivate all silenced notifications
    if ( inControl == true )
    {
        _scheduler.ReactivateAllSilencedNotifications();
    }
}

void DisplayNotificationManager::HandleLeaderFound()
{
    _leaderLostTimer.Stop();
    _scheduler.HandleNotificationSourceFound();
    _highestActiveLevel = NotificationData::NotificationLevel::None;
}

void DisplayNotificationManager::HandleLeaderMissing()
{
    _leaderLostTimer.StartIfNotAlreadyRunning( _LeaderLostExpiryTime );
}

void DisplayNotificationManager::HandleMainAreaInBackupScreen( bool inBackupScreen )
{
    //Ticket 7842 - SDU based backup: Backup confirmation screen must remain as topmost screen in display
    // When in Backup Screen, inhibit the scheduler.
    _scheduler.Inhibit( inBackupScreen );
}

/// Has attribute Handler(OperatingConditionSTMStateChanged, Function)
///
void DisplayNotificationManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
    AVX3::OperatingConditionSTM::State previous, AVX3::OperatingConditionSTM::State current )
{
    if ( psignallingSTM == nullptr )
    {
        _DEBUG_ASSERT_( true );
    }
    else
    {
        if ( ( psignallingSTM->SubstateOfOperational( previous ) ) && ( !psignallingSTM->SubstateOfOperational( current ) ) )
        {
            // Left Operational. Tell the scheduler to remove all notifications
            _scheduler.HandleLeftOperational();
        }
    }
}

const char* DisplayNotificationManager::GetNotificationSummary( HamJet::Types::AVX3Types::NotificationID id,
                                                                NotificationSubCode subCode )
{
    DisplayNotificationData* pdata = static_cast<DisplayNotificationData*>( _notificationDatabase.GetNotification( id ) );
    if ( pdata != nullptr )
    {
        pdata->ProcessSubcode( subCode );
        return pdata->Summary();
    }
    else
    {
        return nullptr;
    }
}

NotificationData::NotificationLevel DisplayNotificationManager::GetNotificationLevel( HamJet::Types::AVX3Types::NotificationID id )
{
    DisplayNotificationData* pdata = static_cast<DisplayNotificationData*>( _notificationDatabase.GetNotification( id ) );
    if ( pdata != nullptr )
    {
        return pdata->Level();
    }
    else
    {
        return NotificationData::NotificationLevel::None;
    }
}

void DisplayNotificationManager::UpdateButtons()
{
    DisplayButtonManager::Authority authority = DisplayButtonManager::Authority::NotificationManager;

    const DisplayNotificationData* pnotification = IndicatedNotification();
    if ( pnotification != nullptr )
    {
        // Exert our authority to turn off all buttons except the ones we want active when a Notification is active.
        // This will only turn off buttons whose functionality has been requested by a class with lower authority
        for ( uint32_t i = 0; i < DisplayButtonManager::TotalButtonCount; i++ )
        {
            // Set the button function of the NavUp and NavDown to Illumination Control, all others to None
            DisplayButtonManager::Button button = static_cast<DisplayButtonManager::Button>( i );
            if ( button == DisplayButtonManager::Button::NavUpButton )
            {
                DisplayButtonManager::SetButtonFunction( button, DisplayButtonManager::Function::IlluminationUp, authority );
            }
            else if ( button == DisplayButtonManager::Button::NavDownButton )
            {
                DisplayButtonManager::SetButtonFunction( button, DisplayButtonManager::Function::IlluminationDown, authority );
            }
            else
            {
                DisplayButtonManager::SetButtonFunction( button, DisplayButtonManager::Function::None, authority );
            }
        }

        if ( pnotification->Level() == NotificationData::NotificationLevel::Alarm )
        {
            // The Alarm Ack/Silence button is only available if the current Notification is an Alarm
            // As we set it to None just above, this will lock the Button when the Notification changes!
            DisplayButtonManager::SetButtonFunction( DisplayButtonManager::Button::AlarmButton,
                                                     DisplayButtonManager::Function::AlarmAcknowledge,
                                                                    authority );
            // The virtual Associated Alarm button gets the same treatment
            DisplayButtonManager::SetButtonFunction( DisplayButtonManager::Button::AssociatedAlarmButton,
                                                     DisplayButtonManager::Function::AlarmAcknowledge,
                                                     authority );
        }
    }
    else
    {
        // Allow other classes to use buttons for whatever they like
        for ( uint32_t i = 0; i < DisplayButtonManager::TotalButtonCount; i++ )
        {
            DisplayButtonManager::Button button = static_cast<DisplayButtonManager::Button>( i );
            DisplayButtonManager::ReleaseAuthority( button, authority );
        }
    }

    // Don't call ButtonManager::ButtonAvailabilityChanged here as caller always calls IndicatedNotificationChanged
    // which will cause the SDUDisplayStatus to be sent, and we don't want it to be sent twice.
    // If the Indicated Notification and Button Availability are ever split into separate messages, we will need
    // to add a trigger call in here.
}

void DisplayNotificationManager::SendAcknowledgement( const ScheduledNotification* pnotification )
{
    // Default with what to send if given nullptr
    HamJet::Types::AVX3Types::NotificationID id = HamJet::Types::AVX3Types::NotificationID::None;
    HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode;
    if ( pnotification == nullptr )
    {
        // Send NotificationID::None with the default SubCode
    }
    else
    {
        const NotificationData* pdata = pnotification->Data();
        if ( pdata != nullptr )
        {
            id = pdata->ID();
        }
        subCode = pnotification->SubCode();
    }
    HamJet::Protocols::AVX3Protocol::AlarmAcknowledge message( id, (HamJet::Types::AVX3Types::NotificationSubCodeKey )subCode.CreateKey() );

    HamJet::Comms::Network::NetworkService::Send( &message );
}

}
