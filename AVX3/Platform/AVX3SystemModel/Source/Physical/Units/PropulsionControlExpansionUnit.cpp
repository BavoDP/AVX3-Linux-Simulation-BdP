/// A PropulsionControlExpansionUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/PropulsionControlExpansionUnit.h"

using namespace HamJet::Types::HJTypes;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    Node* PropulsionControlExpansionUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_ioNodeA;
        case 1:
            return &_ioNodeB;
        }
        return nullptr;
    }

    const Node* PropulsionControlExpansionUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_ioNodeA;
        case 1:
            return &_ioNodeB;
        }
        return nullptr;
    }

}
// namespace HamJet::Models::SystemModels::AVX3
