//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - SDU Access Service API
///
/// This file implements the routines that make up the System Access SDU Access Service API.
///
/// @file   SDUAccessServiceAPI.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <Windows.h>

#include "SDUAccessService.h"
#include "SystemAccess/SDUAccessServiceAPI.h"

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

/// InitSDUAcess
///
void InitSDUAccess(void)
{
    SDUAccessServiceInit();
} // InitSDUAcess

/// OpenSDUSession
///
SDUSessionHandle OpenSDUSession( char * sduIdentifier,
                                 int    servicePort )
{
    return SDUAccessOpenSession( sduIdentifier, servicePort );

} // OpenSDUSession


/// CloseSDUSession
///
void CloseSDUSession( SDUSessionHandle session )
{
    SDUAccessCloseSession( session );

} // CloseSDUSession


/// SendToSDU
///
int SendToSDU( SDUSessionHandle session,
               unsigned char *  dataBuffer,
               int              dataLength )
{
    return SDUAccessSend( session, dataBuffer, dataLength );

} // SendToSDU

/// SetSDURxRateLimit
///
void SetSDURxRateLimit(unsigned int bytesPerSecond)
{
    SDUAccessSetRxRateLimit(bytesPerSecond);
} // SetSDURxRateLimit

/// ReceiveFromSDU
///
int ReceiveFromSDU( SDUSessionHandle session,
                    unsigned char *  dataBuffer,
                    int              bufferCapacity )
{
    return SDUAccessReceive( session, dataBuffer, bufferCapacity );

} // ReceiveFromSDU


/// DumpLWIPStatistics
///
void DumpLWIPStatistics( void )
{
    SDUAccessDumpLWIPStatistics();

} // DumpLWIPStatistics

