/// A HelmJoystickUnit in the System Model
///
/// @file HelmJoystickUnit.h
/// @date 24/06/2016
///

#ifndef __HELMJOYSTICKUNIT_H__
#define __HELMJOYSTICKUNIT_H__

// Includes
#include "AVX3SystemModel/Physical/Units/ControlInputUnit.h"


// Types
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{
    class HelmJoystickUnit : public ControlInputUnit
    {
    public:
        HelmJoystickUnit() :
            _pstandardControlSet( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::HJU; }

        // Source Owners
        void BindSourceOwner( AVX3::StandardControlSet& standardControlSet )
        {
            _pstandardControlSet = &(standardControlSet);
            standardControlSet.Bind( this );
        }
        AVX3::StandardControlSet* StandardControlSet() const override { return _pstandardControlSet; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pstandardControlSet = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const override;

    private:
        // Source Owners
        AVX3::StandardControlSet* _pstandardControlSet;

    };

} // namespace AVX3
} // namespace SystemModels
} // namespace Models
} // namespace HamJet

#endif // __HELMJOYSTICKUNIT_H__