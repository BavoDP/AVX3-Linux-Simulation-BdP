//////////////////////////////////////////////////////////////////////////////////////////////
///
/// AVX3 System Access Interop Library API
///
/// The following ifdef block is the standard way of creating macros which make exporting
/// from a DLL simpler. All files within this DLL are compiled with the VCS_EXPORTS
/// symbol defined on the command line. This symbol should not be defined on any project
/// that uses this DLL. This way any other project whose source files include this file see
/// VAS_API functions as being imported from a DLL, whereas this DLL sees symbols
/// defined with this macro as being exported.
///
/// @file   HamJet.SystemAccess.AVX3.Interop.v1.h
///
#ifdef VAS_EXPORTS
#define VAS_API __declspec(dllexport)
#else
#define VAS_API __declspec(dllimport)
#endif

#include <basetsd.h>

#include "SystemAccess/SystemAccessAdminServiceAPI.h"
#include "SystemAccess/SystemAccessPointServiceAPI.h"
#include "SystemAccess/SystemAccessNotificationServiceAPI.h"
#include "SystemAccess/SDUAccessServiceAPI.h"
#include "CANTunneler/CANTunnelerAdminServiceAPI.h"


// System Access Admin Service
VAS_API int StartSystemAccessWrapper( int mode, int closeConnections, char* logFolderName, char* userId );
VAS_API void StopSystemAccessWrapper( int closeConnections );
VAS_API int ResetWifiWrapper( void );
VAS_API int WifiSelectInterfaceWrapper( const char* guidData, int guidLength );

// System Access Point Service
VAS_API int DeviceIsAvailableWrapper( void );
VAS_API int StartSystemAccessPointScanWrapper();
VAS_API void GetSystemAccessPointIdentifierListWrapper( UINT8* serialisedDataBuffer, unsigned int bufferCapacity );
VAS_API int OpenConnectionWrapper( char * sduIdentifier, char* sduAuthKey );
VAS_API int CloseConnectionWrapper( char * sduIdentifier );
VAS_API void GetSystemAccessPointConnectionListWrapper( char * serialisedDataBuffer, int bufferCapacity );
VAS_API void GetConnectionWrapper( char * sduIdentifier, char * serialisedDataBuffer, int bufferCapacity );
VAS_API int ReestablishExistingAccessPointConnectionWrapper( void );
VAS_API SystemAccessNotificationType AwaitSystemAccessNotificationWrapper( char * serialisedDataBuffer, int bufferCapacity );

// SDU Access Service
VAS_API SDUSessionHandle OpenSDUSessionWrapper( char * sduIdentifier, int servicePort );
VAS_API void CloseSDUSessionWrapper( SDUSessionHandle session );
VAS_API int SendToSDUWrapper( SDUSessionHandle session, unsigned char * dataBuffer, int dataLength );
VAS_API void SetSDURxRateLimitWrapper( unsigned int bytesPerSecond );
VAS_API int ReceiveFromSDUWrapper( SDUSessionHandle session, unsigned char * dataBuffer, int bufferCapacity );
VAS_API void DumpLWIPStatisticsWrapper( void );

// CAN Tunneler Admin Service
VAS_API void StartCANTunnelerWrapper( char* logFolderName, char* userId );
VAS_API void StopCANTunnelerWrapper( void );
VAS_API void GetCANTunnelerCountersWrapper( int instance, char * serialisedDataBuffer, int bufferCapacity );
VAS_API void EnableCANTunnelerLoggingWrapper( int instance );
VAS_API void DisableCANTunnelerLoggingWrapper( int instance );
