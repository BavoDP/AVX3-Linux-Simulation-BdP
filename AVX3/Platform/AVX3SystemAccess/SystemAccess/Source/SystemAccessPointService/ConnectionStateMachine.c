//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Connection State Machine
///
/// This file implements the vessel connection state machine. A seperate thread is used for
/// removing events from the event queue and processing the events. An event handler is
/// implemented for processing each event.
///
/// @file   ConnectionStateMachine.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <Windows.h>

#include "SystemAccessLog/SystemAccessLog.h"

#include "LinkManagement.h"
#include "ConnectionEventQueue.h"
#include "ConnectionStateMachine.h"

//////////////////////////////////////////////////////////////////////////////////////////////
// Macro Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Routine Declarations
//
void ProcessConnectionEvents( void );
void HandleConnectionEvent( SystemConnection * connection,
                            SystemConnectionEvent connectionEvent );
void ChangeStateTo( SystemConnection * connection,
                    SystemConnectionState newState,
                    const char * connectionEvent );
void NoStateChange( SystemConnection * connection,
                    const char * connectionEvent );

void HandleOpenConnectionEvent(SystemConnection * connection);
void HandleCloseConnectionEvent(SystemConnection * connection);
void HandleWifiConnectedEvent(SystemConnection * connection);
void HandleWifiDisconnectedEvent(SystemConnection * connection);
void HandleWifiFailedEvent(SystemConnection * connection);
void HandleLinkUpEvent(SystemConnection * connection);
void HandleLinkDownEvent(SystemConnection * connection);
void HandleLinkFailedEvent(SystemConnection * connection);

//////////////////////////////////////////////////////////////////////////////////////////////
// Private Data
//
const char * UnknownStateString = "Unknown";
const char * InitialStateString = "Initial";
const char * ListeningOnWifiStateString = "ListeningOnWifi";
const char * EstablishingWifiStateString = "EstablishingWifi";
const char * EstablishingLinkStateString = "EstablishingLink";
const char * LinkStoppingStateString = "LinkStopping";
const char * LinkEstablishedStateString = "LinkEstablished";

static HANDLE _eventProcessingThread;
static BOOL _initialised = FALSE;
static BOOL _keepProcessingEvents = FALSE;


//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void InitiateStateMachine( void )
{
    const char * routineName = "InitiateStateMachine";
    DWORD  threadId;
    void * arg = NULL;

    if ( _initialised == FALSE )
    {
        LOG( (routineName, "Initiating connection state-machine") );

        InitialiseConnectionEventQueue();

        _keepProcessingEvents = TRUE;

        _eventProcessingThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)ProcessConnectionEvents, arg, 0, &threadId);

        InitialiseLinkManagement();

        _initialised = TRUE;
    }

} // InitiateStateMachine


void TerminateStateMachine(void)
{
    const char * routineName = "TerminateStateMachine";

    if ( _initialised == TRUE )
    {
        LOG( (routineName, "Terminating connection state-machine") );

        _keepProcessingEvents = FALSE;

        ClearConnectionEventQueue();

        _initialised = FALSE;
    }

} // TerminateStateMachine


void TriggerConnectionEvent(SystemConnection * connection,
                            SystemConnectionEvent connectionEvent)
{
    ConnectionEventEnqueue( connection, connectionEvent );

} // TriggerConnectionEvent


const char * StateToString(SystemConnectionState state)
{
    const char * stateString;

    switch (state)
    {
        case Initial:
        {
            stateString = InitialStateString;
            break;
        }

        case EstablishingWifi:
        {
            stateString = EstablishingWifiStateString;
            break;
        }

        case EstablishingLink:
        {
            stateString = EstablishingLinkStateString;
            break;
        }

        case LinkStopping:
        {
            stateString = LinkStoppingStateString;
            break;
        }

        case LinkEstablished:
        {
            stateString = LinkEstablishedStateString;
            break;
        }

        default:
        {
            stateString = UnknownStateString;
        }
    }

    return stateString;

} // StateToString


void ProcessConnectionEvents(void)
{
    SystemConnection * connection = NULL;
    SystemConnectionEvent connectionEvent = NoEvent;
    BOOL keepProcessing = TRUE;

    while ( _keepProcessingEvents == TRUE )
    {
        ConnectionEventDequeue( &connection, &connectionEvent );

        if ( connectionEvent != NoEvent)
        {
            HandleConnectionEvent( connection, connectionEvent );
        }

        if ( _keepProcessingEvents == TRUE )
        {
            Sleep(100);
        }
    }

    LOG(("ProcessConnectionEvents", "Exiting Connection Event Handling thread"));

} // ProcessConnectionEvents


//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Routines
//////////////////////////////////////////////////////////////////////////////////////////////

static void HandleConnectionEvent( SystemConnection * connection,
                                   SystemConnectionEvent connectionEvent )
{
    switch (connectionEvent)
    {
        case OpenConnectionEvent:
        {
            HandleOpenConnectionEvent(connection);
            break;
        }

        case CloseConnectionEvent:
        {
            HandleCloseConnectionEvent(connection);
            break;
        }

        case WifiConnectedEvent:
        {
            HandleWifiConnectedEvent(connection);
            break;
        }

        case WifiDisconnectedEvent:
        {
            HandleWifiDisconnectedEvent(connection);
            break;
        }

        case WifiFailedEvent:
        {
            HandleWifiFailedEvent(connection);
            break;
        }

        case LinkUpEvent:
        {
            HandleLinkUpEvent(connection);
            break;
        }

        case LinkDownEvent:
        {
            HandleLinkDownEvent(connection);
            break;
        }

        case LinkFailedEvent:
        {
            HandleLinkFailedEvent(connection);
            break;
        }

        default:
        {
            LOG( ("HandleConnectionEvent", "cn%d - Unknown event %d", connection->Instance, connectionEvent) );
        }
    }

} // HandleConnectionEvent


static void ChangeStateTo( SystemConnection * connection,
                           SystemConnectionState newState,
                           const char * connectionEvent )
{
    SystemConnectionState oldState = connection->State;

    LOG(("ChangeStateTo", "cn%d - %s: %s -> %s\r\n",
                          connection->Instance,
                          connectionEvent,
                          StateToString(connection->State),
                          StateToString(newState)));

    connection->State = newState;

    if ( newState == LinkEstablished )
    {
        ConnectionUp( connection );
    }
    else if ( newState == Initial )
    {
        ConnectionClosed( connection );
    }

    if ( oldState == Initial )
    {
        ConnectionOpened( connection );
    }
    else if ( oldState == LinkEstablished )
    {
        ConnectionDown( connection );
    }

    if ( ( ( oldState == EstablishingWifi ) ||
           ( oldState == EstablishingLink ) ) &&
         ( newState == Initial ) )
    {
        ConnectionFailed( connection );
    }

} // ChangeStateTo


static void NoStateChange( SystemConnection * connection,
                           const char * connectionEvent )
{
    LOG(("NoStateChange", "cn%d - %s: %s -> %s\r\n",
                          connection->Instance,
                          connectionEvent,
                          StateToString(connection->State),
                          StateToString(connection->State)));
} // NoStateChange


//////////////////////////////////////////////////////////////////////////////////////
// Open Connection Event
//////////////////////////////////////////////////////////////////////////////////////
static void HandleOpenConnectionEvent( SystemConnection * connection )
{
    const char * routineName = "HandleOpenConnectionEvent";
    const char * openEvent = "OPEN";

    switch (connection->State)
    {
        case Initial:
        {
            ChangeStateTo( connection, EstablishingWifi, openEvent );
            connection->WifiConnection = ActivateLinkInterface(connection->AccessPointIdentifier, connection->AccessPointAuthKey);
            break;
        }

        case EstablishingWifi:
        case EstablishingLink:
        case LinkStopping:
        case LinkEstablished:
        {
            NoStateChange(connection, openEvent);
            break;
        }

        default:
        {
            LOG((routineName, "Unknown state %s", StateToString(connection->State)));
        }
    }

} // HandleOpenConnectionEvent


//////////////////////////////////////////////////////////////////////////////////////
// Close Connection Event
//////////////////////////////////////////////////////////////////////////////////////
static void HandleCloseConnectionEvent( SystemConnection * connection )
{
    const char * routineName = "HandleCloseConnectionEvent";
    const char * closeEvent = "CLOSE";

    switch (connection->State)
    {
        case Initial:
        {
            NoStateChange(connection, closeEvent);
            break;
        }

        case EstablishingWifi:
        {
            ChangeStateTo( connection, Initial, closeEvent );

            ClearConnection(connection);

            break;
        }

        case LinkStopping:
        {
            NoStateChange(connection, closeEvent);
            break;
        }

        case EstablishingLink:
        case LinkEstablished:
        {
            ChangeStateTo( connection, LinkStopping, closeEvent );

            StopLink(connection);

            break;
        }

        default:
        {
            LOG((routineName, "cn%d - Unknown state %s", connection->Instance, StateToString(connection->State)));
        }
    }

} // HandleCloseConnectionEvent


//////////////////////////////////////////////////////////////////////////////////////
// WifiConnected Event
//////////////////////////////////////////////////////////////////////////////////////
static void HandleWifiConnectedEvent( SystemConnection * connection )
{
    const char * routineName = "HandleWifiConnectedEvent";
    const char * wifiConnectedEvent = "WIFI_CONNECTED";

    switch (connection->State)
    {
        case EstablishingWifi:
        case Initial:
        {
            ChangeStateTo( connection, EstablishingLink, wifiConnectedEvent );
            connection->LinkDescriptor = StartLink(connection,connection->WifiConnection);
            break;
        }

        case EstablishingLink:
        case LinkStopping:
        case LinkEstablished:
        {
            NoStateChange(connection, wifiConnectedEvent);
            break;
        }

        default:
        {
            LOG((routineName, "cn%d - Unknown state %s", connection->Instance, StateToString(connection->State)));
        }
    }

} // HandleWifiConnectedEvent


//////////////////////////////////////////////////////////////////////////////////////
// WifiDisconnected Event
//////////////////////////////////////////////////////////////////////////////////////
static void HandleWifiDisconnectedEvent( SystemConnection * connection )
{
    const char * routineName = "HandleWifiDisconnectedEvent";
    const char * wifiDisconnectedEvent = "WIFI_DISCONNECTED";

    switch (connection->State)
    {
        case Initial:
        case EstablishingWifi:
        {
            NoStateChange( connection, wifiDisconnectedEvent );
            break;
        }

        case EstablishingLink:
        {
            ChangeStateTo( connection, LinkStopping, wifiDisconnectedEvent );

            LinkCarrierDown(connection);

            break;
        }

        case LinkStopping:
        {
            NoStateChange( connection, wifiDisconnectedEvent );

            LinkCarrierDown( connection );

            break;
        }

        case LinkEstablished:
        {
            ChangeStateTo( connection, LinkStopping, wifiDisconnectedEvent );

            LinkCarrierDown( connection );

            break;
        }

        default:
        {
            LOG((routineName, "cn%d - Unknown state %s", connection->Instance, StateToString(connection->State)));
        }
    }

} // HandleWifiDisconnectedEvent


//////////////////////////////////////////////////////////////////////////////////////
// WifiFailed Event
//////////////////////////////////////////////////////////////////////////////////////
static void HandleWifiFailedEvent( SystemConnection * connection )
{
    const char * routineName = "HandleWifiFailedEvent";
    const char * wifiFailedEvent = "WIFI_FAILED";

    switch (connection->State)
    {
        case Initial:
        {
            NoStateChange( connection, wifiFailedEvent );

            break;
        }

        case EstablishingWifi:
        {
            ChangeStateTo( connection, Initial, wifiFailedEvent );

            ClearConnection(connection);

            break;
        }

        case EstablishingLink:
        {
            ChangeStateTo( connection, LinkStopping, wifiFailedEvent );

            LinkCarrierDown(connection);

            break;
        }

        case LinkStopping:
        {
            NoStateChange( connection, wifiFailedEvent );

            break;
        }

        case LinkEstablished:
        {
            ChangeStateTo( connection, LinkStopping, wifiFailedEvent );

            LinkCarrierDown(connection);

            break;
        }

        default:
        {
            LOG((routineName, "cn%d - Unknown state %s", connection->Instance, StateToString(connection->State)));
        }
    }

} // HandleWifiFailedEvent


//////////////////////////////////////////////////////////////////////////////////////
// LinkUp Event
//////////////////////////////////////////////////////////////////////////////////////
static void HandleLinkUpEvent( SystemConnection * connection )
{
    const char * routineName = "HandleLinkUpEvent";
    const char * linkUpEvent = "LINK_UP";

    switch (connection->State)
    {
        case Initial:
        case EstablishingWifi:
        {
            NoStateChange(connection, linkUpEvent);
            break;
        }

        case EstablishingLink:
        {
            ChangeStateTo(connection, LinkEstablished, linkUpEvent);

            break;
        }

        case LinkStopping:
        case LinkEstablished:
        {
            NoStateChange(connection, linkUpEvent);
            break;
        }

        default:
        {
            LOG((routineName, "cn%d - Unknown state %s", connection->Instance, StateToString(connection->State)));
        }
    }

} // HandleLinkUpEvent


//////////////////////////////////////////////////////////////////////////////////////
// LinkDown Event
//////////////////////////////////////////////////////////////////////////////////////
static void HandleLinkDownEvent( SystemConnection * connection )
{
    const char * routineName = "HandleLinkDownEvent";
    const char * linkDownEvent = "LINK_DOWN";

    switch (connection->State)
    {
        case Initial:
        case EstablishingWifi:
        {
            NoStateChange(connection, linkDownEvent);
            break;
        }

        case EstablishingLink:
        {
            ChangeStateTo(connection, Initial, linkDownEvent);

            DeactivateLinkCarrier( connection );

            ClearConnection(connection);

            break;
        }

        case LinkStopping:
        case LinkEstablished:
        {
            ChangeStateTo(connection, Initial, linkDownEvent);

            ClearConnection(connection);

            break;
        }

        default:
        {
            LOG((routineName, "cn%d - Unknown state %s", connection->Instance, StateToString(connection->State)));
        }
    }

} // HandleLinkDownEvent


//////////////////////////////////////////////////////////////////////////////////////
// LinkFailed Event
//////////////////////////////////////////////////////////////////////////////////////
static void HandleLinkFailedEvent( SystemConnection * connection )
{
    const char * routineName = "HandleLinkFailedEvent";
    const char * linkFailedEvent = "LINK_FAILED";

    switch (connection->State)
    {
        case Initial:
        case EstablishingWifi:
        case LinkStopping:
        {
            NoStateChange(connection, linkFailedEvent);
            break;
        }

        case EstablishingLink:
        {
            ChangeStateTo( connection, LinkStopping, linkFailedEvent );

            break;
        }

        case LinkEstablished:
        {
            ChangeStateTo( connection, LinkStopping, linkFailedEvent );

            break;
        }

        default:
        {
            LOG((routineName, "cn%d - Unknown state %s", connection->Instance, StateToString(connection->State)));
        }
    }

} // HandleLinkFailedEvent



