//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Service - Connection Event Queue
///
/// This file implements the event queue for the vessel connection state machine. It uses
/// a mutex for thread safety.
///
/// @file   ConnectionEventQueue.c
/// @author PLJ
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <Windows.h>

#include "SystemAccessLog/SystemAccessLog.h"

#include "ConnectionEventQueue.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//
#define EVENT_QUEUE_CAPACITY 200

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

typedef struct
{
    SystemConnection *    connection;
    SystemConnectionEvent connectionEvent;

} ConnectionEventQueueItem;

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
static HANDLE _connectionEventQueueMutex;
static BOOL _eventQueueInitialised = FALSE;
static ConnectionEventQueueItem _eventQueueBuffer[EVENT_QUEUE_CAPACITY];
static int _indexOfFront;
static int _indexOfBack;
static int _eventQueueLength;


//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void InitialiseConnectionEventQueue(void)
{
    int index;

    if ( !_eventQueueInitialised )
    {
        _connectionEventQueueMutex = CreateMutex( NULL,   // default security attributes
                                                  FALSE,  // initially not owned
                                                  NULL);  // unnamed mutex

        if ( _connectionEventQueueMutex != NULL )
        {
            _indexOfFront = -1;
            _indexOfBack = -1;
            _eventQueueLength = 0;

            for(index = 0; index < EVENT_QUEUE_CAPACITY; index++)
            {
                _eventQueueBuffer[index].connection = NULL;
                _eventQueueBuffer[index].connectionEvent = NoEvent;
            }

            _eventQueueInitialised = TRUE;
        }
    }

} // InitialiseConnectionEventQueue


void ClearConnectionEventQueue(void)
{
    int index;

    if ( _eventQueueInitialised )
    {
        CloseHandle(_connectionEventQueueMutex);

        _indexOfFront = -1;
        _indexOfBack = -1;
        _eventQueueLength = 0;

        for(index = 0; index < EVENT_QUEUE_CAPACITY; index++)
        {
            _eventQueueBuffer[index].connection = NULL;
            _eventQueueBuffer[index].connectionEvent = NoEvent;
        }

        _eventQueueInitialised = FALSE;
    }

} // ClearConnectionEventQueue


void ConnectionEventEnqueue( SystemConnection *    connection,
                             SystemConnectionEvent connectionEvent )
{
    DWORD waitResult;

    if ( _eventQueueInitialised )
    {
        waitResult = WaitForSingleObject( _connectionEventQueueMutex, INFINITE);  // no time-out interval

        if (waitResult == WAIT_OBJECT_0)
        {
            __try
            {
                if (_eventQueueLength < EVENT_QUEUE_CAPACITY)
                {
                    if (_indexOfBack == (EVENT_QUEUE_CAPACITY-1))
                    {
                        _indexOfBack = 0;
                    }
                    else
                    {
                        _indexOfBack++;
                    }

                    _eventQueueBuffer[_indexOfBack].connection = connection;
                    _eventQueueBuffer[_indexOfBack].connectionEvent = connectionEvent;

                    _eventQueueLength++;

                    if (_eventQueueLength == 1)
                    {
                        _indexOfFront = _indexOfBack;
                    }
                }
            }
            __finally
            {
                // Release ownership of the mutex object
                if (! ReleaseMutex( _connectionEventQueueMutex ))
                {
                    LOG(("Enqueue", "ERROR: Failed to release mutex."));

                    // Generate exception here!!!
                }
            }
        }
    }

} // ConnectionEventEnqueue


void ConnectionEventDequeue( SystemConnection **     connection,
                             SystemConnectionEvent * connectionEvent )
{
    DWORD waitResult;

    *connection = NULL;
    *connectionEvent = NoEvent;

    if ( _eventQueueInitialised )
    {
        waitResult = WaitForSingleObject( _connectionEventQueueMutex, INFINITE );  // no time-out interval

        if (waitResult == WAIT_OBJECT_0)
        {
            __try
            {
                if (_eventQueueLength > 0)
                {
                    *connection = _eventQueueBuffer[_indexOfFront].connection;
                    *connectionEvent = _eventQueueBuffer[_indexOfFront].connectionEvent;

                    _eventQueueBuffer[_indexOfFront].connection = NULL;
                    _eventQueueBuffer[_indexOfFront].connectionEvent = NoEvent;

                    _eventQueueLength--;

                    if (_indexOfFront == (EVENT_QUEUE_CAPACITY-1))
                    {
                        _indexOfFront = 0;
                    }
                    else
                    {
                        _indexOfFront++;
                    }

                    if (_eventQueueLength == 0)
                    {
                        _indexOfBack = -1;
                        _indexOfFront = -1;
                    }
                    else if (_eventQueueLength == 1)
                    {
                        _indexOfBack = _indexOfFront;
                    }
                }
            }
            __finally
            {
                // Release ownership of the mutex object
                if (! ReleaseMutex( _connectionEventQueueMutex ))
                {
                    LOG(("Dequeue", "ERROR: Failed to release mutex."));

                    // Generate exception here!!!
                }
            }
        }
    }

} // ConnectionEventDequeue
