/// A static wrapper for an Election Monitor for the SDUDisplay only, to hook up code-gen triggers
/// and provide easy access to the Rightful Leader Node.
/// The SDUSupport uses its Manual Membership to host the Election Monitor,
/// but the SDUDisplay doesn't have that privilege.
/// Used to keep track of the Rightful Leader of the Vessel Group, as opposed to the Latched Leader.
/// This should be used to request and command the Rightful Leader of the Remote System,
/// so that those procedures work even in the case that this SDU or a VCU/CCU have been replaced.
///

#pragma once

#include "ElectionMonitor.h"
#include "AVX3SystemTracking/NodeTracker.h"

namespace AVX3
{

    class RemoteElectionMonitor
    {
    public:
        /// Get the Leader Node.
        /// Returns nullptr if there is no Leader.
        ///
        static const HamJet::Models::SystemModels::AVX3::Node* RightfulLeaderNode();

        /// Get the Leader Node which is trusted by at least one node in the system.
        /// Returns nullptr if there is no Trusted Leader.
        ///
        static const HamJet::Models::SystemModels::AVX3::Node* TrustworthyRightfulLeaderNode();

        /// Call any expiry triggers if any timers have expired
        ///
        /// @attribute Handler(CommandTick, 10)
        ///
        static void CheckTimers();

        /// Handle LeadershipStatus parameter group messages from our Leader.
        /// Used to track our Leader and make sure we switch Leaders fast when required.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus)
        ///
        static void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    private:
        static ElectionMonitor _electionMonitor;

    };
}