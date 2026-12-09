/// The XCPTimeServer handles Time/Date requests from external nodes.
/// Not to be confused with the AVX3 Common TimeServer, which handles synchronising the internal time.
/// The quality of the reported time will depend on what the AVX3 TimeServer (running as a Client only) has synchronised to:
/// In the worst case it will be only as good as the local Node's RTC,
/// but it is more likely to be the SDU (battery backed RTC, set by a Field Support Engineer), or even better, the GNSS time from the ACU.
/// Always reports UTC, and is designed to NACK rather than send out invalid data.
///

#pragma once

#include "ISO11783Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"

namespace AVX3
{
    class XCPTimeServer
    {
    public:

        // No Init or other configuration required: This feature is always available.

        /// @attribute Handler(Request, HamJet::Protocols::ISO11783Protocol::PGNumber::PGNTimeDate)
        ///
        static bool HandleTimeDateRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                           HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                           HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );
    };
}