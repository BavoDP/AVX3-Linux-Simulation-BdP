/// Generic notification controller.
///

// Includes
#include "NotificationController.h"
#include "OperatingConditionManager.h"
#include "NotificationDatabase.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataUtilities/BitArithmetic.h"

using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Collections;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

Notification const Notification::TooManyNotifications { NotificationID::TooManyNotifications,
                                                        Notification::SubCodeKeyType::Invalid,
                                                        NotificationState::Active,
                                                        NotificationLevel::Warning,
                                                        false };

NotificationController::NotificationController()
    : Status( ErrorNotInitialised ), _cycle( 0 )
{
    Status = ErrorOK;
}


void NotificationController::PollOne()
{
    if ( ErrorNo::ErrorOK == Status )
    {
        // Only update and send notifications when Operational
        if ( OperatingConditionManager::IsOperational() )
        {
            bool changed = Update();

            // Don't care if it doesn't succeed, retry it next time.
            (void)Announce( changed );
        }
    }
}

bool NotificationList::NotificationMatch( const Notification& notification, const uint64_t& keyToMatch )
{
    return (notification.ID == (NotificationID)(keyToMatch >> 32)) && (notification.SubCodeKey == (keyToMatch & 0x00000000FFFFFFFF));
}

bool NotificationList::NotificationMatch( const Notification& notification, const NotificationID& id, const Notification::SubCodeKeyType& subCodeKey )
{
    return ( notification.ID == id ) && ( notification.SubCodeKey == subCodeKey );
}

bool NotificationList::NotificationMatch( const Notification& notification, const NotificationID& idToMatch )
{
    return ( notification.ID == idToMatch );
}

bool NotificationController::HasActiveNotification( const NotificationList& list )
{
    for ( uint_fast8_t i = 0; i < list.Count(); i++ )
    {
        Notification* pnotification = list.Item( i );

        if ( pnotification != nullptr )
        {
            if ( ( pnotification->State == NotificationState::Active ) ||
                 ( pnotification->State == NotificationState::Reactivated ) )
            {
                return true;
            }
        }
    }

    return false;
}

uint32_t NotificationController::ActiveNotificationCount( const NotificationList& list )
{
    uint32_t count = 0;
    for ( uint_fast8_t i = 0; i < list.Count(); i++ )
    {
        Notification* pnotification = list.Item( i );

        if ( pnotification != nullptr )
        {
            if ( ( pnotification->State == NotificationState::Active ) ||
                 ( pnotification->State == NotificationState::Reactivated ) )
            {
                count++;
            }
        }
    }

    return count;
}

bool NotificationController::HasActiveAlarm( const NotificationList& list )
{
    for ( uint_fast8_t i = 0; i < list.Count(); i++ )
    {
        Notification* pnotification = list.Item( i );

        if ( pnotification != nullptr )
        {
            if ( pnotification->Level == NotificationLevel::Alarm )
            {
                if ( pnotification->Superseded == false )
                {
                    if ( ( pnotification->State == NotificationState::Active ) ||
                         ( pnotification->State == NotificationState::Reactivated ) ||
                         ( ( pnotification->AcknowledgeRequired == true ) && ( pnotification->State == NotificationState::Healed ) ) )
                    {

                        return true;
                    }
                    else
                    {
                        // Not Active, keep looking
                    }
                }
                else
                {
                    // This has been superseded, keep looking
                }
            }
            else
            {
                // Not an Alarm, keep looking
            }
        }
    }

    return false;
}

bool NotificationController::HasActiveWarning( const NotificationList& list )
{
    for ( uint_fast8_t i = 0; i < list.Count(); i++ )
    {
        Notification* pnotification = list.Item( i );

        if ( pnotification != nullptr )
        {
            if ( pnotification->Level == NotificationLevel::Warning )
            {
                if ( pnotification->Superseded == false )
                {
                    // Note: Warnings always have AcknowledgeRequired as false so a Healed Warning will never be active
                    if ( ( pnotification->State == NotificationState::Active ) ||
                         ( pnotification->State == NotificationState::Reactivated ) ||
                         ( pnotification->AcknowledgeRequired == true && pnotification->State == NotificationState::Healed ) )
                    {

                        return true;
                    }
                    else
                    {
                        // Not Active, keep looking
                    }
                }
                else
                {
                    // This has been superseded, keep looking
                }
            }
            else
            {
                // Not a Warning, keep looking
            }
        }
    }

    return false;
}

bool NotificationController::UpdateList( NotificationList& list, const NotificationMapItem* pmap, uint32_t count, uint32_t skip /*= 0*/ )
{
    // 'Changed' means that SOMETHING is different in the list - it may be multiple somethings...
    bool changed = false;
    bool alreadyHadTooManyNotifications = false;

    // Clear the Too Many Notifications notification in case the notification that was causing it is no longer present (which we have no record of).
    // If that (or any other) notification is present then it will be re-added
    Notification* ptooManyNotifications = list.Find( NotificationID::TooManyNotifications );
    if ( ptooManyNotifications != nullptr )
    {
        // Already found this item and nothing else could have removed it
        (void)list.Remove( *ptooManyNotifications );
        ptooManyNotifications = nullptr;

        // Don't treat removing the TooManyNotifications notification as a change.
        alreadyHadTooManyNotifications = true;
    }

    // Check states of all possible notifications
    for ( uint_fast8_t i = skip; i < (count + skip); i++ )
    {
        NotificationID id = pmap[i].ID;

        // Cycle through all the possible sources of this Notification ID
        bool moreToCheck;
        do
        {
            // It is important that these defaults be maintained, the IsPresent function can then depend on only needing
            // to set these true, and can leave them false otherwise.
            bool isActive = false;
            bool isSuperseded = false;
            Notification::SubCodeKeyType subCodeKey = Notification::SubCodeKeyType::None;
            bool isAckRequired = false;
            bool hasRetriggered = false;

            moreToCheck = (pmap[i].IsPresent)( isActive, subCodeKey, isSuperseded, isAckRequired, hasRetriggered );
            // Check if the notification was present in the List...
            Notification* pnotification = list.Find( id, subCodeKey );

            if ( isActive )
            {
                // Notification ACTIVE - Was it already in the List?
                if ( pnotification == nullptr )
                {
                    // No - add it now...
                    bool acknowledgeRequired = isAckRequired && !isSuperseded;
                    Notification newNotification( id,
                                                  subCodeKey,
                                                  NotificationState::Active,
                                                  pmap[i].Level,
                                                  acknowledgeRequired );
                    newNotification.Superseded = isSuperseded;
                    changed = AddToList( list, newNotification, !alreadyHadTooManyNotifications );
                }
                else
                {
                    // Active Notification that was already in the list - update...
                    if ( isSuperseded && !pnotification->Superseded )
                    {
                        Trace::WriteLineIf( _Trace, "%s Superseding Notification! (%d:%04X)", __FUNCTION__, id, subCodeKey );

                        pnotification->Superseded = true;
                        pnotification->AcknowledgeRequired = false;
                        changed = true;
                    }

                    if ( !isSuperseded && pnotification->Superseded )
                    {
                        // Notification is no longer superseded - show notification again
                        Trace::WriteLineIf( _Trace, "%s Notification is no longer superseded! (%d:%04X)", __FUNCTION__, id, subCodeKey );
                        pnotification->Superseded = false;
                        changed = true;
                    }

                    if ( hasRetriggered || ( pnotification->State == NotificationState::Healed ) )
                    {
                        Trace::WriteLineIf( _Trace, "%s Reactivating Notification! (%d:%04X)", __FUNCTION__, id, subCodeKey );

                        pnotification->State = NotificationState::Reactivated;
                        pnotification->Trigger++;
                        pnotification->Superseded = isSuperseded;
                        pnotification->AcknowledgeRequired = isAckRequired;
                        changed = true;
                    }
                }
            }
            else
            {
                // Notification INACTIVE - Was it previously in the List?
                if ( pnotification != nullptr )
                {
                    // Yes - Has it changed it's mind about needing an Acknowledgement?
                    if ( !isAckRequired  && pnotification->AcknowledgeRequired )
                    {
                        Trace::WriteLineIf( _Trace, "%s Self Acknowledged Notification! (%d:%04X)", __FUNCTION__, id, subCodeKey );

                        pnotification->AcknowledgeRequired = false;
                        // Lock the notification into the list until it has announced with the change to AcknowledgeRequired
                        pnotification->IsLockedInNotificationList = true;

                        changed = true;
                    }

                    // Not Active = 'Healed'
                    if ( pnotification->State != NotificationState::Healed )
                    {
                        Trace::WriteLineIf( _Trace, "%s Healing Notification! (%d:%04X)", __FUNCTION__, id, subCodeKey );

                        pnotification->State = NotificationState::Healed;
                        changed = true;
                    }
                }
                else
                {
                    // Notification wasn't present before and isn't present now, do nothing
                }
            }
        } while ( moreToCheck );
    }

    // NOTE: We don't heal the Too Many Notificaitons notification. Rationale being there is already a lot wrong with the
    //       system a lingering notification makes little difference. Should it be added consider Reactivating as well.

    return changed;
}

bool NotificationController::UpdateList( NotificationList& list, const NotificationGeneratorsVec& generators )
{
    // We're updating the passed NotificationList from a collection of NotificationGenerators. A NotificationGenerator
    // will only return active Notfications, so we can only identify a Notification as inactive by its absence in
    // the generator. For this reason, we need to keep a list of active Notifications that we've seen during generation
    // so that we can traverse the NotificationList afterwards and Heal any Notifications that we didn't see.
    //
    // We make the assumption that this NotificationList only contains generated Notifications. If a list were passed
    // that would contain both INotificationGenerator generated Notifications AND NotificationMap generated Notifications,
    // then we'd erroneously heal the map ones.
    bool changed = false;

    FixedSizeVector<Notification, MaximumNotificationCountPerList> activeNotifications;

    for ( const auto& iter : generators )
    {
        // Iterate over the generator, yielding (optionally populated) Notifications.
        for ( auto generated : iter.Item() )
        {
            if ( generated.has_value() )
            {
                Notification& notification = generated.value();

                // Make sure we don't add duplicates to the active list, as we're size limited by the max Notification count.
                auto* pexistingActive = std::find_if( activeNotifications.begin(), activeNotifications.end(),
                                                      [&]( const Notification& active )
                {
                    return NotificationList::NotificationMatch( notification, active.ID, active.SubCodeKey );
                } );
                if ( pexistingActive == activeNotifications.end() )
                {
                    activeNotifications.Add( notification );

                    // We don't allow duplicates in the NotificationList, so check if this already exists
                    Notification* pexisting = list.Find( notification.ID, notification.SubCodeKey );
                    if ( pexisting == nullptr )
                    {
                        // This is a new Notification, set its state to Active.
                        notification.State = NotificationState::Active;

                        // Pass true here so that the last Notification to be added (which is TooManyNotifications) also triggers an announcement.
                        constexpr bool treatTooManyAsChanged = true;
                        if ( AddToList( list, notification, treatTooManyAsChanged ) )
                        {
                            changed = true;
                        }
                    }
                }

                // PENDING: We currently do not support setting Notifications to NotificationState::Reactivated from an
                // INotificationGenerator. To mimic the existing implementation we'd need to find the existing Notification
                // in the list and increment the trigger count.
            }
        }
    }

    // Heal any in the existing list that the generators didn't report as active.
    for ( uint_fast8_t i = 0; i < list.Count(); ++i )
    {
        // We assume that the passed NotificationList only contains generated Notifications. So we can iterate through
        // again and heal any that were not returned by the generator.
        auto* existingInList = list.Item( i );
        if ( existingInList->State != NotificationState::Healed )
        {
            auto* pactive = std::find_if( activeNotifications.begin(), activeNotifications.end(),
                                         [&]( const Notification& active )
            {
                return NotificationList::NotificationMatch( *existingInList, active.ID, active.SubCodeKey );
            } );
            if ( pactive == activeNotifications.end() )
            {
                Trace::WriteLineIf( _Trace, "%s Healing Notification! (%d:%04X)",
                                    __FUNCTION__,
                                    existingInList->ID,
                                    existingInList->SubCodeKey );
                existingInList->State = NotificationState::Healed;
                changed = true;
            }
        }
    }

    return changed;
}


void NotificationController::CleanUpList( NotificationList& list )
{
    // Sent last id, check if anything needs removing/updating
    // Remove last to first as removing moves items up the list
    for ( uint_fast8_t i = list.Count(); i > 0; i-- )
    {
        Notification* pnotification = list.Item( i - 1 );

        if ( ( pnotification != nullptr ) && ( !pnotification->IsLockedInNotificationList ) )
        {
            if ( ( pnotification->Superseded || !pnotification->AcknowledgeRequired ) && ( pnotification->State == NotificationState::Healed ) )
            {
                // Already found this item and nothing else could have removed it
                Trace::WriteLineIf( _Trace, "%s Removing Notification! (%d:%04X)",
                                    __FUNCTION__, pnotification->ID, pnotification->SubCodeKey );
                (void)list.Remove( *pnotification );
            }
            else
            {
                // Do nothing, leave it as it is
            }
        }
        else
        {
            // Do nothing
        }
    }
}

bool NotificationController::AddToList( NotificationList& list, const Notification& notification, bool treatTooManyAsChange )
{
    bool changed = false;

    Notification newNotification( notification );
    newNotification.AcknowledgeRequired = notification.AcknowledgeRequired && !notification.Superseded;

    if ( list.RemainingCount() == 1 )
    {
        // Only have one remaining notification, use it for Too Many Notifications instead
        // Too Many Notifications does not have a sub code and user acknowledgement is not required
        newNotification = Notification::TooManyNotifications;
        newNotification.AcknowledgeRequired = false;
        newNotification.Level = NotificationLevel::Warning;
        newNotification.State = NotificationState::Active;
    }

    if ( !list.IsFull() )
    {
        Trace::WriteLineIf( _Trace, "%s Adding Notification! (%d:%04X)", __FUNCTION__, newNotification.ID, newNotification.SubCodeKey );

        // Already checked list is not full
        (void)list.Add( newNotification );

        // Filter out re-adding of the TooManyNotifications notification
        if ( ( newNotification.ID != NotificationID::TooManyNotifications ) || treatTooManyAsChange )
        {
            changed = true;
        }
    }
    else
    {
        // Do nothing
    }

    return changed;
}

void NotificationList::ClearAndReset()
{
    Clear();
    _startupDelayTimer.Start( _startupDelay );
}

Notification* NotificationList::Find( uint64_t notificationKey ) const
{
    return List::Find( NotificationMatch, notificationKey );
}

Notification* NotificationList::Find( NotificationID id ) const
{
    return List::Find( NotificationMatch, id );
}

Notification* NotificationList::Find( NotificationID id, Notification::SubCodeKeyType subCode ) const
{
    return List::Find( NotificationMatch, id, subCode );
}

bool NotificationList::HasTooManyNotifications() const
{
    return Find( NotificationID::TooManyNotifications ) != nullptr;
}

std::optional<NotificationList::NotificationStaticData> MapBasedNotificationList::FindNotificationStaticData( NotificationID id ) const
{
    // PENDING: The MapBased implementation gets the level and IsActionDriven data from the map. If we had IsActionDriven in the
    // NotificationDatabase then we could look everything up there instead.
    auto* pmapItem = FindMapItem( id );
    if ( pmapItem != nullptr )
    {
        return { { pmapItem->Level, pmapItem->IsActionDriven } };
    }
    return std::nullopt;
}

const NotificationMapItem* MapBasedNotificationList::FindMapItem( NotificationID id ) const
{
    for ( uint32_t i = 0; i < _notificationMapCount; i++ )
    {
        const auto* mapItem = &_pnotificationMap[i];
        if ( mapItem->ID == id )
        {
            return mapItem;
        }
    }
    return nullptr;
}

std::optional<NotificationList::NotificationStaticData> GeneratorBasedNotificationList::FindNotificationStaticData( NotificationID id ) const
{
    // The Generator based implementation gets the level from the NotificationDatabase.
    auto* plevel = StaticMap<NotificationID, NotificationLevel>::Find(
        NotificationDatabase::NotificationLevelMap,
        std::size( NotificationDatabase::NotificationLevelMap ),
        id );

    if ( plevel != nullptr )
    {
        // For Generated Notifications, we currently require that IsActionDriven is false because this information is
        // not stored in the database. Ideally it should be.
        constexpr bool isActionDriven = false;
        return { { *plevel, isActionDriven } };
    }
    return std::nullopt;
}
