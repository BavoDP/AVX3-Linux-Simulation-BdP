//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Notification Service API
///
/// This file implements the routines that make up the Notification Service API.
///
/// @file   NotificationServiceAPI.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <Windows.h>

#include "NotificationService.h"
#include "SystemAccess/SystemAccessNotificationServiceAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// AwaitSystemAccessNotification
///
SystemAccessNotificationType AwaitSystemAccessNotification( char * serialisedDataBuffer,
                                                            int    bufferCapacity )
{
    return WaitForNotification( serialisedDataBuffer, bufferCapacity );

} // AwaitSystemAccessNotification


/// SubscribeToSystemAccessNotification
///
void SubscribeToSystemAccessNotification( int                          index,
                                          SystemAccessNotificationType notificationType, 
                                          HANDLE                       notificationEvent )
{
    SubscribeToNotification( index, notificationType, notificationEvent );
    
} // SubscribeToSystemAccessNotification


/// UnsubscribeFromSystemAccessNotification
///
void UnsubscribeFromSystemAccessNotification( int                          index,
                                              SystemAccessNotificationType notificationType )
{
    UnsubscribeFromNotification( index, notificationType );
    
} // UnsubscribeFromSystemAccessNotification

