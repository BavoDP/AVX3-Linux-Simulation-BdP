///
/// An implementation of a socket driver for Linux, used for sending and receiving raw bytes
/// over a socket.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/SocketDriver.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class LinuxSocketDriver : public SocketDriver
    {
    public:
        /// Constructor
        ///
        /// @param  psocketName   Socket name
        ///
        LinuxSocketDriver( const char* psocketName );

        /// @see SocketDriver::Send
        ///
        void Send( uint8_t* pbuffer, uint32_t bufferSize, ISendProcessFunctor& process ) override;

        /// Strictly only send the contents of the buffer, without additions of a header.
        ///
        void Send( const uint8_t* pbuffer, uint32_t bufferSize );

        /// @see SocketDriver::Fetch
        ///
        uint32_t Fetch( uint8_t* pbuffer, uint32_t bufferSize, IFetchProcessFunctor& process ) override;

        /// @see SocketDriver::HasDataToFetch
        ///
        bool HasDataToFetch() override;

        /// The FileDescriptor this Socket uses.
        ///
        int32_t FileDescriptor() const;

    protected:
        /// Connect to the socket
        ///
        virtual void ConnectSocket() = 0;

        /// Close the socket
        ///
        void CloseSocket();

        static constexpr bool _Trace = false;

        char* _psocketName;
        int32_t _socketHandle;
        int32_t _socketFileDescriptor;

    private:
        // Not used, here to inform the reader that headers are not used in Linux
        static constexpr uint32_t _HeaderSize = 0;

    };

    // Global data

    // Macros

    // Functions

}
}
// namespace Drivers
// namespace HamJet
