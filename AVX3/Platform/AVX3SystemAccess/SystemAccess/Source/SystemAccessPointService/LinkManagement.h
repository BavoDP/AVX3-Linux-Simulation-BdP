//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Service - Link Management
///
/// This file defines the routines that manage the link layer of the connection.
///
/// @file   LinkManagement.h
///

#ifndef __LINKMANAGEMENT_H__
#define __LINKMANAGEMENT_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include "WifiConnection/WifiConnectionAPI.h"
#include "SystemConnection.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Link Management Routines
//////////////////////////////////////////////////////////////////////////////////////////////

void                 InitialiseLinkManagement( void );
int                  StartLink( SystemConnection * connection,
                                WifiConnectionHandle wifiConnection );
void                 StopLink( SystemConnection * connection );
void                 DeactivateLinkCarrier( SystemConnection * connection );
void                 LinkCarrierDown( SystemConnection * connection );
WifiConnectionHandle ActivateLinkInterface( char * deviceName, char * authKey );
void                 LinkStatusCallback(void * context, int errorCode, void * arg);

#endif /* __LINKMANAGEMENT_H__ */
