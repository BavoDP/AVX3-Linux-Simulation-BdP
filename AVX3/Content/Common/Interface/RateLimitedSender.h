/// Manages the sending of a ParameterGroup message at a certain rate.
/// Send will only send if:
///    More than the RegularUpdateTime has elapsed or,
///    More than the OnChangeUpdateTime has elapsed AND the changed flag is set
///    More than the OnChangeUpdateTime has elapsed AND a prior "changed" send failed
///
/// Rates may be reconfigured on the fly, for example to allow different rates depending on InControl status.
///

#pragma once

// Includes
#include <stdint.h>
#include "HJNetworkComms/NetworkService.h"


// Types

namespace AVX3
{
    class RateLimits
    {
    public:
        // All rate limits are in SystemTicks (i.e. ms)
        // These all include 9 ms of grace time to allow for calls happening a bit early following
        // the last call coming a bit late, which can happen if e.g. the CommandTask is pre-empted by the MainTask.
        // Blocking calls that come a little early can lead to a long delay (50 ms) in sending the message.
        // 9 ms grace because some things call Send every 10 ms
        struct UpdateTimes
        {
            int32_t OnChangeUpdateTime;
            int32_t RegularUpdateTime;
        };
        // 'Normal' rates = Every 1 s or on change (but limited to 100 ms) - Most common use.
        static constexpr UpdateTimes NormalUpdateTimes = { 91, 991 };
        // 'Super Fast' rates = Every 50 ms or immediately on change - Used for private 'Unbound' Networks (e.g. HRJU<->HRIU).
        // So named as 'Fast' generally means our typical 100 ms rate (but we don't use RateLimitedSender's for these).
        static constexpr UpdateTimes SuperFastUpdateTimes = { 1, 41 };
        // 'Super Slow' rates = Every 3 s or on change (but limited to 500 ms) - Used for continuously-updated Diagnostic values.
        static constexpr UpdateTimes SuperSlowUpdateTimes = { 491, 2991 };
    };

    class RateLimitedSender
    {
    public:
        /// Construct a RateLimitedSender with a slow and a fast period defined by the public constants.
        ///
        RateLimitedSender( bool useSuperSlowTimes = false );

        RateLimitedSender& operator=( const RateLimitedSender& rhs ) = default;

        /// Send a ParameterGroup Message to the desired networks
        ///
        bool Send( HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup, bool changed = false,
                   HamJet::Comms::Network::NetworkPortReference networkReference = HamJet::Comms::Network::NetworkService::AllNetworks,
                   HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::AddressGlobal,
                   uint32_t additionalGrace = 0 );

        /// Send a ParameterGroup Message to the desired networks from a particular source address
        ///
        bool SendFrom( HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup,
                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                       bool changed = false,
                       HamJet::Comms::Network::NetworkPortReference networkReference = HamJet::Comms::Network::NetworkService::AllNetworks,
                       HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::AddressGlobal,
                       uint32_t additionalGrace = 0 );

        /// Send immediately, regardless of the rate limit. The next call to Send will know this send happened.
        ///
        bool SendImmediately( HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup,
                              HamJet::Comms::Network::NetworkPortReference networkReference = HamJet::Comms::Network::NetworkService::AllNetworks,
                              HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::AddressGlobal,
                              uint32_t additionalGrace = 0 );

        /// Send a ParameterGroup Message to the desired networks
        ///
        /// Sends:
        ///    - immediately, if sendImmediately is true, otherwise,
        ///    - sends on changed (if changed is true), but rate limited to OnChangeUpdateTime, otherwise,
        ///    - sends at the slow rate
        ///
        bool SendAsRequired( HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup, bool sendImmediately, bool changed,
                             HamJet::Comms::Network::NetworkPortReference networkReference = HamJet::Comms::Network::NetworkService::AllNetworks,
                             HamJet::Protocols::ISO11783Protocol::Address destinationAddress = HamJet::Protocols::ISO11783Protocol::AddressGlobal,
                             uint32_t additionalGrace = 0 );

        /// Configure this RateLimitedSender to use a faster Rate, or not.
        /// The actual rate depends on whether the default is 'Normal' ( => 'Super Fast') or 'Super Slow' ( => 'Normal')
        ///
        void UseFastRates( bool useThem )
        {
            _isUsingFasterRates = useThem;
        }

        void Reset();

        /// The additionalGrace parameters in the above calls allows the caller to add an extra amount of time before the RateLimited
        /// sender will 'expire' (i.e. send a [non-immediate] change)
        /// It is intended for use-cases where:
        ///   - SendImmediately is used upon receipt of a CAN message, and
        ///   - a tick event is used as a fall-back (in the situation where the triggering CAN message is absent)
        /// the additional grace is used to prevent any jitter in the arrival of the triggering CAN messages from being sent
        /// from the tick event, and then again (shortly thereafter) when the 'late' triggering message arrives

        /// The RecommendedAdditionalGrace time of 29 ms (with OnChangeUpdateTime = 91) gives an expected timeout period of 120ms
        /// For CAN messages that are expected to arrive at 100ms intervals, this allows +/-10ms jitter
        static const uint32_t RecommendedAdditionalGrace = 29;

    private:
        static constexpr bool _Trace = false;

        /// Register that a Send (normal or immediate) happened.
        ///
        void RegisterSent( uint32_t additionalGrace );

        bool Send( HamJet::Protocols::BaseProtocol::IParameterGroup* pparameterGroup,
                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                   bool changed,
                   HamJet::Comms::Network::NetworkPortReference networkReference,
                   HamJet::Protocols::ISO11783Protocol::Address destinationAddress,
                   uint32_t additionalGrace );

        uint32_t _lastSent;
        bool _changeNotSent;
        bool _isUsingFasterRates;
        bool _defaultIsSuperSlow;
    };
}
