/// A ManoeuvringJoystickUnit in the System Model
///

// Includes
#include "AVX3SystemModel/Physical/Units/ManoeuvringJoystickUnit.h"


// Functions
using namespace HamJet::Models::SystemModels::AVX3;

ControlStation* ManoeuvringJoystickUnit::ControlStation() const
{
    if ( _pthreeAxisControlSet != nullptr )
    {
        return _pthreeAxisControlSet->ParentOperatingPosition()->ParentControlStation();
    }
    return nullptr;
}

void ManoeuvringJoystickUnit::SetType( HamJet::Types::AVX3Types::UnitType unitType )
{
    _unitType = unitType;

    _DEBUG_ASSERT_INFO_( ( unitType == HamJet::Types::AVX3Types::UnitType::MJU ) ||
                         ( unitType == HamJet::Types::AVX3Types::UnitType::SMJU ),
                         "Illegal unit type for Manoeuvring Joystick Unit." );
}