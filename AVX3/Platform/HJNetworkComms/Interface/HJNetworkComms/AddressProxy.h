/// Maps an address from one network to an address on another network.
///
/// An AddressProxy claims an address on another network and holds network information
/// about address claimed on both networks.
///

#pragma once

// Includes
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HJDataLinkComms/ICANFrameBufferPort.h"
#include "HJNetworkComms/NetworkPort.h"
#include "ISO11783Comms/AddressClaimSTM.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"

// Types

// Global data

// Macros

// Functions

namespace HamJet {
namespace Comms {
namespace Network
{
    class AddressProxy
    {
    public:
        /// Creates an AddressProxy that allows a node existing on one network
        /// that does address claim on another network and allows the addresses to be
        /// translated.
        ///
        /// @param  pgBroadcastFunctor  A functor that can be used to Broadcast Parameter Groups from a given address.
        /// @param  nameData            Address claim name data.
        /// @param  originalNetwork     The original network id that a node exists on.
        /// @param  originalAddress     The original address that a node has claimed
        /// @param  claimedNetwork      The network id of the network that a new address is claimed on.
        ///
        AddressProxy( HamJet::Comms::ISO11783::IParameterGroupBroadcastFunctor& pgBroadcastFunctor,
                      HamJet::Comms::ISO11783::AddressClaimNameData& nameData,
                      NetworkPortReference originalNetwork,
                      HamJet::Protocols::ISO11783Protocol::Address originalAddress,
                      NetworkPortReference claimedNetwork );

        NetworkPortReference OriginalNetwork() const { return _OriginalNetwork; }
        HamJet::Protocols::ISO11783Protocol::Address OriginalAddress() const { return _OriginalAddress; }

        NetworkPortReference ClaimedNetwork() const { return _ClaimedNetwork; }
        HamJet::Protocols::ISO11783Protocol::Address ClaimedAddress() const;

        /// Call this on manual detection of an Address Clash.
        /// It will trigger the state machine to attempt to re-claim it's current Address - complete with the silence while
        /// it waits to see if it has been successful.
        ///
        void ReClaim();

        /// Handle a received AddressClaimed message on the claimed network.
        ///
        void HandleAddressClaim( const HamJet::Protocols::ISO11783Protocol::AddressClaimed& addressClaimedPG,
                                 HamJet::Protocols::ISO11783Protocol::Address source );

        /// Returns whether the AddressProxy is expired or not.
        ///
        bool IsExpired() const;

        /// Restarts the AddressProxy expiry timer.
        ///
        void RestartTimer();

        /// Check the address claim expiry timer for this network port to see if it has timed out.
        /// If it has it fires a TimerExpired event in the Address Claim state-machine.
        /// Expiry time = 250 ms.
        ///
        void CheckAddressClaimExpiry();

        /// Release the claimed proxy address from the AddressClaimSTM claimed addresses list
        void ReleaseClaimedAddress();

    private:
        const NetworkPortReference _OriginalNetwork;
        const HamJet::Protocols::ISO11783Protocol::Address _OriginalAddress;
        const NetworkPortReference _ClaimedNetwork;
        HamJet::RTE::Timing::ExpiryTimer _expiryTimer;
        HamJet::Comms::ISO11783::AddressClaimSTM _addressClaim;

        /// Timeout after not seeing a heartbeat for three seconds
        static const uint32_t _AddressProxyTimeout = 3000;

    };

}
}
}
