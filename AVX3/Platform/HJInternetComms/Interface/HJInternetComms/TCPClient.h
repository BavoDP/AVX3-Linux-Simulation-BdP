/// TCP client interface
///
/// Represents an established connection to a remote host, and is used to send
/// data to the host and close or abort the connection. May not be constructed
/// directly - use TCPService to open a connection and obtain a TCPClient. Data
/// received from the remote host is passed to the application by the
/// DataSentHandler, which is specified when creating the client using
/// TCPService. The implementations of this depend on the TCP/IP stack and are
/// provided as extensions.
///
/// IMPORTANT Note that due to limitations of the lwIP "raw" API, TCPService must ONLY
/// be called from MainTask. This restriction could be avoided by using a higher level
/// lwIP API (which would require implementing some more OSAL support), or by re-designing
/// our lwIPTCPService and lwIPTCPClient to only call lwIP from MainTask which would make
/// the code a lot more complex.
///

#pragma once

#include "HJInternetComms/TCPSocket.h"

#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/Functor.h"

namespace HamJet::Comms::Internet
{
    class TCPClient
    {
    public:
        /// Functor to be called when a requested send completes
        ///    * The first parameter is the remote socket
        ///    * The second parameter is a pointer to the sent data
        ///    * The third parameter indicates success or failure
        ///
        using DataSentHandler = HamJet::RTE::Patterns::IFunctor<void, const TCPSocket&, uint8_t*, ErrorNo>;

        /// Functor to be called when new data is received.
        ///    * The first parameter is the remote socket.
        ///    * The second parameter is a pointer to the received data
        ///    * The third parameter indicates the length of the received data, which may be read from the pointer
        /// The data pointer is only valid for the lifetime of the callback and may be
        /// re-allocated afterwards
        ///
        using DataReceivedHandler = HamJet::RTE::Patterns::IFunctor<void, const TCPSocket&, uint8_t*, uint32_t>;

        /// Functor to be called when the remote host disconnects
        ///    * The first argument is the TCPClient calling the handler
        ///    * The second indicates if the disconnect as an abort (true) or not (false)
        /// If the connection was closed due to an abort, the argument will be true and
        /// no more data may be sent. The user of the client must still call
        /// TCPClient::Close to allow the TCPClient to be freed
        ///
        using ClientDisconnectedHandler = HamJet::RTE::Patterns::IFunctor<void, TCPClient*, bool>;

        virtual ~TCPClient() {};

        /// Send some data to the remote host
        /// The function will always return promptly and returns ErrorOK or an error
        /// code. Even if the function returns ErrorOK, the data may not be sent
        /// straight away, but following the function returning ErrorOK psentCallback
        /// will be called on successful transmission of all of the data, or on subsequent
        /// failure.
        /// The data pointer must remain valid until the data is sent (i.e. DataSendHandler is called).
        /// May ONLY be called from the Internet Stack thread.
        ///
        virtual ErrorNo Send( uint8_t* pdata, uint16_t dataLength ) = 0;

        /// How many bytes can be sent right now
        /// May be called from ANY thread
        ///
        virtual uint32_t BytesCanSend() = 0;

        /// Close the client, indicating that no more data will be sent. Any data
        /// already enqueued for sending (via Send) will still be sent. The remote
        /// client may still send data after this, in which case the
        /// DataReceivedHandler will be called as normal. The Client will get
        /// de-allocated once the connection is fully closed so any pointers to it
        /// should be set to nullptr after calling this function, however the DataReceivedHandler
        /// callback pointer must remain valid.
        /// May be called from ANY thread.
        ///
        virtual void Close() = 0;

        /// Forcibly close the connection. Any data enqueued for sending but not yet
        /// sent will not be sent, and the remote client cannot send any more data.
        /// The Client will get de-allocated, so any pointers to it should be set to
        /// nullptr after calling this function.
        /// Should only be called in extreme cases - use Close where possible.
        /// May be called from ANY thread.
        ///
        virtual void Abort() = 0;

        /// The remote socket to which this client is bound.
        /// May be called from ANY thread.
        ///
        TCPSocket RemoteSocket() { return _remoteSocket; }

    protected:
        TCPClient( TCPSocket remoteSocket, DataSentHandler* pdataSentHandler, DataReceivedHandler* pdataReceivedHandler,
                   ClientDisconnectedHandler* pclientDisconnectedHandler = nullptr ) :
            _remoteSocket( remoteSocket ),
            _pdataReceivedHandler( pdataReceivedHandler ),
            _pdataSentHandler( pdataSentHandler ),
            _pclientDisconnectedHandler( pclientDisconnectedHandler )
        {}

        TCPSocket _remoteSocket;

        DataReceivedHandler* _pdataReceivedHandler;
        DataSentHandler* _pdataSentHandler;
        ClientDisconnectedHandler* _pclientDisconnectedHandler;
    };

}