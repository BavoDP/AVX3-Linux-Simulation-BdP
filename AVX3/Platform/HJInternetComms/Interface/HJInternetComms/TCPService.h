/// TCPService interface
///
/// Used to establish connections to remote hosts, either by creating a client
/// which will attempt to connect to a remote server, or by listening on a port
/// and waiting for connections from remote clients. The implementations of this
/// depend on the TCP/IP stack and are provided as extensions.
///
/// IMPORTANT Note that due to limitations of the lwIP "raw" API, TCPService must ONLY
/// be called from MainTask. This restriction could be avoided by using a higher level
/// lwIP API (which would require implementing some more OSAL support), or by re-designing
/// our lwIPTCPService and lwIPTCPClient to only call lwIP from MainTask which would make
/// the code a lot more complex.
///

#pragma once

#include "HJInternetComms/IPNetworkInterface.h"
#include "HJInternetComms/TCPClient.h"

#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Patterns/Highlander.h"
#include "HJTypes/Types.h"

namespace HamJet::Comms::Internet
{
    class TCPService : public HamJet::RTE::Patterns::Highlander<TCPService>
    {
    public:
        /// Functor to be called when a client connects to a listening port
        /// The argument is a pointer to a TCPClient that may be used to communicate with
        /// the remote client.
        /// The functor should return true if the application accepts the connection, or
        /// false otherwise. If the functor returns true, the TCPClient pointer is
        /// guaranteed valid until the application calls "Close" or "Abort" on it. If the
        /// functor returns false the client may be de-allocated straight away.
        ///
        using ClientConnectedHandler = HamJet::RTE::Patterns::IFunctor<bool, TCPClient*>;

        /// Initialise the TCP service
        virtual ErrorNo Init() = 0;

        /// Create a client to communicate with a remote host.
        /// May return nullptr if there is not enough memory to create a new client,
        /// but if initially valid, the returned pointer is guaranteed to remain
        /// valid until the application calls Close or Abort on the TCPClient.
        ///
        virtual TCPClient* CreateClient( TCPSocket remoteSocket, TCPClient::DataSentHandler* pdatasentHandler,
                                         TCPClient::DataReceivedHandler* preceivedHandler ) = 0;

        /// Start listening for remote connections on a given port. When a remote
        /// client attempts to connect, assuming sufficient memory is available, the
        /// ClientConnectedHandler will be called and will pass a TCPClient to the
        /// application that can be used to communicate with the remote client. The
        /// TCPService remains listening on the port until StopListening is called, allowing
        /// multiple clients to connect (so long as there is sufficient memory)
        ///  - Will return ErrorExists if someone is already listening on the specfidd port.
        ///  - Will return ErrorNoMem if there isn't suffient memory to start listening
        ///
        virtual ErrorNo StartListening( TCPSocket::PortNumber localPort, ClientConnectedHandler* pclientConnectedHandler,
                                        TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                        TCPClient::DataSentHandler* pdataSentHandler, TCPClient::DataReceivedHandler* pdataReceivedHandler ) = 0;

        /// Stop listening for new connections on the specified port. Established
        /// connections will not be affected
        ///
        virtual ErrorNo StopListening( TCPSocket::PortNumber localPort ) = 0;

        /// Tick the TCPService
        ///
        virtual void Tick() = 0;

    };

}
