/// Manages the Leadership of a Node following the Leader-Member model.
/// This class provides the always-required static interface for the LeadershipManager.
/// On init', it creates a specific Leadership implementation, which then provides all of the Leadership functionality - complete
/// with Ticks, message handling, etc.
///
/// This model allows non-Leader Node Apps to doxygen-EXCLUDE the Leadership implementation - and therefore all the generated
/// Functions too - as well as saving some RAM.
/// NOTE that for non-Leaders that do not init' the LeadershipManager, the Triggers are simply NEVER called.
///
/// Current Leaders:        : -- Group Led--        : -- Member Of --       : -- Redundancy --
///     - VCUControl        : Vessel Group          : Support Group         : Dual-Redundant EXternal
///     - PCUPropulsionLine : PropulsionLine Group  : Vessel Group          : Dual-Redundant INternal (HAS MUX!)
///     - PCUBackupControl  : Backup Group          : PropulsionLine Group  : NonRedundant
///     - CCUControl        : Vessel Group          : Support Group         : Multiply Redundant (HAS MUX!)
///                         : PropulsionLine (LOCAL)
///     - SDUSupport        : Support Group         : None                  : NonRedundant
///     - STU Support Node  : Support Group         : None                  : NonRedundant
///         NOTE:- STU Support doesn't use this code and instead uses a simpler C# implementation
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Types/Types.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"


// Types

namespace AVX3
{
    // Forward-declare this class for the public interface - the public don't need to know about it...
    class Leadership;

    class LeadershipManager
    {
    public:
        /// Initialise the Leadership Manager
        ///
        static void Init( HamJet::Types::AVX3Types::Group groupToLead,
                          HamJet::Types::AVX3Types::Group localGroup = HamJet::Types::AVX3Types::Group::None );

        /// Return true if this Node is actually a Leader Node - otherwise false
        ///
        static bool IsALeader() { return ( _pimplementation != nullptr ); }

        /// Returns true if we are Leader of the main Group, OR if there is a Local Group and we are leading that.
        ///
        static bool IsLeadingMainOrLocalGroup();

        /// Check whether we are currently leading the specified Group.
        /// Returns true if we are Leader of the specified Group (either main or Local).
        /// Passing in Group::None will always return false - use IsLeadingMainOrLocalGroup()
        /// if you want to check that we're leading ANY group.
        ///
        static bool IsLeading( HamJet::Types::AVX3Types::Group group );

        /// Returns whether the Leader has established a stable leadership state, with trusting members.
        ///
        static bool IsLeadershipEstablished();

        /// Returns what state the Leadership state machine is in
        ///
        static HamJet::Types::AVX3Types::LeadershipState State();


        /// Check the state of the Peer. Will return true if the peer is present and Operational (OR a Peer is not expected), false otherwise
        ///
        static bool PeerIsOK();

        /// Check the state of the Local Peer. Will return true if the peer is present and Operational (OR a Peer is not expected), false otherwise
        ///
        static bool LocalPeerIsOK();

        /// Get a Pointer to the latched Peer (if there is one). Will return 'nullptr' if no Peer is latched.
        ///
        static const HamJet::Models::SystemModels::AVX3::Node* PeerNode();

    private:
        /// Private constructor as this is a static class
        LeadershipManager() = delete;

        // Private Triggers
        // PENDING:(WLF:) These MUST exist here as they have Handlers in Common code, but they need to be callable by the Leadership implementation.
        // Is 'friend' an OK way to achieve that?
        // If we don't like to use 'friend', then passing them into the Leadership constructor as functors is a possibility...
        friend class Leadership;

        /// Indicates, to any handlers, that Leadership has been established.
        /// This is triggered whenever the Leader gains the trust of Members after having no trust and is in a
        /// stable Leadership state, or when it enters a stable Leadership state while having trusting members.
        /// NEVER called for non-Leader Node Apps.
        ///
        /// @attribute Trigger(LeadershipEstablished, Function)
        ///
        static void LeadershipEstablished();

        /// Indicates, to any handlers, that all members have lost trust with this Leader.
        /// NEVER called for non-Leader Node Apps.
        ///
        /// @attribute Trigger(AllMembersLostTrust, Function)
        ///
        static void AllMembersLostTrust();

        /// Indicates, to any handlers, that the Leadership state has changed.
        /// NEVER called for non-Leader Node Apps.
        ///
        /// @attribute Trigger(LeadershipStateChanged, Function)
        ///
        static void LeadershipStateChanged();

        static Leadership* _pimplementation;

    };
}
