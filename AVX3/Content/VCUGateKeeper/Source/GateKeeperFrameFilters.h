/// Functions used for filtering frames on the VCUGateKeeper's Bus Bridge
///

#pragma once

#include <stdint.h>
#include "HJDataLinkComms/BusBridge.h"

namespace AVX3
{
    namespace GateKeeperFrameFilters
    {
        bool SystemBusBridgeFrameIsBridged( const HamJet::Protocols::ISO11783Protocol::CANFrame& frame,
                                             HamJet::Drivers::HWMap::CANPort sourcePortID, HamJet::Drivers::HWMap::CANPort targetPortID );

        static const HamJet::Comms::DataLink::BusBridge::BridgedFrameFilterFunction SystemBusBridgeFrameFilter( &SystemBusBridgeFrameIsBridged );
    }
}