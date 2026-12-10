/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "VCUControl.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;


uint_fast8_t Context::PropulsionLineCount()
{
    if ( !VCUControl::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    // The VCU Control is bound to all propulsion-lines
    return VCUControl::Binding().PropulsionLineCount;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    // The VCUControl node isn't bound to a Location
    return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
}
