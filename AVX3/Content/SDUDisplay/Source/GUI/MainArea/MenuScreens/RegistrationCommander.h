/// Class to manage Commanding Registration codes to Remote Controllers for Registration updates
///

#pragma once

// Includes
#include "PasscodeScreen.h"
#include "NMEA2000Comms/Commander.h"
#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Physical/Nodes/Node.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Defines

// Types

namespace AVX3
{

class RegistrationCommander
{
public:
    RegistrationCommander();

    /// Sets the remote controller pointer to a new remote controller pointer
    ///
    void SetRemoteController( HamJet::Models::SystemModels::AVX3::RemoteController* premoteController );

    /// Decides if the Commander have Succeeded
    ///
    bool Succeeded() { return ( _remoteControllerCommander.State() == HamJet::Comms::NMEA2000::GroupFunction::StateType::Succeeded ); }

    /// Decides if the Commander has failed network delivery
    ///
    bool FailedDelivery() { return ( ( _remoteControllerCommander.State() == HamJet::Comms::NMEA2000::GroupFunction::StateType::Error ) ||
                                     ( _remoteControllerCommander.State() == HamJet::Comms::NMEA2000::GroupFunction::StateType::TimedOut ) ); }

    /// Is the Commander Idle?
    ///
    bool IsIdle() { return ( _remoteControllerCommander.State() == HamJet::Comms::NMEA2000::GroupFunction::StateType::Idle ); }

    /// Is the Commander Running?
    ///
    bool IsRunning() { return ( _remoteControllerCommander.State() == HamJet::Comms::NMEA2000::GroupFunction::StateType::Running ); }

    /// Commands a Registration Code to the remote controller
    ///
    void CommandRegistration( HamJet::Protocols::AVX3Protocol::RegistrationParameterPairs& registrationFields );

    /// Cancels the running Commander
    ///
    void CancelCommanding() { _remoteControllerCommander.Cancel(); }

    /// Discerns if all of the expected Remote Controller Nodes are Visible on the network
    ///
    bool AllRemoteControllerNodesAreVisible();

    /// Discerns if a RemoteController is currently assigned to this Commander
    ///
    bool HasRemoteController() { return ( _premoteController != nullptr ); }

private:
    /// Must account for the Remote Controller to have, at maximum, the number of Control Nodes in a Combined Control Unit
    ///
    using NodeNetworkInfoVector = HamJet::RTE::Collections::FixedSizeVector<HamJet::Models::SystemModels::AVX3::NodeNetworkInfo,
                                                                            HamJet::Models::SystemModels::AVX3::SystemConstraints::CCURemoteControlNodesPerUnit>;

    /// Gets the expected Nodes' network info
    /// Will return an empty Vector for any expected remote controller with no present node network info
    ///
    NodeNetworkInfoVector GetFirstPresentControlNodesNetworkInfo();

    HamJet::Models::SystemModels::AVX3::RemoteController* _premoteController;
    HamJet::Comms::NMEA2000::Commander _remoteControllerCommander;

    uint32_t _expectedRemoteControllerNodeCount;
};
}
