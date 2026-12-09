/// GPS Status Reporter.
/// Sends out GPS Status messages periodically and on change of Status.
///

#pragma once

#include "RateLimitedSender.h"
#include "AVX3Protocol/Protocol.h"
#include "HJTypes/Types.h"


namespace AVX3
{
class GPSStatusReporter
{
public:
    /// @attribute Handler(AllInternalNetworksEstablished, Function)
    ///
    static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// Send an GPSStatus message at the SlowUpdateRate
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void SendNextStatusMessage();

    /// @attribute Handler(LocalGPSStatusUpdated, Function)
    ///
    static void HandleLocalGPSStatusUpdated( HamJet::Types::HJTypes::PositionFixStatus positionFixStatus,
                                             HamJet::Types::HJTypes::CountShorter satellites,
                                             HamJet::Types::HJTypes::PercentageLowShort hdop,
                                             HamJet::Types::HJTypes::TimeIntervalUltraHigh fixStatusTime,
                                             HamJet::Types::HJTypes::HeadingMode headingMode );

private:
    /// Private constructor as this is a static class
    ///
    GPSStatusReporter();

    /// Send the status message
    ///
    static void SendStatus( bool changed );

    static HamJet::Comms::Network::NetworkPortReference _networkReference;

    static RateLimitedSender _statusSender;

    static HamJet::Protocols::AVX3Protocol::GPSStatus _gpsStatusMessage;
};

}
// namespace AVX3
