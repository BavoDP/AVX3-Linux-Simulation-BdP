//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - CAN Tunnel Service API
///
/// This file defines the routines that make up the CAN Tunnel Service API.
///
/// @file   CANTunnelServiceAPI.h
///

#ifndef __CANTUNNELSERVICEAPI_H__
#define __CANTUNNELSERVICEAPI_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header Dependencies
//////////////////////////////////////////////////////////////////////////////////////////////

// Exclude rarely-used stuff from Windows headers
#define WIN32_LEAN_AND_MEAN

#include <Windows.h>

#ifdef __cplusplus
extern "C" {
#endif 

//////////////////////////////////////////////////////////////////////////////////////////////
//  CAN Tunnel Service API Routines
//////////////////////////////////////////////////////////////////////////////////////////////
void CANTunnelServiceStart( void );

void CANTunnelServiceStop( void );

int SendToCANTunnel( int instance, unsigned char * dataBuffer, int dataLength );

int ReceiveFromCANTunnel( int instance, unsigned char * dataBuffer, int bufferCapacity );

BOOL CANTunnelIsConnected( void );

#ifdef __cplusplus
}
#endif 

#endif /* __CANTUNNELSERVICEAPI_H__ */