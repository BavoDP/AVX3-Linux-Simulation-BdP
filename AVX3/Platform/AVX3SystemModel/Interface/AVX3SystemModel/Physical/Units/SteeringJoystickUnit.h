/// A SteeringJoystickUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Physical/Units/JoystickUnit.h"

// Types
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{
    class SteeringJoystickUnit : public JoystickUnit
    {
    public:
        static constexpr uint32_t NodeCount = SystemConstraints::SJUNodesPerUnit;

        SteeringJoystickUnit() :
            _pstandardControlSet( nullptr )
        {}

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::SJU; }

        // Source Owners
        void BindSourceOwner( AVX3::StandardControlSet& standardControlSet )
        {
            _pstandardControlSet = &( standardControlSet );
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
