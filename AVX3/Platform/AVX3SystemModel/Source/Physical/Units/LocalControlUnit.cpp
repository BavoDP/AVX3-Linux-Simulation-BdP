/// A LocalControlUnit in the System Model
///
/// @file LocalControlUnit.cpp
/// @date 20/11/2018
///

// Includes
#include "AVX3SystemModel/Physical/Units/LocalControlUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* LocalControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_localControlNode;
        }
        return nullptr;
    }

    const Node* LocalControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_localControlNode;
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet