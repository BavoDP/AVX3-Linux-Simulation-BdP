/// Controls CAN termination for the NTU
///

#pragma once

// Includes
#include <stdint.h>

#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJProtocol/Protocol.h"

namespace AVX3
{
    // Types
    class NTUCANTerminator
    {
    public:
        /// Handle CAN Termination parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNCANTermination)
        ///
        static void HandleCANTerminationMessage( const HamJet::Protocols::HJProtocol::CANTermination& message,
                HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                HamJet::Protocols::ISO11783Protocol::Address sourceAddress );


    private:
        /// Deleted as static class
        ///
        NTUCANTerminator() = delete;

        static const uint16_t _TerminationKey = 0xDEAD;
    };

}
