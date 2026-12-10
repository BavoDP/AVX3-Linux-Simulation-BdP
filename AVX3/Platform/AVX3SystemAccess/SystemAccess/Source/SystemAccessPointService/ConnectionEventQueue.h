//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Connection Event Queue
///
/// This file defines the routines for managing and using the connection event queue.
///
/// @file   ConnectionEventQueue.h
///

#ifndef __CONNECTIONEVENTQUEUE_H__
#define __CONNECTIONEVENTQUEUE_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include "SystemConnection.h"
#include "ConnectionStateMachine.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Connection Event Queue Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// InitialiseConnectionEventQueue
///
void InitialiseConnectionEventQueue( void );

/// ClearConnectionEventQueue
///
void ClearConnectionEventQueue(void);

/// ConnectionEventEnqueue
///
void ConnectionEventEnqueue( SystemConnection *    connection, 
                             SystemConnectionEvent connectionEvent );

/// ConnectionEventDequeue
///
void ConnectionEventDequeue( SystemConnection **     connection, 
                             SystemConnectionEvent * connectionEvent );

#endif /* __CONNECTIONEVENTQUEUE_H__ */