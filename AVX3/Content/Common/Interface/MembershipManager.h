/// The static interface for the MembershipManager.
/// Creates a specific implementation on Initialisation, depending on the
/// Group the Node App is a member of.
///
/// Implements the processes described in
/// AVX3_R1_ACT_090, AVX3_R1_ACT_091, AVX3_R1_ACT_092, AVX3_R1_ACT_093 found in:
/// http://hamctl/trac/browser/Systems/trunk/AVX/03%20System%20Design/01%20System%20Requirements/02%20Systems%20Models%20(SYSML)/AVX3GroupRelationshipActivities_v3.vsd
///

#pragma once

// Includes
#include "Membership.h"
#include "ManualMembership.h"
#include "PrivateMembership.h"
#include "BackupMembership.h"
#include "VesselMembership.h"
#include "SupportMembership.h"
#include "PropulsionLineMembership.h"
#include "VesselOrPropulsionLineMembership.h"

#include "HJTypes/Types.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HJDataUtilities/Builder.h"

// Defines & Macros

// Types

namespace AVX3
{
    class MembershipManager
    {
    public:
        /// Initialise the Membership Manager.
        /// Creates the correct Membership implementation depending on the Group.
        /// Calling ANY function in this interface before Init will result in
        /// a TRACE_ASSERT! This includes the Handlers!
        ///
        static void Init( HamJet::Types::AVX3Types::Group group,
                          Membership::IsOverrideableFunctor* pisOverrideable );

        static bool IsOverridden();
        static bool IsStopped();
        static bool IsOverrideable();
        static HamJet::Types::HJTypes::Key32 SystemKey();

        /// Manually control the Overridden and Stopped states
        /// To use these, you'll need to SetIsFollowingLeader( false ), or our real leaders heartbeats will overwrite these states
        ///
        static void ForceOverridden( bool isOverridden );
        static void ForceStopped( bool isStopped );

        /// Get whether the given Unit contains our current (Latched) Leader Node.
        ///
        /// DO NOT USE THIS FOR NEW CODE! In future *ALWAYS* use the Node GUID based versions.
        /// That is the correct thing to do and we are in the process of switching over to that.
        ///
        static bool IsLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit );

        /// Get whether the given Node is our currently Latched Leader.
        ///
        static bool IsLeader( HamJet::Types::HJTypes::GUID32 nodeGUID );

        /// Sets whether the Membership Manager is following the nodes leader for the Stopped and Overridden states
        /// By default each node will follow its leader (isFollowingLeader=true), but this behaviour can be changed, for
        /// example, when the PCU is in Local, and it follows the LCU ... and the LCU follows nothing
        ///
        static void SetIsFollowingLeader( bool isFollowingLeader );

        /// Get whether the given Unit contains our last Latched Leader Node.
        /// If the Leader is present, this will be the same as IsLeader.
        /// This should be used in functions that handle Source expiry as well as updates,
        /// so that expiry is still handled if it happens after the Leader goes missing.
        ///
        /// DO NOT USE THIS FOR NEW CODE! In future *ALWAYS* use the Node GUID based versions.
        /// That is the correct thing to do and we are in the process of switching over to that.
        ///
        static bool IsLastSeenLeader( const HamJet::Models::SystemModels::AVX3::Unit& unit );

        /// Get whether the given Node was our last Latched Leader.
        /// If the Leader is present, this will be the same as IsLeader.
        /// This should be used in functions that handle Source expiry as well as updates,
        /// so that expiry is still handled if it happens after the Leader goes missing.
        ///
        static bool IsLastLatchedLeader( HamJet::Types::HJTypes::GUID32 nodeGUID );

        /// PENDING - Rename to "IsLeaderTrusted" to line up with trigger names?
        /// Would need to change OperatingConditionSTM too.
        ///
        /// @return True if the membership state has been established with the leader, False otherwise.
        ///
        static bool IsMembershipEstablished();

        /// In the case where the memberGroup is None, Manual Membership is required.
        /// Manual Membership is useless without some way to interact with it, so here it is.
        ///
        /// @returns the Manual Membership Implementation if correctly set up, nullptr otherwise.
        ///
        static ManualMembership* GetManualMembership();

        /// In the case where the memberGroup is Private, Private Membership is required.
        /// Private Membership is useless without some way to configure it, so here it is.
        ///
        /// @returns the Private Membership Implementation if correctly set up, nullptr otherwise.
        ///
        static PrivateMembership* GetPrivateMembership();

        /// In the case where the memberGroup is VesselOrPropulsionLine, VesselOrPropulsionLine Membership is required.
        /// VeeselOrPropulsionLine membership has non-essential configuration, so here it is
        ///
        /// @returns the VesselOrPropulsionLine Membership Implementation if correctly set up, nullptr otherwise.
        ///
        static VesselOrPropulsionLineMembership* GetVesselOrPropulsionLineMembership();

        /// Special feature for the Support Node: switch Membership activities (such as sending Heartbeats, System Credentials, and
        /// Leadership Status) ON.
        ///
        static void EnableManualMembershipActivities();

        /// Special feature for the Support Node: switch Membership activities (such as sending Heartbeats, System Credentials, and
        /// Leadership Status) OFF.
        ///
        static void DisableManualMembershipActivities();

        static bool MembershipActivitiesAreEnabled()
        {
            return (_group != HamJet::Types::AVX3Types::Group::None) || _manualMembershipActivitiesAreEnabled;
        }

        static HamJet::Comms::Network::NetworkPortReference MembershipTxNetwork()
        {
            return _txNetworkReference;
        }

        /// Compute the SystemKey from the give binding key
        ///
        static HamJet::Types::HJTypes::Key32 ComputeSystemKey( HamJet::Types::HJTypes::Key32 bindingKey );

        // Handlers:

        /// @attribute Handler(AllInternalNetworksEstablished, Function)
        ///
        static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );


        /// Call any expiry triggers if any timers have expired
        ///
        /// @attribute Handler(CommandTick, 10)
        ///
        static void CheckTimers();

        /// Send system credentials every second.
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void SendSystemCredentials();

        /// Update the SystemKey based on the new BindingKey and the SoftwareVersion
        ///
        /// @attribute Handler(BindingKeyUpdated, Function)
        ///
        static void UpdateSystemKey( HamJet::Types::HJTypes::Key32 newBindingKey );

        /// Handle Heartbeat parameter group messages from our Leader.
        /// Used to follow the Stop and Override state of our Leader.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat)
        ///
        static void HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                            HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Handle LeadershipStatus parameter group messages from our Leader.
        /// Used to track our Leader and make sure we switch Leaders fast when required.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus)
        ///
        static void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                                   HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                   HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Handle SystemCredentials parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemCredentials)
        ///
        static void HandleSystemCredentialsMessage( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Handle LocalUnitIdentity parameter group messages.
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNLocalUnitIdentity)
        ///
        static void HandleLocalUnitIdentityMessage( const HamJet::Protocols::AVX3Protocol::LocalUnitIdentity& message,
                                                    HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                    HamJet::Comms::Network::NetworkPortReference sourceNetwork );

    private:
        /// Private constructor as this is a static class
        MembershipManager();

        /// The Node Application Group dependent implementation.
        /// Only one can be in use at a time.
        using MembershipImplementation = HamJet::Data::Utilities::Builder<IMembership,
            ManualMembership, PrivateMembership, BackupMembership, VesselMembership,
            PropulsionLineMembership, SupportMembership, VesselOrPropulsionLineMembership>;

        static MembershipImplementation _membership;
        static HamJet::Types::AVX3Types::Group _group;
        static bool _manualMembershipActivitiesAreEnabled;
        static HamJet::Comms::Network::NetworkPortReference _txNetworkReference;

    };

}
