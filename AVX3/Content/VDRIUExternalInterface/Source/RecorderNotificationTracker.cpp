/// A static class to track active notifications
///
///

// Includes
#include "RecorderNotificationTracker.h"

#include "MembershipManager.h"
#include "OperatingConditionManager.h"

#include "AVX3SystemModel/Layout/Source/ListSourceItems.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"

#include "HJHAL/HAL.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Drivers;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

RecorderNotificationTracker::TrackedNotificationList RecorderNotificationTracker::_trackedNotificationList;
SummaryNotificationDatabase RecorderNotificationTracker::_notificationDatabase;

// Constant data

// Local Functions

// Class Implementation

void RecorderNotificationTracker::HandleNewNodeRecordLoaded()
{
    // Clears the list
    _trackedNotificationList.Clear();
}

const RecorderNotificationTracker::TimeTrackedNotification* RecorderNotificationTracker::NextActiveNotification( const TimeTrackedNotification* pprevious /*=nullptr*/ )
{
    const TimeTrackedNotification* pnotification = pprevious;

    // Look for the next active notification!
    bool foundNotification = false;
    for ( uint32_t i = 0; i < _trackedNotificationList.Count() && !foundNotification; i++ )
    {
        pnotification = NextNotification( pnotification );
        foundNotification = ( ( pnotification != nullptr ) && pnotification->Active );
    }

    return foundNotification ? pnotification : nullptr;
}

const RecorderNotificationTracker::TimeTrackedNotification* RecorderNotificationTracker::NextNotification( const TimeTrackedNotification* pprevious )
{
    TimeTrackedNotification* pnotification = nullptr;
    if ( pprevious == nullptr )
    {
        // Get the VERY FIRST notification (if any)
        pnotification = _trackedNotificationList.Item(0);
    }
    else
    {
        int32_t index = _trackedNotificationList.IndexOf( *pprevious );
        if ( index == TrackedNotificationList::NotFound )
        {
            // Default to nullptr
        }
        else if ( index + 1 < (int32_t)_trackedNotificationList.Count() )
        {
            pnotification = _trackedNotificationList.Item( index + 1 );
        }
        else
        {
            // Going off the list. Back to the start.
            pnotification = _trackedNotificationList.Item( 0 );
        }
    }

    return pnotification;
}

const RecorderNotificationTracker::TimeTrackedNotification* RecorderNotificationTracker::PreviousActiveNotification( const TimeTrackedNotification* pnotification )
{
    const TimeTrackedNotification* pprevious = pnotification;

    // Look for the previous active notification!
    bool foundNotification = false;
    for ( uint32_t i = 0; i < _trackedNotificationList.Count() && !foundNotification; i++ )
    {
        pprevious = PreviousNotification( pprevious );
        foundNotification = ( ( pprevious != nullptr ) && pprevious->Active );
    }

    return foundNotification ? pprevious : nullptr;
}

const RecorderNotificationTracker::TimeTrackedNotification* RecorderNotificationTracker::PreviousNotification( const TimeTrackedNotification* pnotification /*=nullptr*/ )
{
    TimeTrackedNotification* pprevious = nullptr;
    if ( pnotification == nullptr )
    {
        // Get the VERY FIRST notification (if any)
        pprevious = _trackedNotificationList.Item( 0 );
    }
    else
    {
        int32_t index = _trackedNotificationList.IndexOf( *pnotification );
        if ( index == TrackedNotificationList::NotFound )
        {
            // Default to nullptr
        }
        else if ( index == 0 )
        {
            // Beginning of the list. Wrap to the end
            pprevious = _trackedNotificationList.Item( _trackedNotificationList.Count() - 1 );
        }
        else
        {
            pprevious = _trackedNotificationList.Item( index - 1 );
        }
    }

    return pprevious;
}

const char* RecorderNotificationTracker::GetNotificationSummary( NotificationID id, NotificationSubCode subCode )
{
    if ( auto* pdata = static_cast<SummaryNotificationData*>( _notificationDatabase.GetNotification( id ) );
         pdata != nullptr )
    {
        pdata->ProcessSubcode( subCode );
        return pdata->Summary();
    }
    else
    {
        return nullptr;
    }
}

void RecorderNotificationTracker::HandleRemoteNotificationListUpdated( RemoteNotificationController& remoteNotificationController,
                                                                       const SourceEvents& eventFlags )
{
    if ( MembershipManager::IsLastSeenLeader( *remoteNotificationController.BoundUnit() ) )
    {
        // Only update notifications when we're Operational
        if ( OperatingConditionManager::IsOperational() )
        {
            for ( uint_fast8_t i = 0; ( i < remoteNotificationController.NotificationList().Value().Count() ); i++ )
            {
                NotificationListItem* pnotification = remoteNotificationController.NotificationList().Value().Item( i );

                // Is this a real notification?
                if ( pnotification != nullptr && pnotification->ID != NotificationID::None )
                {
                    SummaryNotificationData* pdata =
                                    static_cast< SummaryNotificationData* >( _notificationDatabase.GetNotification( pnotification->ID ) );

                    if ( pdata != nullptr &&
                         // PENDING: Trunk: This is hard-coded for Waiatoto only. A parameter to control this is desired.
                         ( ( pdata->Level() == NotificationData::NotificationLevel::Alarm ) ||
                           ( pdata->Level() == NotificationData::NotificationLevel::Warning ) ||
                           ( pdata->Level() == NotificationData::NotificationLevel::Confirmation ) ) )
                    {
                        TimeTrackedNotification* ptrackedNotification = _trackedNotificationList.Count() > 0 ?
                                                                        _trackedNotificationList.Find( MatchNotificationIDAndSubCode, *pnotification ) :
                                                                        nullptr;

                        bool active = ( !pnotification->Healed && !pnotification->Superseded );
                        bool acked = !pnotification->AcknowledgeRequired;
                        if ( ptrackedNotification == nullptr )
                        {
                            // Not on the list. Must be new.
                            // Track the notification if active!
                            if ( active )
                            {
                                TimeTrackedNotification newNotification;
                                newNotification.ID = pnotification->ID;
                                newNotification.SubCode = pnotification->SubCode;
                                newNotification.Acknowledged = acked;
                                newNotification.Active = true;

                                UnixTime unixTime( UnixTime::Error );
                                CentiSeconds centiSeconds( CentiSeconds::Error );
                                HAL::Time( unixTime, centiSeconds );
                                newNotification.LastChangedUnixTime = unixTime;
                                newNotification.LastChangedCentiSecond = centiSeconds;

                                _trackedNotificationList.Add( newNotification );

                                // Notify
                                ptrackedNotification = _trackedNotificationList.Item( _trackedNotificationList.Count() - 1 );
                                TrackedNotificationUpdated( *ptrackedNotification );
                            }
                        }
                        else
                        {
                            // Already tracked. Anything changed?
                            if ( ( ptrackedNotification->Acknowledged != acked ) || ( ptrackedNotification->Active != active ) )
                            {
                                ptrackedNotification->Acknowledged = acked;
                                ptrackedNotification->Active = active;

                                UnixTime unixTime( UnixTime::Error );
                                CentiSeconds centiSeconds( CentiSeconds::Error );
                                HAL::Time( unixTime, centiSeconds);
                                ptrackedNotification->LastChangedUnixTime = unixTime;
                                ptrackedNotification->LastChangedCentiSecond = centiSeconds;

                                // Notify
                                TrackedNotificationUpdated( *ptrackedNotification );

                                // Not active and has been ack'ed. Stop tracking.
                                if ( !active && acked )
                                {
                                    // Notify before removing
                                    TrackedNotificationBeingRemoved( *ptrackedNotification );
                                    _trackedNotificationList.Remove( *ptrackedNotification );
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

bool RecorderNotificationTracker::MatchNotificationIDAndSubCode( const TimeTrackedNotification& item,
                                                                 const NotificationListItem& notification )
{
    return ( item.ID == notification.ID ) && ( item.SubCode == notification.SubCode );
}

void RecorderNotificationTracker::HandleSystemTimeUpdated()
{
    // We have an valid time! Update
    UnixTime unixTime;
    CentiSeconds centiSeconds;
    if ( HAL::Time( unixTime, centiSeconds ) )
    {
        for ( uint32_t i = 0; i < _trackedNotificationList.Count(); i++ )
        {
            TimeTrackedNotification* ptimeTrackedNotification = _trackedNotificationList.Item( i );
            if ( ptimeTrackedNotification != nullptr )
            {
                if ( !IsInRange( ptimeTrackedNotification->LastChangedUnixTime ) ||
                     !IsInRange( ptimeTrackedNotification->LastChangedCentiSecond ) )
                {
                    ptimeTrackedNotification->LastChangedUnixTime = unixTime;
                    ptimeTrackedNotification->LastChangedCentiSecond = centiSeconds;
                }
            }
        }
    }
}