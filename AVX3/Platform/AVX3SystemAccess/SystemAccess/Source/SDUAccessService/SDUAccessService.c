//////////////////////////////////////////////////////////////////////////////////////////////
///
/// System Access - SDU Access Service
///
/// This file implements the routines that allow access to an SDU via TCP sockets.
///
/// @file   SDUAccessService.c
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <Windows.h>
#include <stdio.h>

//#include "lwip\stats.h"

#include "SocketsWrappers\SocketsWrapper.h"
#include "SystemAccessPointService\SystemConnection.h"
#include "SystemAccessLog\SystemAccessLog.h"
#include "SystemAccess\SDUAccessServiceAPI.h"
#include "SDUAccessService.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Macro Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
//  Type Definitions
//

//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Routine Declarations
//
SDUSessionHandle OpenSession( SystemConnection * connection,
                              int                servicePort );

OperationResult SendHTTPRequest( SDUSessionHandle session );

void ReceiveHTTPResponse( SDUSessionHandle session,
                          char * httpResponseBuffer,
                          int    httpResponseBufferCapacity,
                          int *  httpResponseLength );

void ExtractSDUIdentifier( char * responseBuffer,
                           char * sduIdentifier,
                           size_t sduIdentifierCapacity );

void DumpData( char *          dataString,
               unsigned char * dataBuffer,
               int             dataLength );

//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Data
//
// TCP receive rate limiting support
// controlled by setting the maximum number of bytes that can be received per interval
// intervals is less than a second to make the rate limiting less bursty
static unsigned int _maxBperInterval = 0;    // 0 implies no rate limit
static const int _intervalsPerS = 10;
static HANDLE _rxLimitLock = NULL;           // For thread-safety in EnforceRxRateLimit()


//////////////////////////////////////////////////////////////////////////////////////////////
//  Public Routines
//////////////////////////////////////////////////////////////////////////////////////////////

/// SDUAccessServiceInit
///
void SDUAccessServiceInit(void)
{
    if ( _rxLimitLock == NULL )
    {
        _rxLimitLock = CreateMutex( NULL, FALSE, NULL );
    }
}

/// SDUAccessOpenSession
///
SDUSessionHandle SDUAccessOpenSession( char * sduIdentifier,
                                       int    servicePort )
{
    SystemConnection * connection = GetConnectionByIdentifier( sduIdentifier );

    if ( connection == NULL )
    {
        return (SDUSessionHandle)INVALID_SDU_SESSION;
    }
    else
    {
        return OpenSession( connection, servicePort );
    }

} // SDUAccessOpenSession


/// SDUAccessCloseSession
///
void SDUAccessCloseSession( SDUSessionHandle session )
{
    if (session != INVALID_SDU_SESSION)
    {
        if (SocketClose(session) < 0)
        {
            LOG( ("SDUAccessCloseSession", "ERROR: Unable to close session.") );
        }
    }
    else
    {
        LOG( ("SDUAccessCloseSession", "ERROR: Attempting to close an invalid session.") );
    }

} // SDUAccessCloseSession


/// SDUAccessSend
///
int SDUAccessSend( SDUSessionHandle session,
                   unsigned char *  dataBuffer,
                   int              dataLength )
{
    int             totalBytesSent = 0;
    int             bytesSent = 0;
    unsigned char * dataPt = NULL;

    dataPt = dataBuffer;

    while ( totalBytesSent < dataLength )
    {
        if ( (bytesSent = SocketSend(session, dataPt, (dataLength - totalBytesSent))) < 0 )
        {
            LOG( ("SDUAccessSend", "ERROR (%d): Send failed.", errno) );
            break;
        }

        dataPt += bytesSent;
        totalBytesSent += bytesSent;
    }

    return totalBytesSent;

} // SDUAccessSend


/// SDUAccessSetRxRateLimit
///
/// Set the TCP recieve rate limit.
/// A limit of 0 Bytes/S turns off rate limiting
///
void SDUAccessSetRxRateLimit(unsigned int bytesPerS)
{
    // We do not need to claim the rxLimitLock
    // worst case is that
    unsigned int bPerInterval = 0;
    if (bytesPerS != 0)
    {
        bPerInterval = bytesPerS / _intervalsPerS;
        // ensure bPerInterval is non-zero
        if (bPerInterval == 0)
        {
            bPerInterval = 1;
        }
    }
    _maxBperInterval = bPerInterval;

} // SDUAccessSetRxRateLimit


/// EnforceRXRateLimit
///
/// Enforce the recieve rate limit.
/// Returns the number of bytes that the caller should attempt to read.
/// A return value of 0 indicates a fault.
///
/// Rate limiting is enforced by determining the maximum number of bytes
/// that can be recieved this interval or blocking until the next interval.
/// The recieve itself is not done here are a blocking read would block
/// all other threads indpendent of the availability of data on the particular
/// socket being read.
///
static int EnforceRXRateLimit( int nBytes )
{
    static DWORD intervalNumber = 0;
    static unsigned int intervalRxCount = 0;
    int space = 0;
    DWORD thisInterval;
    unsigned int maxBytes;

    if ( _maxBperInterval == 0 )
    {
        // rate limiting is disabled - allow client to read what it wants
        return nBytes;
    }

    if ( WaitForSingleObject( _rxLimitLock, INFINITE ) != WAIT_OBJECT_0 )
    {
        // Failed to claim lock
        return 0;
    }

    // We now hold the rxLimitLock - be sure to release it

    // capture maxBperInterval in case it changes on us whilst Sleep()ing
    // and re-check in case it changed whilst acquiring rxLimitLock
    maxBytes = _maxBperInterval;
    if ( maxBytes == 0 )
    {
        // rate limiting is disabled - allow client to read what it wants
        return nBytes;
    }

    thisInterval = GetTickCount() / ( 1000 / _intervalsPerS );

    if ( intervalNumber != thisInterval )
    {
        // Now in a new interval - reset counters
        intervalNumber = thisInterval;
        intervalRxCount = 0;
    }

    if ( intervalRxCount >= maxBytes )
    {
        // Wait for next interval
        // blocks ths thread AND all others waiting for the rxLimitLock

        DWORD nextTickCount = ( thisInterval + 1 )*( 1000 / _intervalsPerS );
        DWORD ms = nextTickCount - GetTickCount();
        if ( ms <= 1000 )
        {
            Sleep( ms );
        }
        else
        {
            // must have already rolled over - carry on immediately
        }
        // Now in a new interval - update counters
        intervalNumber = thisInterval + 1;
        intervalRxCount = 0;
    }
    space = maxBytes - intervalRxCount;
    if ( nBytes > space )
    {
        nBytes = space;
    }
    intervalRxCount += nBytes;
    ReleaseMutex( _rxLimitLock );
    return nBytes;

} // EnforceRXRateLimit


/// SDUAccessReceive
///
int SDUAccessReceive( SDUSessionHandle session,
                      unsigned char *  dataBuffer,
                      int              bufferCapacity )
{
    const char *    routineName = "SDUAccessReceive";
    int             stopReceiving = 0;
    int             capacityLeft = 0;
    int             totalBytesReceived = 0;
    int             bytesReceived = 0;
    unsigned char * dataPt = NULL;

//    char      dataString[1000];

    dataPt = dataBuffer;
    capacityLeft = bufferCapacity;

    while (stopReceiving == 0)
    {
        int nbytes = EnforceRXRateLimit(capacityLeft);
        bytesReceived = SocketReceive(session, dataPt, nbytes);

        if (bytesReceived == -1)
        {
            // An error has occurred on the socket - it is probably disconnected.
            // Be wary of logging anything here - previous logging caused logs 10's of GB in size!
            stopReceiving = 1;
        }
        else if (bytesReceived == 0)
        {
            //LOG( (routineName, "No bytes received") );
            //LOG( (routineName, "Total bytes received = %d", totalBytesReceived) );

            //DumpData(dataString, dataBuffer,totalBytesReceived);

            //LOG( (routineName, dataString ) );

            stopReceiving = 1;
        }
        else
        {
            totalBytesReceived += bytesReceived;
            dataPt += bytesReceived;
            capacityLeft -= bytesReceived;

            //LOG( (routineName, "Received %d bytes", bytesReceived) );

            //DumpData(dataString, dataBuffer,totalBytesReceived);

            //LOG( (routineName, dataString ) );

            //LOG( (routineName, "Capacity left = %d", capacityLeft) );

            if ( capacityLeft <= 0 )
            {
                //LOG( (routineName, "Total bytes received = %d", totalBytesReceived) );

                stopReceiving = 1;
            }
        }
    }

    return totalBytesReceived;

} // SDUAccessReceive


/// SDUAccessDumpLWIPStatistics
///
void SDUAccessDumpLWIPStatistics( void )
{
    //stats_display();

} // SDUAccessDumpLWIPStatistics


//////////////////////////////////////////////////////////////////////////////////////////////
//  Private Routines
//////////////////////////////////////////////////////////////////////////////////////////////

static SDUSessionHandle OpenSession( SystemConnection * connection,
                                     int                servicePort )
{
    const char *       routineName = "OpenSession";
    int                socket;
    int                connectResult;
    SDUSessionHandle   session = INVALID_SDU_SESSION;

    LOG( (routineName, "Opening session to %s at %d.%d.%d.%d.", connection->AccessPointIdentifier,
                                                                ((ntohl( connection->RemoteIPAddress) >> 24) & 0xff),
                                                                ((ntohl( connection->RemoteIPAddress) >> 16) & 0xff),
                                                                ((ntohl( connection->RemoteIPAddress) >> 8) & 0xff),
                                                                (ntohl( connection->RemoteIPAddress)) & 0xff) );
    if ( connection == NULL )
    {
        LOG( (routineName, "Connection is NULL.") );
    }
    else if ( connection->State != LinkEstablished )
    {
        LOG( (routineName, "Connection link is not established.") );
    }
    else
    {
        if ((socket = SocketOpenTCP()) < 0)
        {
            LOG( (routineName, "ERROR (%d): Unable to open socket.", errno) );
        }
        else
        {
            if ((connectResult = SocketConnect(socket, connection->RemoteIPAddress, servicePort)) < 0)
            {
                LOG( (routineName, "ERROR (%d): Unable to connect to server on port %d.", errno, servicePort) );
            }
            else
            {
                session = socket;
                LOG( (routineName, "Connected to server on port %d.", errno, servicePort) );
            }
        }
    }

    return session;

} // OpenSession


static OperationResult SendHTTPRequest( SDUSessionHandle session )
{
    OperationResult  result = OperationSuccessful;
    char             request[50];
    int              requestLength;
    int              bytesSent;

    if (session != INVALID_SDU_SESSION)
    {
        requestLength = sprintf_s( request, sizeof(request), "GET /serial HTTP/1.1\r\nConnection: close\r\n\r\n");

        bytesSent = SendToSDU(session, (unsigned char *)request, requestLength);

        if ( bytesSent < requestLength )
        {
            result = OperationFailed;
        }
    }

    return result;

} // SendHTTPRequest


static void ReceiveHTTPResponse( SDUSessionHandle session,
                                 char * httpResponseBuffer,
                                 int    httpResponseBufferCapacity,
                                 int *  httpResponseLength )
{
    unsigned char * dataPt = (unsigned char *)httpResponseBuffer;

    int bufferCapacityLeft = httpResponseBufferCapacity;

    int bytesReceived = ReceiveFromSDU(session, dataPt, bufferCapacityLeft );

   *httpResponseLength = 0;

    while ( bytesReceived > 0 )
    {
        *(dataPt + bytesReceived) = '\0';
        dataPt += bytesReceived;
        bufferCapacityLeft -= bytesReceived;
        *httpResponseLength += bytesReceived;

        bytesReceived = ReceiveFromSDU(session, dataPt, bufferCapacityLeft );
    }

} // ReceiveHTTPResponse


static void ExtractSDUIdentifier( char * responseBuffer,
                                  char * sduIdentifier,
                                  size_t sduIdentifierCapacity )
{
    char * startPt = (strstr( responseBuffer, "\r\n\r\n" ) + 4);
    char * endPt = NULL;

    if ( startPt != NULL )
    {
        endPt = strstr( startPt, "\n" );

        if ( endPt != NULL )
        {
            *endPt = '\0';

            if ( ( strlen( startPt ) + 4 ) < sduIdentifierCapacity )
            {
                sprintf_s( sduIdentifier, sduIdentifierCapacity, "%s", startPt );
            }
        }
    }

} // ExtracSDUIdentifier


static void DumpData( char *          dataString,
                      unsigned char * dataBuffer,
                      int             dataLength)
{
    char * dataPt;
    int    i;

    dataPt = (char *)dataBuffer;
    for (i=0; i < dataLength; i++)
    {
        sprintf_s(dataString, 1000,"%s[%d]", dataString, *dataPt);
        dataPt++;
    }
}

