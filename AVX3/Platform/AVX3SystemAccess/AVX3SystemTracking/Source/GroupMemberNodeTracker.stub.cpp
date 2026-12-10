/// GroupMemberNodeTracker stub
///
/// @file   GroupMemberNodeTracker.stub.cpp
/// @date   22/11/2016
///

// Includes
#include "AVX3Types/Types.h"
#include "AVX3SystemTracking/GroupMemberNodeTracker.h"

using namespace HamJet::Types;
using namespace HamJet::Services::Models;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
namespace HamJet {
namespace Services {
namespace SystemAccess {
namespace AVX3
{
    void GroupMemberNodeTracker::Init( HamJet::Types::AVX3Types::AppType appType )
    {
        (void)appType;
    }

    bool GroupMemberNodeTracker::AllMembersOverrideable()
    {
        return false;
    }

    uint32_t GroupMemberNodeTracker::TrustingMemberCount( uint32_t localSystemKey, HamJet::Types::HJTypes::GUID28 localUnitGUID )
    {
        (void)localSystemKey;
        (void)localUnitGUID;

        return 0;
    }

} // namespace AVX3
} // namespace SystemAccess
} // namespace Services
} // namespace HamJet
