//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Service - Connection State Machine
///
/// This file defines the vessel connection state machine events, states and public routines. 
///
/// @file   ConnectionStateMachine.h
///

#ifndef __CONNECTIONSTATEMACHINE_H__
#define __CONNECTIONSTATEMACHINE_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include "SystemConnection.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Connection State Machine Type Definitions
//////////////////////////////////////////////////////////////////////////////////////////////

typedef enum
{
    NoEvent = 0,
    OpenConnectionEvent = 1,
    CloseConnectionEvent = 2,
    ActivateEvent = 3,
    DeviceSelectedEvent = 4,
    WifiConnectedEvent = 5,
    WifiFailedEvent = 6,
    WifiDisconnectedEvent = 7,
    LinkUpEvent = 8,
    LinkFailedEvent = 9,
    LinkDownEvent = 10

} SystemConnectionEvent;

//////////////////////////////////////////////////////////////////////////////////////////////
// Connection State Machine Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// InitialiseStateMachine
///
void InitiateStateMachine( void );

/// TerminateStateMachine
///
void TerminateStateMachine( void );

/// TriggerConnectionEvent
///
void TriggerConnectionEvent( SystemConnection * connection, 
                             SystemConnectionEvent connectionEvent );

/// StateToString
///
const char * StateToString( SystemConnectionState state );

#endif /* __CONNECTIONSTATEMACHINE_H__ */
