/// A VoyageDataRecorderInterfaceUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/VoyageDataRecorderInterfaceUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    Node* VoyageDataRecorderInterfaceUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber )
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

    const Node* VoyageDataRecorderInterfaceUnit::NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const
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

}
}
}
}
