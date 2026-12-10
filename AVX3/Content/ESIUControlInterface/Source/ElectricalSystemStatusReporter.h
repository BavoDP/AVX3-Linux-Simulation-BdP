// Electrical System Status Reporter

#pragma once

#include "HJNetworkComms/NetworkPort.h"

namespace AVX3
{
    class ElectricalSystemStatusReporter
    {
    public:
        /// @attribute Handler(AllInternalNetworksEstablished, Function)
        ///
        static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Send status periodically.
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

    private:
        static constexpr bool _Trace = true;

        static inline HamJet::Comms::Network::NetworkPortReference _networkReference{ HamJet::Comms::Network::NoNetwork };
    };
}

