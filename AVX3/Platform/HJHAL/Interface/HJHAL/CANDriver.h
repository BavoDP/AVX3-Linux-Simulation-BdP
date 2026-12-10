/// Base class definition for CAN Driver.
///
/// @file   CANDriver.h
/// @date   09/04/2015
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Blocking/Event.h"
#include "BaseProtocol/CANFrame.h"

#include "CANDriverDiagnostics.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
    /// Generic CAN driver interface. The actual implementation is made
    /// available elsewhere.
    ///
    class CANDriver : public CANDriverDiagnostics
    {
    public:

        /// Bit-flags of Configuration options. Presented as an Enum.
        enum Config : uint16_t
        {
            /// Frames are sent out in priority order. Priority is determined by
            /// the Frame Identifier with the LOWEST NUMBER being the HIGHEST
            /// PRIORITY.
            SendOrderPriority       = 0x0000,
            /// Frames and sent out in the order they are presented to the
            /// Driver.
            SendOrderChronological  = 0x0001,
            SendOrder               = 0x0001,

            /// Normal mode - no hardware loopback
            TestModeNone            = 0x0000,
            /// Loopback mode (self-test with something that ACKs)
            TestModeLoopback        = 0x0010,
            /// Silent mode
            TestModeSilent          = 0x0020,
            /// Loopback + Silent mode (stand-alone self-test)
            TestModeStandAlone      = 0x0030,
            TestMode                = 0x0030,

            DefaultConfig = SendOrderPriority + TestModeNone
        };

        /// Sets up the basic Event interface and initialises all of the
        /// counters on this driver
        /// @param prxEvent     Pointer to ISettable object used to notify of
        ///                     received Frame - may be 'nullptr'
        /// @param ptxEvent     Pointer to ISettable object used to notify of
        ///                     space for a transmit Frame - may be 'nullptr'
        ///
        CANDriver(HamJet::RTE::Blocking::ISettable* prxEvent,
                    HamJet::RTE::Blocking::ISettable* ptxEvent)
            : _prxEvent( prxEvent ),
              _ptxEvent( ptxEvent )
        { }

        /// Send a single CAN frame via the CAN transport mechanism.
        ///
        /// @param frame  Frame to send.
        ///
        /// @return       True if driver Tx queue is not full and frame
        ///               was added to the queue, false otherwise.
        ///
        virtual bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame ) = 0;

        /// Fetch a single CAN frame from the queue of received frames.
        ///
        /// @param frame  Frame to copy received data into.
        ///
        /// @return  True if frame retrieved from driver Rx queue; false if
        ///             driver Rx queue is empty
        ///
        virtual bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame ) = 0;

        ///@return  True if there are frames on the driver Rx queue to fetch,
        ///             false otherwise.
        ///
        virtual bool HasFramesToFetch() = 0;

        /// Prints counters for testing purposes
        ///
        virtual void DumpCounters() = 0;

        struct CANFrameFilter
        {
            // The values that the identifier must match if the corresponding mask bit is set:
            uint32_t Identifier;
            // The mask of bits the identifier must match. e.g. if we care about the value of bit 10, then bit 10 in the mask is set to 1:
            uint32_t Mask;
        };

        /// Applies an identifier filter on received frames
        ///
        virtual void ApplyFilter( CANFrameFilter filter ) = 0;

    protected:
        HamJet::RTE::Blocking::ISettable* _prxEvent;
        HamJet::RTE::Blocking::ISettable* _ptxEvent;
    };

}
}

