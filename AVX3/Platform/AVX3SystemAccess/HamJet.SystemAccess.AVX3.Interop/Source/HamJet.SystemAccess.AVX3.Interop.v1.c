//////////////////////////////////////////////////////////////////////////////////////////////
///
/// AVX3 System Access Interop Library API
///
/// Defines the exported functions for the DLL application.
///
/// @file   HamJet.SystemAccess.AVX3.Interop.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////

// HamJet.SystemAccess.AVX3.Interop.c : Defines the exported functions for the DLL application.
//
#include "AVX3SystemAccessInterop/HamJet.SystemAccess.AVX3.Interop.v1.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  System Access Admin Service
//////////////////////////////////////////////////////////////////////////////////////////////

VAS_API int StartSystemAccessWrapper( int mode, int closeConnections, char* logFolderName, char* userId )
{
    int errorCode = -1;
    StartSystemAccess( (SystemAccessMode)mode, &errorCode, closeConnections, logFolderName, userId );
    return errorCode;
}

VAS_API void StopSystemAccessWrapper( int closeConnections  )
{
    StopSystemAccess( closeConnections );
}

VAS_API int ResetWifiWrapper( void )
{
    int errorCode = -1;
    ResetWifi( &errorCode );
    return errorCode;
}

VAS_API int WifiSelectInterfaceWrapper( const char* guidData, int guidLength )
{
    int errorCode = -1;

    SelectWifiInterface( guidData, guidLength, &errorCode );
    return errorCode;
}

//////////////////////////////////////////////////////////////////////////////////////////////
//  System Access Point Service
//////////////////////////////////////////////////////////////////////////////////////////////

VAS_API int DeviceIsAvailableWrapper( void )
{
    return DeviceIsAvailable();
}

VAS_API int StartSystemAccessPointScanWrapper()
{
    return StartSystemAccessPointScan();
}

VAS_API void GetSystemAccessPointIdentifierListWrapper( UINT8*        serialisedDataBuffer,
                                                        unsigned int bufferCapacity )
{
    GetSystemAccessPointIdentifierList( serialisedDataBuffer, bufferCapacity );
}

VAS_API int OpenConnectionWrapper( char * systemAccessPointIdentifier, char * systemAccessPointAuthKey )
{
    return OpenConnection( systemAccessPointIdentifier, systemAccessPointAuthKey );
}

VAS_API int CloseConnectionWrapper( char * systemAccessPointIdentifier )
{
    return CloseConnection( systemAccessPointIdentifier );
}

VAS_API void GetConnectionWrapper( char * systemAccessPointIdentifier,
                                   char * serialisedDataBuffer,
                                   int bufferCapacity )
{
    GetConnection( systemAccessPointIdentifier, serialisedDataBuffer, bufferCapacity );
}

VAS_API int ReestablishExistingAccessPointConnectionWrapper( void )
{
    return ReestablishExistingAccessPointConnection();
}

VAS_API void GetSystemAccessPointConnectionListWrapper( char * serialisedDataBuffer,
                                                        int    bufferCapacity )
{
    GetSystemAccessPointConnectionList( serialisedDataBuffer, bufferCapacity );
}

VAS_API SystemAccessNotificationType AwaitSystemAccessNotificationWrapper( char * serialisedDataBuffer,
                                                                           int    bufferCapacity )
{
    return AwaitSystemAccessNotification( serialisedDataBuffer, bufferCapacity );
}

//////////////////////////////////////////////////////////////////////////////////////////////
//  SDU Access Service
//////////////////////////////////////////////////////////////////////////////////////////////

VAS_API SDUSessionHandle OpenSDUSessionWrapper( char * sduIdentifier,
                                                int    servicePort )
{
    return OpenSDUSession( sduIdentifier, servicePort );
}

VAS_API void CloseSDUSessionWrapper( SDUSessionHandle session )
{
    CloseSDUSession( session );
}

VAS_API int SendToSDUWrapper( SDUSessionHandle session,
                              unsigned char *  dataBuffer,
                              int              dataLength )
{
    return SendToSDU( session, dataBuffer, dataLength );
}

VAS_API void SetSDURxRateLimitWrapper(unsigned int bytesPerSecond)
{
    SetSDURxRateLimit(bytesPerSecond);
}

VAS_API int ReceiveFromSDUWrapper( SDUSessionHandle session,
                                   unsigned char *  dataBuffer,
                                   int              bufferCapacity )
{
    return ReceiveFromSDU( session, dataBuffer, bufferCapacity );
}

VAS_API void DumpLWIPStatisticsWrapper( void )
{
    DumpLWIPStatistics();
}

//////////////////////////////////////////////////////////////////////////////////////////////
//  CAN Tunneler Admin Service
//////////////////////////////////////////////////////////////////////////////////////////////

VAS_API void StartCANTunnelerWrapper( char* logFolderName, char* userId)
{
    StartCANTunneler( logFolderName, userId );
}

VAS_API void StopCANTunnelerWrapper( void )
{
    StopCANTunneler();
}

VAS_API void GetCANTunnelerCountersWrapper( int   instance,
                                            char* serialisedDataBuffer,
                                            int   bufferCapacity )
{
    GetCANTunnelerCounters( instance, serialisedDataBuffer, bufferCapacity );
}

VAS_API void EnableCANTunnelerLoggingWrapper( int instance )
{
    EnableCANTunnelerLogging( instance );
}

VAS_API void DisableCANTunnelerLoggingWrapper( int instance )
{
    DisableCANTunnelerLogging( instance );
}

