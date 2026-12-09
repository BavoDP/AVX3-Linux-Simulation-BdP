/// The Support Operation to reset the rest of the system
///

#pragma once

// Includes
#include "HamRTime/Timing/Timer.h"
#include "HJProtocol/Protocol.h"
#include "HamRTime/Collections/Blob.h"
#include "HJNetworkComms/NetworkStack.h"

#include "SupportOperation.h"

// Types
namespace AVX3
{
    class DoReset : public SupportOperation
    {
    public:
        DoReset( HamJet::Comms::Network::NetworkPortReference networkReference, HamJet::Types::HJTypes::NodeNumber nodeNumber );

        ~DoReset() override;

        void SendReset();

        HamJet::Types::HJTypes::PercentageShort Poll() override;

    private:

        static constexpr uint_fast8_t _ResetCount = 10u;
        static constexpr uint_fast8_t _ResetDelayInMs = 100u;

        HamJet::Comms::Network::NetworkPortReference _networkReference;

        HamJet::RTE::Patterns::Functor<DoReset, void> _sendResetCallback;
        HamJet::RTE::Timing::Timer _sendResetTimer;

        uint_fast8_t _sentCounter;

        uint8_t _data[HamJet::Protocols::HJProtocol::BootMessage::DataCapacity];
        HamJet::RTE::Collections::Blob _blob;
    };
}
