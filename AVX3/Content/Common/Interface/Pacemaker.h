/// Heartbeat pacemaker
///

#pragma once

#include "RateLimitedSender.h"
#include "ISO11783Comms/AddressClaimSTM.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Utilities/ChangeDetection.h"


namespace AVX3
{
    class Pacemaker
    {
    public:
        using MuxStateFunction = HamJet::Types::HJTypes::Discrete();

        /// Initialize GUID, node number and type info for future heartbeats from this node.
        static void Init( HamJet::Types::HJTypes::GUID28 unitGUID,
                          HamJet::Types::HJTypes::NodeNumber nodeNumber,
                          HamJet::Types::AVX3Types::NodeType nodeType );

        /// Send a heartbeat every second (or on-change of Mux State), polling via the main Command Tick loop
        ///
        /// @attribute Handler(CommandTick, 50)
        static void Tick();

        /// Handle an address claim state change: Send a heartbeat immediately upon claiming an address.
        /// This allows node trackers to maintain an up to date list. Without it, it takes a second before
        /// any system models can respond after startup or address change!
        ///
        /// @attribute Handler(AddressClaimSTMStateChanged, Function)
        ///
        static void HandleAddressClaimStateChanged( const HamJet::Comms::ISO11783::AddressClaimSTM *psignallingClaim,
                                                    HamJet::Comms::ISO11783::AddressClaimSTM::State previous,
                                                    HamJet::Comms::ISO11783::AddressClaimSTM::State current );

        /// If a nullptr MuxStateFunction is provided, or this function is never called,
        /// the default Common MuxManager::MuxState is used.
        ///
        static void OverrideMuxStateDetermination( MuxStateFunction* pmuxState ) { _pmuxState = pmuxState; }

    private:
        /// Private constructor as this is a static class
        Pacemaker() = delete;

        /// Send the next Heartbeat on the given network(s), immediately or rate limited.
        ///
        static void SendNextHeartbeat( bool immediately, HamJet::Comms::Network::NetworkPortReference networkReference );

        static HamJet::Types::HJTypes::GUID28 _unitGUID;
        static HamJet::Types::HJTypes::NodeNumber _nodeNumber;
        static HamJet::Types::AVX3Types::NodeType _nodeType;
        static MuxStateFunction* _pmuxState;

        static RateLimitedSender _heartbeatSender;
        static HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::HJTypes::Discrete> _muxState;

    };

}
