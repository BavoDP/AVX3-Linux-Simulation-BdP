///
/// An interface definition for a pipe driver used for sending and receiving raw bytes
/// over pipe(s).
///
/// PENDING: HLDM 448: Consider unifying with SocketDriver
///

#pragma once

// Includes
#include <stdint.h>

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    class PipeDriver
    {
    public:
        /// Read up to the specified number of bytes from the pipe.
        /// If there are less than the requested number of bytes available - the
        /// driver reads what is there and returns immediately.
        ///
        /// @return     number of bytes read.
        ///
        virtual uint32_t Read( uint8_t* pbuffer, uint32_t count ) = 0;

        /// Write the specified number of bytes to the pipe.
        /// If less than the specified number of bytes can be written - the driver
        /// writes what it can and returns immediately.
        ///
        /// @return     number of bytes written.
        ///
        virtual uint32_t Write( const uint8_t* pbuffer, uint32_t count ) = 0;

        /// Flush the pipe buffer. This will block until ALL queued data
        /// has been sent and the transmit buffer is empty.
        ///
        virtual void Flush() = 0;

        /// Get the total size of the transmit buffer.
        ///
        virtual uint32_t GetTxSize() const = 0;

        /// Get the total size of the receive buffer.
        ///
        virtual uint32_t GetRxSize() const = 0;

        /// Check the receive buffer for available bytes to read.
        ///
        virtual bool HasReceiveData() = 0;
    };

// Global data

// Macros

// Functions

}
}
