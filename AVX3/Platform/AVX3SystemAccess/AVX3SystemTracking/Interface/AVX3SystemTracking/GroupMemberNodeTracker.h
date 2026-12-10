/// A static class providing useful functions regarding group member nodes
///

#pragma once

// Includes
#include "NodeTracker.h"
#include "HJDataLinkComms/NodeMonitor.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "HamRTime/Collections/Vector.h"


namespace HamJet::SystemAccess::AVX3
{
    class GroupMemberNodeTracker : public NodeTracker
    {
    public:
        /// Initialise GroupMemberNodeTracker
        ///
        /// @param  appType  Type of application the GroupMemberNodeTracker is being used in.
        ///         This is used to determine what nodes are members of the relevant group.
        ///
        static void Init( HamJet::Types::AVX3Types::AppType appType );

        /// Set the Design Reference of an expected member unit in the local propulsion line bus.
        /// Only used on PCUPropulsionLineNodes so it can filter out nodes from other Propulsion-Line Buses when counting Trust.
        ///
        static void AddExpectedLocalPropulsionLineBusUnit( HamJet::Types::AVX3Types::DesignReference unit );
        static void ClearExpectedLocalPropulsionLineBusUnits();
        static bool IsExpectedLocalPropulsionLineBusUnit( HamJet::Types::AVX3Types::DesignReference unit );

        /// Returns true if all group members are override-able and false otherwise
        ///
        static bool AllMembersOverrideable();

        /// Returns the number of group members that are trusting.
        /// Must be called in the CommandTask context (see NodeTracker::Nodes())
        ///
        static uint32_t TrustingMemberCount( HamJet::Types::HJTypes::GUID28 localUnitGUID );

    private:
        /// Private constructor as this is a static class
        GroupMemberNodeTracker() = delete;

        static uint32_t CountTrustingMembers( const HamJet::Models::SystemModels::AVX3::Node& node );

        static HamJet::Types::AVX3Types::Group DetermineMembership( HamJet::Types::AVX3Types::AppType appType );

        static HamJet::Types::AVX3Types::Group _memberGroupType;

        // PENDING: This is only used in the PCUPropulsionLine. Memory usage can be reduced by passing in this from Init().
        static HamJet::RTE::Collections::FixedSizeVector<HamJet::Types::AVX3Types::DesignReference,
                                                         HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumUnitsPerPropulsionLineBus> _expectedLocalPropulsionLineBusUnits;

    };

}
// namespace HamJet::SystemAccess::AVX3
