// Energy Storage System Status Reporter

#pragma once

#include "HJNetworkComms/NetworkPort.h"

namespace AVX3
{

class EnergyStorageSystemStatusReporter
{
public:
    /// @attribute Handler(AllInternalNetworksEstablished, Function)
    ///
    static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

    /// Handle new parameters loaded. Initialises battery-level parameters.
    ///
    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// Send status periodically.
    ///
    /// @attribute Handler(CommandTick, 1000)
    ///
    static void Tick();

private:
    static inline HamJet::Comms::Network::NetworkPortReference _networkReference{ HamJet::Comms::Network::NoNetwork };
};
}
