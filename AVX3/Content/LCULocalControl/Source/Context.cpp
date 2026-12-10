/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "LCULocalControl.h"

using namespace AVX3;

uint_fast8_t Context::PropulsionLineCount()
{
    if ( !LCULocalControl::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    // The LCU Local Control is bound to one propulsion line
    return 1;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    if ( !LCULocalControl::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
    }
    return LCULocalControl::Context().Local.Location;
}

HamJet::Types::HJTypes::JetRole Context::JetRole()
{
    if ( !LCULocalControl::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HamJet::Types::HJTypes::JetRole::Unknown;
    }
    return LCULocalControl::Configuration().Local.JetRole;
}
