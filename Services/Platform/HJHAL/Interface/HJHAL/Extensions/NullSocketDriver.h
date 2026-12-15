/// A null implementation of a SocketDriver. Useful to keep things building on unsupported platforms while work is in progress.
///
/// PENDING: Remove once an actual implementation of the SocketDriver interface exists for all required platforms.
///

#pragma once

// Includes
#include "HJHAL/SocketDriver.h"

// Types
namespace HamJet {
namespace Drivers
{
    class NullSocketDriver : public SocketDriver
    {
    public:
        /// Doesn't do anything, so doesn't need anything to do it with...
        ///
        NullSocketDriver() = default;

        /// @see SocketDriver::Send()
        ///
        void Send( uint8_t* pbuffer, uint32_t bufferSize, ISendProcessFunctor& process ) override 
        {
            (void)pbuffer;
            (void)bufferSize;
            (void)process;
        }

        /// @see SocketDriver::Fetch()
        ///
        uint32_t Fetch( uint8_t* pbuffer, uint32_t bufferSize, IFetchProcessFunctor& process ) override
        {
            (void)pbuffer;
            (void)bufferSize;
            (void)process;
            return 0;
        }

        /// @see SocketDriver::HasDataToFetch()
        ///
        bool HasDataToFetch() override { return false; }

    };
}
}
