/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "CIUConsole.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;


AreaIndex Context::AreaIndex()
{
    if ( !CIUConsole::NodeRecordExists() )
    {
        return AreaIndex::None;
    }
    return CIUConsole::Context().Local.AreaIndex;
}

ControlStationIndex Context::ControlStationIndex()
{
    if ( !CIUConsole::NodeRecordExists() )
    {
        return ControlStationIndex::None;
    }
    return CIUConsole::Context().Local.ControlStationIndex;
}
