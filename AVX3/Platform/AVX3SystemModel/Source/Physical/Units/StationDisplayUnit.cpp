/// A VesselControlUnit in the System Model
///
/// @file VesselControlUnit.cpp
/// @date 22/06/2016
///

// Includes
#include "AVX3SystemModel/Physical/Units/StationDisplayUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* StationDisplayUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_consoleNodeA;
        case 1:
            return &_consoleNodeB;
        case 2:
            return &_displayNode;
        case 3:
            return &_apiNode;
        case 4:
            return &_supportNode;
        }
        return nullptr;
    }

    const Node* StationDisplayUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_consoleNodeA;
        case 1:
            return &_consoleNodeB;
        case 2:
            return &_displayNode;
        case 3:
            return &_apiNode;
        case 4:
            return &_supportNode;
        }
        return nullptr;
    }

    ControlStation* StationDisplayUnit::ControlStation() const
    {
        if ( _poperatorHMI != nullptr )
        {
            return _poperatorHMI->ParentOperatingPosition()->ParentControlStation();
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet
