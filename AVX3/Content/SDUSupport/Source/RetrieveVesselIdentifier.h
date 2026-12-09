/// The Support Operation to read the Vessel Identifier from the Vessel Controller
///


#pragma once

// Includes
#include "SupportOperation.h"
#include "ManualMembership.h"
#include "NMEA2000Comms/Requestor.h"


// Types
namespace AVX3
{
class RetrieveVesselIdentifier : public SupportOperation
{
public:
    RetrieveVesselIdentifier( ManualMembership* pmembership );

    ~RetrieveVesselIdentifier() override;

    HamJet::Types::HJTypes::PercentageShort Poll() override;

    /// Handle the receipt of a Vessel Identity message. Most likely 'cos we requested it
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselIdentity)
    ///
    static void HandleVesselIdentity( const HamJet::Protocols::AVX3Protocol::VesselIdentity& message,
                                      const HamJet::Comms::ISO11783::PDU& pdu,
                                      HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

private:
    // Trace the Progress of the Operation - setting to 'false' just Traces summary information
    static const bool _Trace = false;

    ManualMembership* _pmembership;
    static HamJet::Comms::NMEA2000::Requestor _requestor;

};

}
// namespace AVX3
