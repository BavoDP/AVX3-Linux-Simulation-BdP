/// A separate implementation of the NodeIdentity::Init function.
/// Exists so Win32 can implement special command-line behaviour by building its own Win32 version.
///

#include "NodeIdentity.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Characteristics;

void NodeIdentity::Init( HJTypes::GUID28 defaultGUID )
{
    // Non-Win32 NodeIdentity doesn't use the default Unit and App Type parameters.
    Identity::NodeIdentity::Init( defaultGUID );

    if ( Identity::NodeIdentity::EnvironmentIdentityTableIsValid() )
    {
        // If the App Header is invalid, then 'AppType()' will return "AppType::Unknown"
        _nodeType = AVX3Types::Convert::ToNodeType( UnitType(), AppType() );
    }
    else
    {
        _nodeType = AVX3Types::NodeType::Unknown;
    }
}