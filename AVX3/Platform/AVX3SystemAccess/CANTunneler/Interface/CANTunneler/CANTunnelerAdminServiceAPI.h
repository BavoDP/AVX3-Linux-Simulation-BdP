//////////////////////////////////////////////////////////////////////////////////////////////
///
/// CAN Tunneler Admin Service API
///
/// This file contains the types and routines that make up the CAN Tunneler Admin Service API.
///
/// @file   CANTunnelerAdminServiceAPI.h
///

#ifndef __CANTUNNELERADMINSERVICEAPI_H__
#define __CANTUNNELERADMINSERVICEAPI_H__

#ifdef __cplusplus
extern "C" {
#endif

//////////////////////////////////////////////////////////////////////////////////////////////
//  CAN Tunneler Admin Service API Routines
//////////////////////////////////////////////////////////////////////////////////////////////
void StartCANTunneler( char* logFolderName, char* userId );
void StopCANTunneler(void);
void GetCANTunnelerCounters( int instance, char * serialisedDataBuffer, int bufferCapacity );
void EnableCANTunnelerLogging( int instance );
void DisableCANTunnelerLogging( int instance );

#ifdef __cplusplus
}
#endif

#endif /* __CANTUNNELERADMINSERVICEAPI_H__ */