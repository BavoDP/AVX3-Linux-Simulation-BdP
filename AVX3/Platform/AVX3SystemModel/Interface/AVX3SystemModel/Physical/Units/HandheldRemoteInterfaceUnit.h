/// A HandheldRemoteInterfaceUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class HandheldRemoteInterfaceUnit : public Unit
    {
    public:
        using HRIURemoteInterfaceNode = SingleNetworkNode<HandheldRemoteInterfaceUnit, HamJet::Types::AVX3Types::AppType::HRIURemoteInterfaceNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::HRIUNodesPerUnit;

        HandheldRemoteInterfaceUnit() :
            _interfaceNodeA( *this, 0 ),
            _interfaceNodeB( *this, 1 ),
            _pcontrolSet( nullptr )
        {}

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::HRIU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override
        {
            switch ( ( uint8_t )nodeNumber )
            {
            case 0:
                return &_interfaceNodeA;
            case 1:
                return &_interfaceNodeB;
            }
            return nullptr;
        }

        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override
        {
            switch ( ( uint8_t )nodeNumber )
            {
            case 0:
                return &_interfaceNodeA;
            case 1:
                return &_interfaceNodeB;
            }
            return nullptr;
        }


        // Nodes
        HRIURemoteInterfaceNode& InterfaceNodeA() { return _interfaceNodeA; }
        HRIURemoteInterfaceNode& InterfaceNodeB() { return _interfaceNodeB; }
        // ...and const overloads of the same
        const HRIURemoteInterfaceNode& InterfaceNodeA() const { return _interfaceNodeA; }
        const HRIURemoteInterfaceNode& InterfaceNodeB() const { return _interfaceNodeB; }

        // Source Owners
        void BindSourceOwner( AVX3::ThreeAxisControlSet& threeAxisControlSet )
        {
            _pcontrolSet = &( threeAxisControlSet );
            threeAxisControlSet.Bind( this );
        }
        AVX3::ThreeAxisControlSet* ThreeAxisControlSet() const override { return _pcontrolSet; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pcontrolSet = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const
        {
            if ( _pcontrolSet != nullptr )
            {
                return _pcontrolSet->ParentOperatingPosition()->ParentControlStation();
            }
            return nullptr;
        }

    private:
        // Nodes
        HRIURemoteInterfaceNode _interfaceNodeA;
        HRIURemoteInterfaceNode _interfaceNodeB;

        // Source Owners
        AVX3::ThreeAxisControlSet* _pcontrolSet;

    };

}
