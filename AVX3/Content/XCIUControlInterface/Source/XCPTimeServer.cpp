/// The XCPTimeServer handles Time/Date requests from external nodes.
/// Not to be confused with the AVX3 Common TimeServer, which handles synchronising the internal time.
/// The quality of the reported time will depend on what the AVX3 TimeServer (running as a Client only) has synchronised to:
/// In the worst case it will be only as good as the local Node's RTC,
/// but it is more likely to be the SDU (battery backed RTC, set by a Field Support Engineer), or even better, the GNSS time from the ACU.
/// Always reports UTC, and is designed to NACK rather than send out invalid data.
///

#include "XCPTimeServer.h"

#include "ISO11783Time.h"
#include "HJHAL/HAL.h"
#include "HJTypes/Types.h"
#include "ISO11783Types/Types.h"
#include "HJNetworkComms/NetworkStack.h"
#include "HJNetworkComms/NetworkService.h"
#include "Generated/NetworkMap.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::ISO11783Types;
using namespace HamJet::Protocols;

bool XCPTimeServer::HandleTimeDateRequest( NetworkPortReference sourceNetwork,
                                           ISO11783Protocol::Address sourceAddress,
                                           ISO11783Protocol::AcknowledgementMessage& ack )
{
    // ExternalNetwork1 is currently only being used for the External Hybrid (Transfluid) interface, not XCP or generic ISO11783.
    if ( const auto externalNetwork = NetworkStack::NetworkReference( NetworkPortID::ExternalNetwork0 );
         ( externalNetwork == NoNetwork ) || ( sourceNetwork != externalNetwork ) )
    {
        // WTF? Do NOTHING! Don't even Nack!
        return false;
    }

    // Currently this feature is always enabled, but it is via request only, not on tick.
    // We don't care who's asking or why, we'll just tell them what we know.
    UnixTime unixTime;
    CentiSeconds centiseconds;
    if ( HamJet::Drivers::HAL::Time( unixTime, centiseconds ) )
    {
        // Do not send garbage, prefer to nack:
        if ( const auto time = ISO11783Time::FromHJTypes( unixTime, centiseconds );
             time.IsInRange() )
        {
            ISO11783Protocol::TimeDate message
            {
                time.Seconds, time.Minutes, time.Hours,
                time.Month, time.Day, time.Year,
                // This is always UTC time, and we don't know the local time offset:
                LocalMinuteOffset::NotFitted,
                LocalHourOffset::ReportIsUTCLocalTimeUnknown
            };
            // We can't reply only to the sourceAddress, even if we provided it here, because the TimeDate PG isn't destination
            // addressable (unless wrapped in a DestinationAddressable PG). All replies are to AddressGlobal.
            NetworkService::Send( &message, sourceNetwork );
            return false;
        }
    }
    // else: nack
    return true;
}
