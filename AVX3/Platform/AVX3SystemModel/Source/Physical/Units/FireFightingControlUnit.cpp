/// A FireFightingControlUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/FireFightingControlUnit.h"

using namespace HamJet::Types::HJTypes;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    Node* FireFightingControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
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

    const Node* FireFightingControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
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


    ControlStation* FireFightingControlUnit::ControlStation() const
    {
        if ( _pfifiControlSet != nullptr )
        {
            return _pfifiControlSet->ParentControlStation();
        }
        return nullptr;
    }

    PropulsionLineLocation FireFightingControlUnit::Location() const
    {
        if ( _pfifiControlSet != nullptr )
        {
            return _pfifiControlSet->TargetPropulsionLine();
        }
        return HamJet::Types::HJTypes::PropulsionLineLocation::Unknown;
    }

}
// namespace HamJet::Models::SystemModels::AVX3
