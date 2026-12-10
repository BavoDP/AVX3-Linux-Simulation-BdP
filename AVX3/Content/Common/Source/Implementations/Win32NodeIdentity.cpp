/// An extra Win32 implementation of the NodeIdentity::Init function.
/// Exists so it can translate command line configuration of the Identity
/// down to the HJIdentity service. The actual targets (STM32/Linux) will build
/// the "Default" version of this file.
///

#include "NodeIdentity.h"
#include "HJIdentity/NodeIdentity.h"
#include "AVX3Types/Convert.h"

#include "HJConsoleApp/Configuration.h"

#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Characteristics;

using namespace HamJet::RTE::Diagnostics;

void NodeIdentity::Init( HJTypes::GUID28 defaultGUID )
{
    //Trace::WriteLine("%s", "Common - Win32NodeIdentity - Init");
    // Try to determine UnitType and AppType...
    //Trace::WriteLine("%s: %s", "Common - Win32NodeIdentity - Init - appHeader", Identity::appHeader);
    const char* defaultUnitType = AVX3Types::ToString( AVX3Types::Convert::ToUnitType( ( AVX3Types::AppType )Identity::appHeader.AppType ) );
    //Trace::WriteLine("%s: %s", "Common - Win32NodeIdentity - Init - UnitType", defaultUnitType);
    const char* pcommandLineValue = Configuration::Get( "HW", "unittype", 0, defaultUnitType );
    AVX3Types::UnitType unitType = AVX3Types::StringTo( (char*)pcommandLineValue, AVX3Types::UnitType::Unknown );

    const char* pdefaultApptype = AVX3Types::ToString( ( AVX3Types::AppType )Identity::appHeader.AppType );
    pcommandLineValue = Configuration::Get( "ID", "productionapptype", 0, pdefaultApptype );
    AVX3Types::AppType productionAppType = AVX3Types::StringTo( (char*)pcommandLineValue, AVX3Types::AppType::Unknown );

    Identity::NodeIdentity::Init( defaultGUID,
                                  static_cast<HJTypes::UnitType>( unitType ),
                                  static_cast<HJTypes::AppType>( productionAppType ) );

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