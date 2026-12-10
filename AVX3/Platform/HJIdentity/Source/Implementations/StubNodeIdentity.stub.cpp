/// Stub implementation for Identity.
///
/// @file   StubNodeIdentity.cpp
/// @date   04/09/15
///

// Includes
#include "HJIdentity/NodeIdentity.h"

using namespace HamJet::Services::Characteristics::Identity;


// Defines

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External Functions

// Local Functions

void NodeIdentity::TargetInit()
{
}

HamJet::Types::HJTypes::NodeNumber NodeIdentity::ReadNodeNumber()
{
    return HamJet::Types::HJTypes::NodeNumber(0);
}

HamJet::Types::HJTypes::NodeNumber NodeIdentity::NodeNumber()
{
    return ReadNodeNumber();
}

bool NodeIdentity::IsLengthValid( const EnvironmentIdentityTable* ptable )
{
    (void)ptable;
    return false;
}

bool NodeIdentity::IsCRCValid(const EnvironmentIdentityTable* ptable)
{
    (void)ptable;
    return false;
}

bool NodeIdentity::IsLengthValid(const CodeBlockHeader* pheader)
{
    (void)pheader;
    return false;
}

bool NodeIdentity::IsCRCValid(const CodeBlockHeader* pheader)
{
    (void)pheader;
    return false;
}

bool NodeIdentity::IsLengthValid(const PackageRecord* precord)
{
    (void)precord;
    return false;
}

bool NodeIdentity::IsCRCValid(const PackageRecord* precord)
{
    (void)precord;
    return false;
}
