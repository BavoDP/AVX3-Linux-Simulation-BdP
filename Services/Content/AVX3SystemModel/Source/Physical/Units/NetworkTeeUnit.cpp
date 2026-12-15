/// A NetworkTeeUnit in the System Model
///
/// @file NetworkTeeUnit.cpp
/// @date 18/11/2016
///

// Includes
#include "AVX3SystemModel/Physical/Units/NetworkTeeUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* NetworkTeeUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_monitorNode;
        }
        return nullptr;
    }

    const Node* NetworkTeeUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_monitorNode;
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet