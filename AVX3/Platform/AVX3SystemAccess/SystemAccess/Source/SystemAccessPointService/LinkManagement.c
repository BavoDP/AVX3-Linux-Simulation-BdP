//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Service - Link Management
///
/// This file implements the routines that manage the link layer of the connection. It
/// calls the ppp routines of the lwIP stack.
///
/// @file   LinkManagement.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <Windows.h>

//#include "ppp.h"

#include "SystemAccessLog/SystemAccessLog.h"
#include "Simulation/Simulation.h"

#include "SystemConnection.h"
#include "ConnectionStateMachine.h"
#include "LinkManagement.h"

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
static const char* SDUIPAddress = "10.11.12.1";

//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void InitialiseLinkManagement( void )
{
    //const char * routineName = "InitialiseLinkManagement";

    // Assume that the SDU version is v2.0 so don't do IPCP address allocation as v2.0 doesn't
    // support it. For SDU version v2.1 a change will be made so that the SDU will allow the
    // Support Tool to allocate it an IP address. In order to connect to upgrade the SDU the
    // Support Tool will need to call this routine but then after that should not.

    //LOG((routineName,"Initialising PPP"));

    //pppInit();

} // InitialiseLinkManagement


int StartLink( SystemConnection* connection,
               WifiConnectionHandle wifiConnection )
{
    const char* routineName = "StartLink";
    int linkDescriptor = -1;

    LOG((routineName, "Starting link"));

    connection->RemoteIPAddress = inet_addr(SDUIPAddress);

    TriggerConnectionEvent( connection, LinkUpEvent );
    linkDescriptor = 0;


 // PENDING - left in as we may want to change back to PPP in release 2
 // if ( InSimulationMode() == 0 )
 // {
 //    if (wifiConnection != NULL)
 //    {
 //       pppSetAuth(PPPAUTHTYPE_ANY, "", "");

 //       LOG((routineName, "Starting PPP link over Wifi connection [0x%X]", *((int *)wifiConnection)));
 //
 //           linkDescriptor = pppOpen((sio_fd_t)wifiConnection, &LinkStatusCallback, (void *)connection);
 //
 //           if ( linkDescriptor == PPPERR_OPEN )
 //           {
 //               LOG((routineName, "ERROR: Maximum number of PPP links has been exceeded"));
 //
 //               TriggerConnectionEvent(connection, LinkDownEvent);
 //           }
 //       }
 //   }
 //   else
 //   {
 //       LOG((routineName, "Starting link"));

 //       Wait( 1000 );

 //       connection->remoteIPAddress = inet_addr("127.0.0.1");
 //       connection->localIPAddress = inet_addr("127.0.0.2");

 //       TriggerConnectionEvent( connection, LinkUpEvent );
 //   }

    return linkDescriptor;

} // StartLink


void StopLink( SystemConnection* connection )
{
    const char* routineName = "StopLink";

    if ( connection != NULL )
    {
        if ( !InSimulationMode() )
        {
            if ( connection->WifiConnection != NULL )
            {
                int wifiConnection =  *( ( int* ) connection->WifiConnection );
                LOG( ( routineName, "cn%d - Stopping link over Wifi connection [0x%X]",
                    connection->Instance, wifiConnection ) );
            }
            else
            {
                LOG( ( routineName, "cn%d - ERROR - Stopping link over Wifi connection but handle is NULL!", connection->Instance ) );
            }

            //pppClose(connection->LinkDescriptor);

            WifiDisconnect( connection->AccessPointIdentifier );
        }
        else
        {
            LOG( ( routineName, "cn%d - Stopping link", connection->Instance ) );

            Wait( 1000 );

            // In non-simulation mode this happens when the WifiDisconnect event
            // gets fired
            TriggerConnectionEvent( connection, LinkDownEvent );
        }

    }
    else
    {
        LOG( ( routineName, "Unable to stop link - connection is NULL" ) );
    }

} // StopLink


void DeactivateLinkCarrier( SystemConnection* connection )
{
    const char* routineName = "DeactivateLinkCarrier";

    if ( connection != NULL )
    {
        if ( !InSimulationMode() )
        {
            LOG( ( routineName, "cn%d - Disconnecting Wifi connection [0x%X]",
                connection->Instance, *( (int*)connection->WifiConnection ) ) );

            WifiDisconnect( connection->AccessPointIdentifier );
        }
        else
        {
            LOG( ( routineName, "cn%d - Disconnecting", connection->Instance ) );

            Wait( 1000 );

            TriggerConnectionEvent( connection, WifiDisconnectedEvent );
        }
    }
    else
    {
        LOG( ( routineName, "Unable to deactivate link carrier - connection is NULL" ) );
    }

} // DeactivateLinkCarrier


void LinkCarrierDown( SystemConnection* connection )
{
    const char* routineName = "LinkCarrierDown";

    if ( connection != NULL )
    {
        if ( !InSimulationMode() )
        {
            LOG( ( routineName, "Signalling carrier down on link %d", connection->LinkDescriptor ) );

            TriggerConnectionEvent( connection, LinkDownEvent );

            //pppSigHUP(linkDescriptor);
        }
        else
        {
            LOG( ( routineName, "Signalling carrier down on link %d", connection->LinkDescriptor ) );

            //TriggerConnectionEvent( connection, LinkDownEvent );
        }
    }
    else
    {
        LOG( ( routineName, "Unable to signal link carrier down - connection is NULL" ) );
    }

} // LinkCarrierDown


WifiConnectionHandle ActivateLinkInterface( char* deviceName, char* authKey )
{
    const char* routineName = "ActivateLinkInterface";
    SystemConnection* connection = NULL;

    if ( !InSimulationMode() )
    {
        LOG((routineName, "Activating Wifi connection to %s", deviceName));

        return WifiConnect(deviceName, authKey);
    }
    else
    {
        LOG((routineName, "Activating connection to %s", deviceName));

        connection = GetConnectionByIdentifier(deviceName);

        if ( connection != NULL )
        {
            connection->WifiConnection = (WifiConnectionHandle)1;

            Wait( 1000 );

            TriggerConnectionEvent( connection, WifiConnectedEvent );
        }

        return (WifiConnectionHandle)1;
    }

} // ActivateLinkInterface


void LinkStatusCallback(void* context, int errorCode, void* arg)
{
 //   const char * routineName = "LinkStatusCallback";
    //SystemConnectionEvent pppLinkEvent = LinkFailedEvent;
 //   SystemConnection * connection = (SystemConnection *)context;

    //switch(errorCode)
    //{
    //  case PPPERR_NONE:  /* No error. */
    //  {
    //      struct ppp_addrs *ppp_addrs = ((struct ppp_addrs *)arg);
    //      struct in_addr remoteIPAddress;
    //      struct in_addr localIPAddress;

 //           LOG( (routineName, "cn%d - PPP link opened.", connection->instance) );
 //           LOG( (routineName, "      Local IP Address  = %s", inet_ntoa(*(struct in_addr*)&(ppp_addrs->our_ipaddr.addr))) );
    //      LOG( (routineName, "      Remote IP Address = %s", inet_ntoa(*(struct in_addr*)&(ppp_addrs->his_ipaddr.addr))) );
    //      LOG( (routineName, "      Netmask           = %s", inet_ntoa(*(struct in_addr*)&(ppp_addrs->netmask.addr))) );
    //      LOG( (routineName, "      DNS1              = %s", inet_ntoa(*(struct in_addr*)&(ppp_addrs->dns1.addr))) );
    //      LOG( (routineName, "      DNS2              = %s", inet_ntoa(*(struct in_addr*)&(ppp_addrs->dns2.addr))) );
    //
    //      remoteIPAddress = *((struct in_addr*)&(ppp_addrs->his_ipaddr.addr));
    //      localIPAddress = *((struct in_addr*)&(ppp_addrs->our_ipaddr.addr));
    //
 //           connection->remoteIPAddress = remoteIPAddress.s_addr;
 //           connection->localIPAddress = localIPAddress.s_addr;

    //      pppLinkEvent = LinkUpEvent;

    //      break;
    //  }

    //  case PPPERR_PARAM: /* Invalid parameter. */
    //  {
 //           LOG( (routineName,"cn%d - ERROR (PPPERR_PARAM): Invalid parameter.", connection->instance) );
 //           break;
    //  }
    //
    //  case PPPERR_OPEN:  /* Unable to open PPP link. */
    //  {
 //           LOG( (routineName,"cn%d - ERROR (PPPERR_OPEN): Unable to open PPP link.", connection->instance) );
    //      break;
    //  }

    //  case PPPERR_DEVICE: /* Invalid I/O device for PPP. */
    //  {
 //           LOG((routineName,"cn%d - ERROR (PPPERR_DEVICE): Invalid I/O device for PPP.", connection->instance) );
    //      break;
    //  }

    //  case PPPERR_ALLOC: /* Unable to allocate resources. */
    //  {
 //           LOG((routineName,"cn%d - ERROR (PPPERR_ALLOC): Unable to allocate resources.", connection->instance));
    //      break;
    //  }

    //  case PPPERR_USER: /* User interrupt. */
    //  {
 //           LOG((routineName,"cn%d - ERROR (PPPERR_USER): Connection closed by user.", connection->instance));
    //      pppLinkEvent = LinkDownEvent;
    //      break;
    //  }

    //  case PPPERR_CONNECT: /* Connection lost. */
    //  {
 //           LOG((routineName,"cn%d - ERROR (PPPERR_CONNECT): Connection lost.", connection->instance));
    //      break;
    //  }

    //  case PPPERR_AUTHFAIL: /* Failed authentication challenge. */
    //  {
 //           LOG((routineName,"cn%d - ERROR (PPPERR_AUTHFAIL): Failed authentication challenge.", connection->instance));
    //      break;
    //  }
    //
    //  case PPPERR_PROTOCOL: /* Failed to meet protocol. */
    //  {
 //           LOG( (routineName,"cn%d - ERROR (PPPERR_PROTOCOL): Failed to meet protocol.", connection->instance) );
    //      pppLinkEvent = LinkDownEvent;
    //      break;
    //  }
    //
    //  default:
    //  {
 //           LOG((routineName,"cn%d - ERROR: Unknown error code %d", connection->instance, errorCode));
    //      break;
    //  }
    //}

    //if (pppLinkEvent != NoEvent)
    //{
    //  TriggerConnectionEvent( connection, pppLinkEvent );
    //}

} // LinkStatusCallback



