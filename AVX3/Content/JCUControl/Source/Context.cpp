/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "JCUControl.h"

using namespace AVX3;


uint_fast8_t Context::PropulsionLineCount()
{
    if ( !JCUControl::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    // The JCUControl is bound to ONE propulsion line
    return 1;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    if ( !JCUControl::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
    }
    return JCUControl::Context().Local.Location;
}
