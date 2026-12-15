/// An ESIU in the System Model
///
#pragma once

// Includes
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystemInterface.h"
#include "AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "SystemModelBase/PropulsionLineMap.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class ElectricalSystemInterfaceUnit : public Unit
    {
    public:
        using ESIUControlInterfaceNode = DualNetworkNode<ElectricalSystemInterfaceUnit, HamJet::Types::AVX3Types::AppType::ESIUControlInterfaceNode>;
        using ESIUBusGuardianNode = SingleNetworkNode<ElectricalSystemInterfaceUnit, HamJet::Types::AVX3Types::AppType::ESIUBusGuardianNode>;
        // ESIU uses the EIU hardware - same as the XCIU...
        static constexpr uint32_t NodeCount = SystemConstraints::ESIUNodesPerUnit;

        ElectricalSystemInterfaceUnit() :
            _busGuardianNodeA( *this, 0 ),
            _busGuardianNodeB( *this, 1 ),
            _controlNode( *this, 2 ),
            _pelectricalSystem( nullptr )
        {}

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::ESIU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        ESIUBusGuardianNode& BusGuardianNodeA() { return _busGuardianNodeA; }
        ESIUBusGuardianNode& BusGuardianNodeB() { return _busGuardianNodeB; }
        ESIUControlInterfaceNode& ControlInterfaceNode() { return _controlNode; }
        // ...and const overloads of the same
        const ESIUBusGuardianNode& BusGuardianNodeA() const { return _busGuardianNodeA; }
        const ESIUBusGuardianNode& BusGuardianNodeB() const { return _busGuardianNodeB; }
        const ESIUControlInterfaceNode& ControlInterfaceNode() const { return _controlNode; }

        // Source Owners
        void BindSourceOwner( AVX3::ElectricalSystemInterface& electricalSystem )
        {
            _pelectricalSystem = &( electricalSystem );
            electricalSystem.Bind( this );
        }
        const AVX3::ElectricalSystemInterface* ElectricalSystemInterface() const { return _pelectricalSystem; }
        AVX3::ElectricalSystemInterface* ElectricalSystemInterface() { return _pelectricalSystem; }

        void BindSourceOwner( AVX3::ElectricMachineInterface& electricSystem,
            HamJet::Types::HJTypes::PropulsionLineLocation location );
        AVX3::ElectricMachineInterface* ElectricMachineInterface( HamJet::Types::HJTypes::PropulsionLineLocation location ) const;

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce from any existing System Functions so we're free to bind again...
            _pelectricalSystem = nullptr;
            _pelectricMachineInterfaces.SetAll( nullptr );
        }

        // Context

    private:
        // Nodes
        ESIUBusGuardianNode _busGuardianNodeA;
        ESIUBusGuardianNode _busGuardianNodeB;
        ESIUControlInterfaceNode _controlNode;

        // Source Owners
        AVX3::ElectricalSystemInterface* _pelectricalSystem;
        HamJet::Models::System::PropulsionLineSpecific<AVX3::ElectricMachineInterface*> _pelectricMachineInterfaces;

        // Context
        // --- NONE! ---

    };

}
