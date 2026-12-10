/// TCP Client using the lwIP stack
/// There are two "modes" the client can be established in depending on which
/// constructor is called:
///   * Connection to a remote server. In this case, a connection is only
///     established when the application tries to Send. After that we don't close the
///     connection unless the Client is closed. After two hours of inactivity, lwIP
///     will send KeepAlive packets to determine if the remote is still connected. If
///     the connection is lost due to the remote sending a RST or not ACKing sent
///     packets, we will try and re-establish the connection whenever the user tries
///     to Send. If the remote closes their side of the connection by sending a FIN
///     we will close our connection, then try and re-establish the next time the
///     user calls Send.
///   * Connection from a remote client, with us as the server. In this case the
///     connection is already established. If the remote closes the connection, we
///     don't attempt to re-establish the connection, but inform the application
///     using the ClientDisconnectedHandler.
/// In both cases, we don't set the state of the client to "Dead" (Which signals
/// to the TCPService that it can be de-allocated) until the application has
/// called Close or Abort to indicate they're done with the client.
///

#include "HJInternetComms/TCPClient.h"
#include "lwip/tcp.h"
#include "HamRTime/Collections/MinQueue.h"

#pragma once

namespace HamJet::Comms::Internet
{

class lwIPTCPClient : public TCPClient
{
public:
    /// Create a new TCPClient to connect to a remote server (see above)
    /// Do not call directly - use TCPService to create clients!
    ///
    lwIPTCPClient( TCPSocket remoteSocket, DataSentHandler* pdataSentHandler,
                   DataReceivedHandler* pdataReceivedHandler )
    : TCPClient(remoteSocket, pdataSentHandler, pdataReceivedHandler),
      _ppcb(nullptr), _state(ConnectionStatus::NotConnected),
      _allowReconnect(true), _localDisconnectPending(false),
      _closeNeeded(false), _abortNeeded(false)
    {
        CreatePCB();
    }

    /// Create a new TCPClient in response to a connection from a remote client (see above)
    /// Do not call directly - use TCPService to create clients!
    ///
    lwIPTCPClient( tcp_pcb* ppcb, TCPSocket remoteSocket, DataSentHandler* pdataSentHandler,
                   DataReceivedHandler* pdataReceivedHandler,
                   ClientDisconnectedHandler* pclientDisconnectedHandler )
    : TCPClient(remoteSocket, pdataSentHandler, pdataReceivedHandler, pclientDisconnectedHandler),
      _ppcb(ppcb), _state(ConnectionStatus::Connected),
      _allowReconnect(false), _localDisconnectPending(false),
      _closeNeeded(false), _abortNeeded(false)
    {
        SetPCBCallbacks();
    }

    /// Destructor
    ~lwIPTCPClient() override
    {
        ClearPCBCallbacks();
    }

    /// @see TCPClient::Send
    ///
    ErrorNo Send( uint8_t* pdata, uint16_t dataLength ) override;

    /// @see TCPClient::BytesCanSend
    ///
    uint32_t BytesCanSend() override;

    /// @see TCPClient::Close
    ///
    void Close() override;

    /// @see TCPClient::Abort
    ///
    void Abort() override;

    /// Tick the client
    /// lwIP does provide a 'tcp_poll' method that we could use instead of this
    /// but that has at most 0.5 s resolution, and I can't see any advantage in
    /// using that over the normal AVX3 tick method
    ///
    void Tick();

    /// Indicate that this Client is dead, i.e. can be de-allocated
    /// The assumption is that all resources have been freed
    /// if this is true
    ////
    bool IsDead() { return (_state == ConnectionStatus::Dead ); }


private:

    /// Send timeout
    ///
    /// AFAICT lwIP doesn't do anything if no ACK is received for sent data... it's up
    /// to us to do that. This is important because otherwise half-open connections can
    /// go undetected, e.g. if the remote crashes or a cable is unplugged, we would
    /// be blindly unaware. Currently the send timeout is our only way of detecting
    /// half-open connections. This is fine for the Modbus TCP CLient use-case because
    /// we're sending frequently. It may cause issues for applications where we play the role
    /// of server because if we don't receive anything from the client we'd never try and send
    /// so would never close half-open connections, even though the client may attempt to re-connect.
    /// This could be handled at application level by closing server connections if nothing is
    /// received from the client for a certain length of time (this is how http works).
    /// See https://www.codeproject.com/Articles/37490/Detection-of-Half-Open-Dropped-TCP-IP-Socket-Conne
    /// for a good writeup on half-open connections
    /// PENDING - May need to tune this time
    ///
    static constexpr uint32_t _SendTimeout = 1000;

    enum class ConnectionStatus : uint32_t
    {
        NotConnected,
        Connecting,
        Connected,
        RemoteDisconnected,
        LocalDisconnected,
        Dead
    };

    struct TransferItem
    {
        uint8_t* pData;
        uint32_t RemainingBytes;
        uint32_t TimeEnqueued;
    };

    void CreatePCB();
    void SetPCBCallbacks();
    void ClearPCBCallbacks();
    void HandleRemoteDisconnect();
    void HandleLocalDisconnect();
    void HandleConnectionAborted( ErrorNo error );
    void TryLocalDisconnect();
    void DoAbort();

    tcp_pcb* _ppcb;
    ConnectionStatus _state;

    bool _allowReconnect;
    bool _localDisconnectPending;
    bool _closeNeeded;
    bool _abortNeeded;

    static constexpr uint32_t _MaxSendItems = 10;
    HamJet::RTE::Collections::MinQueue<TransferItem, _MaxSendItems> _sendQueue;

public:
    // These are only public as they need to be called from the static extern "C" callbacks
    err_t lwIPConnectedCallback(tcp_pcb *ppcb, err_t err);
    void  lwIPErrorCallback(err_t err);
    err_t lwIPSentCallback(tcp_pcb *ppcb, uint16_t len);
    err_t lwIPReceiveCallback(tcp_pcb *pPCB, pbuf *ppbuf, err_t err);

};

}