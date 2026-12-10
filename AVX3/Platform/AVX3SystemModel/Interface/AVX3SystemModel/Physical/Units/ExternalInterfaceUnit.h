/// An XIU in the System Model
///
/// @file ExternalInterfaceUnit.h
/// @date 15/02/2017
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class ExternalInterfaceUnit : public Unit
    {
    public:
        using XIUExternalInterfaceNode = DualNetworkNode<ExternalInterfaceUnit, HamJet::Types::AVX3Types::AppType::XIUExternalInterfaceNode>;
        using XIUBusGuardianNode = SingleNetworkNode<ExternalInterfaceUnit, HamJet::Types::AVX3Types::AppType::XIUBusGuardianNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::XIUNodesPerUnit;

        ExternalInterfaceUnit() :
            _busGuardianNodeA( *this, 0 ),
            _busGuardianNodeB( *this, 1 ),
            _xiNode( *this, 2 ),
            _pcontrolStation( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::XIU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        XIUBusGuardianNode& BusGuardianNodeA() { return _busGuardianNodeA; }
        XIUBusGuardianNode& BusGuardianNodeB() { return _busGuardianNodeB; }
        XIUExternalInterfaceNode& ExternalInterfaceNode() { return _xiNode; }
        // ...and const overloads of the same
        const XIUBusGuardianNode& BusGuardianNodeA() const { return _busGuardianNodeA; }
        const XIUBusGuardianNode& BusGuardianNodeB() const { return _busGuardianNodeB; }
        const XIUExternalInterfaceNode& ExternalInterfaceNode() const { return _xiNode; }

        // System Functions
        // --- NONE! ---
        void UnbindSystemFunctions() override {}

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const { return _pcontrolStation; }
        void SetControlStation(HamJet::Models::SystemModels::AVX3::ControlStation& controlStation) { _pcontrolStation = &(controlStation); }

    private:
        // Nodes
        XIUBusGuardianNode _busGuardianNodeA;
        XIUBusGuardianNode _busGuardianNodeB;
        XIUExternalInterfaceNode _xiNode;

        // Source Owners
        // --- NONE! ---

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* _pcontrolStation;

    };

}
