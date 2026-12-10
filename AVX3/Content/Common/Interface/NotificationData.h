/// A class to hold Data about a Notification.
///

#pragma once

#include <stdint.h>
#include "AVX3Types/Types.h"
#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"

namespace AVX3
{
class NotificationData
{
public:
    enum class NotificationLevel : uint8_t
    {
        None,
        Confirmation,
        Guidance,
        Warning,
        Alarm
    };

    enum class NotificationPriority : uint8_t
    {
        // Special value for when the Notification Priority
        // is waiting for definition from Systems:
        PENDING = 0,
        Highest = 0,
        Lowest = 200,
        // Operator Action Alarms are the most important Alarms as they are there to remind the user
        // that they may not have full control of the vessel due to being in Backup or Local,
        // or to recommend an action to avoid damage to the vessel.
        // We do not want to Alarm with a Safety Critical fault then leave them confused about
        // how they need to act.
        OperatorActionAlarm = Highest,

        // Safety Critical Alarms must always be shown on the screen and stay there,
        // even if raised during otherwise very important and temporary
        // Warnings/Confirmations/Guidances
        // The most important thing for the user to do is to address these Alarms.
        SafetyCriticalAlarm = 25,

        // Operator Critical Guidance must be shown at the expense of everything but
        // Safety Critical Alarms.
        // The most important thing for the user to do is to follow the Guidance,
        // unless there's a Safety Critical Alarm active at the same time.
        OperatorGuidance = 50,

        // Operator Critical Confirmations are shown after the corresponding Guidance,
        // so the Guidance should have been superseded. But just in case the Warning
        // has not been, these have a higher priority.
        OperatorActionConfirmation = 75,

        // Emergency Disengage Warning to be shown before Operator Warnings
        // This is a special case prioritising Emergency Disengage slightly over Warnings
        // to avoid the Emergency Disengage Warning being masked by other warnings
        // that occur when Emergency Disengage is activated
        EmergencyDisengageOperatorWarning = 99,
        // Operator Critical Warnings are shown before Operator Critical Guidance,
        // so need to be a lower priority so they don't come back while the Guidance is active.
        OperatorWarning = 100,

        // There is some "problem" with the system, but not a complete loss of functionality.
        // Higher priority than the Problem and Lost Functionality Alarms
        // as this will force it to be displayed before it Expires, while the Alarms will stick
        // around.
        ProblemWarning = 125,

        // Some really important functionality has been lost - it may be an immediate safety hazard
        LostCriticalFunctionalityAlarm = 150,
        // Some functionality has been lost, but is not an immediate safety hazard
        LostFunctionalityAlarm = 160,

        // There is some "problem" with the system, but not a complete loss of functionality.
        // Lower priority than LostFunctionality Alarm as several problems may combine to cause a
        // loss of functionality.
        ProblemAlarm = 175,

        // And finally, reminders should always defer to all other Notifications
        OperatorReminder = Lowest,

        Invalid = UINT8_MAX
    };

    /// Construct some Notification Data with the given values
    /// The intent is for this to only be used by a NotificationDatabase
    ///
    NotificationData( HamJet::Types::AVX3Types::NotificationID id, NotificationLevel level,
                      NotificationPriority priority, HamJet::Types::AVX3Types::NotificationSound sound ) :
        _id( id ), _level( level ), _priority( priority ), _sound( sound )
    {}

    /// Do whatever needs to be done to modify the NotificationData to match the SubCode given
    ///
    virtual void ProcessSubcode( const HamJet::Models::SystemModels::AVX3::NotificationSubCode& subCode )
    {
        // Do nothing in the base implementation
    }

    /// Get the ID for this Notification
    ///
    HamJet::Types::AVX3Types::NotificationID ID() const { return _id; }

    /// Get the Level for this Notification
    ///
    NotificationLevel Level() const { return _level; }

    /// Get the Priority for this Notification
    ///
    NotificationPriority Priority() const { return _priority; }

    /// Get the Sound this Notification should make
    ///
    HamJet::Types::AVX3Types::NotificationSound Sound() const { return _sound; }

private:
    HamJet::Types::AVX3Types::NotificationID _id;
    NotificationLevel _level;
    NotificationPriority _priority;
    HamJet::Types::AVX3Types::NotificationSound _sound;

};

}
