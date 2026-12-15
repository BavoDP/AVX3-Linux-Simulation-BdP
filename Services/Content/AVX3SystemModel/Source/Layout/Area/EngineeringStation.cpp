/// An Engineering Station in the System Model - Will be linked to an Area.
/// Has Lists of EngineerHMIs and SupportInterfaces; and is not bound to any Unit.
///

//Includes
#include "AVX3SystemModel/Layout/Area/EngineeringStation.h"
#include "AVX3SystemModel/Layout/Area/Area.h"
#include "AVX3SystemModel/SystemModel.h"

using namespace HamJet::RTE::Patterns;


// Types
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    EngineeringStation::EngineeringStation() :
        _index( HamJet::Types::HJTypes::EngineeringStationIndex::None ),
        _globalIndex( GlobalEngineeringStationIndexNone ),
        _role( HamJet::Types::HJTypes::EngineeringStationRole::Unknown ),
        _pparent( nullptr ),
        _psupportInterface( nullptr )
    {}

    void EngineeringStation::Tick()
    {
        // Tick EngineeringStation sources
        if ( _psupportInterface != nullptr )
        {
            _psupportInterface->Tick();
        }
    }

    bool EngineeringStation::Host( IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting = true;

        // Visit EngineeringStation sources
        if ( keepHosting && ( _psupportInterface != nullptr ) )
        {
            keepHosting = _psupportInterface->Host( visitor );
        }

        return keepHosting;
    }

    void EngineeringStation::SetParentArea( Area& parent )
    {
        _pparent = &( parent );
        _index = parent.EngineeringStations().Count();
        parent.EngineeringStations().Add( *this );
        // Make sure we're only adding it ONCE...
        if ( _globalIndex == GlobalEngineeringStationIndexNone )
        {
            _globalIndex = parent.ParentSystem()->EngineeringStations().Count();
            parent.ParentSystem()->EngineeringStations().Add( *this );

            if ( _pengineerHMI != nullptr )
            {
                _pengineerHMI->AddToModel( *( parent.ParentSystem() ) );
            }
        }
    }

    void EngineeringStation::LinkSourceOwner( AVX3::SupportInterface& supportInterface )
    {
        _psupportInterface = &supportInterface;
        supportInterface.SetParent( *this );
    }

    void EngineeringStation::LinkSourceOwner( AVX3::EngineerHMI& engineerHMI )
    {
        _pengineerHMI = &engineerHMI;
        engineerHMI.SetParent( *this );
    }

}
}
}
}
