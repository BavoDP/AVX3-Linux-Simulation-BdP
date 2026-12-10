/// UDP Server using the lwIP stack.

#include "HJInternetComms/UDPClient.h"
#include "lwip/UDP.h"

#pragma once

namespace HamJet::Comms::Internet
{

class lwIPUDPClient : public UDPClient
{
public:
    /// Constructor
    /// Do not call directly; use UDPService to create clients.
    /// A default constructed UDP Client is merely an object that is ready to open a port.
    /// It may be re-used several times for different ports.
    /// The UDPService takes care of all the detail of opening, closing, and re-using UDP Clients.
    ///
    lwIPUDPClient() = default;

    /// @see UDPClient::Send
    ///
    ErrorNo Send( uint8_t* pdata, uint16_t dataLength ) override;

    /// UDPService functions:
    /// These are not virtual, as there is no need and this simplifies the interface for consumers of UDPClients.
    /// However these functions should exist on all UDPClients, to enable the static (template based) polymorphism of the
    /// UDPClientPool.
    ///
    bool IsOpen() const { return _ppcb != nullptr; }

    bool OpenPort( UDPSocket socket, DataReceivedHandler* pdataReceivedHandler );

    void ClosePort();

private:
    DataReceivedHandler* _pdataReceivedHandler = nullptr;
    UDPSocket _socket;
    udp_pcb* _ppcb = nullptr;

public:
    // This is only public as it needs to be called from the static extern "C" callbacks
    void lwIPReceiveCallback(udp_pcb *pPCB, pbuf *ppbuf, const ip_addr_t *addr, u16_t port);

};

}