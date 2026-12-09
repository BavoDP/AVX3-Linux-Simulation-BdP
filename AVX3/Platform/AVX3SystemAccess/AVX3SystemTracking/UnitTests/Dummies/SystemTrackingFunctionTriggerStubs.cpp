#include "AVX3SystemTracking/NodeTracker.h"

void HamJet::SystemAccess::AVX3::NodeTracker::NodeFaultsChanged( const HamJet::Models::SystemModels::AVX3::Node& node, HamJet::Protocols::ISO11783Protocol::Address sourceAddress, HamJet::Comms::Network::NetworkPortReference sourceNetwork )
{
    (void)node;
    (void)sourceAddress;
    (void)sourceNetwork;
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeAddressChanged( const HamJet::Models::SystemModels::AVX3::Node& node, HamJet::Protocols::ISO11783Protocol::Address newAddress, HamJet::Comms::Network::NetworkPortReference sourceNetwork )
{
    (void)node;
    (void)newAddress;
    (void)sourceNetwork;
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeTrackerCleared()
{
}