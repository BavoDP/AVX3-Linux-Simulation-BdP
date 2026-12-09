/// Functions used for filtering frames on the Propulsion Line's Bus Bridge
///

#pragma once

#include <stdint.h>
#include "HJDataLinkComms/BusBridge.h"

namespace AVX3
{
    namespace PropulsionLineFrameFilters
    {
        bool System0BusBridgeFrameIsBridged( const HamJet::Protocols::ISO11783Protocol::CANFrame& frame,
                                             HamJet::Drivers::HWMap::CANPort sourcePortID, HamJet::Drivers::HWMap::CANPort targetPortID );

        static const HamJet::Comms::DataLink::BusBridge::BridgedFrameFilterFunction System0BusBridgeFrameFilter( &System0BusBridgeFrameIsBridged );

        bool System0BusBridgeFrameIsSent( const HamJet::Protocols::ISO11783Protocol::CANFrame& frame,
                                          HamJet::Drivers::HWMap::CANPort targetPortID );

        static const HamJet::Comms::DataLink::BusBridge::SentFrameFilterFunction System0BusSentFrameFilter( &System0BusBridgeFrameIsSent );
    }
}