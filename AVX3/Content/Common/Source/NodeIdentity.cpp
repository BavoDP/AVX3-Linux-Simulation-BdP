/// Node Identity.
/// EVERY Node in the AVX3 system has one of these.
/// AVX3::NodeIdentity is a specialised wrapper around the parts of the generic
/// HamJet::Characteristics::Identity::NodeIdentity that benefit from re-interpretation
/// into AVX3 Types.
///

#include "NodeIdentity.h"
#include "HJIdentity/NodeIdentity.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Characteristics;

AVX3Types::NodeType NodeIdentity::_nodeType = AVX3Types::NodeType::Unknown;

/// See Implementations/Win32NodeIdentity.cpp and Implementations/DefaultNodeIdentity.cpp for the implementation of Init.

AVX3Types::AppType NodeIdentity::AppType()
{
    return static_cast<AVX3Types::AppType>( Identity::NodeIdentity::AppType() );
}

AVX3Types::UnitType NodeIdentity::UnitType()
{
    return static_cast<AVX3Types::UnitType>( Identity::NodeIdentity::UnitType() );
}

AVX3Types::AppType NodeIdentity::ProductionAppType()
{
    return static_cast<AVX3Types::AppType>( Identity::NodeIdentity::ProductionAppType() );
}

HamJet::Types::AVX3Types::EnvironmentDescriptor NodeIdentity::LoadedAppEnvironment()
{
    return static_cast<AVX3Types::EnvironmentDescriptor>( Identity::NodeIdentity::LoadedAppEnvironment() );
}
