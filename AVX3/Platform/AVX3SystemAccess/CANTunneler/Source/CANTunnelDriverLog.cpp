//////////////////////////////////////////////////////////////////////////////////////////////
///
/// CAN Tunnel Driver Log
///
/// This file implements the CAN Tunnel driver routines that records CAN frames in a trace log
/// to allow the CAN traffic to be viewed and analysed in the event of a problem.
///
/// @file   CANTunnelDriverLog.cpp
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdint.h>
#include <stdio.h>
#include <Windows.h>

#include "TraceLog/TraceLogAPI.h"

#include "CANTunnelDriverLog.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  Macro Definitions
//
#define MAXIMUM_LOGNAME_LENGTH 20

//////////////////////////////////////////////////////////////////////////////////////////////
//  Type Definitions
//
using namespace HamJet::Protocols::BaseProtocol;

namespace HamJet {
namespace SystemAccess {
namespace AVX3
{
    //////////////////////////////////////////////////////////////////////////////////////////////
    //  Private Routine Declarations
    //

    //////////////////////////////////////////////////////////////////////////////////////////////
    //  Private Data
    //
    TraceLogHandle _canTunnelDriverLog[2] = {NULL, NULL};

    //////////////////////////////////////////////////////////////////////////////////////////////
    //  Public Routines
    //////////////////////////////////////////////////////////////////////////////////////////////

    /// CANTunnelDriverLogOpen
    ///
    int CANTunnelDriverLogOpen( int instance, char* logFolderName, char* userId )
    {
        int  errorCode = 0;
        char logName[MAXIMUM_LOGNAME_LENGTH];

        sprintf_s( logName, MAXIMUM_LOGNAME_LENGTH, "CANTunnel%dDriverLog", instance );

        _canTunnelDriverLog[instance] = TraceLogOpen( (const char*)logFolderName, (const char*)userId, (const char *)logName, &errorCode );

        return errorCode;

    } // CANTunnelDriverLogOpen


    /// CANTunnelDriverLogClose
    ///
    void CANTunnelDriverLogClose( int instance )
    {
        if ( _canTunnelDriverLog[instance] != NULL )
        {
            TraceLogClose( _canTunnelDriverLog[instance] );
            _canTunnelDriverLog[instance] = NULL;
        }

    } // CANTunnelDriverLogClose


    /// CANTunnelDriverLogRecordEntry
    ///
    void CANTunnelDriverLogRecordEntry( int          instance,
                                        const char * source,
                                        CANFrame     frame )
    {
        char     dataBuffer[1000];
        wchar_t  wideTextBuffer[1000];
        int      length;
        uint32_t index;

        dataBuffer[0] = '\0';

        for ( index = 0; index < frame.DataCapacity; index++ )
        {
            sprintf_s( dataBuffer, "%s%x,", dataBuffer, frame.Data()[index] );
        }

        length = swprintf_s( wideTextBuffer, ( sizeof( wideTextBuffer ) / sizeof( wchar_t ) ), L"%x|%d|%S", frame.Identifier(),
                                                                                                            frame.DLC(),
                                                                                                            dataBuffer );

        if ( _canTunnelDriverLog[instance] != NULL )
        {
            TraceLogRecordEntry( _canTunnelDriverLog[instance], source, wideTextBuffer );
        }

    } // CANTunnelDriverLogRecordEntry

} // namespace AVX3
} // namespace SystemAccess
} // namespace HamJet
