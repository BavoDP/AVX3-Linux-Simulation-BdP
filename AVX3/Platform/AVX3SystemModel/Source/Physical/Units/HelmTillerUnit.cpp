/// A HelmTillerUnit in the System Model
///
/// @file HelmTillerUnit.cpp
/// @date 18/11/2016
///

// Includes
#include "AVX3SystemModel/Physical/Units/HelmTillerUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    ControlStation* HelmTillerUnit::ControlStation() const
    {
        if ( _pstandardControlSet != nullptr )
        {
            return _pstandardControlSet->ParentOperatingPosition()->ParentControlStation();
        }
        return nullptr;
    }

}
}
}
}