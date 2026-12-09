//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Notification Service API
///
/// This file contains the types and routines that make up the System Access Notificaition 
/// Service API.
///
/// @file   SystemAccessNotificationServiceAPI.h
///

#ifndef __SYSTEMACCESSNOTIFICATIONSERVICEAPI_H__
#define __SYSTEMACCESSNOTIFICATIONSERVICEAPI_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header Dependencies
//////////////////////////////////////////////////////////////////////////////////////////////

// Exclude rarely-used stuff from Windows headers
#define WIN32_LEAN_AND_MEAN

#include <Windows.h>

//////////////////////////////////////////////////////////////////////////////////////////////
//  Type Definitions
//////////////////////////////////////////////////////////////////////////////////////////////

typedef enum
{
    NoNotification = 0,
    NotificationsTerminated = 1,
    SDUConnectionFailed = 2,
    SDUConnectionEstablished = 3,
    SDUConnectionLost = 4,
    CANTunnelFailed = 5,
    CANTunnelEstablished = 6,
    CANTunnelLost = 7,
    CANTunnelReRouted = 8,
    SystemAccessPointScanComplete = 9,
    SystemAccessPointScanFailed = 10

} SystemAccessNotificationType;

#ifdef __cplusplus
extern "C" {
#endif 
//////////////////////////////////////////////////////////////////////////////////////////////
//  System Access Notification Service API Routines
//////////////////////////////////////////////////////////////////////////////////////////////

SystemAccessNotificationType AwaitSystemAccessNotification( char * serialisedDataBuffer, int bufferCapacity );

void SubscribeToSystemAccessNotification( int index, SystemAccessNotificationType notificationType, HANDLE notificationEvent );

void UnsubscribeFromSystemAccessNotification( int index, SystemAccessNotificationType notificationType );

#ifdef __cplusplus
}
#endif 

#endif /* __SYSTEMACCESSNOTIFICATIONSERVICEAPI_H__ */