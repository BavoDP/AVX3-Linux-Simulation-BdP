/// Win32 TCP Service implementation
/// Uses Winsock2 in overlapped (asynchronous / non-blocking) mode,
/// wth separate threads to wait for socket events and set HamRTime
/// events when they are set to trigger the MainTask to respond.
/// This shouldn't be taken as the best way to implement a TCP service using
/// Winsock! The idea was to build something that meets the same interface and
/// behaves similarly to the embedded code and lwIP.
///
#pragma once

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <mswsock.h>
#include <windows.h>

#include "HJInternetComms/TCPService.h"
#include "HJInternetComms/Extensions/Win32TCPClient.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/StaticMap.h"


namespace HamJet::Comms::Internet
{

    class Win32TCPService : public TCPService
    {

    public:
        explicit Win32TCPService( HamJet::RTE::Blocking::EventGroup& eventGroup );

        /// This will only be destroyed on program shutdown, and needs to clean up any open sockets so that
        /// when we re-start, we don't have to wait for the OS to time out the old connections.
        ///
        ~Win32TCPService();

        /// @see TCPService::Init
        ///
        ErrorNo Init() override;

        /// @see TCPService::CreateClient
        ///
        TCPClient* CreateClient( TCPSocket remoteSocket, TCPClient::DataSentHandler* pdatasentHandler,
                                 TCPClient::DataReceivedHandler* preceivedHandler ) override;


        /// @see TCPService::StartListening
        ///
        virtual ErrorNo StartListening( TCPSocket::PortNumber localPort, ClientConnectedHandler* pclientConnectedHandler,
                                        TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                        TCPClient::DataSentHandler* pdataSentHandler, TCPClient::DataReceivedHandler* pdataReceivedHandler ) override;

        /// @see TCPService::StopListening
        ///
        ErrorNo StopListening( TCPSocket::PortNumber localPort ) override;

        /// @see TCPService::Tick
        ///
        void Tick() override;


        /// Process any pending Winsock events
        /// In the embedded lwIP implementation, frames are fetched from the driver
        /// and passed up to lwIP, which in turn passes data to the TCP layer. In
        /// Win32 we don't manage the interface so have to call Winsock at this
        /// level to process any events - this is called by the Win32EthernetInterface class
        ///
        bool ProcessEvents();

    private:

        struct Listener
        {
            TCPSocket::PortNumber Port;
            ClientConnectedHandler* pClientConnectedHandler;
            TCPClient::ClientDisconnectedHandler* pClientDisconnectedHandler;
            TCPClient::DataSentHandler* pDataSentHandler;
            TCPClient::DataReceivedHandler* pDataReceivedHandler;
            WSAOVERLAPPED WSAOverlapped;
            SOCKET ListenSocket;
            SOCKET AcceptSocket;
            uint8_t AcceptBuffer[2 * ( sizeof( SOCKADDR_IN ) + 16 )];

            void Reset()
            {
                if ( ListenSocket != INVALID_SOCKET )
                {
                    closesocket( ListenSocket );
                    ListenSocket = INVALID_SOCKET;
                }
                if ( AcceptSocket != INVALID_SOCKET )
                {
                    closesocket( AcceptSocket );
                    AcceptSocket = INVALID_SOCKET;
                }
                if ( WSAOverlapped.hEvent != nullptr )
                {
                    HANDLE event = WSAOverlapped.hEvent;
                    WSAResetEvent( WSAOverlapped.hEvent );
                    ZeroMemory( &WSAOverlapped, sizeof( WSAOverlapped ) );
                    ZeroMemory( &AcceptBuffer, sizeof( AcceptBuffer ) );
                    WSAOverlapped.hEvent = event;
                }
            }
        };


        TCPClient* CreateClient( TCPSocket remoteSocket,
                                 TCPClient::DataSentHandler* pdatasentHandler,
                                 TCPClient::DataReceivedHandler* preceivedHandler,
                                 TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                 SOCKET acceptedSocket );

        bool TryAccept( Listener& listener );

        /// Client pool
        // This client limit has been set based on the needs of the ESIU for a Fullers-like vessel, which needs to
        // maintain 25 Modbus connections per ESIU (12 * 2 for the Corvus BSCs (Primary and Secondary), 1 for the Danfoss ECS).
        static constexpr uint32_t _MaxClients = 28;
        Win32TCPClient* _pclients[_MaxClients];
        uint8_t _clientDataPool[_MaxClients * sizeof( Win32TCPClient )];

        /// Listeners
        static constexpr uint32_t _MaxListeners = 10;
        Listener _listeners[_MaxListeners];
        WSAEVENT _listenerEvents[_MaxListeners];

        void HandleListenSocketEvent( Listener& listener );

        HamJet::RTE::Blocking::Event _tcpEvent;

    };

}
