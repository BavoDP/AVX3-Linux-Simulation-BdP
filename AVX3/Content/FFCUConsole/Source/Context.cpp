/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "FFCUConsole.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;


// FFCU needs to know its Area for Illumination Control... And Area + Station for Lamp Tester...
// FFCU's are located in a Control Station and are bound to a Propulsion-Line
AreaIndex Context::AreaIndex()
{
    if ( !FFCUConsole::NodeRecordExists() )
    {
        return AreaIndex::None;
    }
    return FFCUConsole::Context().Local.AreaIndex;
}

ControlStationIndex Context::ControlStationIndex()
{
    if ( !FFCUConsole::NodeRecordExists() )
    {
        return ControlStationIndex::None;
    }
    return FFCUConsole::Context().Local.ControlStationIndex;
}

// FFCU's are located in a Control Station and are bound to a Propulsion-Line
HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    if ( !FFCUConsole::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
    }
    return FFCUConsole::Context().Local.Location;
}
