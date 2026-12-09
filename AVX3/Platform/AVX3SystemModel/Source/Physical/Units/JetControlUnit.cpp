/// A JetControlUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/JetControlUnit.h"


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    Node* JetControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
    {
        switch ( (uint8_t)nodeNumber )
        {
        case 0:
            return &_controlNodeA;
        case 1:
            return &_controlNodeB;
        }
        return nullptr;
    }

    const Node* JetControlUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
    {
        switch ( ( uint8_t )nodeNumber )
        {
        case 0:
            return &_controlNodeA;
        case 1:
            return &_controlNodeB;
        }
        return nullptr;
    }

}
// namespace HamJet::Models::SystemModels::AVX3
