/// An Area in the System Model.
/// Has a List of ControlStations, and is not bound to any Unit.
///
/// @file Area.cpp
/// @date 08/07/2016
///

// Includes
#include "AVX3SystemModel/Layout/Area/Area.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::RTE::Patterns;


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Area::Area() :
        _index( HamJet::Types::HJTypes::AreaIndex::None ),
        _pparentSystem( nullptr )
    { }

    void Area::Tick()
    {
        TickAll( _controlStations );
    }

    bool Area::Host( IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting = true;
        HostInAll( _controlStations, visitor, keepHosting );

        return keepHosting;
    }

    void Area::SetParentSystem( SystemModel& parentSystem )
    {
        _pparentSystem = &( parentSystem );
        _index = parentSystem.Areas().Count();
        parentSystem.Areas().Add( *this );
    }

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3
