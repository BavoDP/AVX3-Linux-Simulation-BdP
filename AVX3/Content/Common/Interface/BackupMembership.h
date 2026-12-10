/// Defines Membership for a member of the Backup Group.
///
/// Leaders:
///     PCUBackupControl
/// Members:
///     BIUConsole
///

#pragma once

// Includes
#include "SystemMembership.h"
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Timing/ExpiryTimer.h"


// Types

namespace AVX3
{
class BackupMembership : public SystemMembership
{
public:

    /// Construct Membership for a Backup Group Member
    ///
    explicit BackupMembership( IsOverrideableFunctor* pisOverrideable );

    /// @see Membership::HandleHeartbeatMessage
    ///
    void HandleHeartbeatMessage( const HamJet::Protocols::AVX3Protocol::Heartbeat& message,
                                 HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                 HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

    /// @see Membership::HandleLeadershipStatusMessage
    ///
    /// Note this does nothing in the Backup case as there's only ever one Leader of the Backup System.
    ///
    void HandleLeadershipStatusMessage( const HamJet::Protocols::AVX3Protocol::LeadershipStatus& message,
                                        HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

    /// @see Membership::HandleSystemCredentialsMessage
    ///
    void HandleSystemCredentialsMessage( const HamJet::Protocols::AVX3Protocol::SystemCredentials& message,
                                         HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork ) override;

    /// @see Membership::CheckTimers
    ///
    void CheckTimers() override;

protected:
    HamJet::Types::AVX3Types::Group Group() const override { return HamJet::Types::AVX3Types::Group::Backup; }

    void UpdateLeaderStatus( HamJet::Types::HJTypes::GUID32 senderNodeGUID,
                             HamJet::Types::AVX3Types::LeadershipState senderLeadershipState ) override;

private:
    // For Membership that responds to LeadershipStatus messages, this should be 150ms
    // For Membership that only responds to Heartbeats, this should be 3000ms
    static constexpr uint32_t _LeaderExpiryTimeout = 3000;
    HamJet::RTE::Timing::ExpiryTimer _leaderTimer;

};

}
