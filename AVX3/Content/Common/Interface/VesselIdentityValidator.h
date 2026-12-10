/// Manages the job of ensuring the Vessel GUID is correct according to our Vessel Key.
/// Also handles the Requests and Commands for the Vessel Identifier (GUID) since this is the only thing that really cares...
///

#pragma once

// Includes
#include <stdint.h>

#include "VesselIdentityManager.h"
#include "NMEA2000Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"


namespace AVX3
{

// Types
class VesselIdentityValidator
{
public:

    static bool VesselKeyMatchesGUID( HamJet::Types::HJTypes::Key32 vesselKey );

    /// Handle a Request for the Vessel GUID
    /// @attribute Handler(Request, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselIdentity)
    static bool HandleVesselIdentityRequest( HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                             HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage& ack );

    /// Handle a Command to set the Vessel GUID
    /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselIdentity)
    static bool HandleVesselIdentityCommand( const HamJet::Protocols::AVX3Protocol::VesselIdentityParameterPairs& fields,
                                             HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

private:
    // Private constructor 'cos this is a static class
    VesselIdentityValidator() = delete;
    ~VesselIdentityValidator() = default;

    static const bool _Trace = true;

};

}
// namespace AVX3