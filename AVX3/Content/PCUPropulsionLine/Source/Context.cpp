/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "PCUPropulsionLine.h"

using namespace AVX3;


uint_fast8_t Context::PropulsionLineCount()
{
    if ( !PCUPropulsionLine::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    // The PCU Propulsion-Line is bound to one propulsion line
    return 1;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    if ( !PCUPropulsionLine::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
    }
    return PCUPropulsionLine::Context().Local.Location;
}

HamJet::Types::HJTypes::JetRole Context::JetRole()
{
    if ( !PCUPropulsionLine::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HamJet::Types::HJTypes::JetRole::Unknown;
    }
    return PCUPropulsionLine::Configuration().Local.JetRole;
}
