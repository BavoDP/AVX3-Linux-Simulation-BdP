/// Helper functions for the Vessel Controller to determine the input target based on Propulsion-Line location.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"


// Functions
namespace AVX3 {
namespace RemoteDemandTarget
{
    static HamJet::Types::HJTypes::InputTarget GetInputTarget( const HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine )
    {
        using namespace HamJet::Types::HJTypes;

        PropulsionLineLocation location = propulsionLine.BoundLocation();

        // Determine the InputTarget we should assign to this Propulsion-Line location
        InputTarget target = InputTarget::None;
        switch ( location )
        {
        case PropulsionLineLocation::PortInner:
        case PropulsionLineLocation::PortOuter:
        case PropulsionLineLocation::CentrePort:
            target = InputTarget::Port;
            break;
        case PropulsionLineLocation::StarboardInner:
        case PropulsionLineLocation::StarboardOuter:
        case PropulsionLineLocation::CentreStarboard:
            target = InputTarget::Starboard;
            break;
        case PropulsionLineLocation::Centre:
            target = InputTarget::Centre;
            break;
        case PropulsionLineLocation::Unknown:
        default:
            // Unknown location. Do nothing.
            break;
        }

        return target;
    }
}

}
// namespace AVX3
