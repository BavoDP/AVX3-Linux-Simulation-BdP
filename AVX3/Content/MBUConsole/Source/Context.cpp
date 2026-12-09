/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "MBUConsole.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;


AreaIndex Context::AreaIndex()
{
    if ( !MBUConsole::NodeRecordExists() )
    {
        return AreaIndex::None;
    }
    return MBUConsole::Context().Local.AreaIndex;
}
