/// Functions used for filtering frames on the VCUGateKeeper's Bus Bridge
///

#include "GateKeeperFrameFilters.h"

using namespace AVX3;
using namespace HamJet::Protocols;
using namespace HamJet::Drivers;

static constexpr uint32_t _SystemBusBlackList[] = { (uint32_t)HJProtocol::PGNumber::PGNBootMessage
                                                  };

bool GateKeeperFrameFilters::SystemBusBridgeFrameIsBridged( const ISO11783Protocol::CANFrame& frame,
                                                                 HWMap::CANPort sourcePortID,
                                                                 HWMap::CANPort targetPortID )
{
    const uint32_t pgn = frame.PGN();
    // PGN Blacklist - If PGN is in the blacklist, don't forward
    for ( uint32_t blackListedPGN : _SystemBusBlackList )
    {
        if ( pgn == blackListedPGN )
        {
            return false;
        }
    }

    return true;
}
