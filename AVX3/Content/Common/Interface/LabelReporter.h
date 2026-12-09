/// Sends out unit/sub-assembly labels when requested
///

#pragma once

// Includes
#include <stdint.h>

#include "HJProtocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"


namespace AVX3
{
    // Types
    class LabelReporter
    {
    public:
        /// Handle a request for a Label.
        ///
        /// @param fields           const reference to the Parameter Pairs defining the request
        /// @param sourceNetwork    the network on which the request was received
        /// @param sourceAddress    the address from which the request was received
        /// @param ack              acknowledgement message that can be filled out by the function
        ///
        /// @return                 whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexRequest, HamJet::Protocols::HJProtocol::PGNumber::PGNLabel)
        ///
        static bool HandleLabelRequest( const HamJet::Protocols::HJProtocol::LabelParameterPairs& fields,
                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    private:
        /// Private constructor as this is a static class
        LabelReporter() = delete;
        ~LabelReporter() = delete;

    };

}
// namespace AVX3
