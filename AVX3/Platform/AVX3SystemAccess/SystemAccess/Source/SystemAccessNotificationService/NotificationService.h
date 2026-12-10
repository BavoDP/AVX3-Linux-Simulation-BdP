//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Notification Service
///
/// This file defines the routines that allow notifications to be sent to the managed code.
///
/// @file   NotificationService.h
///

#ifndef __NOTIFICATIONSERVICE_H__
#define __NOTIFICATIONSERVICE_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include "SystemAccess/SystemAccessNotificationServiceAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Notification Service Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// InitiateNotifications
///
void InitiateNotifications( void );

/// TerminateNotifications
///
void TerminateNotifications(void);

/// Notify
///
void Notify( SystemAccessNotificationType notificationType, 
             char *                       serialisedDataBuffer,
             int                          serialisedDataLength );

/// WaitForNotification
///
SystemAccessNotificationType WaitForNotification( char * serialisedDataBuffer,
                                                  int    bufferCapacity );

/// SubscribeToNotification
///
void SubscribeToNotification( int                          index,
                              SystemAccessNotificationType notificationType, 
                              HANDLE                       notificationEvent );

/// UnsubscribeFromNotification
/// 
void UnsubscribeFromNotification( int                          index,
                                  SystemAccessNotificationType notificationType );

#endif /* __NOTIFICATIONSERVICE_H__ */