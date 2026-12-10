/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "VDRIUExternalInterface.h"

using namespace AVX3;


HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    // The VDRIU isn't bound to any particular propulsion-line
    return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
}
