//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - Connection Wifi Event
///
/// This file implements the Wifi event handler.
///
/// @file   WifiEventHandler.c
/// @author PLJ
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <Windows.h>

#include "WifiConnection/WifiConnectionAPI.h"

#include "SystemAccessLog/SystemAccessLog.h"

#include "SystemConnection.h"
#include "ConnectionStateMachine.h"
#include "SystemAccessNotificationService/NotificationService.h"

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

/// HandleWifiEvent
///
void HandleWifiEvent( WifiEvent            wifiEvent,
                      WifiConnectionHandle wifiConnection,
                      char *               deviceName )
{
    SystemConnection * connection = NULL;

    switch ( wifiEvent )
    {
        case WifiConnected:
        {
            LOG( ("HandleWifiEvent", "WifiConnected") );
            if ( deviceName == NULL )
            {
                connection = GetInactiveConnection();
            }
            else
            {
                connection = GetConnectionByIdentifier(deviceName);
            }

            if ( connection != NULL )
            {
                connection->WifiConnection = wifiConnection;

                TriggerConnectionEvent( connection, WifiConnectedEvent );

                connection->WifiFailed = False;
            }
            break;
        }

        case WifiUnavailable:
        case WifiFailed:
        {
            LOG( ("HandleWifiEvent", "WifiUnavailable or WifiFailed [%d]", wifiEvent) );
            if ( wifiConnection == NULL )
            {
                connection = GetConnectionByIdentifier(deviceName);
            }
            else
            {
                connection = GetConnectionByWifiHandle( wifiConnection );
            }

            if ( ( connection != NULL ) &&
                 ( connection->WifiFailed == False ) )
            {
                TriggerConnectionEvent( connection, WifiFailedEvent);

                connection->WifiFailed = True;
            }

            break;
        }

        case WifiDisconnected:
        {
            LOG( ("HandleWifiEvent", "WifiDisconnected") );
            connection = GetConnectionByWifiHandle( wifiConnection );

            if ( connection != NULL )
            {
                TriggerConnectionEvent( connection, WifiDisconnectedEvent);
            }

            break;
        }

        case WifiAccessPointScanComplete:
        {
            LOG( ("HandleWifiEvent", "WifiAccessPointScanComplete") );
            Notify( SystemAccessPointScanComplete, "", 0 );

            break;
        }

        // PENDING: Awaiting implementation of WifiConnection
        //case WifiAccessPointScanFailed:
        //{
        //    Notify( SystemAccessPointScanFailed, "", 0 );

        //    break;
        //}

        default:
        {
            LOG( ("HandleWifiEvent", "Unknown event [%d]", wifiEvent) );
        }
    }

} // HandleWifiEvent
