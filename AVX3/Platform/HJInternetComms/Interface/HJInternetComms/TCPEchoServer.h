/// A TCP echo server.
/// Will accept connections from any client, and will echo
/// back any data the host sends, until the client disconnects at which point
/// it will also disconnect. Useful for testing, but not much else.
/// Involves a lot of copying so not useful for throughput/performance tests
///

#pragma once

#include "HJInternetComms/TCPService.h"
#include "HamRTime/Collections/MinQueue.h"
#include <cstddef>

namespace HamJet::Comms::Internet
{

class TCPEchoServer
{
public:
    static constexpr uint32_t BufferSize = 512;

    struct Buffer
    {
        uint8_t Data[BufferSize];
        uint32_t Length;
        bool IsSending;
    };

    using BufferQueue = HamJet::RTE::Collections::BaseMinQueue<Buffer>;

    static void Init( BufferQueue& bufferQueue, TCPSocket::PortNumber port );

private:
    static ErrorNo _status;

    static bool HandleClientConnected(TCPClient* client);
    static void HandleClientDisconnected(TCPClient* client, bool isAbort);
    static void HandleDataReceived(const TCPSocket& socket, uint8_t* pdata, uint32_t dataLength);
    static void HandleDataSent(const TCPSocket& socket, uint8_t* psentData, ErrorNo result);

    static void TrySend();
    static void TryDisconnect();

    static HamJet::RTE::Patterns::Function<bool, TCPClient*> _clientConnectedHandler;
    static HamJet::RTE::Patterns::Function<void, TCPClient*, bool> _clientDisconnectedHandler;
    static HamJet::RTE::Patterns::Function<void, const TCPSocket&, uint8_t*, uint32_t> _dataReceivedHandler;
    static HamJet::RTE::Patterns::Function<void, const TCPSocket&, uint8_t*, ErrorNo> _dataSentHandler;

    static BufferQueue* _pbufferQueue;

    static TCPSocket::PortNumber _port;
    static TCPClient* _pclient;
    static bool _clientDisconnected;
    static bool _sendInProgress;

};
}
