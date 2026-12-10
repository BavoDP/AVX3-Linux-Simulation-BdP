/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "HRIURemoteInterface.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;

// NOTE: Not actually used at the moment for HRIURemoteInterface - but it could be and *should* be sometime in the future.
// This got added for another reason - which then went away - but it was decided to leave this here as it *will* be used sometime...
// These are static functions anyway so if they're not actually used they'll get removed by the Linker.

AreaIndex Context::AreaIndex()
{
    if ( !HRIURemoteInterface::NodeRecordExists() )
    {
        return AreaIndex::None;
    }
    return HRIURemoteInterface::Context().Local.AreaIndex;
}

ControlStationIndex Context::ControlStationIndex()
{
    if ( !HRIURemoteInterface::NodeRecordExists() )
    {
        return ControlStationIndex::None;
    }
    return HRIURemoteInterface::Context().Local.ControlStationIndex;
}
