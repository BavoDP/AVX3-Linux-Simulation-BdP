/// A TCP Server Listens for remote TCP Clients on a given port.
/// It keeps track of TCP Clients as they connect and disconnect, and allows the user of this class to send and receive data.
/// This is really just a thin wrapper around the TCPService and TCPClient implementations, but it helps to separate concerns.
///

#pragma once

#include <stdint.h>
#include "HamRTime/ErrorNo.h"
#include "HJInternetComms/TCPClient.h"
#include "HJInternetComms/TCPSocket.h"
#include "HJTypes/Types.h"

namespace HamJet::Comms::Internet
{
    /// A TCP Server.
    /// Requires an inheriting class to provide the storage for managing the connected clients.
    /// Can be consumed as an interface to avoid users needing to be templated on the exact client management details.
    ///
    class TCPServer
    {
    public:
        /// Create a TCP Server ready for the given port.
        /// Does not begin listening for clients until Start is called.
        ///
        explicit TCPServer( TCPSocket::PortNumber port );

        virtual ~TCPServer();

        /// Start listening for clients.
        /// The callbacks provided here will be registered directly with the TCPService.
        /// Requires the TCPService to be instantiated before a TCPServer can be Started.
        ///
        ErrorNo Start( TCPClient::DataSentHandler* pdataSentHandler,
                       TCPClient::DataReceivedHandler* pdataReceivedHandler );

        /// Access the client connected on the given socket.
        /// Returns nullptr if there is no such client connected.
        ///
        virtual TCPClient* ConnectedClient( const TCPSocket& remoteSocket ) = 0;

        ///  Diagnostics:
        virtual uint32_t ConnectedClientCount() const = 0;
        // Under normal scenarios, these counts should all be 0:
        uint32_t RejectedClientConnectionCount() const { return _rejectedClientConnectionCount; }
        uint32_t DuplicateClientConnectionCount() const { return _duplicateClientConnectionCount; }
        uint32_t UnknownClientDisconnectionCount() const { return _unknownClientDisconnectionCount; }

    protected:
        // Inheriting classes must implement these handlers to manage clients as they connect and disconnect:
        virtual bool HandleClientConnected( TCPClient* pclient ) = 0;
        virtual void HandleClientDisconnected( TCPClient* pclient, bool abort ) = 0;

        /// Stop listening for clients.
        /// Safe to call even if the server is not currently started, or has already been Stopped.
        /// Automatically called in the destructor, but can be called manually by the inheriting class if
        /// necessary to stop listening before the rest of the destructor runs.
        /// Not exposed publicly: for the correct behaviour of a public Stop function, it would need to be virtual.
        ErrorNo Stop();

        TCPSocket::PortNumber _port;
        // It seems a little silly to define functors that then call virtual functions, as this adds yet another
        // layer of indirection that isn't really necessary.
        // However, any alternative also has its own complexity and memory usage trade-offs.
        // Presumably connecting and disconnecting clients will not be performance critical.
        HamJet::RTE::Patterns::Functor<TCPServer, bool, TCPClient*> _clientConnectedHandler;
        HamJet::RTE::Patterns::Functor<TCPServer, void, TCPClient*, bool> _clientDisconnectedHandler;

        uint32_t _rejectedClientConnectionCount = 0;
        uint32_t _duplicateClientConnectionCount = 0;
        uint32_t _unknownClientDisconnectionCount = 0;

        bool _isStarted = false;
    };
}
