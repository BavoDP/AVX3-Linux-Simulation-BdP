/// A "more sophisticated" Mock TCP Service, designed for testing Server-side code.
/// Allows TCP Servers to listen on ports and accept connections.
/// Provides the ability for tests to artificially create and close connections.
///

#pragma once

#include <map>
#include "HamRTime/ErrorNo.h"
#include "HJInternetComms/Dummies/MockTCPClient.h"
#include "HJInternetComms/TCPClient.h"
#include "HJInternetComms/TCPService.h"
#include "HJInternetComms/TCPSocket.h"
#include "HamRTime/Patterns/Functor.h"

namespace HamJet::Comms::Internet
{
    /// A "more sophisticated" Mock TCP Service, designed for testing Server-side code.
    /// PENDING: Will be extended in future tests to support sending data between Clients and Servers.
    ///
    class ServerSideMockTCPService : public TCPService
    {
    public:
        ServerSideMockTCPService();

        /// @see TCPService::Init
        ///
        ErrorNo Init() override { return ErrorOK; }

        /// @see TCPService::CreateClient
        ///
        TCPClient* CreateClient( TCPSocket remoteSocket, TCPClient::DataSentHandler* pdatasentHandler,
                                 TCPClient::DataReceivedHandler* preceivedHandler ) override;

        /// @see TCPService::StartListening
        ///
        ErrorNo StartListening( TCPSocket::PortNumber localPort, ClientConnectedHandler* pclientConnectedHandler,
                                TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                TCPClient::DataSentHandler* pdataSentHandler, TCPClient::DataReceivedHandler* pdataReceivedHandler ) override;

        /// @see TCPService::StopListening
        ///
        ErrorNo StopListening( TCPSocket::PortNumber localPort ) override;

        /// @see TCPService::Tick
        ///
        void Tick() {};

        /// Functions to mock Client operations:
        bool TryAcceptClient( TCPSocket remoteSocket, TCPSocket::PortNumber localPort );

        /// If TryAcceptClient fails, we don't remove the client from our connections map,
        /// so that tests have a chance to inspect the client first.
        /// Once the test is done doing that, it can call this function to clean up all the clients that are currently not accepted.
        /// This must be done before attemtping to connect another client on the same port.
        ///
        void CleanUpNotAcceptedClients();

        MockTCPClient::Status DisconnectClient( TCPSocket remoteSocket, bool abort );

    private:
        struct TCPConnection;

        TCPConnection* FindConnection( TCPSocket remoteSocket );

        ErrorNo SendDataFromServer( TCPSocket remoteSocket, uint8_t* pdata, uint16_t dataLength )
        {
            return SendData( true, remoteSocket, pdata, dataLength );
        }

        ErrorNo SendDataFromRemoteClient( TCPSocket remoteSocket, uint8_t* pdata, uint16_t dataLength )
        {
            return SendData( false, remoteSocket, pdata, dataLength );
        }

        ErrorNo SendData( bool fromServer, TCPSocket socket, uint8_t* pdata, uint16_t dataLength );

        using SendDataFunctor = HamJet::RTE::Patterns::Functor<ServerSideMockTCPService, ErrorNo, TCPSocket, uint8_t*, uint16_t>;
        SendDataFunctor _mockSendDataFromServer;
        SendDataFunctor _mockSendDataFromRemoteClient;

        void ForwardDataToListeningServer( const TCPSocket& socket, uint8_t* pdata, uint32_t dataLength );

        void SignalDataSentFromListener( const TCPSocket& socket, uint8_t* pdata, ErrorNo result );

        using DataReceivedFunctor = HamJet::RTE::Patterns::Functor<ServerSideMockTCPService, void, const TCPSocket&, uint8_t*, uint32_t>;
        DataReceivedFunctor _dataReceivedFromRemoteClientHandler;

        using DataSentFunctor = HamJet::RTE::Patterns::Functor<ServerSideMockTCPService, void, const TCPSocket&, uint8_t*, ErrorNo>;
        DataSentFunctor _dataSentToRemoteClientHandler;

        struct Listener
        {
            ClientConnectedHandler* pClientConnectedHandler;
            TCPClient::ClientDisconnectedHandler* pClientDisconnectedHandler;
            TCPClient::DataSentHandler* pDataSentHandler;
            TCPClient::DataReceivedHandler* pDataReceivedHandler;
        };
        // Only one Listener per port:
        std::map<TCPSocket::PortNumber, Listener> _listeners;

        struct TCPConnection
        {
            // Create with the details of the Test Fixture Client.
            // Automatically fills in the gaps with the correct Functors from this Service.
            TCPConnection( ServerSideMockTCPService& service,
                           HamJet::Comms::Internet::TCPSocket remoteSocket,
                           HamJet::Comms::Internet::TCPClient::DataSentHandler* pdatasentHandler,
                           HamJet::Comms::Internet::TCPClient::DataReceivedHandler* preceivedHandler ) :
                ServerSideClient( remoteSocket,
                                  &service._dataSentToRemoteClientHandler,
                                  &service._dataReceivedFromRemoteClientHandler,
                                  &service._mockSendDataFromServer ),
                TestFixtureClient( remoteSocket,
                                   pdatasentHandler,
                                   preceivedHandler,
                                   &service._mockSendDataFromRemoteClient )
            {}

            void HandleConnectionAccepted( TCPSocket::PortNumber localPort )
            {
                ServerSideClient.Accept();
                TestFixtureClient.Accept();
                LocalPort = localPort;
            }

            // The client that will be passed to the UUT/Server to send/receive data to/from the Test Fixture:
            MockTCPClient ServerSideClient;
            // The client that can be used by the TestFixture to send/receive data to/from the UUT/Server:
            MockTCPClient TestFixtureClient;
            // The Local Port on the Server-side. Only populated once the connection has been accepted:
            TCPSocket::PortNumber LocalPort = TCPSocket::PortInvalid;
        };
        std::map<TCPSocket, TCPConnection> _connections;
    };
}