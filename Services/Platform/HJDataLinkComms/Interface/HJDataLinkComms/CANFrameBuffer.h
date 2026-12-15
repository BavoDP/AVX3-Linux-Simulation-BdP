///
/// A sortable, perishable buffer that contains an ISO11783 CAN frame.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Collections/Buffer.h"
#include "HamRTime/Collections/BufferQueue.h"

#include "ISO11783Protocol/CANFrame.h"


// Defines

// Types

namespace HamJet {
namespace Comms {
namespace DataLink
{
    class CANFrameBuffer : public HamJet::RTE::Collections::Buffer
    {
    public:
        HamJet::Protocols::ISO11783Protocol::CANFrame CANContent;

        /// Required by SortedBufferQueue
        ///
        uint32_t SortValue() { return CANContent.Identifier(); }

        /// Required by SortedBufferQueue
        ///
        uint32_t LastUpdate()
        {
            return CANContent.TimeStamp();
        }
    };

    // This is defined here so that dependent libraries can use it
    using CANFrameBufferQueue = HamJet::RTE::Collections::BufferQueue<HamJet::Comms::DataLink::CANFrameBuffer>;
}
}
}
