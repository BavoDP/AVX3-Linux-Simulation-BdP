/// A simple class for basic Indication enable/disable control for those Remote system Nodes that don't have a RemoteIlluminationManager.
/// A Remote system Node should have this OR RemoteIlluminationManager - not both.
///
/// Required as the Remote and Propulsion-Line and Backup systems all do things a little differently...
/// Managed directly through message reception as not all Nodes have a System Model.
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkPort.h"


// Types

namespace AVX3
{
class RemoteIndicationManager
{
public:

    /// Handle every attempt to Load a Node Record (successful or otherwise).
    /// Used to enable Indication at start-up if we don't have a valid Node Record (un-configured).
    ///
    /// @attribute Handler(NewNodeRecordLoaded, Function)
    ///
    static void HandleNodeRecordLoaded();

    /// Handle an incoming AreaIllumination message.
    /// Updates the Indication enabled / disabled state whenever our Trusted Leader tells us to.
    ///
    /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNAreaIllumination)
    ///
    static void Handle( const HamJet::Protocols::AVX3Protocol::AreaIllumination& message,
                        HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

};

}
// namespace AVX3
