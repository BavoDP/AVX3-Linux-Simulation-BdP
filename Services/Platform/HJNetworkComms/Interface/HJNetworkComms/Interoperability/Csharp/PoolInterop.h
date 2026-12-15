///
/// An interface to the pool classes required for HJNetworkComms
/// internal classes.
///
/// It is not practical to swig the pool classes directly as they use
/// multiple templated inheritance. However, since they are all highlanders,
/// we can safely create and initialise them in an interop class
///

#pragma once

// Includes
#include <stdint.h>
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/DatablockPool.h"
#include "ISO11783Comms/PDUPool.h"
#include "ISO11783Comms/PDUBuffer.h"

// Defines

// Global data

// Macros

// Functions

namespace HamJet::Comms::Network
{
    // Types

    class PoolInterop
    {
    public:
        static void Reset();

        /// Claim a PDUBuffer
        /// Just a thin interface to PDUPoolManager - don't check that we actually got a buffer
        ///
        static HamJet::Comms::ISO11783::PDUBuffer* ClaimPDUBuffer();

        // Use larger than usual pools as if we're swigged to C# we're probably running on something better than an STM32...
        static constexpr uint32_t MaximumBusPortCount = 2;
        static constexpr uint32_t RXCANFramePoolCapacity = 100;
        static constexpr uint32_t TXCANFramePoolCapacity = 100;
        static constexpr uint32_t PDUPoolCapacity = 200;
        static constexpr uint32_t FastPacketDatablockPoolCapacity = 100;
        static constexpr uint32_t ConnectedModeDatablockPoolCapacity = 2;

        static_assert( ConnectedModeDatablockPoolCapacity == 2, "Only support 2 for now. See ISO11783Comms::PDUForge.");

    private:
        /// Private constructor as this is a static class
        PoolInterop() = default;
        ~PoolInterop() = default;

    };

}
