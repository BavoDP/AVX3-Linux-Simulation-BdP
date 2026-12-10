/// A SupportToolUnit in the System Model
///
/// @file SupportToolUnit.cpp
/// @date 18/04/2017
///

// Includes
#include "AVX3SystemModel/Physical/Units/SupportToolUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* SupportToolUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_supportNode;
        }
        return nullptr;
    }

    const Node* SupportToolUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_supportNode;
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet
