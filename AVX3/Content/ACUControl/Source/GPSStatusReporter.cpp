/// GPS Status Reporter.
/// Sends out GPS Status messages periodically and on change of Status.
///

// Includes
#include "HJNetworkComms/NetworkService.h"
#include "GPSStatusReporter.h"
#include "GPSLamp.h"

using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::Types::HJTypes;


Network::NetworkPortReference GPSStatusReporter::_networkReference( Network::NoNetwork );
RateLimitedSender GPSStatusReporter::_statusSender;
AVX3Protocol::GPSStatus GPSStatusReporter::_gpsStatusMessage = AVX3Protocol::GPSStatus( PositionFixStatus::Unknown,
                                                                                        CountShorter::Unknown,
                                                                                        PercentageLowShort::Unknown,
                                                                                        TimeIntervalUltraHigh::Minimum,
                                                                                        HeadingMode::Unknown );

void GPSStatusReporter::HandleAllInternalNetworksEstablished( Network::NetworkPortReference networkReference )
{
    _networkReference = networkReference;
}

void GPSStatusReporter::SendNextStatusMessage()
{
    SendStatus( false );
}

void GPSStatusReporter::HandleLocalGPSStatusUpdated( PositionFixStatus positionFixStatus,
                                                     CountShorter satellites,
                                                     PercentageLowShort hdop,
                                                     TimeIntervalUltraHigh fixStatusTime,
                                                     HeadingMode headingMode )
{
    GPSLamp::UpdateGPSLampState( positionFixStatus );

    bool changed = ( _gpsStatusMessage.FixStatus != positionFixStatus ) ||
        ( _gpsStatusMessage.SatelliteCount != satellites ) ||
        ( _gpsStatusMessage.HDOP != hdop ) ||
        ( _gpsStatusMessage.HeadingMode != headingMode );
                   // NOTE that we don't count "( _gpsStatusMessage.FixStatusTime != fixStatusTime )" as a change - it's always changing...
                   // Any changes in this will get sent at the next regular 1 s send (it only has 1 second resolution anyway).
    _gpsStatusMessage = AVX3Protocol::GPSStatus( positionFixStatus, satellites, hdop, fixStatusTime, headingMode );
    SendStatus( changed );
}

void GPSStatusReporter::SendStatus( bool changed )
{
    if ( _statusSender.Send( &_gpsStatusMessage, changed, _networkReference ) )
    {
        // PENDING: Count success
    }
    else
    {
        // PENDING: Count failure
    }
}
