//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Notification Service
///
/// This file implements the notification queue for the vessel connection state machine. It
/// implements a mutex for thread safety.
///
/// @file   NotificationService.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdio.h>
#include <Windows.h>

#include "SystemAccessLog/SystemAccessLog.h"
#include "NotificationService.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//
#define NOTIFICATION_QUEUE_CAPACITY    200
#define EVENT_ARRAY_CAPACITY           2
#define TERMINATE_NOTIFICATION_TIMEOUT 1000 // 1 second

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

typedef struct
{
    SystemAccessNotificationType notificationType;
    char *                       serialisedData;

} NotificationQueueItem;

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//
void NotificationEnqueue( SystemAccessNotificationType notification,
                          char *                       serialisedDataBuffer,
                          int                          serialisedDataLength );

SystemAccessNotificationType NotificationDequeue( char * serialisedDataBuffer,
                                                  int    bufferCapacity );


//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
static HANDLE                _notificationEvent = NULL;
static HANDLE                _terminateNotificationRetrievedEvent = NULL;
static HANDLE                _notificationQueueMutex = NULL;
static BOOL                  _notificationQueueInitialised = FALSE;
static NotificationQueueItem _notificationQueueBuffer[NOTIFICATION_QUEUE_CAPACITY];
static int                   _indexOfFront;
static int                   _indexOfBack;
static int                   _notificationQueueLength;

// CAN Tunnel events are subscribed to from the CAN tunneler unmanaged code so require
// an event array to signal the CAN tunneler code. An event is required for each
// tunneler instance.
//
static HANDLE                _CANTunnelEstablishedEvents[EVENT_ARRAY_CAPACITY];
static HANDLE                _CANTunnelLostEvents[EVENT_ARRAY_CAPACITY];
static HANDLE                _CANTunnelReRoutedEvents[EVENT_ARRAY_CAPACITY];

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void InitiateNotifications(void)
{
    int index;

    _notificationEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
    _terminateNotificationRetrievedEvent = CreateEvent(NULL, FALSE, FALSE, NULL);

    if ( _notificationQueueInitialised == FALSE )
    {
        _notificationQueueMutex = CreateMutex( NULL,   // default security attributes
                                               FALSE,  // initially not owned
                                               NULL);  // unnamed mutex

        if ( _notificationQueueMutex != NULL )
        {
            _indexOfFront = -1;
            _indexOfBack = -1;
            _notificationQueueLength = 0;

            for ( index = 0; index < NOTIFICATION_QUEUE_CAPACITY; index++ )
            {
                _notificationQueueBuffer[index].notificationType = NoNotification;
                _notificationQueueBuffer[index].serialisedData = NULL;
            }

            _notificationQueueInitialised = TRUE;
        }
    }

    for ( index = 0; index < EVENT_ARRAY_CAPACITY; index++ )
    {
        _CANTunnelEstablishedEvents[index] = NULL;
        _CANTunnelLostEvents[index] = NULL;
        _CANTunnelReRoutedEvents[index] = NULL;
    }

} // InitiateNotifications


void TerminateNotifications(void)
{
    int index;
    
    LOG( ( "TerminateNotifications", "Terminating Notifications\r\n" ) );

    Notify( NotificationsTerminated, "Terminate!!!", strlen("Terminate!!!"));

    WaitForSingleObject(_terminateNotificationRetrievedEvent, TERMINATE_NOTIFICATION_TIMEOUT);

    CloseHandle(_terminateNotificationRetrievedEvent);

    CloseHandle(_notificationEvent);

    if ( _notificationQueueInitialised == TRUE )
    {
        CloseHandle(_notificationQueueMutex);

        _indexOfFront = -1;
        _indexOfBack = -1;
        _notificationQueueLength = 0;

        for(index = 0; index < NOTIFICATION_QUEUE_CAPACITY; index++)
        {
            _notificationQueueBuffer[index].notificationType = NoNotification;
            _notificationQueueBuffer[index].serialisedData = NULL;
        }

        _notificationQueueInitialised = FALSE;
    }

    for ( index = 0; index < EVENT_ARRAY_CAPACITY; index++ )
    {
        _CANTunnelEstablishedEvents[index] = NULL;
        _CANTunnelLostEvents[index] = NULL;
        _CANTunnelReRoutedEvents[index] = NULL;
    }

} // TerminateNotifications


void Notify( SystemAccessNotificationType notificationType,
             char *                       serialisedDataBuffer,
             int                          serialisedDataLength )
{
    int index;

    if ( notificationType == CANTunnelEstablished )
    {
        for ( index = 0; index < EVENT_ARRAY_CAPACITY; index++ )
        {
            if ( _CANTunnelEstablishedEvents[index] != NULL )
            {
                SetEvent(_CANTunnelEstablishedEvents[index]);
            }
        }
    }

    if ( notificationType == CANTunnelLost )
    {
        for ( index = 0; index < EVENT_ARRAY_CAPACITY; index++ )
        {
            if ( _CANTunnelLostEvents[index] != NULL )
            {
                SetEvent(_CANTunnelLostEvents[index]);
            }
        }
    }

    if ( notificationType == CANTunnelReRouted )
    {
        for ( index = 0; index < EVENT_ARRAY_CAPACITY; index++ )
        {
            if ( _CANTunnelReRoutedEvents[index] != NULL )
            {
                SetEvent(_CANTunnelReRoutedEvents[index]);
            }
        }
    }

    // Add notification to queue
    NotificationEnqueue(notificationType, serialisedDataBuffer, serialisedDataLength );

    if ( _notificationEvent != NULL )
    {
        // Inform the ‘listener' that data is available.
        SetEvent(_notificationEvent);
    }

} // Notify


//////////////////////////////////////////////////////////////////////////////////////////////
//
// WaitForNotification is used to pass back a notification to the caller, whenever the
// notification thread has data available.
//
// WaitForNotification can be called from unmanaged code or via P/Invoke from managed code.
//
//
SystemAccessNotificationType WaitForNotification( char * serialisedDataBuffer,
                                                  int    bufferCapacity )
{
    const char * routineName = "WaitForNotification";
    SystemAccessNotificationType notificationType = NoNotification;

    if ( _notificationEvent != NULL )
    {
        if ( WaitForSingleObject( _notificationEvent, 500 ) == WAIT_TIMEOUT )
        {
            // No notification event for 500ms.
        }
        else
        {
            notificationType = NotificationDequeue( serialisedDataBuffer, bufferCapacity );

            LOG( ( routineName, "Notification %d\r\n", notificationType ) );

            if ( notificationType == NotificationsTerminated )
            {
                SetEvent( _terminateNotificationRetrievedEvent );
            }

            if (_notificationQueueLength > 0)
            {
                // There are more notifications. Re-set the event
                // so that we handle them next time we're called
                SetEvent(_notificationEvent);
            }

        }
    }

    return notificationType;

} // WaitForNotification


void SubscribeToNotification( int                          index,
                              SystemAccessNotificationType notificationType,
                              HANDLE                       notificationEvent )
{
    if ( notificationType == CANTunnelEstablished )
    {
        _CANTunnelEstablishedEvents[index] = notificationEvent;
    }

    if ( notificationType == CANTunnelLost )
    {
        _CANTunnelLostEvents[index] = notificationEvent;
    }

    if ( notificationType == CANTunnelReRouted )
    {
        _CANTunnelReRoutedEvents[index] = notificationEvent;
    }

} // SubscribeToNotification


void UnsubscribeFromNotification( int                          index,
                                  SystemAccessNotificationType notificationType )
{
    if ( notificationType == CANTunnelEstablished )
    {
        _CANTunnelEstablishedEvents[index] = NULL;
    }

    if ( notificationType == CANTunnelLost )
    {
        _CANTunnelLostEvents[index] = NULL;
    }

    if ( notificationType == CANTunnelReRouted )
    {
        _CANTunnelReRoutedEvents[index] = NULL;
    }

} // UnsubscribeFromNotification


//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Routines
//////////////////////////////////////////////////////////////////////////////////////////////

static void NotificationEnqueue( SystemAccessNotificationType notificationType,
                                 char *                       serialisedDataBuffer,
                                 int                          serialisedDataLength )
{
    DWORD waitResult;

    if (_notificationQueueInitialised == TRUE)
    {
        waitResult = WaitForSingleObject( _notificationQueueMutex, INFINITE);  // no time-out interval

        if (waitResult == WAIT_OBJECT_0)
        {
            __try
            {
                if (_notificationQueueLength < NOTIFICATION_QUEUE_CAPACITY)
                {
                    if (_indexOfBack == (NOTIFICATION_QUEUE_CAPACITY-1))
                    {
                        _indexOfBack = 0;
                    }
                    else
                    {
                        _indexOfBack++;
                    }

                    _notificationQueueBuffer[_indexOfBack].notificationType = notificationType;
                    _notificationQueueBuffer[_indexOfBack].serialisedData = (char *)malloc(serialisedDataLength + 1);
                    sprintf_s(_notificationQueueBuffer[_indexOfBack].serialisedData, serialisedDataLength + 1, "%s", serialisedDataBuffer);

                    _notificationQueueLength++;

                    if (_notificationQueueLength == 1)
                    {
                        _indexOfFront = _indexOfBack;
                    }
                }
            }
            __finally
            {
                // Release ownership of the mutex object
                if (! ReleaseMutex( _notificationQueueMutex ))
                {
                    LOG(("Enqueue", "ERROR: Failed to release mutex."));

                    // Generate exception here!!!
                }
            }
        }
    }

} // NotificationEnqueue


static SystemAccessNotificationType NotificationDequeue( char * serialisedDataBuffer,
                                                         int    bufferCapacity )
{
    SystemAccessNotificationType  notificationType = NoNotification;
    DWORD waitResult;

    if (_notificationQueueInitialised == TRUE)
    {
        waitResult = WaitForSingleObject( _notificationQueueMutex, INFINITE );  // no time-out interval

        if (waitResult == WAIT_OBJECT_0)
        {
            __try
            {
                if (_notificationQueueLength > 0)
                {
                    notificationType = _notificationQueueBuffer[_indexOfFront].notificationType;
                    sprintf_s(serialisedDataBuffer, bufferCapacity, "%s", _notificationQueueBuffer[_indexOfFront].serialisedData);

                    _notificationQueueBuffer[_indexOfFront].notificationType = NoNotification;
                    free(_notificationQueueBuffer[_indexOfFront].serialisedData);
                    _notificationQueueBuffer[_indexOfFront].serialisedData = NULL;

                    _notificationQueueLength--;

                    if (_indexOfFront == (NOTIFICATION_QUEUE_CAPACITY-1))
                    {
                        _indexOfFront = 0;
                    }
                    else
                    {
                        _indexOfFront++;
                    }

                    if (_notificationQueueLength == 0)
                    {
                        _indexOfBack = -1;
                        _indexOfFront = -1;
                    }
                    else if (_notificationQueueLength == 1)
                    {
                        _indexOfBack = _indexOfFront;
                    }
                }
            }
            __finally
            {
                // Release ownership of the mutex object
                if (! ReleaseMutex( _notificationQueueMutex ))
                {
                    LOG(("Dequeue", "ERROR: Failed to release mutex."));

                    // Generate exception here!!!
                }
            }
        }
    }

    return notificationType;

} // NotificationDequeue
