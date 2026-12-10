/// Static class to handle Notifications coming from a ConsoleNotificationController
///

// Includes
#include "ConsoleNotificationManager.h"

#include "Context.h"
#include "ConsoleModelManager.h"
#include "AlarmLamp.h"
#include "Sounder.h"
#include "SDUConsoleButtonMonitor.h"
#include "MembershipManager.h"
#include "SDUConsole.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "AVX3Types/Types.h"

#include "AVX3SystemModel/Caster.h"

// Defines & Macros
using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Types;


// Types

// External Functions & Data

// Global data

// Local data
HamJet::RTE::Timing::ExpiryTimer ConsoleNotificationManager::_displayStartupGraceTimer;
bool ConsoleNotificationManager::_displayIsMissing = false;
bool ConsoleNotificationManager::_inControl = false;
SounderNotificationDatabase ConsoleNotificationManager::_notificationDatabase;
NotificationScheduler ConsoleNotificationManager::_scheduler( _notificationDatabase );
uint_fast8_t ConsoleNotificationManager::_lastSequenceNumber = 0;
NotificationData::NotificationLevel ConsoleNotificationManager::_highestActiveLevel = NotificationData::NotificationLevel::None;
bool ConsoleNotificationManager::_sendingAcknowledgements = false;
bool ConsoleNotificationManager::_sendingFirstAcknowledgement = false;
HamJet::RTE::Timing::ExpiryTimer ConsoleNotificationManager::_leaderLostTimer;

// Constant data

// Local Functions

// Class Implementation

void ConsoleNotificationManager::Init()
{
    _displayStartupGraceTimer.Start( _DisplayStartupGraceTime );
    UpdateAlarmLamp();
}

NotificationData::NotificationLevel ConsoleNotificationManager::HighestActiveLevel()
{
    return _highestActiveLevel;
}

void ConsoleNotificationManager::HandleIndicatedNotificationUpdated( NotificationIndicator& notificationIndicator,
                                                                     const SourceEvents& eventFlags )
{
    // Need to do this even when not Operational, because if not Operational
    // we need to switch to our local scheduler so that alerts can get expired
    if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
    {
        // The DisplayController sources just ticked, so could have expired.
        if ( ( !NotificationIndicatorSourcesAvailable( notificationIndicator ) ) &&
             ( _displayStartupGraceTimer.IsExpired() ) )
        {
            if ( !_displayIsMissing )
            {
                // We just lost the display source. Switch to the local scheduler
                _displayIsMissing = true;
                SetIndicatedNotification( _scheduler.IndicatedNotification() );
            }
        }
        else
        {
            _displayIsMissing = false;
        }
    }
    // We follow the notification from the Display even when not Operational.
    else if ( eventFlags.LatchedSourceUpdated )
    {
        // The source manager ensures that we are only ever passed the correct notification indicator
        if ( NotificationIndicatorSourcesAvailable( notificationIndicator ) )
        {
            _displayIsMissing = false;
            const auto sequenceNumber = notificationIndicator.NotificationSequenceNumber().Latched();
            if ( ( sequenceNumber.has_value() ) &&
                 ( sequenceNumber.value() != _lastSequenceNumber ) )
            {
                _lastSequenceNumber = sequenceNumber.value();
                const auto notificationID = notificationIndicator.IndicatedNotification().Value( AVX3Types::NotificationID::None );
                const NotificationData* pnotification = _notificationDatabase.GetNotification( notificationID );
                SetIndicatedNotification( pnotification );
            }
        }
        else if ( _displayStartupGraceTimer.IsExpired() )
        {
            if ( !_displayIsMissing )
            {
                // We just lost the display source. Switch to the local scheduler
                _displayIsMissing = true;
                SetIndicatedNotification( _scheduler.IndicatedNotification() );
            }
        }
        else
        {
            // No Sources yet, but don't switch to the local scheduler just yet.
        }
    }
    else
    {
        // Unhandled 'status' Flag - do nothing
    }
}

void ConsoleNotificationManager::Tick()
{
    // Don't check the OperatingCondition because we still want to expire notifications
    // even when not Operational

    // Always tick the scheduler to keep it up to date
    bool change = _scheduler.Tick();

    // Action the change from the local scheduler if we're not using the display
    // controller sources
    if ( change && _displayIsMissing )
    {
        SetIndicatedNotification( _scheduler.IndicatedNotification() );
    }

    if ( _sendingAcknowledgements )
    {
        // Send the next Acknowledgement, unless it's nullptr or we've lost control mid-send, or the DisplayController has taken over
        // In any of these cases, and if this is the first Tick of the new cycle, send None
        const ScheduledNotification* pnotification = _scheduler.NextSilencedNotification( _sendingFirstAcknowledgement );
        if ( ( pnotification == nullptr ) ||
             ( _inControl == false ) ||
             ( _displayIsMissing == false ) )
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
        // Only trigger this action if we're operational.
        // Leave the timer expired so if we become Operational without a VCU we'll still trigger it
        // PENDING: Is this possible?
        if ( OperatingConditionManager::IsOperational() )
        {
            _leaderLostTimer.Stop();
            _scheduler.HandleNotificationSourceLost();
            _highestActiveLevel = NotificationData::NotificationLevel::Alarm;
            UpdateAlarmLamp();
        }
    }
}

void ConsoleNotificationManager::StartSendingAcknowledgements()
{
    if ( _sendingAcknowledgements || _sendingFirstAcknowledgement )
    {
        // We shouldn't be still sending Acks when we start the next round!
        _DEBUG_ASSERT_( false );
    }
    else if ( _displayIsMissing )
    {
        if ( OperatingConditionManager::IsOperational() )
        {
            // Let the 50ms tick handle things
            _sendingAcknowledgements = true;
            _sendingFirstAcknowledgement = true;
        }
    }
    else
    {
        // Don't do any Acknowledging when using the DisplayController sources
    }
}

void ConsoleNotificationManager::HandleRemoteNotificationListUpdated( RemoteNotificationController& remoteNotificationController,
                                                                      const SourceEvents& eventFlags )
{
    // Only follow our current Leader, and only update notifications when Operational
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteNotificationController.BoundUnit() ) &&
         OperatingConditionManager::IsOperational() )
    {
        // PENDING: This is inefficient, if the interface provided only the changed/removed item it could have the same
        // functionality with less overhead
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

void ConsoleNotificationManager::HandleRemoteNotificationLevelUpdated( RemoteController& remoteController,
                                                                       const SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    // We don't want to turn the alarm lamp off when this Source Expires as we'll probably be
    // setting _highestActiveLevel to Alarm manually when we handle the loss of our leader.
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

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

    UpdateAlarmLamp();
}

void ConsoleNotificationManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                          AVX3::OperatingConditionSTM::State previous,
                                                                          AVX3::OperatingConditionSTM::State current )
{
    if ( psignallingSTM == nullptr )
    {
        _DEBUG_ASSERT_( true );
    }
    else
    {
        if ( ( psignallingSTM->SubstateOfOperational( previous ) ) &&
             ( !psignallingSTM->SubstateOfOperational( current ) ) )
        {
            // Left Operational. Tell the scheduler to remove all notifications
            _scheduler.HandleLeftOperational();
        }
    }
}

void ConsoleNotificationManager::HandleAlarmButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent )
{
    // Only handle Local events if we're not using the Display Controller for our Notifications
    if ( _displayIsMissing )
    {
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
            const NotificationData* pnotification = _scheduler.IndicatedNotification();
            if ( pnotification == nullptr )
            {
                // Nothing indicated, shouldn't have gotten this event!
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
}

void ConsoleNotificationManager::HandleInControlSetUpdated( RemoteController& remoteController,
                                                            const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        // If we just took control reactivate all silenced notifications
        bool priorInControl = _inControl;
        if ( SDUConsole::NodeRecordExists() )
        {
            if ( const auto inControlSet = remoteController.InControlSetContext().Latched();
                 inControlSet.has_value() )
            {
                _DEBUG_ASSERT_( OperatingConditionManager::IsOperational() );

                _inControl = Context::Matches( inControlSet.value() );
            }
            else
            {
                _inControl = false;
            }
        }
        else
        {
            // Can't be In Control when not bound
            _inControl = false;
        }

        if ( _inControl == true && priorInControl == false )
        {
            _scheduler.ReactivateAllSilencedNotifications();
        }
    }
}

void ConsoleNotificationManager::HandleLeaderFound()
{
    _leaderLostTimer.Stop();
    _scheduler.HandleNotificationSourceFound();
    _highestActiveLevel = NotificationData::NotificationLevel::None;
    UpdateAlarmLamp();
}

void ConsoleNotificationManager::HandleLeaderMissing()
{
    _leaderLostTimer.StartIfNotAlreadyRunning( _LeaderLostExpiryTime );
}

void ConsoleNotificationManager::SetIndicatedNotification( const NotificationData* pnotification )
{
    bool ackAvailable = false;
    AVX3Types::NotificationSound sound = AVX3Types::NotificationSound::Silence;

        // nullptr means no notification
    if ( pnotification != nullptr )
    {
        // If the indicated notification is an alarm, there must be a non-acknowleded/silenced alarm
        // so the AlarmAckOrSilence button is available.
        ackAvailable = ( pnotification->Level() == NotificationData::NotificationLevel::Alarm );
        sound = pnotification->Sound();
    }

    AlarmLamp::SetAlarmAckOrSilenceAvailable( ackAvailable );
    SDUConsoleButtonMonitor::SetAlarmButtonActive( ackAvailable );
    HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: %d", __FUNCTION__, sound );
    Sounder::SetSound( sound );
}

bool ConsoleNotificationManager::NotificationIndicatorSourcesAvailable( NotificationIndicator& notificationIndicator )
{
    return ( notificationIndicator.IndicatedNotification().Latched().has_value() &&
             notificationIndicator.NotificationSequenceNumber().Latched().has_value() );
}

void ConsoleNotificationManager::SendAcknowledgement( const ScheduledNotification* pnotification )
{
    // Default with what to send if given nullptr
    AVX3Types::NotificationID id = HamJet::Types::AVX3Types::NotificationID::None;
    NotificationSubCode subCode;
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

    HamJet::Protocols::AVX3Protocol::AlarmAcknowledge message( id, (AVX3Types::NotificationSubCodeKey)subCode.CreateKey() );

    HamJet::Comms::Network::NetworkService::Send( &message );
}

void ConsoleNotificationManager::UpdateAlarmLamp()
{
    if ( _highestActiveLevel == NotificationData::NotificationLevel::Alarm )
    {
        AlarmLamp::SetAlarmActive( true );
    }
    else
    {
        AlarmLamp::SetAlarmActive( false );
    }
}
