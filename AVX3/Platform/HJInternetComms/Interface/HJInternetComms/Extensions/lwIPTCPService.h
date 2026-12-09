/// TCP Service implementation using lwIP
///

#pragma once

#include "HJInternetComms/TCPService.h"
#include "HJInternetComms/Extensions/lwIPTCPClient.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/StaticMap.h"

#include "lwip/tcp.h"

namespace HamJet::Comms::Internet
{

class lwIPTCPService : public TCPService
{

public:
    lwIPTCPService();

    /// @see TCPService::Init
    ///
    ErrorNo Init() override;

    /// @see TCPService::Tick
    ///
    void Tick() override;

    /// @see TCPService::CreateClient
    ///
    TCPClient* CreateClient( TCPSocket remoteSocket, TCPClient::DataSentHandler* pdatasentHandler,
                             TCPClient::DataReceivedHandler* preceivedHandler ) override;

    /// @see TCPService::StartListening
    ///
    virtual ErrorNo StartListening( TCPSocket::PortNumber localPort, ClientConnectedHandler* pclientConnectedHandler,
                                    TCPClient::ClientDisconnectedHandler* pclientDisconnectedHandler,
                                    TCPClient::DataSentHandler* pdataSentHandler, TCPClient::DataReceivedHandler* pdataReceivedHandler ) override;

    /// @see TCPService::StopListening
    ///
    ErrorNo StopListening( TCPSocket::PortNumber localPort ) override;


private:

    struct Listener
    {
        TCPSocket::PortNumber Port;
        ClientConnectedHandler* pClientConnectedHandler;
        TCPClient::ClientDisconnectedHandler* pClientDisconnectedHandler;
        TCPClient::DataSentHandler* pDataSentHandler;
        TCPClient::DataReceivedHandler* pDataReceivedHandler;
        tcp_pcb* pPCB;

        void Reset();
    };

    /// Client managent methods
    uint8_t* GetClientMemory();
    lwIPTCPClient* ClientAt(uint32_t index);
    void DeleteClient(lwIPTCPClient* pclient);

    /// Listeners
    static constexpr uint32_t _MaxListeners = 10;
    Listener _listeners[_MaxListeners];

    /// Memory Pool for clients
    // This count should be kept in sync with the Win32TCPService's corresponding value.
    static constexpr uint32_t _MaxClients = 28;
    uint8_t _clientData[_MaxClients * sizeof(lwIPTCPClient)];

    /// Bit word indicating which slots in the pool
    /// are currenly allocated
    uint32_t _allocatedClients;

public:
    // These are only public as they need to be called from the static extern "C" callbacks
    err_t lwIPAcceptCallback(tcp_pcb *pnewPCB, err_t err);
    static lwIPTCPClient* Client(void* ppointer);

};

}
