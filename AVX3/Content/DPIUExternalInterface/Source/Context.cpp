/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "DPIUExternalInterface.h"

using namespace AVX3;


uint_fast8_t Context::PropulsionLineCount()
{
    if ( !DPIUExternalInterface::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    // The DPIUExternalInterface is bound to ONE propulsion line
    return 1;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    if ( !DPIUExternalInterface::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
    }
    return DPIUExternalInterface::Context().Local.Location;
}
