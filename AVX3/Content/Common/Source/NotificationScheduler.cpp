/// Class to handle adding, ticking and expiring a list of Notifications,
/// while exposing the one Notification that should be indicated.

// Includes
#include "NotificationScheduler.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros
using namespace AVX3;

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

NotificationScheduler::NotificationScheduler( NotificationDatabase& database, bool notificationTimeoutIsEnabled /*=false*/, uint32_t period /*=50*/ ):
    _database( database ),
    _pindicatedNotification( nullptr ),
    _leaderPresent( false ),
    _inhibit(false),
    _silencedNotificationIndex( 0 ),
    _newNotificationIsWaiting( false ),
    _platchedNewNotification( nullptr ),
    _TickPeriod( period ),
    _NotificationTimeoutIsEnabled( notificationTimeoutIsEnabled )

{
    // Go through an add the addresses of all Notifications in our array to our free list
    for ( uint32_t i = 0; i < _MaximumNotificationCount; i++ )
    {
        _freeNotifications.Add( &(_notifications[i]) );
    }
}

bool NotificationScheduler::Tick()
{
    // Tick the list of active Notifications, remove them when they expire,
    // and keep track of the highest active level
    ScheduledNotification* priorNotification = _pindicatedNotification;
    bool notificationChanged = false;
    bool anyActiveNotifications = false;

    // List::RemoveAt shifts all items after the one removed down by one index.
    // Therefore to keep this loop in sync, we need to keep track
    // of how many we've removed and iterate correctly.
    uint32_t activeNotificationCount = _activeNotifications.Count();
    uint32_t removed = 0;
    for ( uint32_t i = 0; i < activeNotificationCount; i++ )
    {
        uint32_t index = ( i - removed );
        ScheduledNotification* pnotification = *_activeNotifications.Item( index );
        if ( pnotification == nullptr )
        {
            // Something is seriously wrong with our activeNotifications List
            _DEBUG_ASSERT_( false );
        }
        else
        {
            // We don't process updates when our Leader isn't present so don't time-out our own internally generated Notification!
            // http://hamctl/trac/ticket/6885
            pnotification->Tick( ( _NotificationTimeoutIsEnabled && _leaderPresent ), _TickPeriod );
            if ( pnotification->ToDisplay() )
            {
                anyActiveNotifications = true;
            }
            else if ( pnotification->ToRemove() )
            {
                _freeNotifications.Add( pnotification );
                if ( pnotification == _pindicatedNotification )
                {
                    _pindicatedNotification = nullptr;
                }
                if ( pnotification == _platchedNewNotification )
                {
                    _platchedNewNotification = nullptr;
                }
                _activeNotifications.RemoveAt( index );
                removed++;
            }
            else
            {
               // Do nothing
            }
        }
    }

    // Find the correct Notification to indicate
    if ( anyActiveNotifications )
    {
        _pindicatedNotification = FindNotificationToDisplay();
        // If there are any active Notifications this should always select one of them!
        _DEBUG_ASSERT_( _pindicatedNotification != nullptr );
    }
    else
    {
        _pindicatedNotification = nullptr;
    }

    if ( priorNotification != _pindicatedNotification )
    {
        if ( priorNotification != nullptr )
        {
            priorNotification->Hide();
        }
        if ( _pindicatedNotification != nullptr )
        {
            _pindicatedNotification->Show();
        }
        notificationChanged = true;
    }
    else
    {
        notificationChanged = false;
    }
    return ( notificationChanged );
}

const NotificationData* NotificationScheduler::IndicatedNotification() const
{
    if ( _pindicatedNotification == nullptr )
    {
        return nullptr;
    }
    else
    {
        _DEBUG_ASSERT_( _pindicatedNotification->Data() != nullptr );
        return _pindicatedNotification->Data();
    }
}

uint32_t NotificationScheduler::ScheduledAlarmCount() const
{
    uint32_t alarmCount = 0;
    for ( uint32_t i = 0; i < _activeNotifications.Count(); i++ )
    {
        ScheduledNotification* pcandidate = *_activeNotifications.Item( i );
        if ( pcandidate->IsScheduledAlarm() )
        {
            alarmCount++;
        }
    }
    return alarmCount;
}

const ScheduledNotification* NotificationScheduler::NextSilencedNotification( bool start )
{
    ScheduledNotification* pnextSilenced = nullptr;
    uint32_t candidateIndex = 0;
    // Go through the list of Active Notifications and find the next one that is locally silenced but not Acknowledged
    if ( start )
    {
        _silencedNotificationIndex = 0;
    }
    for ( uint32_t i = 0; i < _activeNotifications.Count(); i++ )
    {
        ScheduledNotification** pitem = _activeNotifications.Item( i );
        if ( pitem == nullptr )
        {
            // Something is seriously wrong with our activeNotifications List
            _DEBUG_ASSERT_( false );
        }
        else
        {
            ScheduledNotification* pcandidate = *pitem;
            if ( pcandidate == nullptr )
            {
                // Something is seriously wrong with our activeNotifications List
                _DEBUG_ASSERT_( false );
            }
            else
            {
                if ( pcandidate->IsSilenced() )
                {
                    if ( candidateIndex == _silencedNotificationIndex )
                    {
                        // Found the one
                        pnextSilenced = pcandidate;
                        _silencedNotificationIndex++;
                        break;
                    }
                    else
                    {
                        candidateIndex++;
                    }
                }
            }
        }
    }

    return pnextSilenced;
}

HamJet::Models::SystemModels::AVX3::NotificationSubCode NotificationScheduler::IndicatedNotificationSubCode() const
{
    if ( _pindicatedNotification == nullptr )
    {
        // Give them the default SubCode
        return HamJet::Models::SystemModels::AVX3::NotificationSubCode();
    }
    else
    {
        return _pindicatedNotification->SubCode();
    }
}

void NotificationScheduler::UpdateNotification( HamJet::Models::SystemModels::AVX3::NotificationListItem& item )
{
    if ( _leaderPresent == false )
    {
        // Don't accept Updates until NotificationSourceFound is called
    }
    else if ( _inhibit )
    {
        // Don't accept update when inhibiting.
    }
    else if ( item.ID == HamJet::Types::AVX3Types::NotificationID::None )
    {
        // Do nothing
    }
    else
    {
        ScheduledNotification* pnotification = FindNotification( item.ID, item.SubCode );
        // Check if we need to add it
        if ( pnotification != nullptr )
        {
            // Notification already exists, do nothing
        }
        else
        {
            if ( item.Healed && !item.AcknowledgeRequired )
            {
                // Don't add a Notification if it has already been healed and acknowledged.
                // In the best case we missed the Notification when it was relevant,
                // in the worst case the Healed+Acknowledged update has already been called for this Notification,
                // which means if we process it now we'll re-add it!
            }
            else if ( item.Superseded )
            {
                // Don't add a Notification that's been superseded, we'll just remove it immediately
            }
            else
            {
                // Add this as a new notification
                if ( _freeNotifications.IsEmpty() || _activeNotifications.IsFull() )
                {
                    // No more space
                    // PENDING: What to do here?
                }
                else
                {
                    uint32_t lastIndex = _freeNotifications.Count() - 1;
                    ScheduledNotification** pitem = _freeNotifications.Item( lastIndex );
                    if ( pitem == nullptr )
                    {
                        // Something is seriously wrong with our freeNotifications list
                        _DEBUG_ASSERT_( false );
                    }
                    else
                    {
                        pnotification = *pitem;
                        if ( pnotification == nullptr )
                        {
                            // Something is seriously wrong with our freeNotifications list
                            _DEBUG_ASSERT_( false );
                            pnotification = nullptr;
                        }
                        else
                        {
                            NotificationData* pnotificationData = _database.GetNotification( item.ID );
                            if ( pnotificationData == nullptr )
                            {
                                // Failed to get the Notification Data, something is wrong with our database
                                _DEBUG_ASSERT_( false );
                            }
                            else
                            {
                                _freeNotifications.RemoveAt( lastIndex );
                                pnotification->Activate( pnotificationData, item.SubCode, item.TriggerID );
                                // Add the Notification to the List sorted by oldest first
                                _activeNotifications.Add( pnotification );
                                _newNotificationIsWaiting = true;
                                NotificationAdded( *pnotification );
                            }
                        }
                    }
                }
            }
        }

        // Now that the Notification has been added (or not)
        if ( pnotification != nullptr )
        {
            if ( ( pnotification->TriggerID() != item.TriggerID ) ||
                 ( (!item.Healed) && pnotification->IsHealed() ) )
            {
                // Either the trigger ID changed, or the Notification had
                // previously healed but is now un-healed
                //- treat all of these cases as a retrigger
                pnotification->Retrigger( item.TriggerID );
                NotificationRetriggered( *pnotification );
            }
            if ( item.Healed )
            {
                if ( !pnotification->IsHealed() )
                {
                    pnotification->Heal();
                    NotificationHealed( *pnotification );
                }
            }
            if ( !item.AcknowledgeRequired )
            {
                if ( pnotification->NeedsAcknowledgement() )
                {
                    pnotification->Acknowledge();
                    NotificationAcknowledged( *pnotification );
                }
            }
            if ( item.Superseded )
            {
                pnotification->Remove();
                NotificationSuperseded( *pnotification );
            }
            // PENDING: Update any extra states here

            // We just updated the notification, reset its timeout
            pnotification->Update( _NotificationTimeoutIsEnabled );
        }
    }
}

void NotificationScheduler::UpdateNotification( Notification& item )
{
    HamJet::Models::SystemModels::AVX3::NotificationListItem listItem;
    listItem.ID = item.ID;
    listItem.AcknowledgeRequired = item.AcknowledgeRequired;
    listItem.Healed = ( item.State == HamJet::Types::AVX3Types::NotificationState::Healed );
    listItem.Superseded = item.Superseded;
    listItem.SubCode.UnpackKey( item.SubCodeKey );
    listItem.TriggerID = item.Trigger;

    UpdateNotification( listItem );
}

void NotificationScheduler::SilenceIndicatedNotification()
{
    if ( _pindicatedNotification != nullptr )
    {
        if ( _pindicatedNotification->IsScheduledAlarm() )
        {
            if ( _pindicatedNotification->Data()->ID() == HamJet::Types::AVX3Types::NotificationID::AlarmDisplayLeaderLost )
            {
                // We can't Silence this Notification in the normal way because it didn't come from the VCU.
                // If we don't remove it now it will stay in our list forever, and will be sent out in the Acknowledgement message!
                _pindicatedNotification->Remove();
            }
            else
            {
                _pindicatedNotification->Silence();
            }
            NotificationSilenced( *_pindicatedNotification );
        }
        else
        {
            // Can't silence non-Alarm Notifications (or already Silenced/AcknowledgedAlarms)
        }
    }
    else
    {
        // Nothing to Acknowledge
    }
}

void NotificationScheduler::ReactivateAllSilencedNotifications()
{
    for ( uint32_t i = 0; i < _activeNotifications.Count(); i++ )
    {
        ScheduledNotification** pitem = _activeNotifications.Item( i );
        if ( pitem == nullptr )
        {
            // Something is seriously wrong with our activeNotifications List
            _DEBUG_ASSERT_( false );
        }
        else
        {
            ScheduledNotification* pcandidate = *pitem;
            if ( pcandidate == nullptr )
            {
                // Something is seriously wrong with our activeNotifications List
                _DEBUG_ASSERT_( false );
            }
            else
            {
                if ( pcandidate->IsSilenced() )
                {
                    pcandidate->Reactivate();
                    NotificationReactivated( *pcandidate );
                }
                else
                {
                    // Not a Silenced Alarm
                }
            }
        }
    }
}

void NotificationScheduler::HandleNotificationSourceLost()
{
    if ( _leaderPresent == false )
    {
        // We're already handling it, don't do it again
    }
    else
    {
        RemoveAllActiveNotifications();

        // Create the internal Notification
        HamJet::Models::SystemModels::AVX3::NotificationListItem item;
        item.ID = HamJet::Types::AVX3Types::NotificationID::AlarmDisplayLeaderLost;
        item.Healed = false;
        item.AcknowledgeRequired = true;
        item.Superseded = false;
        item.TriggerID = 0;
        // Note use the default NotificationListItem SubCode
        UpdateNotification( item );
        // Set this AFTER calling UpdateNotification
        _leaderPresent = false;
    }
}

void NotificationScheduler::HandleNotificationSourceFound()
{
    if ( _leaderPresent == true )
    {
        // We're already handling it, don't do it again
    }
    else
    {
        HamJet::Models::SystemModels::AVX3::NotificationListItem item;
        item.ID = HamJet::Types::AVX3Types::NotificationID::AlarmDisplayLeaderLost;
        // Note use the default NotificationListItem SubCode
        ScheduledNotification* pnotification = FindNotification( item.ID, item.SubCode );
        if ( pnotification != nullptr )
        {
            // Heal this Notification rather than removing immediately so that the user has to Silence it to get rid of it.
            // It doesn't exist in the VCU so it can never be Acknowledged.
            // We have to check for this ID when we call SilenceIndicatedNotification and Remove rather than Silence it!
            pnotification->Heal();
            NotificationHealed( *pnotification );
        }
        _leaderPresent = true;
    }
}

void NotificationScheduler::HandleLeftOperational()
{
    RemoveAllActiveNotifications();
}

void NotificationScheduler::Inhibit( bool inhibit )
{
    _inhibit = inhibit;
    if ( _inhibit )
    {
        RemoveAllActiveNotifications();
    }
}

void NotificationScheduler::RemoveAllActiveNotifications()
{
    // Don't remove the indicated Notification here, rely on Tick to do it so that there's only one place that
    // the indicated Notification can change (this is important for updating Button functionality in the SDU).

    for ( uint32_t i = 0; i < _activeNotifications.Count(); i++ )
    {
        ScheduledNotification** pitem = _activeNotifications.Item( i );
        if ( pitem == nullptr )
        {
            // Something is seriously wrong with our activeNotifications List
            _DEBUG_ASSERT_( false );
        }
        else
        {
            ScheduledNotification* pcandidate = *pitem;
            if ( pcandidate == nullptr )
            {
                // Something is seriously wrong with our activeNotifications List
                _DEBUG_ASSERT_( false );
            }
            else
            {
                pcandidate->Remove();
                // PENDING: Trigger an event here?
                // We will also be triggering a NotificationAdded on the AlarmDisplayLeaderLost Notification
                // And all the Notifications that were still active should also be Healed (and fire that Trigger) when the Source Expires.
            }
        }
    }
}

ScheduledNotification* NotificationScheduler::FindNotificationToDisplay()
{
    // Select the newest Notification if there is a new one waiting and
    // it hasn't been shown for the MinimumDisplayTime,
    // otherwise show the highest priority.
    ScheduledNotification* pnewestNotification = nullptr;
    ScheduledNotification* phighestPriorityNotification = nullptr;

    // Ensure we keep showing the "newest" Notification from last time until its done,
    if ( ( _platchedNewNotification != nullptr ) &&
         ( _platchedNewNotification->ToDisplay() == false ) )
    {
        _platchedNewNotification = nullptr;
    }

    // Set to non-null if there's one that still needs to be displayed,
    // otherwise nullptr
    // Will only be overwritten if there is a new Notification waiting, in which
    // case we need to latch to that one
    pnewestNotification = _platchedNewNotification;

    for ( uint32_t i = 0; i < _activeNotifications.Count(); i++ )
    {
        ScheduledNotification* pcandidate = *( _activeNotifications.Item( i ) );

        // Only consider candidates we actually want to display
        if ( pcandidate->ToDisplay() )
        {
            if ( _newNotificationIsWaiting )
            {
                // The newest Notification is the last not Expired/Silence/Acknowledged Notification
                pnewestNotification = pcandidate;
            }

            // Note the check for <= rather than < means that if two have the same Priority it will prefer the one which is newer
            // This minimises flicking back and forth when multiple Notifications of the same priority are triggered one after the other.
            if ( ( phighestPriorityNotification == nullptr ) ||
                 ( pcandidate->Priority() <= phighestPriorityNotification->Priority() ) )
            {
                phighestPriorityNotification = pcandidate;
            }
        }
    }

    // Prefer the highest priority unless there's a new one that hasn't been shown yet
    // Either way, there won't be a new waiting Notification after this
    _newNotificationIsWaiting = false;

    if ( ( pnewestNotification != nullptr ) &&
         ( pnewestNotification->MinimumDisplayTimeMet() == false ) )
    {
        _platchedNewNotification = pnewestNotification;
        return pnewestNotification;
    }
    else
    {
        _platchedNewNotification = nullptr;
        return phighestPriorityNotification;
    }
}

ScheduledNotification* NotificationScheduler::FindNotification( HamJet::Types::AVX3Types::NotificationID id,
    HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode ) const
{
    // We're done when we find the matching notification, or the matching Notification doesn't exist
    ScheduledNotification* pnotification = nullptr;
    for ( uint32_t i = 0; i < _activeNotifications.Count(); i++ )
    {
        ScheduledNotification** pitem = _activeNotifications.Item( i );
        if ( pitem == nullptr )
        {
            // Something is seriously wrong with our activeNotifications list
            _DEBUG_ASSERT_( false );
        }
        else
        {
            ScheduledNotification* pcandidate = *pitem;
            if ( pcandidate == nullptr )
            {
                // We found a Notification in our list that is nullptr??
                _DEBUG_ASSERT_( false );
            }
            else
            {
                // Check the ID and subCode
                if ( ( pcandidate->Data()->ID() == id ) &&
                    ( pcandidate->SubCode() == subCode ) )
                {
                    pnotification = pcandidate;
                    break;
                }
                else
                {
                    // Wrong ID or subCode, keep looking
                }
            }
        }
    }
    return pnotification;
}
