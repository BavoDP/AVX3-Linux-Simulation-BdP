/// Maps an address from one network to an address on another network.
///
/// An AddressProxy claims an address on another network and holds network information
/// about address claimed on both networks.
///

// Includes
#include "HamRTime/Math/Random.h"
#include "HJNetworkComms/AddressProxy.h"

using namespace HamJet::RTE::Math;
using namespace HamJet::Comms;
using namespace HamJet::Protocols;


// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

namespace HamJet {
namespace Comms {
namespace Network
{
    AddressProxy::AddressProxy( ISO11783::IParameterGroupBroadcastFunctor& pgBroadcastFunctor,
                                ISO11783::AddressClaimNameData& nameData,
                                NetworkPortReference originalNetwork,
                                ISO11783Protocol::Address originalAddress,
                                NetworkPortReference claimedNetwork ) :
        _OriginalNetwork( originalNetwork ),
        _OriginalAddress( originalAddress ),
        _ClaimedNetwork( claimedNetwork ),
        _addressClaim( nameData, ISO11783Protocol::Address::AddressGlobal )
    {
        // Configure and Start the AddressClaimSTM
        _addressClaim.Start( claimedNetwork, pgBroadcastFunctor );

        _expiryTimer.Start( _AddressProxyTimeout );
    }

    ISO11783Protocol::Address AddressProxy::ClaimedAddress() const
    {
        return _addressClaim.ClaimedAddress();
    }

    bool AddressProxy::IsExpired() const
    {
        return _expiryTimer.IsExpired();
    }

    void AddressProxy::ReClaim()
    {
        _addressClaim.ForceReClaim();
    }

    /// Handle a received AddressClaimed message on this instance's Network.
    ///
    void AddressProxy::HandleAddressClaim( const ISO11783Protocol::AddressClaimed& addressClaimedPG,
                                           ISO11783Protocol::Address source )
    {
        _addressClaim.Handle( addressClaimedPG, source );
    }

    void AddressProxy::RestartTimer()
    {
        _expiryTimer.Start( _AddressProxyTimeout );
    }

    /// Check the address claim expiry timer for this network port to see if it has timed out.
    /// If it has it fires a TimerExpired event in the Address Claim state-machine.
    /// Expiry time = 250 ms.
    ///
    void AddressProxy::CheckAddressClaimExpiry()
    {
        _addressClaim.CheckExpiry();
    }

    void AddressProxy::ReleaseClaimedAddress()
    {
        _addressClaim.ReleaseClaimedAddress();
    }

}
}
}
