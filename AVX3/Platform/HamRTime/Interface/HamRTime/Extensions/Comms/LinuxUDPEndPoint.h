///
/// Implements an EndPoint for communicating with devices or other processes via UDP.
///
/// All datagrams are prepended with a little endian-packed u32 containing the process ID.
/// This allows the UDPEndPoint to filter its own messages when receiving.
///
#pragma once

#include <stdint.h>
#include <netinet/in.h>

#include "HamRTime/Extensions/Comms/LinuxEndPoint.h"
#include "HamRTime/Extensions/Comms/LinuxDataHandler.h"

namespace HamJet::RTE::Comms
{
    class UDPEndPoint : public EndPoint
    {
    public:
        UDPEndPoint() = delete;
        UDPEndPoint( const uint16_t port, DataHandler* pdataHandler );
        ~UDPEndPoint();

        UDPEndPoint( const UDPEndPoint& ) = delete;
        UDPEndPoint& operator=( const UDPEndPoint& ) = delete;

        bool Connected() override
        {
            // UDP doesn't maintain stateful connections, so it doesn't really make sense to say that
            // a client is "connected". We return true if our socket initialised correctly, and leave
            // it up to applications to make an intelligent desision on connectivity.
            return _socket != -1;
        }

        bool Write( const uint8_t* pbuffer, uint32_t count ) override;

        int MessageCount() const override;

        /// The socket file descriptor, which the SignalHandler polls for readability.
        int32_t FileDescriptor() const override
        {
            return _socket;
        }

        /// Called when the socket is readable. Drains all pending datagrams.
        void HandleEvent() override;

    private:
        int _socket;
        struct sockaddr_in _addrSend;

        uint8_t _rxBuffer[512];

        DataHandler* _pdataHandler;
        int _messageCount;
    };
}
