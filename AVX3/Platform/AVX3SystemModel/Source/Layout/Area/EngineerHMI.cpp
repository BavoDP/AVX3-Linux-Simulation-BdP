/// The User HMI attached to an Engineering Station in the System Model - Bound to a SDU.
/// Does not currently contain anything extra than a UserHMI, except the association with an Engineering Station.
///

// Includes
#include "AVX3SystemModel/Layout/Area/EngineerHMI.h"
#include "AVX3SystemModel/SystemModel.h"
#include "AVX3SystemModel/Caster.h"
#include "HamRTime/Macros.h"

using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{
    EngineerHMI::EngineerHMI() :
        _pparent( nullptr )
    { }

    void EngineerHMI::AddToModel( SystemModel& model )
    {
        // Make sure we're only adding it ONCE...
        if ( UserHMI::AddToModel( model ) )
        {
            model.EngineerHMIs().Add( *this );
        }
    }

    Area* EngineerHMI::ParentArea()
    {
        if ( _pparent == nullptr )
        {
            return nullptr;
        }
        return _pparent->ParentArea();
    }
}
// namespace HamJet::Models::SystemModels::AVX3
