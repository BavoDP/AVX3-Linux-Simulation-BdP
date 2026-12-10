/// A "more sophisticated" Mock TCP Service, designed for testing Server-side code.
/// Allows TCP Servers to listen on ports and accept connections.
/// Provides the ability for tests to artificially create and close connections.
///
///

#include <map>
#include "HamRTime/ErrorNo.h"
#include "HJInternetComms/Dummies/MockTCPClient.h"
#include "HJInternetComms/Dummies/ServerSideMockTCPService.h"
#include "HJInternetComms/TCPClient.h"
#include "HJInternetComms/TCPService.h"
#include "HJInternetComms/TCPSocket.h"

using namespace HamJet::Comms::Internet;

namespace HamJet::Comms::Internet
{
    ServerSideMockTCPService::ServerSideMockTCPService() :
        _mockSendDataFromServer( this, &ServerSideMockTCPService::SendDataFromServer ),
        _mockSendDataFromRemoteClient( this, &ServerSideMockTCPService::SendDataFromRemoteClient ),
        _dataReceivedFromRemoteClientHandler( this, &ServerSideMockTCPService::ForwardDataToListeningServer ),
        _dataSentToRemoteClientHandler( this, &ServerSideMockTCPService::SignalDataSentFromListener )
    {}

    TCPClient* ServerSideMockTCPService::CreateClient( TCPSocket remoteSocket, TCPClient::DataSentHandler* pdatasentHandler,
                                                       TCPClient::DataReceivedHandler* preceivedHandler )
    {
        // Create the connection and return the Test Fixture Client.
        // The Server-side Client is provided to the UUT via it listening for connection of this client.
        auto [iter, success] = _connections.emplace( remoteSocket, TCPConnection{ *this, remoteSocket, pdatasentHandler, preceivedHandler } );
        if ( !success )
        {
            // This should not happen in tests, but if it does, we have failed to create a duplication connection
            return nullptr;
        }
        return &( iter->second.TestFixtureClient );
    }

    ErrorNo ServerSideMockTCPService::StartListening( TCPSocket::PortNumber localPort, ClientConnectedHandler* pclientConnectedHandler,
                                                      TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                                      TCPClient::DataSentHandler* pdataSentHandler, TCPClient::DataReceivedHandler* pdataReceivedHandler )
    {
        _listeners[localPort] = Listener
        {
            pclientConnectedHandler,
            pclientDisconnectedHandler,
            pdataSentHandler,
            pdataReceivedHandler
        };
        return ErrorOK;
    }

    /// @see TCPService::StopListening
    ///
    ErrorNo ServerSideMockTCPService::StopListening( TCPSocket::PortNumber localPort )
    {
        _listeners.erase( localPort );
        return ErrorNo::ErrorOK;
    }

    bool ServerSideMockTCPService::TryAcceptClient( TCPSocket remoteSocket, TCPSocket::PortNumber localPort )
    {
        auto* pconnection = FindConnection( remoteSocket );
        if ( pconnection == nullptr )
        {
            // This Client didn't come from this Service, or is a copy of a client that has since been disconnected
            return false;
        }
        if ( auto iter = _listeners.find( localPort );
             iter != _listeners.end() )
        {
            if ( const auto* pconnected = iter->second.pClientConnectedHandler;
                 pconnected != nullptr )
            {
                // Switch out the client we've been given (from the Test Fixture) for the
                // corresponding server-side client for that connection:
                bool accepted = ( *pconnected )( &pconnection->ServerSideClient );
                if ( accepted )
                {
                    pconnection->HandleConnectionAccepted( localPort );
                }
                return accepted;

            }
            // else: We have an incomplete Listener
            return false;
        }
        // else: no Listener on this port
        return false;
    }

    void ServerSideMockTCPService::CleanUpNotAcceptedClients()
    {
        // Remove any connections whose server-side client has not been accepted.
        std::erase_if( _connections, []( const auto& pair )
                       {
                           return pair.second.ServerSideClient.ConnectionStatus() == MockTCPClient::Status::NotAccepted;
                       } );
    }

    MockTCPClient::Status ServerSideMockTCPService::DisconnectClient( TCPSocket remoteSocket, bool abort )
    {
        if ( _connections.count( remoteSocket ) == 0 )
        {
            // This should not happen in tests, but if it does, return an Error as there's no client to disconnect
            return MockTCPClient::Status::Error;
        }

        auto node = _connections.extract( remoteSocket );
        auto& connection = node.mapped();
        if ( abort )
        {
            connection.ServerSideClient.Abort();
        }

        if ( auto iter = _listeners.find( connection.LocalPort );
             iter != _listeners.end() )
        {
            if ( const auto* pdisconnected = iter->second.pClientDisconnectedHandler;
                 pdisconnected != nullptr )
            {
                ( *pdisconnected )( &connection.ServerSideClient, abort );
            }
            // else: We have an incomplete Listener
        }
        // else: no Listener on this port

        // On returning from this function, the connection is destroyed.
        // Caution: the test may still possess dangling pointers to this connection.
        return connection.ServerSideClient.ConnectionStatus();
    }

    ServerSideMockTCPService::TCPConnection* ServerSideMockTCPService::FindConnection( TCPSocket remoteSocket )
    {
        if ( auto iter = _connections.find( remoteSocket );
             iter != _connections.end() )
        {
            return &( iter->second );
        }
        return nullptr;
    }

    ErrorNo ServerSideMockTCPService::SendData( bool fromServer, TCPSocket socket, uint8_t* pdata, uint16_t dataLength )
    {
        if ( pdata == nullptr )
        {
            return ErrorNo::ErrorIllegal;
        }
        auto* pconnection = FindConnection( socket );
        if ( pconnection == nullptr )
        {
            // No Client?
            return ErrorNo::ErrorNoDevice;
        }
        // Signal to the originator that the data has been sent, before sending the data on:
        auto& sendingClient = fromServer ? pconnection->ServerSideClient : pconnection->TestFixtureClient;
        sendingClient.CallDataSent( ErrorNo::ErrorOK );
        // Send the data on:
        auto& receivingClient = fromServer ? pconnection->TestFixtureClient : pconnection->ServerSideClient;
        receivingClient.CallDataReceived( pdata, dataLength );
        return ErrorNo::ErrorOK;
    }

    void ServerSideMockTCPService::ForwardDataToListeningServer( const TCPSocket& socket, uint8_t* pdata, uint32_t dataLength )
    {
        if ( auto* pconnection = FindConnection( socket );
             pconnection != nullptr )
        {
            // Note: throws an exception if there is no listener for this client.
            // This will cause a unit test failure, which is the right thing to do in this Mock.
            const auto& listener = _listeners.at( pconnection->LocalPort );
            if ( const auto* pdataReceived = listener.pDataReceivedHandler;
                 pdataReceived != nullptr )
            {
                ( *pdataReceived )( socket, pdata, dataLength );
            }
        }
    }

    void ServerSideMockTCPService::SignalDataSentFromListener( const TCPSocket& socket, uint8_t* pdata, ErrorNo result )
    {
        if ( auto* pconnection = FindConnection( socket );
             pconnection != nullptr )
        {
            // Note: throws an exception if there is no listener for this client.
            // This will cause a unit test failure, which is the right thing to do in this Mock.
            const auto& listener = _listeners.at( pconnection->LocalPort );
            if ( const auto* pdataSent = listener.pDataSentHandler;
                 pdataSent != nullptr )
            {
                ( *pdataSent )( socket, pdata, result );
            }
        }
    }
}