//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access Admin Service API
///
/// This file contains the types and routines that make up the System Access Admin Service API.
/// They can be used to start and stop System Access Services which manage connections
/// and provides access to an AVX system or simulation.
///
/// @file   SystemAccessAdminServiceAPI.h
///

#ifndef __SYSTEMACCESSADMINSERVICEAPI_H__
#define __SYSTEMACCESSADMINSERVICEAPI_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Type Definitions
//////////////////////////////////////////////////////////////////////////////////////////////

typedef enum
{
    Normal = 0,
    Simulation = 1

} SystemAccessMode;

#ifdef __cplusplus
extern "C" {
#endif

//////////////////////////////////////////////////////////////////////////////////////////////
//  System Access Admin Service API Routines
//////////////////////////////////////////////////////////////////////////////////////////////
void StartSystemAccess( SystemAccessMode mode, int * errorCode, int CloseConnections, char* logFolderName, char* userId );

void StopSystemAccess( int closeConnections );

void ResetWifi( int * errorCode );

void SelectWifiInterface( const char* guidData, int guidLength, int* errorCode );

#ifdef __cplusplus
}
#endif

#endif /* __SYSTEMACCESSADMINSERVICEAPI_H__ */