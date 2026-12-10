/// UDP Client interface
///
/// Represents a connectionless UDP socket. May not be constructed
/// directly - use UDPService to open a connection and obtain a UDPClient. Data
/// received from the remote host is passed to the application by the
/// DataSentHandler, which is specified when creating the client using
/// UDPService. The implementations of this depend on the UDP stack and are
/// provided as extensions.
///
/// IMPORTANT Note that due to limitations of the lwIP "raw" API, UDPService must ONLY
/// be called from MainTask. This restriction could be avoided by using a higher level
/// lwIP API (which would require implementing some more OSAL support), or by re-designing
/// our lwIPUDPService and lwIPUDPClient to only call lwIP from MainTask which would make
/// the code a lot more complex.
///

#pragma once

#include "HJInternetComms/UDPSocket.h"

#include "HamRTime/ErrorNo.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/Span.h"

namespace HamJet::Comms::Internet
{
    class UDPClient
    {
    public:
        /// Functor to be called when new data is received.
        ///    * The first parameter is the remote socket.
        ///    * The second parameter is a pointer to the received data
        ///    * The third parameter indicates the length of the received data, which may be read from the pointer
        /// The data pointer is only valid for the lifetime of the callback and may be re-allocated afterwards.
        ///
        using DataReceivedHandler = HamJet::RTE::Patterns::IFunctor<void, const UDPSocket&, const uint8_t*, uint32_t>;

        /// Send some data to the remote host
        /// The function will always return promptly and returns ErrorOK or an error
        /// code. Data will be sent immediately, the data pointer may be re-used immediately after this function call.
        /// May ONLY be called from the Internet Stack thread.
        ///
        virtual ErrorNo Send( uint8_t* pdata, uint16_t dataLength ) = 0;

        /// Exposition only: UDP clients will in general also supply the following functions, to enable the static (template based)
        /// polymorphism of the UDPClientPool. As far as consumers are concerned, a UDPClient obtained by the UDPService is
        /// guaranteed to *always* be Open, the consumer does not have to check.
        ///
        /// Returns whether the client has an open port.
        /// If it does, Send will work and you can expect the DataReceivedHandler to be called.
        /// If it does not, Send will return ErrorNo::ErrorNotInitialised, and the last DataReceivedHandler will not be called.
        ///
        /// bool IsOpen() const;
        ///
        /// Open a new Port with the given Socket and DataReceivedHandler.
        /// If this client already has an open port, it will close that port first before opening the new one.
        /// Returns false if the Port could not be opened, for any reason, true otherwise.
        ///
        /// bool OpenPort( UDPSocket socket, DataReceivedHandler* pdataReceivedHandler );
        ///
        /// Close the Port. Will have no effect if the client does not have an open port.
        /// The client may be re-used with OpenPort again after this.
        ///
        /// void ClosePort();
    };

}