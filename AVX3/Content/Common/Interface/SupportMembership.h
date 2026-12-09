/// Defines Membership for a member of the Support Group.
///
/// Leaders:
///     Support (as in AVX Field Support),
///     SDUSupport
/// Members:
///     VCUControl
///

#pragma once

// Includes
#include "RemoteMembership.h"


// Types

namespace AVX3
{
    class SupportMembership : public RemoteMembership
    {
    public:

        /// Construct Membership for a Support Group Member
        ///
        explicit SupportMembership( IsOverrideableFunctor* pisOverrideable ) :
            RemoteMembership( pisOverrideable )
        { }

    protected:
        HamJet::Types::AVX3Types::Group Group() const override { return HamJet::Types::AVX3Types::Group::Support; }

    private:
        /// @see RemoteMembership::HandleLeaderLost
        ///
        void HandleLeaderLost() override
        {
            // The Support Node may come and go, so Members of the Support Group need to operate without a leader.
            // Since we now don't have a leader, we have just established membership, if we didn't trust our leader previously.
            UpdateLeaderTrustWithoutSystemKey( true );
        }

    };

}
