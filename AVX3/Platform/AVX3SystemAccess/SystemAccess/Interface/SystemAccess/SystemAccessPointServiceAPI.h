//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Point Service API
///
/// This file contains the types and routines that make up the System Access Point Service API.
///
/// @file   SystemAccessPointServiceAPI.h
///

#ifndef __SYSTEMACCESSPOINTSERVICEAPI_H__
#define __SYSTEMACCESSPOINTSERVICEAPI_H__

#include <basetsd.h>

//////////////////////////////////////////////////////////////////////////////////////////////
//  Type Definitions
//////////////////////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus
extern "C" {
#endif
//////////////////////////////////////////////////////////////////////////////////////////////
//  System Access Point Service API Routines
//////////////////////////////////////////////////////////////////////////////////////////////
void SystemAccessPointServiceStart( void );

void SystemAccessPointServiceStop( int closeConnections );

int DeviceIsAvailable( void );

int StartSystemAccessPointScan();

void GetSystemAccessPointIdentifierList( UINT8* serialisedDataBuffer, int bufferCapacity );

int OpenConnection( char * accessPointIdentifier, char * accessPointAuthKey );

int CloseConnection( char * accessPointIdentifier );

void GetSystemAccessPointConnectionList( char* serialisedDataBuffer, int bufferCapacity );

void GetConnection( char * accessPointIdentifier, char* serialisedDataBuffer, int bufferCapacity );

int ReestablishExistingAccessPointConnection();

#ifdef __cplusplus
}
#endif

#endif /* __SYSTEMACCESSPOINTSERVICEAPI_H__ */