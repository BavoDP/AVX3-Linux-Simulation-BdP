///
/// A special version of a BusBridge that
/// supports node monitoring with NodeMonitor
///

#pragma once

// Includes
#include "HJDataLinkComms/BusBridge.h"
#include "HJHAL/HAL.h"

// Defines

namespace HamJet {
namespace Comms {
namespace DataLink
{
// Types

/// Defines a class that inherits from the HJDataLinkComms BusBridge. Provides support for usage of NodeMonitor.
///
class MonitoringBusBridge : public HamJet::Comms::DataLink::BusBridge
    {
    public:

        /// Constructor does nothing extra
        /// @param portCount            The number of ports this bridge is going to handle
        ///
        MonitoringBusBridge( uint32_t portCount ) : HamJet::Comms::DataLink::BusBridge( portCount ) {}

        /// Add a CANFrameBufferPort, this time with a port number so we can create a correctly numbered AddressRecorder.
        /// Specify CANPort as HWMAP::PortNone to forgo creating an AddressRecorder for this port
        /// while still bridging all ports and recording addresses on other ports.
        /// @param frameBufferPort          The port to add
        /// @param portID                   The number of the added port
        ///
        bool AddCANFrameBufferPort(ICANFrameBufferPort& frameBufferPort, HamJet::Drivers::HWMap::CANPort portID);

    private:

        /// Let the NodeMonitor know we saw an Address on a Port. Called in the base HJComms BusBridge Fetch function.
        /// @param frame               The frame from which the source address will be pulled
        /// @param portID              The port number the frame is from
        ///
        void ProcessFrame( const HamJet::Protocols::ISO11783Protocol::CANFrame& frame, HamJet::Drivers::HWMap::CANPort portID ) override;
    };

}
}
}
