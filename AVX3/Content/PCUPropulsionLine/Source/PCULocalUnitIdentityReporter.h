/// Static class that periodically send the LocalUnitIdentity messages.

#pragma once

#include "AVX3Protocol/Protocol.h"
#include "AVX3Types/Types.h"

#include "RateLimitedSender.h"
#include "PropulsionLineModeSTM.h"

namespace AVX3
{
    class PCULocalUnitIdentityReporter
    {
    public:

        /// @attribute Handler(SystemNetwork0Established, Function)
        ///
        static void HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Send a LocalUnitIdentity message
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void SendNextLocalUnitIdentityMessage();

    private:
        // Private, deleted constructor and destructor as this is a static class
        PCULocalUnitIdentityReporter() = delete;
        ~PCULocalUnitIdentityReporter() = delete;

        static HamJet::Comms::Network::NetworkPortReference _network0Reference;
        static HamJet::Protocols::AVX3Protocol::LocalUnitIdentity _localUnitIdentityMessage;
    };

}