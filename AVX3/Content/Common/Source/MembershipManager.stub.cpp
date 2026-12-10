/// MembershipManager stub
///
/// @file   MembershipManager.stub.cpp
/// @date   31/10/2016
///

// Includes

#include "MembershipManager.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Services::Comms;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Timing;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
namespace AVX3
{
    bool MembershipManager::_isOverridden = false;
    bool MembershipManager::_isStopped = false;
    ExpiryTimer MembershipManager::_leaderOverriddenTimer;
    ExpiryTimer MembershipManager::_leaderStoppedTimer;
    HamJet::RTE::Patterns::IFunctor0<bool>* MembershipManager::_pisOverrideableFunction = nullptr;
    HamJet::Protocols::ISO11783Protocol::Address MembershipManager::_leaderCANAddress0 = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;
    HamJet::Protocols::ISO11783Protocol::Address MembershipManager::_leaderCANAddress1 = HamJet::Protocols::ISO11783Protocol::Address::AddressNull;
    HamJet::Services::Comms::Network::NetworkPortReference MembershipManager::_network0Reference;
    HamJet::Services::Comms::Network::NetworkPortReference MembershipManager::_network1Reference;
    HamJet::Types::HJTypes::GUID28 MembershipManager::_leaderGUID = HamJet::Types::HJTypes::GUID28::None;
    bool MembershipManager::_leaderTrusted = false;
    uint32_t MembershipManager::_systemKey = 0;


} // namespace AVX3
