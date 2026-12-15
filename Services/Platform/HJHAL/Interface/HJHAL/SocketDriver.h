/// A Socket that can act as a transfer for Drivers running on
/// targets that support them. Implemented in a target specific file.
///
/// PENDING: HLDM 448: Consider unifying with PipeDriver
///

#pragma once

// Includes
#include <stdint.h>
#include "HamRTime/Patterns/Functor.h"

// Types
namespace HamJet {
namespace Drivers
{
    class SocketDriver
    {
    public:
        // A functor that is called during a Send after populating the Header.
        // Should takes a pointer to the data and the available capacity.
        // Should return the actual count of data that it populated.
        // It is the responsibility of the functor to ensure that it does not write past the capacity given.
        using ISendProcessFunctor = HamJet::RTE::Patterns::IFunctor<uint32_t, uint8_t*, uint32_t>;
        // A functor that is called during a Fetch after stripping out the header.
        // Should take a pointer to the data and the count of bytes that have been fetched.
        // It is the responsibility of the functor to ensure that it does not read past the count given.
        using IFetchProcessFunctor = HamJet::RTE::Patterns::IFunctor<void, uint8_t*, uint32_t>;

        virtual ~SocketDriver() = default;

        /// Not all sockets require a Header, but the data buffer passed in should
        /// always be large enough to fit one in the case it is required.
        ///
        static constexpr uint32_t MaximumHeaderSize = 4;

        /// Send a data buffer on the underlying socket.
        /// The buffer pointer should point to a buffer large enough
        /// to fit the actual message size, plus the maximum header size.
        /// The buffer should be unpopulated, but set up correctly to have a header populated,
        /// then the data populated afterwards by the process functor.
        ///
        virtual void Send( uint8_t* pbuffer, uint32_t bufferSize, ISendProcessFunctor& process ) = 0;

        /// Fetch some data from the underlying socket.
        /// The buffer pointer should point to a buffer large enough
        /// to fit the maximum message size, plus the maximum header size.
        ///
        /// Calls the FetchProcessFunctor given with the data and size fetched.
        ///
        /// @return the number of actual data bytes fetched, after the header
        ///
        virtual uint32_t Fetch( uint8_t* pbuffer, uint32_t bufferSize, IFetchProcessFunctor& process ) = 0;

        /// Get whether the underlying socket has any data to fetch.
        ///
        virtual bool HasDataToFetch() = 0;

    };
}
}