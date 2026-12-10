/// UDP Client using the Win32 Winsock2 UDP stack.
///
/// The implementation is similar to both the HamRTime UDPEndpoint, and the HJHAL Win32MulticastSocketDriver.
/// The reason that this does not re-use those implementations is that this does not filter out UDP packets
/// that are Broadcast back to ourselves. It is a Win32 equivalent of the lwIP UDP Client for the real hardware,
/// rather than a simulated CAN bus. That said, a lot of the code is common so there is perhaps some scope for
/// refactoring to reduce duplication.
///

#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Winsock2.h>
// NOTE - You have to include MSWSock *after* Winsock2 otherwise you get a
// bunch of complier errors
#include <MSWSock.h>

#pragma comment(lib, "Ws2_32.lib")

#include "HJInternetComms/UDPClient.h"

namespace HamJet::Comms::Internet
{

    class Win32UDPClient : public UDPClient
    {

    public:
        /// Constructor
        /// Do not call directly; use UDPService to create clients.
        /// A default constructed UDP client is merely an object that is ready to open a port.
        /// It may be re-used several times for different ports.
        /// The UDPService takes care of all the detail of opening, closing, and re-using UDP client.
        ///
        Win32UDPClient() = default;

        /// @see UDPClient::Send
        ///
        ErrorNo Send( uint8_t* pdata, uint16_t dataLength ) override;

        /// UDPService functions:
        /// These are not virtual, as there is no need and this simplifies the interface for consumers of UDPClients.
        /// However these functions should exist on all UDPClients, to enable the static (template based) polymorphism of the
        /// UDPClientPool.
        ///
        bool IsOpen() const { return _socket != INVALID_SOCKET; }

        bool OpenPort( UDPSocket socket, DataReceivedHandler* pdataReceivedHandler );

        void ClosePort();

        /// Win32 Only: lwIP takes care of itself
        ///
        void Poll();

    private:
        UDPSocket _originalSocket;
        DataReceivedHandler* _pdataReceivedHandler = nullptr;
        SOCKET _socket = INVALID_SOCKET;
        sockaddr_in _addrSend;
        // PENDING: How large of a buffer is needed?
        static constexpr uint32_t RxBufferSize = 128;
        uint8_t _rxBuffer[RxBufferSize]{};
    };

}