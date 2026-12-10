/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "SDUConsole.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


PropulsionLineLocation Context::PropulsionLineLocation()
{
    // SDUConsole is not bound to a Location
    return PropulsionLineLocation::Unknown;
}

AreaIndex Context::AreaIndex()
{
    if ( !SDUConsole::NodeRecordExists() )
    {
        return AreaIndex::None;
    }
    return SDUConsole::Context().Local.AreaIndex;
}

bool Context::IsBoundToOperatingPosition()
{
    return ( SDUConsole::NodeRecordExists() &&
             SDUConsole::Context().LocalOperatingPositionIsFitted );
}

ControlStationIndex Context::ControlStationIndex()
{
    if ( !IsBoundToOperatingPosition() )
    {
        return ControlStationIndex::None;
    }
    return SDUConsole::Context().LocalOperatingPosition.ControlStationIndex;
}

OperatingPositionIndex Context::OperatingPositionIndex()
{
    if ( !IsBoundToOperatingPosition() )
    {
        return OperatingPositionIndex::None;
    }
    return SDUConsole::Context().LocalOperatingPosition.OperatingPositionIndex;
}

bool Context::Matches( ControlSetContext context )
{
    return IsBoundToOperatingPosition() &&
           context.IsValid() &&
           context.OperatingPositionMatches( Context::AreaIndex(),
                                             Context::ControlStationIndex(),
                                             Context::OperatingPositionIndex() );
}
