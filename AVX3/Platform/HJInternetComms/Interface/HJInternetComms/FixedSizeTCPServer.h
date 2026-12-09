/// A TCPServer implementation that has a fixed upper limit on the number of clients it can have connected at once.
/// Once a client disconnects, the memory will be re-used for clients that connect in future.
/// Note that the global limit of MEMP_NUM_TCP_PCB_LISTEN must also be considered for lwIP targets.
///

#pragma once

#include <stdint.h>
#include "HamRTime/Collections/UnorderedFlatMap.h"
#include "HJInternetComms/TCPClient.h"
#include "HJInternetComms/TCPServer.h"
#include "HJInternetComms/TCPSocket.h"

namespace HamJet::Comms::Internet
{
    ///A TCPServer implementation that has a fixed upper limit on the number of clients it can have connected at once.
    ///
    template<uint32_t MaximumClientCount>
    class FixedSizeTCPServer : public TCPServer
    {
    public:
        static constexpr uint32_t Capacity() { return MaximumClientCount; }

        // Nothing extra to do in constructors:
        using TCPServer::TCPServer;

        ~FixedSizeTCPServer()
        {
            // Stop listening before returning clients.
            // This is also done in the TCPServer destructor, but we want to do it here first
            // to ensure that we stop listening before we return clients to the service.
            Stop();

            // Return all clients to the service
            for ( auto& client : _clients )
            {
                if ( auto* pclient = client.Item2;
                     pclient != nullptr )
                {
                    pclient->Abort();
                }
            }
        }

        // Not copyable or movable: the former because we need unique ownership over the TCPClients,
        // the latter because it's a lot of boilerplate to implement (and would still be a lot to copy),
        // and we can work around it by using a Heap and only moving the pointer instead.
        FixedSizeTCPServer( const FixedSizeTCPServer& other ) = delete;
        FixedSizeTCPServer( FixedSizeTCPServer&& other ) = delete;
        FixedSizeTCPServer& operator=( const FixedSizeTCPServer& other ) = delete;
        FixedSizeTCPServer& operator=( FixedSizeTCPServer&& other ) = delete;

        /// @see TCPServer::ConnectedClient
        ///
        TCPClient* ConnectedClient( const TCPSocket& remoteSocket ) override
        {
            auto* pentry = _clients.At( remoteSocket );
            // The entry may be nullptr if there is no client at this socket, but all entries in the map are guaranteed to be non-nullptr.
            // No need to check *pentry for nullptr.
            if ( pentry == nullptr )
            {
                return nullptr;
            }
            return *pentry;
        }

        /// Diagnostics:
        uint32_t ConnectedClientCount() const override { return _clients.Count(); }

    protected:
        /// @see TCPServer::HandleClientConnected
        ///
        bool HandleClientConnected( TCPClient* pclient ) override
        {
            // The TCPClient we see here can be thought of as a handle to the remote client connection that the TCPService has accepted for us.
            // Calling Send() on this client will send data to the remote client on the other end of the connection.
            // When we receive data we only get given the remote socket address, so we need to keep track of all active connections so we can reply to the correct remote client.
            // This is different to other usage of the TCPClient, where the TCPClient is Created directly and represents the Client's (single) connection to the Server.
            // Despite the very different context, the actual class in both cases is the same.
            if ( pclient == nullptr )
            {
                // Nothing we can do... should never happen.
                return false;
            }
            // Note: because of the check above here, clients in this map are never nullptr:
            const auto [success, inserted] = _clients.InsertOrAssign( pclient->RemoteSocket(), pclient );
            if ( !success )
            {
                ++_rejectedClientConnectionCount;
            }
            else if ( !inserted )
            {
                // The TCPService has given us a TCPClient for a remote client that we thought was still connected.
                // This is unexpected, but we have little choice but to accept the new connection and replace the old one.
                // We assume that the TCPService will take care of closing the old connection.
                // This could happen if for example the remote host powercycled within the window for us to keep the TCP session open.
                // In that case it would initiate a new TCP connection, but we'd still have the old one.
                ++_duplicateClientConnectionCount;
            }
            // else: successfully inserted a new, unique client.
            return success;
        }

        /// @see TCPServer::HandleClientDisconnected
        ///
        void HandleClientDisconnected( HamJet::Comms::Internet::TCPClient* pclient, bool abort ) override
        {
            if ( pclient == nullptr )
            {
                // Nothing we can do... should never happen.
                return;
            }

            // Remove from our set of clients.
            if ( !_clients.Remove( pclient->RemoteSocket() ) )
            {
                // PENDING: Is this worth tracking?
                // Does the TCPService ever call this handler with a client that we haven't had a chance to accept?
                // Does it call this handler more than once for the same client?
                // Does it call this handler for a client we have rejected?
                ++_unknownClientDisconnectionCount;
            }
            // Close it regardless of whether we were tracking it.
            pclient->Close();
        }

    private:
        // The TCPSocket here refers to the IP address and port on the remote Client.
        // The Port here will (probably) not match the _port we are listening on.
        // The same IP address can open multiple concurrent connections to the same server,
        // we are guaranteed by the TCPService not to be connected to Clients that aren't
        // attempting to connect to the port we are listening on.
        HamJet::RTE::Collections::UnorderedFlatMap<TCPSocket, TCPClient*, MaximumClientCount> _clients;
    };
}
