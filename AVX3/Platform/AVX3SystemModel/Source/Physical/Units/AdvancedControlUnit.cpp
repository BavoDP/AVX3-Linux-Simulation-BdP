/// An AdvancedControlUnit in the System Model
///
/// @file AdvancedControlUnit.cpp
/// @date 02/02/2018
///

// Includes
#include "AVX3SystemModel/Physical/Units/AdvancedControlUnit.h"

namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* AdvancedControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_busGuardianNodeA;
        case 1:
            return &_busGuardianNodeB;
        case 2:
            return &_controlNode;
        }
        return nullptr;
    }

    const Node* AdvancedControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_busGuardianNodeA;
        case 1:
            return &_busGuardianNodeB;
        case 2:
            return &_controlNode;
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet
