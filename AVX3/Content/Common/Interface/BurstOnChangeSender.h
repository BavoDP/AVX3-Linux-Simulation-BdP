/// Manages the sending of a ParameterGroup message at a certain rate.
/// When a change occurs BurstOnChangeSender will send burstCount messages at burstInterval
/// before dropping back to the slowInterval.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJNetworkComms/NetworkService.h"

// Defines

// Types

namespace AVX3
{
    class BurstOnChangeSender
    {
    public:
        /// Construct a BurstOnChangeSender.
        /// burstInterval and slowInterval specified in milliseconds
        ///
        BurstOnChangeSender( uint32_t burstInterval, uint32_t slowInterval, uint8_t burstCount = 4 );

        /// Send a ParameterGroup Message to the desired networks
        ///
        /// After a data value change (changed == true) will send burstCount messages at the burstInterval ... and then
        /// continue sending at the slowInterval.
        /// In the event that the 'change' occurs just after the sending of the slowInterval message, the first message of the burst
        /// will be delayed until burstInterval after the last message. In this manner, BurstOnChangeSender can never send messages at a
        /// higher rate than the specified by burstInterval.
        ///
        /// returns true when a message was actually sent
        ///
        bool SendAsRequired( HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup, bool changed,
                             HamJet::Comms::Network::NetworkPortReference networkReference = HamJet::Comms::Network::NetworkService::AllNetworks,
                             HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::AddressGlobal );

        uint8_t PendingBurstMessages() const { return _pendingBurstMessages; }

    private:
        static constexpr bool _Trace = false;

        uint32_t _lastSent;

        const uint32_t _burstInterval;
        const uint32_t _slowInterval;
        const uint8_t _burstCount;

        uint8_t _pendingBurstMessages;
    };
}

// Global data

// Macros

// Functions
