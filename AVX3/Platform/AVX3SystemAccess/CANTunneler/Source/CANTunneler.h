//////////////////////////////////////////////////////////////////////////////////////////////
///
/// CAN Tunneler
///
/// This file defines the CANTunneler class.
///
/// @file   CANTunneler.h
///

#ifndef __CANTUNNELER_H__
#define __CANTUNNELER_H__

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header dependencies
//////////////////////////////////////////////////////////////////////////////////////////////
#include <stdint.h>

#include "HamRTime/Extensions/Blocking/Win32EventHandler.h"
#include "HamRTime/Extensions/Blocking/Win32Reactor.h"
#include "HamRTime/Extensions/Comms/Win32DataHandler.h"
#include "HamRTime/Extensions/Comms/Win32ServerPipe.h"

#include "CANTunnelDriver.h"

//////////////////////////////////////////////////////////////////////////////////////////////
//  CAN Tunneler Macro Definitions
//////////////////////////////////////////////////////////////////////////////////////////////
#define MAX_TOOL_CONNECTIONS 8

namespace HamJet {
namespace SystemAccess {
namespace AVX3
{
    //////////////////////////////////////////////////////////////////////////////////////////////
    //  CAN Tunneler Class Definition
    //////////////////////////////////////////////////////////////////////////////////////////////
    class CANTunneler : public HamJet::RTE::Comms::DataHandler
    {
    public:
        CANTunneler( int CANInstance, char* logFolderName, char* userId );
        ~CANTunneler(void);

        void Start(void);
        void Stop(void);

        void DumpCounters(void);
        void GetCounters(char * serialisedDataBuffer, int bufferCapacity  );
        void EnableLogging(void);
        void DisableLogging(void);

        void TestSendToTools(void);
        void TestSendToTunnel(void);

        /// Dispatch data received from the tools
        ///
        /// @see DataHandler::Dispatch
        ///
        bool Dispatch( HamJet::RTE::Blocking::EventHandler* psource, uint8_t* pbuffer, uint32_t count ) override;

        /// Called when the pipe is connected
        /// No need to do anything
        ///
        /// @see DataHandler::Connected
        ///
        void Connected( HamJet::RTE::Blocking::EventHandler* psource ) override {}

        void Log( const char * format, ... );

        int CANInstance;

        // Tools
        HamJet::RTE::Blocking::Reactor * ToolsReactor;
        HamJet::RTE::Comms::ServerPipeGroup * ToolsPipeGroup;

        // CAN Tunnel
        bool   ListenForTunnelNotifications;
        HANDLE TunnelEstablishedEvent;
        HANDLE TunnelLostEvent;
        bool   TunnelIsConnected;
        HANDLE ReceiveFromTunnelThread;
        CANTunnelDriver * TunnelDriver;

        // Counters
        int FramesReceivedFromTunnelCount;
        int FramesSentToTunnelCount;
        int MessagesReceivedFromToolsCount;
        int MessagesSentToToolsCount;

        int FrameReceiveFailuresCount;
        int FrameSendFailuresCount;
        int MessageReceiveFailuresCount;
        int MessageSendFailuresCount;

    private:

        bool   _started;

        // Tools
        HANDLE _receiveFromToolsThread;

        // CAN Tunnel
        HANDLE _tunnelNotificationThread;
    };

} // namespace AVX3
} // namespace SystemAccess
} // namespace HamJet

#endif // __CANTUNNELER_H__
