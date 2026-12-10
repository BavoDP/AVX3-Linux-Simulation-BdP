/// A DualLeverUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/DualInput.h"
#include "AVX3SystemModel/Physical/Units/ControlInputUnit.h"


// Types
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{
    class DualLeverUnit : public ControlInputUnit
    {
    public:
        DualLeverUnit() :
            _pdualInput( nullptr )
        {}

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::DLU; }

        // Source Owners
        void BindSourceOwner( AVX3::DualInput& dualInput )
        {
            _pdualInput = &(dualInput);
            dualInput.Bind( this );
        }
        AVX3::DualInput* DualInput() const override { return _pdualInput; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pdualInput = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const override;

    private:
        // Source Owners
        AVX3::DualInput* _pdualInput;
    };

}
}
}
}
// namespace HamJet::Models::SystemModels::AVX3