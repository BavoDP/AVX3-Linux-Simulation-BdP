/// A single notification which is (or is to be) scheduled for indication/display.
/// Notifications may be one of:
///    - Guidance or Confirmation (Information Notification),
///    - Warning or Alarm (Alert Notification).

// Includes

#include "ScheduledNotification.h"
#include "NotificationDatabase.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
void ScheduledNotification::Activate( NotificationData* pnotification,
                                      HamJet::Models::SystemModels::AVX3::NotificationSubCode subCode,
                                      uint8_t triggerID )
{
    _pnotification = pnotification;
    _subCode = subCode;
    _triggerID = triggerID;
    _lastUpdateTimer.Start( _LastUpdateTimeout );
    Start();
}

void ScheduledNotification::Reactivate()
{
    Start();
}

void ScheduledNotification::Retrigger( uint8_t triggerID )
{
    _triggerID = triggerID;
    uint8_t wasShowing = _status.IsShowing;
    Start();
    if ( wasShowing )
    {
        // Restore the showing status, otherwise this notification won't know its being shown
        // and will never expire
        _status.IsShowing = true;
        _minimumDisplayTimer.Start( _MinimumDisplayTime );
    }
}

NotificationData const* ScheduledNotification::Data() const
{
    if ( _pnotification != nullptr )
    {
        _pnotification->ProcessSubcode( _subCode );
    }
    return _pnotification;
}

uint8_t ScheduledNotification::TriggerID() const
{
    if ( _pnotification == nullptr )
    {
        return UINT8_MAX;
    }
    else
    {
        return _triggerID;
    }
}

NotificationData::NotificationPriority ScheduledNotification::Priority() const
{
    if ( _pnotification == nullptr )
    {
        return NotificationData::NotificationPriority::Invalid;
    }
    else
    {
        return _pnotification->Priority();
    }
}

bool ScheduledNotification::ToDisplay() const
{
    return ( ( _displayLevel == ScheduledNotification::DisplayLevel::Information ) ||
             ( _displayLevel == ScheduledNotification::DisplayLevel::Warning ) ||
             ( _displayLevel == ScheduledNotification::DisplayLevel::Alarm ) );
}

bool ScheduledNotification::ToRemove() const
{
    return ( _displayLevel == ScheduledNotification::DisplayLevel::ToRemove );
}

bool ScheduledNotification::IsSilenced() const
{
    return ( _displayLevel == ScheduledNotification::DisplayLevel::SilencedAlarm );
}

bool ScheduledNotification::IsScheduledAlarm() const
{
    return ( _displayLevel == ScheduledNotification::DisplayLevel::Alarm );
}

bool ScheduledNotification::NeedsAcknowledgement() const
{
    return ( ( _displayLevel == DisplayLevel::Alarm ) ||
             ( _displayLevel == DisplayLevel::SilencedAlarm ) );
}

bool ScheduledNotification::IsHealed() const
{
    return _status.IsHealed;
}

bool ScheduledNotification::MinimumDisplayTimeMet() const
{
    return _status.IsMinimumDisplayTimeMet;
}

uint32_t ScheduledNotification::Age() const
{
    return _age;
}

void ScheduledNotification::Show()
{
    _minimumDisplayTimer.Start( _MinimumDisplayTime );
    _status.IsShowing = true;
}

void ScheduledNotification::Hide()
{
    _minimumDisplayTimer.Stop();
    _status.IsShowing = false;
}

void ScheduledNotification::Tick( bool timeoutIsEnabled /*=false*/, uint32_t period /*=50*/ )
{
    _DEBUG_ASSERT_( _pnotification != nullptr );
    // Only tick non-null and non-ToRemove Notifications
    if ( ( _pnotification != nullptr ) && ( _displayLevel != DisplayLevel::ToRemove ) )
    {
        // Never let age (in ms) hit or exceed NoExpiryTime
        if ( _age < ( _NoExpiryTime / period ) )
        {
            _age++;
        }
        if ( _minimumDisplayTimer.IsExpired() )
        {
            _status.IsMinimumDisplayTimeMet = true;
            _minimumDisplayTimer.Stop();
        }

        if ( ( _status.IsMinimumDisplayTimeMet ) &&
             ( _expiryTime != _NoExpiryTime ) &&
             ( _age > ( _expiryTime / period ) ) )
        {
            // This notification is no longer relevant and has already been shown for the minimum time
            Expire();
        }
        else if ( ( !_status.IsShowing ) &&
                  ( _expiryTime != _NoExpiryTime ) &&
                  ( _age > ( ( _expiryTime - _BackgroundEarlyExpiryTime ) / period ) ) )
        {
            // This notification is not Showing, and if shown would expire too soon. Just expire it now.
            Expire();
        }
        else if ( ( _status.IsMinimumDisplayTimeMet ) &&
                  ( _status.IsHealed ) &&
                  ( _pnotification->Level() != NotificationData::NotificationLevel::Alarm ) )
        {
            // This notification has been Healed (and isn't an Alarm so doesn't need to wait to be Acknowledged)
            // Remove immediately
            Remove();
        }
        else if ( timeoutIsEnabled && _lastUpdateTimer.IsExpired() )
        {
            // If it's stopped updating the notification may be in an unpredictable state; Nuke it from orbit (it's the only way to be sure)
            Remove();
        }
        else
        {
            // This Notification has been shown for the Minimum Time, but is still valid
        }
    }
}

void ScheduledNotification::Heal()
{
    if ( _pnotification == nullptr )
    {
        // Can't Heal a null Notification
        _DEBUG_ASSERT_( false );
    }
    else if ( _displayLevel == DisplayLevel::ToRemove )
    {
        // Already scheduled for Removal, do nothing
    }
    else
    {
        _status.IsHealed = true;
        if ( _pnotification->Level() == NotificationData::NotificationLevel::Alarm )
        {
            if ( _displayLevel == DisplayLevel::AcknowledgedAlarm )
            {
                // Immediately remove when Healed, don't Expire
                Remove();
            }
            else
            {
                // Wait for Acknowledgement
            }
        }
        else
        {
            if ( MinimumDisplayTimeMet() )
            {
                // Immediately remove when Healed, don't Expire
                Remove();
            }
            else
            {
                // Wait for Minimum Display Time Met
            }
        }
    }
}

void ScheduledNotification::Silence()
{
    if ( ( _pnotification == nullptr ) || ( _displayLevel == DisplayLevel::ToRemove ) )
    {
        // Can't Silence a null Notification or one that's scheduled for Removal
        _DEBUG_ASSERT_( false );
    }
    else
    {
        if ( _pnotification->Level() == NotificationData::NotificationLevel::Alarm )
        {
            _displayLevel = DisplayLevel::SilencedAlarm;
        }
        else
        {
            // Can't Silence non-Alarm Notifications
            _DEBUG_ASSERT_( false );
        }
    }
}

void ScheduledNotification::Acknowledge()
{
    if ( _pnotification == nullptr  )
    {
        // Can't Acknowledge a null Notification
        _DEBUG_ASSERT_( false );
    }
    else if ( _displayLevel == DisplayLevel::ToRemove )
    {
        // Already scheduled for Removal, do nothing
    }
    else
    {
        if ( _pnotification->Level() == NotificationData::NotificationLevel::Alarm )
        {
            if ( _status.IsHealed )
            {
                // Immediately remove when Acknowledged and Healed, don't Expire
                Remove();
            }
            else
            {
                _displayLevel = DisplayLevel::AcknowledgedAlarm;
            }
        }
        else
        {
            // Non-Alarm Notifications are always "Acknowledged" by virtue of not needing acknowledgement
        }
    }
}

void ScheduledNotification::Remove()
{
    if ( _pnotification == nullptr )
    {
        // Can't Remove a null Notification or one that's already scheduled for Removal
        _DEBUG_ASSERT_( false );
    }
    else
    {
        _displayLevel = DisplayLevel::ToRemove;
    }

}

void ScheduledNotification::Start()
{
    if ( _pnotification == nullptr )
    {
        // No such Notification ID
        _DEBUG_ASSERT_( false );
        _displayLevel = DisplayLevel::ToRemove;
        _expiryTime = _NoExpiryTime;
    }
    else
    {
        switch ( _pnotification->Level() )
        {
            case NotificationData::NotificationLevel::Guidance:
                _displayLevel = DisplayLevel::Information;
                _expiryTime = _GuidanceExpiryTime;
                break;
            case NotificationData::NotificationLevel::Confirmation:
                _displayLevel = DisplayLevel::Information;
                _expiryTime = _ConfirmationExpiryTime;
                break;
            case NotificationData::NotificationLevel::Warning:
                _displayLevel = DisplayLevel::Warning;
                _expiryTime = _WarningExpiryTime;
                break;
            case NotificationData::NotificationLevel::Alarm:
                _displayLevel = DisplayLevel::Alarm;
                // No notification expiry for Alarms: They stay until acknowledged and healed.
                _expiryTime = _NoExpiryTime;
                break;
            default:
                // Not supported Level
                _DEBUG_ASSERT_( false );
                Remove();
                break;
        }
    }

    _minimumDisplayTimer.Stop();
    _age = 0;
    // Start off as not showing, minumum display time not met, and not healed.
    _status.IsShowing = false;
    _status.IsMinimumDisplayTimeMet = false;
    _status.IsHealed = false;

}

void ScheduledNotification::Expire()
{
    if ( _pnotification == nullptr )
    {
        // Can't Expire a null Notification
        _DEBUG_ASSERT_( false );
    }
    else
    {
        _displayLevel = DisplayLevel::Expired;
        _expiryTime = _NoExpiryTime;
        // Note: This Notification will hang around until it is Healed, or Healed and Acknowledged (in the case of Alarms).
    }
}

void ScheduledNotification::Update( bool notificationTimeoutIsEnabled )
{
    if ( notificationTimeoutIsEnabled )
    {
        // Restart the timer with a fresh timeout
        _lastUpdateTimer.Start( _LastUpdateTimeout );
    }
}
