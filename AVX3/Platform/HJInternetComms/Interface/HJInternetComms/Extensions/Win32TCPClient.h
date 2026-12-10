/// TCP Client using the Win32 Winsock2 TCP/IP stack
/// Behaves in a very similar way to the lwIPTCPClient so please refer to the
/// comments in that header. Note that this isn't necessarily the best way to
/// implement a TCP Client using Winsock... but designed to behave similarly to
/// lwIP and work with the same interface and in a non-blocking fashion which
/// imposes quite a lot of constraints
///

#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Winsock2.h>
// NOTE - You have to include MSWSock *after* Winsock2 otherwise you get a
// bunch of complier errors
#include <MSWSock.h>

#pragma comment(lib, "Ws2_32.lib")

#include "HJInternetComms/TCPClient.h"
#include "HamRTime/Collections/MinQueue.h"
#include "HamRTime/Blocking/Event.h"

namespace HamJet::Comms::Internet
{

class Win32TCPClient : public TCPClient
{

public:
    /// Constructor
    /// Do not call directly; use TCPService to create clients.
    ///
    Win32TCPClient( HamJet::RTE::Blocking::Event& socketEvent, TCPSocket remoteSocket, DataSentHandler* pdataSentHandler,
        DataReceivedHandler* pdataReceivedHandler, ClientDisconnectedHandler *pclientDisconnectedHandler = nullptr,
        SOCKET acceptedSocket = INVALID_SOCKET );

    /// Destructor
    /// WARNING - will block until the thread finishes - up to 10 ms currently
    ///
    ~Win32TCPClient();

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

    /// Indicate that this Client is dead, i.e. can be de-allocated
    /// The assumption is that all resources have been freed
    /// if this is true
    ///
    bool IsDead() { return ( _state == ConnectionStatus::Dead ); }

    /// Tick the client - called by Win32TCPService
    /// Performs any required Close / Abort actions
    ///
    void Tick();


private:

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
        WSABUF WSABuffer;
        WSAOVERLAPPED WSAOverlapped;

        void Reset()
        {
            WSABuffer.buf = nullptr;
            WSABuffer.len = 0;
            if ( WSAOverlapped.hEvent != nullptr )
            {
                WSAResetEvent( WSAOverlapped.hEvent );
                WSACloseEvent( WSAOverlapped.hEvent );
                WSAOverlapped.hEvent = nullptr;
            }
        }

        bool SendInProgress()
        {
            return WSABuffer.len != 0;
        }
    };

    bool CreateSocket();
    bool CheckSocket();
    void CloseSocket();

    void HandleRemoteDisconnect();
    void HandleLocalDisconnect();
    void HandleRemoteAbort();

    void TryLocalDisconnect();
    bool TryReceive();

    void Connected();

    void InitialiseConnectEx();

    void ConnectionFailed( int32_t error );

    TransferItem* FreeTransferItem();

    /// Pointer to the ConnectEx function
    static LPFN_CONNECTEX _pconnectEx;

    /// Buffer pool for receiving data
    static constexpr uint32_t _ReceiveBufferSize = 512 * 8;
    uint8_t _receiveBuffer[_ReceiveBufferSize];

    /// Transfer items
    static constexpr uint32_t _MaxSendItems = 10;
    TransferItem _transferItems[_MaxSendItems];

    HamJet::RTE::Blocking::Event& _socketEvent;
    SOCKET _wsaSocket;

    /// Winsock "overlapped" is what the rest of the world call asynchronous
    /// This is the WSAOVERLAPPED struct that contains the event handle
    /// to tell when there is data to receive
    WSAOVERLAPPED _receiveOverlapped;
    WSABUF _receiveWSABuffer;
    bool _receiveInProgress;

    WSAOVERLAPPED _connectOverlapped;

    ConnectionStatus _state;

    bool _allowReconnect;
    bool _localDisconnectPending;

    bool _closeNeeded;
    bool _abortNeeded;

    /// Event checking thread
    WSAEVENT _events[_MaxSendItems + 1];
    HANDLE _threadHandle;
    bool _runThread;
    bool _threadFinished;
    void WaitThreadStopped();

public:
    /// Check if any WSA events are set and set our HamRTime Event if so.
    /// This function is run in a dedicated thread.
    ///
    void CheckEvents();

    /// Process any pending WSA events such as data sent or received.
    /// Called from Win32TCPService::ProcessEvents
    ///
    bool ProcessEvents();


public:

};

}