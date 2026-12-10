/// Win32 Implementation of a Socket.
/// Hardcoded to be UDP for now as that's the most useful thing in this environment.
///

#pragma once

// Includes
#include "HJHAL/SocketDriver.h"
#include "HJDataUtilities/IPackable.h"
#include <windows.h>

// Types
namespace HamJet {
namespace Drivers {
    class Win32SocketDriver : public SocketDriver
    {
    public:
        /// Win32SocketDriver Constructor
        ///
        /// @param  port   broadcast UDP port to use as the emulated can bus
        ///
        explicit Win32SocketDriver( const uint16_t port );

        /// Expects a virtual destructor
        ///
        ~Win32SocketDriver() override;

        /// @see SocketDriver::Send
        ///
        void Send( uint8_t* pbuffer, uint32_t bufferSize, ISendProcessFunctor& process ) override;

        /// @see SocketDriver::Fetch
        ///
        uint32_t Fetch( uint8_t* pbuffer, uint32_t bufferSize, IFetchProcessFunctor& process ) override;

        /// @see SocketDriver::HasDataToFetch
        ///
        bool HasDataToFetch() override;

    protected:
        SOCKET _socket;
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
