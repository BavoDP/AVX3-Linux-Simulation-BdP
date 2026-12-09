/// A MouseBoatUnit in the System Model
///
/// @file MouseBoatUnit.cpp
/// @date 15/05/2017
///

// Includes
#include "AVX3SystemModel/Physical/Units/MouseBoatUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* MouseBoatUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_consoleNodeA;
        case 1:
            return &_consoleNodeB;
        }
        return nullptr;
    }

    const Node* MouseBoatUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_consoleNodeA;
        case 1:
            return &_consoleNodeB;
        }
        return nullptr;
    }

    ControlStation* MouseBoatUnit::ControlStation() const
    {
        if ( _pthreeAxisControlSet != nullptr )
        {
            return _pthreeAxisControlSet->ParentOperatingPosition()->ParentControlStation();
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet
