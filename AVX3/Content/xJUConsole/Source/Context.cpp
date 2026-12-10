/// The Context of a Node or the System it exists in.
/// May be determined by the Context section of the Node Record, or by another means.
///

#include "Context.h"
#include "xJUConsole.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;


AreaIndex Context::AreaIndex()
{
    if ( !xJUConsole::NodeRecordExists() )
    {
        return AreaIndex::None;
    }
    return xJUConsole::Context().Local.AreaIndex;
}
