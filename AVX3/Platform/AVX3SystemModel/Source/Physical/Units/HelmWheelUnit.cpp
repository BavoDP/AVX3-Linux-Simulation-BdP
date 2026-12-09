/// A HelmWheelUnit in the System Model
///
/// @file HelmWheelUnit.cpp
/// @date 18/11/2016
///

// Includes
#include "AVX3SystemModel/Physical/Units/HelmWheelUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    ControlStation* HelmWheelUnit::ControlStation() const
    {
        if ( _pstandardControlSet != nullptr )
        {
            return _pstandardControlSet->ParentOperatingPosition()->ParentControlStation();
        }
        return nullptr;
    }

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet