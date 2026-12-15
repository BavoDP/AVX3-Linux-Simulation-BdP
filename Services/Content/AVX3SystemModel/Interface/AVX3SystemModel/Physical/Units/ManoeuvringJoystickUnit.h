/// A ManoeuvringJoystickUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Physical/Units/JoystickUnit.h"


namespace HamJet::Models::SystemModels::AVX3
{
    class ManoeuvringJoystickUnit : public JoystickUnit
    {
    public:
        static constexpr uint32_t NodeCount = SystemConstraints::MJUNodesPerUnit;

        ManoeuvringJoystickUnit() :
            _pthreeAxisControlSet( nullptr ),
            // Default to MJU
            _unitType( HamJet::Types::AVX3Types::UnitType::MJU )
        {}

        HamJet::Types::AVX3Types::UnitType Type() const override { return _unitType; }
        void SetType( HamJet::Types::AVX3Types::UnitType unitType );

        // Source Owners
        void BindSourceOwner( AVX3::ThreeAxisControlSet& threeAxisControlSet )
        {
            _pthreeAxisControlSet = &( threeAxisControlSet );
            threeAxisControlSet.Bind( this );
        }
        AVX3::ThreeAxisControlSet* ThreeAxisControlSet() const override { return _pthreeAxisControlSet; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pthreeAxisControlSet = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const override;

    private:
        // Source Owners
        AVX3::ThreeAxisControlSet* _pthreeAxisControlSet;
        HamJet::Types::AVX3Types::UnitType _unitType;

    };

}