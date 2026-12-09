//////////////////////////////////////////////////////////////////////////////////////////////
///
/// Wifi Connection API
///
/// This file contains the types and routines that make up the Wifi Connection API.
/// They can be used to initiate a Wifi connection to an AVX3 system.
///
/// @file   WifiConnectionAPI.h
///

#ifndef __WIFICONNECTIONAPI_H__
#define __WIFICONNECTIONAPI_H__

// Needed for UINT8
#include <basetsd.h>

//////////////////////////////////////////////////////////////////////////////////////////////
//  Wifi Connection Type Definitions
//////////////////////////////////////////////////////////////////////////////////////////////

typedef enum
{
    OperationSuccessful = 0,
    OperationFailed = 1,
    WifiConnectionLost = 2

} OperationResult;

typedef void * WifiConnectionHandle;

typedef enum
{
    WifiConnected = 0,
    WifiFailed = 1,
    WifiDisconnected = 2,
    WifiUnavailable = 3,
    WifiAccessPointScanComplete = 4,
    WifiAccessPointScanFail = 5

} WifiEvent;


//////////////////////////////////////////////////////////////////////////////////////////////
//  Wifi Connection Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// WifiStart
///
#ifdef __cplusplus
extern "C" {
#endif
OperationResult WifiStart( void( *eventHandler )( WifiEvent, WifiConnectionHandle, char * ), int * errorCode, int closeConnections, char* logFolderName, char* userId);
#ifdef __cplusplus
}
#endif

/// WifiSelectInterface
///
#ifdef __cplusplus
extern "C" {
#endif
void WifiSelectInterface( const char* guidData, int guidLength, int* errorCode );
#ifdef __cplusplus
}
#endif


/// WifiStop
///
#ifdef __cplusplus
extern "C" {
#endif
void WifiStop( void );
#ifdef __cplusplus
}
#endif

/// WifiDeviceIsAvailable
///
#ifdef __cplusplus
extern "C" {
#endif
int WifiDeviceIsAvailable( void );
#ifdef __cplusplus
}
#endif

/// WifiStartAccessPointScan
///
#ifdef __cplusplus
extern "C" {
#endif
OperationResult WifiStartAccessPointScan( );
#ifdef __cplusplus
}
#endif

/// WifiGetAccessPointIdentifierList
///
/// The identifier list is returned as a byte array with the identifiers
/// separated by null terminators. Any access points of zero length or containing
/// a null terminator will be ignored.
///
#ifdef __cplusplus
extern "C" {
#endif
OperationResult WifiGetAccessPointIdentifierList( UINT8*        accessPointIdentifierList,
                                                  unsigned int  accessPointIdentifierListCapacity );
#ifdef __cplusplus
}
#endif

/// WifiConnect
///
#ifdef __cplusplus
extern "C" {
#endif
WifiConnectionHandle WifiConnect(char * ssid, char * authKey);
#ifdef __cplusplus
}
#endif

/// WifiDisconnect
///
#ifdef __cplusplus
extern "C" {
#endif
void WifiDisconnect(char * ssid);
#ifdef __cplusplus
}
#endif

/// WifiDisconnect
///
#ifdef __cplusplus
extern "C" {
#endif
WifiConnectionHandle WifiGetConnectedSSID(char * ssid, unsigned int ssidLength );
#ifdef __cplusplus
}
#endif

#endif /* __WIFICONNECTIONAPI_H__ */