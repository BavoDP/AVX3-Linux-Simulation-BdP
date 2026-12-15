/// A HelmWheelUnit in the System Model
///
/// @file HelmWheelUnit.h
/// @date 24/06/2016
///

#pragma once

// Includes
#include "AVX3SystemModel/Physical/Units/ControlInputUnit.h"


// Types
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{
    class HelmWheelUnit : public ControlInputUnit
    {
    public:
        HelmWheelUnit() :
            _pstandardControlSet( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::HWU; }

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

}
}
}
}
