/// The Support Operation to wait for network exit boot
///

#pragma once

// Includes
#include "SupportOperation.h"
#include "HamRTime/Timing/ExpiryTimer.h"

// Types
namespace AVX3
{
    class WaitForNetworkExitBoot : public SupportOperation
    {
    public:
        WaitForNetworkExitBoot();

        ~WaitForNetworkExitBoot() override;

        HamJet::Types::HJTypes::PercentageShort Poll() override;

    private:

        // Boodloader has a 10 seconds silence window before running the application.
        // When switching to work on the other side of the network, we need to wait
        // long enough in order to keep at least one network working. This will prevent
        // all SDUs going into service mode.
        static constexpr uint32_t _WaitTime = 15000;

        HamJet::RTE::Timing::ExpiryTimer _waitTimer;
    };
}
