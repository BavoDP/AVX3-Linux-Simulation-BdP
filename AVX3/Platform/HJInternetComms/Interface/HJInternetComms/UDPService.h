/// UDPService interface
///

#pragma once

#include "HJInternetComms/UDPSocket.h"
#include "HJInternetComms/UDPClient.h"
#include "HamRTime/Patterns/Highlander.h"

namespace HamJet::Comms::Internet
{
    class UDPService : public HamJet::RTE::Patterns::Highlander<UDPService>
    {
    public:
        static constexpr uint32_t MaximumOpenPortCount = 10;

        /// Open a socket to a remote client: On Win32 this will be a local broadcast socket on the given port,
        /// the IP Address will be ignored.
        /// It is recommended but not mandatory to use a UDPClientHandle to automatically Close the Server when appropriate.
        ///
        virtual UDPClient* Open( UDPSocket socket, UDPClient::DataReceivedHandler* pdataReceivedHandler ) = 0;

        /// Close a socket by returning the client obtained with Open.
        /// Passing a pointer to a client that was *not* obtained via Open is liable to cause undefined behaviour.
        /// Passing in nullptr will validly do nothing.
        /// If using UDPClientHandle, this will be called automatically.
        ///
        virtual void Close( UDPClient* pserver ) = 0;
    };
}
