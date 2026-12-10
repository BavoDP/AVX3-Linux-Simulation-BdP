/// A HelmJoystickUnit in the System Model
///
/// @file HelmJoystickUnit.cpp
/// @date 18/11/2016
///

// Includes
#include "AVX3SystemModel/Physical/Units/HelmJoystickUnit.h"


// Functions
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    ControlStation* HelmJoystickUnit::ControlStation() const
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