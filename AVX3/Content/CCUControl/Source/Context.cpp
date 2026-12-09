/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "CCUControl.h"
#include "Generated/HWMap.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types;


uint_fast8_t Context::PropulsionLineCount()
{
    if ( !CCUControl::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return 0;
    }
    // The CCUControl implements ONE Propulsion-Line, BUT is bound to ALL Propulsion-Lines (for Vessel Control)
    return CCUControl::Binding().PropulsionLineCount;
}

HJTypes::PropulsionLineLocation Context::PropulsionLineLocation()
{
    if ( !CCUControl::NodeRecordExists() )
    {
        // Unbound - return the value from the Switch
        return CCUControl::LocationFromPositionSwitch();
    }
    // else - Bound - return the value from the Node Record
    return CCUControl::Context().Local.Location;
}

HJTypes::JetRole Context::JetRole()
{
    if ( !CCUControl::NodeRecordExists() )
    {
        // Node record doesn't exist yet
        return HJTypes::JetRole::Unknown;
    }
    // CCU doesn't have a separate copy of this in Local Configuration - we can get it from Binding data...
    for ( uint_fast8_t i = 0; i < CCUControl::Binding().PropulsionLineCount; i++ )
    {
        if ( PropulsionLineLocation() == CCUControl::Binding().PropulsionLine[i].PropulsionController.Location )
        {
            // So this is us (and Us Is This)
            return CCUControl::Binding().PropulsionLine[i].PropulsionController.JetRole;
        }
    }
    return HJTypes::JetRole::Unknown;
}
