/// A DirectPropulsionInterfaceUnit (DPIU) in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/DirectPropulsionInterfaceUnit.h"

using namespace HamJet::Types::HJTypes;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    Node* DirectPropulsionInterfaceUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_nodeA;
        case 1:
            return &_nodeB;
        }
        return nullptr;
    }

    const Node* DirectPropulsionInterfaceUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_nodeA;
        case 1:
            return &_nodeB;
        }
        return nullptr;
    }

}
// namespace HamJet::Models::SystemModels::AVX3
