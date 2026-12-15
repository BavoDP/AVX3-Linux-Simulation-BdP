/// Extension of a BusPort which adds rate limiting to the Fetch
///
/// @file   GuardedBusPort.h
/// @date   05/04/2016
///

#ifndef __GUARDEDBUSPORT_H__
#define __GUARDEDBUSPORT_H__

// Includes
#include "HJDataLinkComms/BusPort.h"
#include "HamRTime/Collections/List.h"

// Defines
class TestGuardedBusPort;

namespace HamJet {
namespace Comms {
namespace DataLink
{
    // Constant data

    // Types

    /// BusPort with the additional functionality of rate limiting on the Fetch function
    ///
    class GuardedBusPort : public BusPort
    {
    public:
        /// Extension to BusPort which adds rate limiting to the Fetch method
        ///
        /// @param canDriver    The CAN driver used for communication
        /// @param rate         Determines how many messages we keep in the list.
        ///                     A rate of 50 means we store all messages in the last
        ///                     50 milliseconds.
        GuardedBusPort(HamJet::Drivers::CANDriver& canDriver, uint32_t rate);

        /// Similar to BusPort::Fetch with the added functionality of rate limiting
        ///
        CANFrameBuffer* Fetch() override;

    private:
        const uint32_t _rate;
        // PENDING: Get _frames list size from somewhere
        // Max traffic on AVX3 bus is 2000 frames/s
        // which is 100 frames in 50 ms
        static constexpr uint32_t _FrameBufferSize = 200;
        HamJet::RTE::Collections::FixedSizeList<HamJet::Protocols::ISO11783Protocol::CANFrame, _FrameBufferSize> _frames;

        // The number of duplicates we are allowed in our stored list before we drop a frame.
        // PENDING - relax the threshold for now as this was causing a lot of false positives
        static const uint32_t _AllowedDuplicates = 10;

        friend class ::TestGuardedBusPort;

        bool MessageIsWhiteListed( uint32_t messagePGN );

    };


    // Global data

    // Macros

    // Functions

} // DataLink
} // Comms
} // HamJet

// Global data

// Macros

// Functions

#endif // __GUARDEDBUSPORT_H__