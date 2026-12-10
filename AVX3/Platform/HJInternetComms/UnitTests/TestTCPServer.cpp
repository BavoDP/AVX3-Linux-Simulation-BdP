///
/// Test the TCPServer class.
///

// Includes

#include <stdint.h>
#include "gtest/gtest.h"
#include "HJInternetComms/Dummies/MockTCPClient.h"
#include "HJInternetComms/Dummies/ServerSideMockTCPService.h"
#include "HJInternetComms/TCPService.h"
#include "HJInternetComms/TCPSocket.h"
#include "HJInternetComms/TCPServer.h"
#include "HJInternetComms/FixedSizeTCPServer.h"
#include "HJTypes/Types.h"
#include <type_traits>


using namespace HamJet::Types::HJTypes;
using namespace HamJet::Comms::Internet;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Data::Utilities;

namespace
{
    // Arbitrary limit for the number of clients that can connect to a TCP Server in these tests
    static constexpr uint32_t MaximumClientCount = 5;
    static constexpr TCPSocket::PortNumber ServerPort = 502;

    // Conveniently create remote sockets for clients based on their instance on a "default" subnet:
    const IPv4Address Subnet{ 192, 168, 1, 0 };

    TCPSocket ClientSocket( uint8_t instance )
    {
        auto ip = Subnet;
        ip.Address3 = instance;

        // Create an arbitrary remote socket port:
        TCPSocket::PortNumber port = 4000 + instance;
        return { ip, port };
    }

}

class TestTCPServer : public testing::Test
{
public:
    TestTCPServer() = default;

    ~TestTCPServer() = default;

    struct ConnectionResult
    {

        bool Accepted;
        MockTCPClient* pClient;
    };

    // It is the responsibility of the user to
    MockTCPClient::Status ConnectClient( TCPSocket socket )
    {
        // Note: Because of the ServerSideMockTCPService instantiated by this fixture, this TCPClient is actually a MockTCPClient
        auto* pnewClient = static_cast<MockTCPClient*>( TCPService::Instance().CreateClient( socket, nullptr, nullptr ) );
        if ( pnewClient == nullptr )
        {
            // The TCPService failed to create a client, so we can't even reject the connection properly.
            // This is an error in the TCPService, not the TCPServer, but we should still report it as best we can.
            return MockTCPClient::Status::Error;
        }

        bool accepted = _tcpService.TryAcceptClient( socket, ServerPort );
        // We need to call CleanUpNotAcceptedClients if a connection isn't accepted,
        // but that will potentially leave pnewClient as a dangling pointer.
        // Get the result first.
        const auto result = pnewClient->ConnectionStatus();
        if ( !accepted )
        {
            _tcpService.CleanUpNotAcceptedClients();
        }
        return result;
    }

protected:
    // The Mock TCP service and client(s) will be created and destroyed automatically for each test
    ServerSideMockTCPService _tcpService;
};

TEST_F( TestTCPServer, TestInitialStatus )
{
    FixedSizeTCPServer<MaximumClientCount> server{ ServerPort };
    server.Start( nullptr, nullptr );

    EXPECT_EQ( 0, server.ConnectedClientCount() );
    EXPECT_EQ( 0, server.RejectedClientConnectionCount() );
    EXPECT_EQ( 0, server.DuplicateClientConnectionCount() );
    EXPECT_EQ( 0, server.UnknownClientDisconnectionCount() );
}

/// Test that we can connect a client (at all)
TEST_F( TestTCPServer, TestConnectClient )
{
    FixedSizeTCPServer<MaximumClientCount> server{ ServerPort };
    server.Start( nullptr, nullptr );

    const auto result = ConnectClient( ClientSocket( 0 ) );
    EXPECT_EQ( MockTCPClient::Status::Open, result );
    EXPECT_EQ( 1, server.ConnectedClientCount() );

    EXPECT_EQ( 0, server.RejectedClientConnectionCount() );
    EXPECT_EQ( 0, server.DuplicateClientConnectionCount() );
    EXPECT_EQ( 0, server.UnknownClientDisconnectionCount() );
}

/// Test that we gracefully hit the client limit:
TEST_F( TestTCPServer, TestConnectMaximumNumberOfClients )
{
    FixedSizeTCPServer<MaximumClientCount> server{ ServerPort };
    server.Start( nullptr, nullptr );

    uint8_t i = 0;
    while ( i < MaximumClientCount )
    {
        const auto result = ConnectClient( ClientSocket( i++ ) );
        EXPECT_EQ( MockTCPClient::Status::Open, result );
        EXPECT_EQ( i, server.ConnectedClientCount() );
    }

    EXPECT_EQ( 0, server.RejectedClientConnectionCount() );
    EXPECT_EQ( 0, server.DuplicateClientConnectionCount() );
    EXPECT_EQ( 0, server.UnknownClientDisconnectionCount() );

    // One too many:
    const auto result = ConnectClient( ClientSocket( i ) );
    EXPECT_EQ( MockTCPClient::Status::NotAccepted, result );
    EXPECT_EQ( MaximumClientCount, server.ConnectedClientCount() );

    EXPECT_EQ( 1, server.RejectedClientConnectionCount() );
    EXPECT_EQ( 0, server.DuplicateClientConnectionCount() );
    EXPECT_EQ( 0, server.UnknownClientDisconnectionCount() );
}

/// Test that we recover our resources when clients disconnect:
TEST_F( TestTCPServer, TestCleanClientDisconnect )
{
    FixedSizeTCPServer<MaximumClientCount> server{ ServerPort };
    server.Start( nullptr, nullptr );

    // Fill up the Server with Clients, the same as the above test:
    uint8_t i = 0;
    {
        while ( i < MaximumClientCount )
        {
            const auto result = ConnectClient( ClientSocket( i++ ) );
            EXPECT_EQ( MockTCPClient::Status::Open, result );
            EXPECT_EQ( i, server.ConnectedClientCount() );
        }

        // One too many:
        const auto result = ConnectClient( ClientSocket( i ) );
        EXPECT_EQ( MockTCPClient::Status::NotAccepted, result );
        EXPECT_EQ( MaximumClientCount, server.ConnectedClientCount() );
    }

    // Disconnect a client, then retry reconnecting the one that failed
    {
        const auto result = _tcpService.DisconnectClient( ClientSocket( 0 ), false );
        EXPECT_EQ( MockTCPClient::Status::ClosedNormally, result );
        EXPECT_EQ( MaximumClientCount - 1, server.ConnectedClientCount() );
    }

    {
        const auto result = ConnectClient( ClientSocket( i ) );
        EXPECT_EQ( MockTCPClient::Status::Open, result );
        EXPECT_EQ( MaximumClientCount, server.ConnectedClientCount() );
    }
}

TEST_F( TestTCPServer, TestCleanClientAbort )
{
    FixedSizeTCPServer<MaximumClientCount> server{ ServerPort };
    server.Start( nullptr, nullptr );

    // Fill up the Server with Clients, the same as the above test:
    uint8_t i = 0;
    {
        while ( i < MaximumClientCount )
        {
            const auto result = ConnectClient( ClientSocket( i++ ) );
            EXPECT_EQ( MockTCPClient::Status::Open, result );
            EXPECT_EQ( i, server.ConnectedClientCount() );
        }

        // One too many:
        const auto result = ConnectClient( ClientSocket( i ) );
        EXPECT_EQ( MockTCPClient::Status::NotAccepted, result );
        EXPECT_EQ( MaximumClientCount, server.ConnectedClientCount() );
    }

    {
        // Disconnect a client (via an abort), then retry reconnecting the one that failed
        const auto result = _tcpService.DisconnectClient( ClientSocket( 0 ), true );
        EXPECT_EQ( MockTCPClient::Status::ClosedFromAbort, result );
        EXPECT_EQ( MaximumClientCount - 1, server.ConnectedClientCount() );
    }

    {
        const auto result = ConnectClient( ClientSocket( i ) );
        EXPECT_EQ( MockTCPClient::Status::Open, result );
        EXPECT_EQ( MaximumClientCount, server.ConnectedClientCount() );
    }
}

TEST_F( TestTCPServer, TestConnectMaximumNumberOfClientsOnSameIP )
{
    FixedSizeTCPServer<MaximumClientCount> server{ ServerPort };
    server.Start( nullptr, nullptr );

    uint8_t i = 0;
    IPv4Address address = { 192, 168, 1, 100 };
    while ( i < MaximumClientCount )
    {
        const auto result = ConnectClient( TCPSocket{ address, TCPSocket::PortNumber{ i++ } } );
        EXPECT_EQ( MockTCPClient::Status::Open, result );
        EXPECT_EQ( i, server.ConnectedClientCount() );
    }

    // One too many:
    const auto result = ConnectClient( TCPSocket{ address, TCPSocket::PortNumber{ i } } );
    EXPECT_EQ( MockTCPClient::Status::NotAccepted, result );
    EXPECT_EQ( MaximumClientCount, server.ConnectedClientCount() );
}