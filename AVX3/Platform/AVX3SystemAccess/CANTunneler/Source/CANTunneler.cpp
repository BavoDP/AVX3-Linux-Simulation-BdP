//////////////////////////////////////////////////////////////////////////////////////////////
///
/// CAN Tunneler
///
/// This file implements the routines for the CANTunneler class.
///
/// @file   CANTunneler.cpp
///

//////////////////////////////////////////////////////////////////////////////////////////////
//  Header files
//
#include <stdint.h>
#include <stdio.h>

#include "HamRTime/Timing/SystemTick.h"

#include "IPCProtocol/Protocol.h"

#include "SystemAccess/SystemAccessNotificationServiceAPI.h"
#include "SystemAccess/SystemAccessLogAPI.h"
#include "SystemAccess/CANTunnelServiceAPI.h"

#include "CANTunneler.h"

using namespace HamJet::RTE::Timing;
using namespace HamJet::RTE::Blocking;
using namespace HamJet::RTE::Comms;
using namespace HamJet::Protocols::BaseProtocol;
using namespace HamJet::Protocols::IPCProtocol;
using namespace HamJet::Drivers;

//////////////////////////////////////////////////////////////////////////////////////////////
//  Constant Data
//
const uint32_t TunnelEventCount = 2;
const uint32_t EncodedCANMessageSize = 28;   // 28 is the value of CANMessage::EncodedSize()

namespace HamJet {
namespace SystemAccess {
namespace AVX3
{
    //////////////////////////////////////////////////////////////////////////////////////////////
    //  Private Routine Declarations
    //
    void ReceiveFromTools(void * arg);
    void ReceiveFromTunnel(void * arg);
    void ListenForNotifications(void * arg);

    void ToCANFrame( const CANMessage& message, CANFrame& frame );
    void FromCANFrame( const CANFrame& frame, CANMessage& message );

    //////////////////////////////////////////////////////////////////////////////////////////////
    //  CANTunneler Class Routines
    //////////////////////////////////////////////////////////////////////////////////////////////

    /// CANTunneler Constructor
    ///
    CANTunneler::CANTunneler( int CANInstance, char* logFolderName, char* userId ) : CANInstance(CANInstance)
    {
        ToolsReactor = new Reactor();

        const char * pipeName;

        if ( CANInstance == 1 )
        {
            pipeName = "\\\\.\\pipe\\HJ.CANTN1";
        }
        else
        {
            pipeName = "\\\\.\\pipe\\HJ.CANTN0";
        }

        ToolsPipeGroup = new ServerPipeGroup(pipeName, this, MAX_TOOL_CONNECTIONS);
        ToolsReactor->Add(ToolsPipeGroup);

        ListenForTunnelNotifications = false;
        TunnelIsConnected = false;
        TunnelDriver = new CANTunnelDriver( CANInstance, logFolderName, userId );

        FramesReceivedFromTunnelCount = 0;
        FramesSentToTunnelCount = 0;
        MessagesReceivedFromToolsCount = 0;
        MessagesSentToToolsCount = 0;

        FrameReceiveFailuresCount = 0;
        FrameSendFailuresCount = 0;
        MessageReceiveFailuresCount = 0;
        MessageSendFailuresCount = 0;

        _started = false;
    }


    /// CANTunneler Destructor
    ///
    CANTunneler::~CANTunneler(void)
    {
    }


    void CANTunneler::Start()
    {
        DWORD receiveFromToolsThreadId;
        DWORD tunnelNotificationThreadId;
        DWORD receiveFromTunnelThreadId;

        if ( !_started )
        {
            ListenForTunnelNotifications = true;

            if ( CANTunnelIsConnected() == TRUE )
            {
                TunnelIsConnected = true;
            }
            else
            {
                TunnelIsConnected = false;
            }

            // Threads
            _receiveFromToolsThread = CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)ReceiveFromTools, this,
                                                    0, &receiveFromToolsThreadId );

            _tunnelNotificationThread = CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)ListenForNotifications, this,
                                                      0, &tunnelNotificationThreadId );

            if ( TunnelIsConnected )
            {
                ReceiveFromTunnelThread = CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)ReceiveFromTunnel, this,
                                                        0, &receiveFromTunnelThreadId );
            }
            else
            {
                ReceiveFromTunnelThread = NULL;
            }

            // Events
            TunnelEstablishedEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
            TunnelLostEvent = CreateEvent(NULL, FALSE, FALSE, NULL);

            // Counters
            FramesReceivedFromTunnelCount = 0;
            FramesSentToTunnelCount = 0;
            MessagesReceivedFromToolsCount = 0;
            MessagesSentToToolsCount = 0;

            FrameReceiveFailuresCount = 0;
            FrameSendFailuresCount = 0;
            MessageReceiveFailuresCount = 0;
            MessageSendFailuresCount = 0;

            _started = true;
        }

    } // Start


    void CANTunneler::Stop()
    {
        if ( _started )
        {
            ListenForTunnelNotifications = false;

            CloseHandle(TunnelEstablishedEvent);
            TunnelEstablishedEvent = NULL;
            CloseHandle(TunnelLostEvent);
            TunnelLostEvent = NULL;

            TunnelIsConnected = false;
            ToolsReactor->WaitStopped();

            if ( ReceiveFromTunnelThread != NULL )
            {
                CloseHandle(ReceiveFromTunnelThread);
                ReceiveFromTunnelThread = NULL;
            }

            CloseHandle(_tunnelNotificationThread);
            _tunnelNotificationThread = NULL;
            CloseHandle(_receiveFromToolsThread);
            _receiveFromToolsThread = NULL;

            _started = false;
        }

    } // Stop


    bool CANTunneler::Dispatch(EventHandler* psource, uint8_t* pbuffer, uint32_t count)
    {
        CANMessage message;

        message.UnpackFromBytes( pbuffer, count );

        MessagesReceivedFromToolsCount++;

        CANFrame frame;

        ToCANFrame( message, frame );

        if ( TunnelDriver->Send(frame) )
        {
            FramesSentToTunnelCount++;

            return true;
        }
        else
        {
            FrameSendFailuresCount++;

            return false;
        }

    } // Dispatch


    void CANTunneler::GetCounters( char * serialisedDataBuffer,
                                   int    bufferCapacity )
    {
        char * dataPt;
        int    capacityLeft;
        int    bytesPrinted;
        int    index;

        dataPt = serialisedDataBuffer;
        capacityLeft = bufferCapacity;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "<?xml version=\"1.0\" encoding=\"utf-8\"?>\r\n" );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "<CANTunnelCounters>\r\n" );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <CANTunnelInstance>%d</CANTunnelInstance>\r\n",
                                  CANInstance );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <MessagesReceivedFromToolsCount>%d</MessagesReceivedFromToolsCount>\r\n",
                                  MessagesReceivedFromToolsCount );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <MessageReceiveFailuresCount>%d</MessageReceiveFailuresCount>\r\n",
                                  MessageReceiveFailuresCount );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <FramesSentToTunnelCount>%d</FramesSentToTunnelCount>\r\n",
                                  FramesSentToTunnelCount );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <FrameSendFailuresCount>%d</FrameSendFailuresCount>\r\n",
                                  FrameSendFailuresCount );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <MessagesSentToToolsCount>%d</MessagesSentToToolsCount>\r\n",
                                  MessagesSentToToolsCount );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <MessageSendFailuresCount>%d</MessageSendFailuresCount>\r\n",
                                  MessageSendFailuresCount );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <FramesReceivedFromTunnelCount>%d</FramesReceivedFromTunnelCount>\r\n",
                                  FramesReceivedFromTunnelCount );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <FrameReceiveFailuresCount>%d</FrameReceiveFailuresCount>\r\n",
                                  TunnelDriver->InvalidNILFrames );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <TunnelDriverCounters>\r\n" );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "        <NILFramesReceived>%d</NILFramesReceived>\r\n",
                                  TunnelDriver->NILFramesReceived );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "        <ReceiveErrors>%d</ReceiveErrors>\r\n",
                                  TunnelDriver->ReceiveErrors );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "        <InvalidNILFrames>%d</InvalidNILFrames>\r\n",
                                  TunnelDriver->InvalidNILFrames );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "        <NILFramesSent>%d</NILFramesSent>\r\n",
                                  TunnelDriver->NILFramesSent );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "        <SendErrors>%d</SendErrors>\r\n",
                                  TunnelDriver->TransmitErrors );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "        <InvalidCANFrames>%d</InvalidCANFrames>\r\n",
                                  TunnelDriver->InvalidCANFrames );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    </TunnelDriverCounters>\r\n" );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    <NILFramesPerNILBuffer>\r\n" );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        for ( index = 0; index < MAXIMUM_NILFRAMES_PER_NILBUNDLE; index++ )
        {
            bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                      "        <Entry>%d</Entry>\r\n",
                                      TunnelDriver->NILFramesPerNILBuffer[index] );
            dataPt += bytesPrinted;
            capacityLeft -= bytesPrinted;
        }

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "    </NILFramesPerNILBuffer>\r\n" );
        dataPt += bytesPrinted;
        capacityLeft -= bytesPrinted;

        bytesPrinted = sprintf_s( dataPt, capacityLeft,
                                  "</CANTunnelCounters>\r\n" );

    } // GetCounters


    void CANTunneler::DumpCounters()
    {
        Log( "============================================================\r\n" );
        Log( "CAN Tunneler %d Counters\r\n\r\n", CANInstance );
        Log( " From Tools\r\n" );
        Log( "  Messages received        %d\r\n", MessagesReceivedFromToolsCount );
        Log( "  Message receive failures %d\r\n", MessageReceiveFailuresCount );
        Log( " To Tunnel\r\n" );
        Log( "  Frames sent              %d\r\n", FramesSentToTunnelCount );
        Log( "  Frame send falures       %d\r\n", FrameSendFailuresCount );
        Log( " To Tools\r\n" );
        Log( "  Messages sent            %d\r\n", MessagesSentToToolsCount );
        Log( "  Message send falures     %d\r\n", MessageSendFailuresCount );
        Log( " From Tunnel\r\n" );
        Log( "  Frames received          %d\r\n", FramesReceivedFromTunnelCount );
        Log( "  Frame receive failures   %d\r\n", FrameReceiveFailuresCount );
        Log( "============================================================\r\n" );
        Log( "CAN Tunnel Driver Counters\r\n" );
        Log( " NIL Frames received       %d\r\n", TunnelDriver->NILFramesReceived );
        Log( " Received errors           %d\r\n", TunnelDriver->ReceiveErrors );
        Log( " Invalid NIL frames        %d\r\n", TunnelDriver->InvalidNILFrames );
        Log( " NIL Frames sent           %d\r\n", TunnelDriver->NILFramesSent );
        Log( " Send errors               %d\r\n", TunnelDriver->TransmitErrors );
        Log( " Invalid CAN frames        %d\r\n", TunnelDriver->InvalidCANFrames );
        Log( "============================================================\r\n" );

    } // DumpCounters


    void CANTunneler::EnableLogging()
    {
        Log( "Tunneler %d - Enabling logging\r\n", CANInstance );

        TunnelDriver->EnableLogging();

    } // EnableLogging


    void CANTunneler::DisableLogging()
    {
        Log( "Tunneler %d - Disabling logging\r\n", CANInstance );

        TunnelDriver->DisableLogging();

    } // DisableLogging


    void CANTunneler::Log( const char * format, ...  )
    {
        const char * source = "CANTunneler";
        va_list argList;

        va_start( argList, format );

        RecordSystemAccessLogEntry( source, format, argList );

        va_end( argList );

    } // Log


    void ReceiveFromTools(void * arg)
    {
        CANTunneler * tunneler = (CANTunneler *)arg;

        (tunneler->ToolsReactor)->Run();

    } // ReceiveFromTools


    void ListenForNotifications(void * arg)
    {
        const DWORD tunnelEstablishedEventIndex = 0;
        const DWORD tunnelLostEventIndex = 1;

        CANTunneler * tunneler = (CANTunneler *)arg;

        HANDLE tunnelEvents[TunnelEventCount];
        tunnelEvents[tunnelEstablishedEventIndex] = tunneler->TunnelEstablishedEvent;
        tunnelEvents[tunnelLostEventIndex] = tunneler->TunnelLostEvent;

        // Subscribe to notifications
        SubscribeToSystemAccessNotification( tunneler->CANInstance,
                                             CANTunnelEstablished,
                                             tunneler->TunnelEstablishedEvent );

        SubscribeToSystemAccessNotification( tunneler->CANInstance,
                                             CANTunnelLost,
                                             tunneler->TunnelLostEvent );

        while ( tunneler->ListenForTunnelNotifications == true )
        {
            DWORD indexOfSignaledEvent = WaitForMultipleObjects( TunnelEventCount, tunnelEvents, FALSE, 1000);

            switch (indexOfSignaledEvent)
            {
                case WAIT_OBJECT_0 + tunnelEstablishedEventIndex:

                    DWORD  receiveFromTunnelThreadId;

                    tunneler->TunnelIsConnected = true;

                    tunneler->ReceiveFromTunnelThread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)ReceiveFromTunnel, tunneler, 0, &receiveFromTunnelThreadId);

                    break;

                case WAIT_OBJECT_0 + tunnelLostEventIndex:

                    tunneler->TunnelIsConnected = false;

                    // Wait for a small (arbitrary) amount of time before closing the receive thread.
                    Sleep(300);

                    CloseHandle(tunneler->ReceiveFromTunnelThread);
                    tunneler->ReceiveFromTunnelThread = NULL;

                    break;

                default:
                    break;
            }
        }

        // Unsubscribe from notifictions

        UnsubscribeFromSystemAccessNotification( tunneler->CANInstance,
                                                 CANTunnelEstablished );

        UnsubscribeFromSystemAccessNotification( tunneler->CANInstance,
                                                 CANTunnelLost );

    } // ListenForNotifications


    void ReceiveFromTunnel(void * arg)
    {
        CANTunneler * tunneler = (CANTunneler *)arg;

        CANFrame canFrame;

        while ( tunneler->TunnelIsConnected == true )
        {
            if ( ( tunneler->TunnelDriver )->Fetch( canFrame ) )
            {
                tunneler->FramesReceivedFromTunnelCount++;

                CANMessage canMessage;

                FromCANFrame( canFrame, canMessage );

                uint8_t canMessageData[EncodedCANMessageSize];

                canMessage.PackIntoBytes( canMessageData, EncodedCANMessageSize );

                if ( ( tunneler->ToolsPipeGroup )->Write( (const uint8_t *)( &canMessageData ), canMessage.EncodedSize() ) )
                {
                    tunneler->MessagesSentToToolsCount++;
                }
                else
                {
                    tunneler->MessageSendFailuresCount++;
                }
            }
            else
            {
                // Nothing to fetch
            }
        }

    } // ReceiveFromTunnel


    void FromCANFrame( const CANFrame& frame, CANMessage& message )
    {
        // Boundary checks
        if ( frame.DLC() <= frame.DataCapacity )
        {
            message.Arbitrator = frame.Identifier();
            message.DLC = frame.DLC();
            message.TimeStamp = HamJet::RTE::Timing::SystemTick::GetTickCount();
            memcpy( message.Data, frame.PeekData(), sizeof( message.Data ) );
        }

    } // FromCANFrame


    void ToCANFrame( const CANMessage& message, CANFrame& frame )
    {
        if ( message.DLC <= frame.DataCapacity )
        {
            frame.SetIdentifier( message.Arbitrator );
            frame.SetDLC( message.DLC );
            memcpy( frame.Data(), message.Data, frame.DataCapacity );
            frame.SetTimeStamp( SystemTick::GetTickCount() );
        }

    } // FromCANFrame

} // namespace AVX3
} // namespace SystemAccess
} // namespace HamJet

