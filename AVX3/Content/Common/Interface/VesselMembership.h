/// Defines Membership for a member of the Vessel Group.
///
/// Leaders:
///     VCUControl / CCUControl
/// Members:
///     PCUPropulsionLine
///     NTUMonitor
///     VCUGateKeeper
///     CIUConsole
///     FFCUConsole
///     MBUConsole
///     xJUConsole
///     SDUConsole
///     SDUDisplay
///     SDUAPI
///     ACUBusGuardian
///     ACUControl
///     VDRIUBusGuardian
///     VDRIUExternalInterface
///     XIUBusGuardian
///     XIUExternalInterface
///     XCIUBusGuardian
///     XCIUControlInterface
///     Ring or Cross-bus mounted ESIUControlInterface + ESIUBusGuardian
///

#pragma once

// Includes
#include "RemoteMembership.h"


// Types

namespace AVX3
{
class VesselMembership : public RemoteMembership
{
public:

    /// Construct Membership for a Vessel Group Member
    ///
    explicit VesselMembership( IsOverrideableFunctor* pisOverrideable ) :
        RemoteMembership( pisOverrideable )
    { }

protected:
    HamJet::Types::AVX3Types::Group Group() const override { return HamJet::Types::AVX3Types::Group::Vessel; }

private:
    /// @see RemoteMembership::HandleLeaderLost
    ///
    void HandleLeaderLost() override
    {
        // Do nothing here...
    }

};

}