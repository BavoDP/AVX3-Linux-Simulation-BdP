/// A VDRIU in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class VoyageDataRecorderInterfaceUnit : public Unit
    {
    public:
        using VDRIUExternalInterfaceNode = DualNetworkNode<VoyageDataRecorderInterfaceUnit, HamJet::Types::AVX3Types::AppType::VDRIUExternalInterfaceNode>;
        using VDRIUBusGuardianNode = SingleNetworkNode<VoyageDataRecorderInterfaceUnit, HamJet::Types::AVX3Types::AppType::VDRIUBusGuardianNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::VDRIUNodesPerUnit;

        VoyageDataRecorderInterfaceUnit() :
            _busGuardianNodeA( *this, 0 ),
            _busGuardianNodeB( *this, 1 ),
            _xiNode( *this, 2 ),
            _pcontrolStation( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::VDRIU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        VDRIUBusGuardianNode& BusGuardianNodeA() { return _busGuardianNodeA; }
        VDRIUBusGuardianNode& BusGuardianNodeB() { return _busGuardianNodeB; }
        VDRIUExternalInterfaceNode& ExternalInterfaceNode() { return _xiNode; }
        // ...and const overloads of the same
        const VDRIUBusGuardianNode& BusGuardianNodeA() const { return _busGuardianNodeA; }
        const VDRIUBusGuardianNode& BusGuardianNodeB() const { return _busGuardianNodeB; }
        const VDRIUExternalInterfaceNode& ExternalInterfaceNode() const { return _xiNode; }

        // System Functions
        // --- NONE! ---
        void UnbindSystemFunctions() override {}

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const { return _pcontrolStation; }
        void SetControlStation(HamJet::Models::SystemModels::AVX3::ControlStation& controlStation) { _pcontrolStation = &(controlStation); }

    private:
        // Nodes
        VDRIUBusGuardianNode _busGuardianNodeA;
        VDRIUBusGuardianNode _busGuardianNodeB;
        VDRIUExternalInterfaceNode _xiNode;

        // Source Owners
        // --- NONE! ---

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* _pcontrolStation;

    };

}
