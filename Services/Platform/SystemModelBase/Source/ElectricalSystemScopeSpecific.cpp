
#include "SystemModelBase/ElectricalSystemScopeSpecific.h"

using HamJet::Models::System::BaseElectricalSystemScopeSpecific;
using HamJet::Types::HJTypes::ElectricalSystemScope;

std::optional<uint32_t> BaseElectricalSystemScopeSpecific::PortStarboardIndex( ElectricalSystemScope scope,
                                                                               uint8_t electricalSystemCount )
{
    // This function behaves largely the same as the equivalent in PropulsionLineMap. The exception to that is that we
    // also support Vessel, Port, and Starboard scopes. If we have only one scope, it must be ::Vessel. Port and Starboard
    // are only used for systems with two scopes.
    if ( electricalSystemCount == 0 )
    {
        return {};
    }

    // PENDING: Currently we only support the following configurations:
    //  Vessel
    //  Port, Starboard
    //  PO, PI, SI, SO
    switch ( scope )
    {
    case ElectricalSystemScope::Vessel:
        if ( electricalSystemCount == 1 )
        {
            return 0;
        }
        break;

    case ElectricalSystemScope::Port:
        if ( electricalSystemCount == 2 )
        {
            return 0;
        }
        break;

    case ElectricalSystemScope::Starboard:
        if ( electricalSystemCount == 2 )
        {
            return 1;
        }
        break;

    case ElectricalSystemScope::PortOuter:
        if ( electricalSystemCount == 4 )
        {
            return 0;
        }
        break;

    case ElectricalSystemScope::PortInner:
        if ( electricalSystemCount == 4 )
        {
            return 1;
        }
        break;

    case ElectricalSystemScope::StarboardInner:
        if ( electricalSystemCount == 4 )
        {
            return electricalSystemCount - 2;
        }
        break;

    case ElectricalSystemScope::StarboardOuter:
        if ( electricalSystemCount == 4 )
        {
            return electricalSystemCount - 1;
        }
        break;

    default:
        break;
    }

    return {};
}
