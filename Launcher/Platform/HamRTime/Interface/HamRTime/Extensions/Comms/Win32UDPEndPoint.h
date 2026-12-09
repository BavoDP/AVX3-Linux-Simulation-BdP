///
/// Implements an EndPoint for communicating with devices or other processes via UDP.
///
/// All datagrams are prepended with a little endian-packed u32 containing the process ID.
/// This allows the UDPEndPoint to filter its own messages when receiving.
///
#pragma once

#include <WinSock2.h>

#include "HamRTime/Extensions/Comms/Win32EndPoint.h"
#include "HamRTime/Extensions/Comms/Win32DataHandler.h"

namespace HamJet::RTE::Comms
{
    class UDPEndPoint : public EndPoint
    {
    public:
        UDPEndPoint() = delete;
        UDPEndPoint( const USHORT port, DataHandler* pdataHandler );

        bool Connected() override
        {
            // UDP doesn't maintain stateful connections, so it doesn't really make sense to say that
            // a client is "connected". We return true if our socket initialised correctly, and leave
            // it up to applications to make an intelligent desision on connectivity.
            return _socket != INVALID_SOCKET;
        }

        bool Write( const uint8_t* pbuffer, uint32_t count ) override;

        int MessageCount() const override;

        HANDLE Event() const override
        {
            return _rxEvent;
        }

        void HandleEvent() override;

    private:
        /// begin an overlapped IO (non-blocking) read operation
        void BeginRead();

        SOCKET _socket;
        struct sockaddr_in _addrSend;

        HANDLE _rxEvent;
        WSAOVERLAPPED _overlappedRead;

        uint8_t _rxBuffer[512];
        WSABUF _rxWsaBuffer;

        DataHandler* _pdataHandler;
        int _messageCount;
    };
}
