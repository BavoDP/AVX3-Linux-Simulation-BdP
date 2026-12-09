/// Functions used for filtering bus bridge frames on the NTU Monitor
///

#pragma once

#include <stdint.h>
#include "HJDataLinkComms/BusBridge.h"

namespace AVX3
{
    namespace NTUMonitorFrameFilters
    {
        bool System0BusFrameIsReceived( const HamJet::Protocols::ISO11783Protocol::CANFrame& frame,
                                        HamJet::Drivers::HWMap::CANPort sourcePortID );

        static const HamJet::Comms::DataLink::BusBridge::ReceivedFrameFilterFunction System0BusFrameIsReceivedFilter( &System0BusFrameIsReceived );
    }
}
