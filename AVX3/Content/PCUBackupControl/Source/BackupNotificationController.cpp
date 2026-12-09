/// Backup specific notification controlling.
///
/// Backup notifications are solely derived from Backup,
/// Propulsion Line and Local Errors from the same Location.
/// The notification list is not announced in any way (i.e. not
/// communicated on the bus).
///
/// @file BackupNotificationController.cpp
/// @date 18/01/2017
///

// Includes
#include "BackupNotificationController.h"
#include "LeadershipManager.h"

#include "AVX3Types/Types.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

BackupNotificationController::BackupNotificationController() :
    NotificationController(),
    _notifications( 0, _NotificationMap, _NotificationMapCount )
{}

void BackupNotificationController::Poll()
{
    if ( Exists() )
    {
        Instance().PollOne();
    }
}

bool BackupNotificationController::HasActiveNotification()
{
    BackupNotificationController& notificationController = Instance();

    return ( ErrorNo::ErrorOK == notificationController.Status ) ?
            NotificationController::HasActiveNotification( notificationController._notifications ) :
            false;
}

bool BackupNotificationController::Update()
{
    return UpdateList( _notifications, _NotificationMap, _NotificationMapCount );
}

bool BackupNotificationController::Announce( bool changed )
{
    (void)changed;

    // Backup Notifications are not announced
    return true;
}
