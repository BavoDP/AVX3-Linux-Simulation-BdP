/// Linux Implementation of a Multicast Socket.
/// Hardcoded to be UDP for now as that's the most useful thing in this environment.
///

#pragma once

// Includes
#include <stdint.h>
#include <netinet/in.h>

#include "HJHAL/SocketDriver.h"

// Types
namespace HamJet {
namespace Drivers {
    class LinuxMulticastSocketDriver : public SocketDriver
    {
    public:
        /// LinuxMulticastSocketDriver Constructor
        ///
        /// @param  port   broadcast UDP port to use as the emulated can bus
        ///
        explicit LinuxMulticastSocketDriver( const uint16_t port );

        ~LinuxMulticastSocketDriver() override;

        LinuxMulticastSocketDriver( const LinuxMulticastSocketDriver& ) = delete;
        LinuxMulticastSocketDriver& operator=( const LinuxMulticastSocketDriver& ) = delete;

        /// @see SocketDriver::Send
        ///
        void Send( uint8_t* pbuffer, uint32_t bufferSize, ISendProcessFunctor& process ) override;

        /// @see SocketDriver::Fetch
        ///
        uint32_t Fetch( uint8_t* pbuffer, uint32_t bufferSize, IFetchProcessFunctor& process ) override;

        /// @see SocketDriver::HasDataToFetch
        ///
        bool HasDataToFetch() override;

        /// The FileDescriptor this Socket uses (-1 if the socket failed to open).
        ///
        int32_t FileDescriptor() const;

    protected:
        int _socket;
        sockaddr_in _addrSend;
        uint32_t _uniqueID;

    private:
        // Every UDP payload is prefixed with a 4 byte sending process Id
        static constexpr uint32_t _HeaderSize = 4;
        static_assert( _HeaderSize <= SocketDriver::MaximumHeaderSize, "Header size is too large" );

        static constexpr uint32_t _SocketIndexMask = 0x0Fu;
        static uint32_t _socketIndex;
    };
}
}
