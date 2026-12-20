/// Local Notification Manager
///
/// Maintains the NotificationScheduler for the LCULocal Node.
/// It is called by the class in charge of controlling notifications when the Notification List is updated.
///

// Includes
#include "LinuxLocalNotificationManager.h"
#include "LocalNotificationController.h"
#include "Sounder.h"
#include "LCULocalControlButtonMonitor.h"
//#include "LocalDisplayManager.h"
#include "LinuxLocalAvailabilityManager.h"
#include "LocalNotificationIDTextMap.h"
#include "SummaryNotificationData.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "AVX3Types/Types.h"
#include "HamRTime/Utilities/StringHelper.h"

using namespace AVX3;
using namespace HamJet::Types;


// Local data
LocalNotificationDatabase LocalNotificationManager::_notificationDatabase;
NotificationScheduler LocalNotificationManager::_scheduler( _notificationDatabase );
char LocalNotificationManager::_indicatedNotificationText[SummaryNotificationData::MaximumSummaryTextLength];


// Class Implementation

void LocalNotificationManager::Init()
{
    // I AM THE NOTIFICATION SOURCE!!!!
    _scheduler.HandleNotificationSourceFound();
}

void LocalNotificationManager::Tick()
{
    // So that we don't continuously un-mute when in Local,
    // keep track of the state here so we only do it once.
    static bool isMuted = false;

    // Don't check the OperatingCondition because we still want to expire notifications
    // even when not Operational

    // Always tick the scheduler to keep it up to date
    bool change = _scheduler.Tick();

    if ( change )
    {
        const auto* pnotificationToIndicate = _scheduler.IndicatedNotification();
        SetIndicatedNotification( pnotificationToIndicate, pnotificationToIndicate != nullptr ? _scheduler.IndicatedNotificationSubCode()
                                                                                              : HamJet::Models::SystemModels::AVX3::NotificationSubCode{} );
        isMuted = false;
    }

    if ( LocalAvailabilityManager::RequestingLocal() )
    {
        // Re-start Continuous Notification Sounds if they were muted and we've entered Local since then.
        if ( ( isMuted ) &&
             ( _scheduler.IndicatedNotification() != nullptr ) &&
             ( _scheduler.IndicatedNotification()->Sound() == AVX3Types::NotificationSound::Continuous ) )
        {
            Sounder::SetSound( AVX3Types::NotificationSound::Continuous );
        }
        // Whether we re-started or not, we're now no longer muted
        isMuted = false;
    }
    else if ( ( !isMuted ) &&
              ( _scheduler.IndicatedScheduledNotification() != nullptr ) &&
              ( _scheduler.IndicatedScheduledNotification()->Age() > _MaximumUnattendedSounderTicks ) )
    {
        // Note that SetIndicatedNotification will re-enable the Sounder for us automatically on a change of Notification.
        Sounder::SetSound( AVX3Types::NotificationSound::Silence );
        isMuted = true;
    }
    else
    {
        // Not Requesting Local, but there's no Notification to mute, or the Notification that exists
        // has not been around for long enough. Do nothing.
    }
}

uint32_t LocalNotificationManager::ScheduledAlarmCount()
{
    return _scheduler.ScheduledAlarmCount();
}

void LocalNotificationManager::HandleLocalNotificationListUpdated( const PrevailingNotificationList& prevailingNotifications )
{
    // Only update notifications when Operational
    if ( OperatingConditionManager::IsOperational() )
    {
        // PENDING: This is inefficient, if the interface provided only the changed/removed item it could have the same
        // functionality with less overhead
        for ( uint_fast8_t i = 0; i < prevailingNotifications.Count(); i++ )
        {
            Notification *pnotification = prevailingNotifications.Item( i );

            if ( pnotification != nullptr )
            {
                _scheduler.UpdateNotification( *pnotification );
            }
        }
    }
}

void LocalNotificationManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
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

void LocalNotificationManager::HandleAlarmButtonEvent( HJTypes::ButtonEvent buttonEvent )
{
    bool pressed = false;
    switch ( buttonEvent )
    {
    case HJTypes::ButtonEvent::ShortPress:
    case HJTypes::ButtonEvent::LongPress:
        // Count a short or a long press as a press
        pressed = true;
        break;
    case HJTypes::ButtonEvent::Held:
    case HJTypes::ButtonEvent::None:
    case HJTypes::ButtonEvent::Pressed:
    case HJTypes::ButtonEvent::Stuck:
    case HJTypes::ButtonEvent::Unstuck:
    case HJTypes::ButtonEvent::Invalid:
    default:
        // Do nothing
        pressed = false;
        break;
    }
    if ( pressed )
    {
        const ScheduledNotification* pnotification = _scheduler.IndicatedScheduledNotification();
        if ( pnotification == nullptr || pnotification->Data() == nullptr )
        {
            // Nothing indicated, shouldn't have gotten this event!
            _DEBUG_ASSERT_( false );
        }
        else if ( pnotification->Data()->Level() != NotificationData::NotificationLevel::Alarm )
        {
            // Notification isn't an Alarm, shouldn't have gotten this event!
            _DEBUG_ASSERT_( false );
        }
        else
        {
            // All valid, Silence the Notification
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "LocalNotificationManager Silencing Notification %s",
                                                          AVX3Types::ToString( pnotification->Data()->ID() ) );
            _scheduler.SilenceIndicatedNotification();
            LocalNotificationController::AcknowledgeNotification( pnotification->Data()->ID(), pnotification->SubCode().CreateKey() );
        }
    }
}

NotificationData::NotificationLevel LocalNotificationManager::GetNotificationLevel( HamJet::Types::AVX3Types::NotificationID id )
{
    NotificationData* pdata = static_cast<NotificationData*>( _notificationDatabase.GetNotification( id ) );
    if ( pdata != nullptr )
    {
        return pdata->Level();
    }
    else
    {
        return NotificationData::NotificationLevel::None;
    }
}

void LocalNotificationManager::SetIndicatedNotification( const NotificationData* pnotification, HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode )
{
    AVX3Types::NotificationSound sound = AVX3Types::NotificationSound::Silence;
    bool ackAvailable = false;

    if ( pnotification == nullptr )
    {
        // nullptr means no notification
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "LocalNotificationManager Set No Notification" );
    }
    else
    {
        // If the indicated notification is an alarm, there must be a non-acknowledged/silenced alarm
        // so the AlarmAckOrSilence button is available.
        if ( pnotification->Level() == NotificationData::NotificationLevel::Alarm )
        {
            ackAvailable = true;
            sound = pnotification->Sound();
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "LocalNotificationManager Set ALARM %s",
                                                          AVX3Types::ToString( pnotification->ID() ) );
        }
        else if ( pnotification->Level() == NotificationData::NotificationLevel::Warning )
        {
            // It's a warning so should auto-ack
            ackAvailable = false;
            sound = pnotification->Sound();
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "LocalNotificationManager Set WARNING %s",
                                                          AVX3Types::ToString( pnotification->ID() ) );
        }
        else
        {
            // Not an Alarm or Warning - not interested
            HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "LocalNotificationManager Irrelevant Notification %s",
                                                          AVX3Types::ToString( pnotification->ID() ) );
        }
    }

    LCULocalControlButtonMonitor::SetAlarmButtonActive( ackAvailable );
    Sounder::SetSound( sound );
    if ( pnotification == nullptr )
    {
        //LocalDisplayManager::ClearActiveAlarm();
        //LocalDisplayManager::ClearActiveWarning();
    }
    else
    {
        SummaryNotificationData summary( pnotification->ID(), pnotification->Level(),
                                         LocalNotificationIDTextMap::GetLocalNotificationIDText( pnotification->ID() ) );
        summary.ProcessSubcode( subCode );

        if ( pnotification->Level() == NotificationData::NotificationLevel::Alarm )
        {
            // The Alarm Overlay Screen only holds a pointer to the text so we need to copy the Summary string into somewhere persistent...
            HamJet::RTE::Utilities::StringHelper::Copy( _indicatedNotificationText, SummaryNotificationData::MaximumSummaryTextLength, summary.Summary() );
            //LocalDisplayManager::SetActiveAlarm( _indicatedNotificationText, "" );
        }
        else if ( pnotification->Level() == NotificationData::NotificationLevel::Warning )
        {
            // The Warning Overlay Screen only holds a pointer to the text so we need to copy the Summary string into somewhere persistent...
            HamJet::RTE::Utilities::StringHelper::Copy( _indicatedNotificationText, SummaryNotificationData::MaximumSummaryTextLength, summary.Summary() );
            //LocalDisplayManager::SetActiveWarning( _indicatedNotificationText, "" );
        }
        else
        {
            // Ignore - not worth getting out of bed for...
    }
}
}
