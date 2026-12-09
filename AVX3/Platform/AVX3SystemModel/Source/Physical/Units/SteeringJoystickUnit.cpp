/// A SteeringJoystickUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/SteeringJoystickUnit.h"


// Functions
using namespace HamJet::Models::SystemModels::AVX3;

ControlStation* SteeringJoystickUnit::ControlStation() const
{
    if ( _pstandardControlSet != nullptr )
    {
        return _pstandardControlSet->ParentOperatingPosition()->ParentControlStation();
    }
    return nullptr;
}
