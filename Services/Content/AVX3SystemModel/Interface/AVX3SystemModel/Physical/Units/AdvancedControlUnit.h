/// An AdvancedControlUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/AdvancedController.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class AdvancedControlUnit : public Unit
    {
    public:
        using ACUControlNode = DualNetworkNode<AdvancedControlUnit, HamJet::Types::AVX3Types::AppType::ACUControlNode>;
        using ACUBusGuardianNode = SingleNetworkNode<AdvancedControlUnit, HamJet::Types::AVX3Types::AppType::ACUBusGuardianNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::ACUNodesPerUnit;

        AdvancedControlUnit() :
            _busGuardianNodeA( *this, 0 ),
            _busGuardianNodeB( *this, 1 ),
            _controlNode( *this, 2 ),
            _padvancedController( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::ACU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        ACUBusGuardianNode& BusGuardianNodeA() { return _busGuardianNodeA; }
        ACUBusGuardianNode& BusGuardianNodeB() { return _busGuardianNodeB; }
        ACUControlNode& ControlNode() { return _controlNode; }
        // ...and const overloads of the same
        const ACUBusGuardianNode& BusGuardianNodeA() const { return _busGuardianNodeA; }
        const ACUBusGuardianNode& BusGuardianNodeB() const { return _busGuardianNodeB; }
        const ACUControlNode& ControlNode() const { return _controlNode; }


        // Source Owners
        void BindSourceOwner( AVX3::AdvancedController& advancedController )
        {
            _padvancedController = &(advancedController);
            advancedController.Bind( this );
        }
        AVX3::AdvancedController* AdvancedController() const override { return _padvancedController; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _padvancedController = nullptr;
        }

        // Context
        // -- NONE YET!!! ---

    private:
        // Nodes
        ACUBusGuardianNode _busGuardianNodeA;
        ACUBusGuardianNode _busGuardianNodeB;
        ACUControlNode _controlNode;

        // Source Owners
        AVX3::AdvancedController* _padvancedController;

    };

}
