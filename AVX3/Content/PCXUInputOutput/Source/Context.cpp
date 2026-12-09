/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "PCXUInputOutput.h"

using namespace AVX3;


uint_fast8_t Context::PropulsionLineCount()
{
    if ( !PCXUInputOutput::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    // The PCXUInputOutput is bound to ONE propulsion line
    return 1;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    if ( !PCXUInputOutput::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
    }
    return PCXUInputOutput::Context().Local.Location;
}
