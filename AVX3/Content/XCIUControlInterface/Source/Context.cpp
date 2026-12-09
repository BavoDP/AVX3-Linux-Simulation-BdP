/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "XCIUControlInterface.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace AVX3;

uint_fast8_t Context::PropulsionLineCount()
{
    if ( !XCIUControlInterface::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    // The XCIUControlInterface Node binds ALL Propulsion-Lines
    return XCIUControlInterface::Binding().PropulsionLineCount;
}

HamJet::Types::HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    // The XCIUControlInterface Node isn't bound to any Location
    _DEBUG_ASSERT_( false );
    return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
}
