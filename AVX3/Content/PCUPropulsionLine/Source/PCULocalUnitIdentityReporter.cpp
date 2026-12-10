/// Static class that periodically sends the LocalUnitIdentity messages.
///

// Includes

#include "PCULocalUnitIdentityReporter.h"
#include "HJIdentity/NodeIdentity.h"

using namespace AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Comms::Network;

NetworkPortReference PCULocalUnitIdentityReporter::_network0Reference( NoNetwork );
LocalUnitIdentity PCULocalUnitIdentityReporter::_localUnitIdentityMessage;

void PCULocalUnitIdentityReporter::HandleSystemNetwork0Established( NetworkPortReference networkReference )
{
    _network0Reference = networkReference;

    // Set the unit GUID here too so we don't need to set this every time we send the message.
    _localUnitIdentityMessage.GUID = HamJet::Characteristics::Identity::NodeIdentity::UnitGUID();
}

void PCULocalUnitIdentityReporter::SendNextLocalUnitIdentityMessage()
{
    static RateLimitedSender sender;
    // Always on slow rate.
    //
    // This message is only sent on the Propulsion-Line Bus and Local Bus.
    // See PropulsionLineFrameFilters.
    sender.Send( &_localUnitIdentityMessage, false, _network0Reference );
}
