/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "SDUDisplay.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;


uint_fast8_t Context::PropulsionLineCount()
{
    if ( !SDUDisplay::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    return SDUDisplay::Binding().PropulsionLineCount;
}

PropulsionLineLocation Context::PropulsionLineLocation()
{
    // The SDUDisplay node isn't bound to a PropulsionLineLocation
    return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
}

AreaIndex Context::AreaIndex()
{
    if ( !SDUDisplay::NodeRecordExists() )
    {
        return AreaIndex::None;
    }
    return SDUDisplay::Context().Local.AreaIndex;
}

bool Context::IsBoundToOperatingPosition()
{
    return ( SDUDisplay::NodeRecordExists() &&
             SDUDisplay::Context().LocalOperatingPositionIsFitted );
}

ControlStationIndex Context::ControlStationIndex()
{
    if ( !IsBoundToOperatingPosition() )
    {
        return ControlStationIndex::None;
    }
    return SDUDisplay::Context().LocalOperatingPosition.ControlStationIndex;
}

OperatingPositionIndex Context::OperatingPositionIndex()
{
    if ( !IsBoundToOperatingPosition() )
    {
        return OperatingPositionIndex::None;
    }
    return SDUDisplay::Context().LocalOperatingPosition.OperatingPositionIndex;
}

bool Context::Matches( ControlSetContext context )
{
    return IsBoundToOperatingPosition() &&
           context.IsValid() &&
           context.OperatingPositionMatches( Context::AreaIndex(),
                                             Context::ControlStationIndex(),
                                             Context::OperatingPositionIndex() );
}
