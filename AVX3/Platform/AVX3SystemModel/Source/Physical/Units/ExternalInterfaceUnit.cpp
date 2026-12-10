/// A ExternalInterfaceUnit in the System Model
///
/// @file ExternalInterfaceUnit.cpp
/// @date 15/02/2017
///

// Includes
#include "AVX3SystemModel/Physical/Units/ExternalInterfaceUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* ExternalInterfaceUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_busGuardianNodeA;
        case 1:
            return &_busGuardianNodeB;
        case 2:
            return &_xiNode;
        }
        return nullptr;
    }

    const Node* ExternalInterfaceUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_busGuardianNodeA;
        case 1:
            return &_busGuardianNodeB;
        case 2:
            return &_xiNode;
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet
