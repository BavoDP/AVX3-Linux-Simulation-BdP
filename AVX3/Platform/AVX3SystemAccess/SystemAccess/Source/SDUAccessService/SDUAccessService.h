//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - SDU Access Service
///
/// This file defines the routines that provide access to the SDU COM
///
/// @file   SDUAccessService.h
///

#ifndef __SDUACCESSSERVICE_H__
#define __SDUACCESSSERVICE_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header Dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include "SystemAccess/SDUAccessServiceAPI.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  SDU Access Service Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// SDUAccessServiceInit
/// Initialisation - Must be called before any other functions
///
void SDUAccessServiceInit(void);

/// SDUAccessOpenSession
///
SDUSessionHandle SDUAccessOpenSession( char * sduIdentifier,
                                       int    servicePort );

/// SDUAccessCloseSession
///
void SDUAccessCloseSession( SDUSessionHandle session );

/// SDUAccessSend
///
int SDUAccessSend( SDUSessionHandle session, 
                   unsigned char *  dataBuffer,
                   int              dataLength );


/// SDUAccessSetRxRateLimit
/// Set the TCP recieve rate limit.
/// A limit of 0 Bytes/S turns off rate limiting
///
void SDUAccessSetRxRateLimit( unsigned int bytesPerS );

/// SDUAccessReceive
///
int SDUAccessReceive( SDUSessionHandle session,
                      unsigned char *  dataBuffer,
                      int              bufferCapacity );

/// SDUAccessDumpLWIPStatistics
///
void SDUAccessDumpLWIPStatistics( void );

#endif /* __SDUACCESSSERVICE_H__ */