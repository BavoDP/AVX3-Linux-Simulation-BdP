/// A DirectPropulsionInterfaceUnit (DPIU) in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/DirectPropulsionController.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class DirectPropulsionInterfaceUnit : public Unit
    {
    public:
        using DPIUExternalInterfaceNode = SingleNetworkNode<DirectPropulsionInterfaceUnit, HamJet::Types::AVX3Types::AppType::DPIUExternalInterfaceNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::DPIUNodesPerUnit;

        DirectPropulsionInterfaceUnit() :
            _nodeA( *this, 0 ),
            _nodeB( *this, 1 )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::DPIU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        DPIUExternalInterfaceNode& NodeA() { return _nodeA; }
        DPIUExternalInterfaceNode& NodeB() { return _nodeB; }
        // ...and const overloads of the same
        const DPIUExternalInterfaceNode& NodeA() const { return _nodeA; }
        const DPIUExternalInterfaceNode& NodeB() const { return _nodeB; }

        // Source Owners
        void BindSourceOwner( AVX3::DirectPropulsionController& systemFunction )
        {
            _pdpSystemFunction = &( systemFunction );
            systemFunction.Bind( this );
        }
        AVX3::DirectPropulsionController* DirectPropulsionController() const override { return _pdpSystemFunction; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pdpSystemFunction = nullptr;
        }

        // Context
        // PENDING: DP: ??? None required??? Only the Parent PCU can make any sense of what a DPIU provides, and it KNOWS where it is...
        // Nothing else in the System will have one of these in their System Model. All raw I/O will be available to FST via Diagnostics, and
        // any function-specific feedback will be provided to the System by the DP Control code in the Propulsion Controller itself...
        // -- None ??? --

        /// @see Unit::MuxOwningNode
        const Node* MuxOwningNode() const override { return NodeByNumber( _nodeWithMux ); }
        const Node* MuxNonOwningNode() const { return NodeByNumber( _nodeWithoutMux ); }
        /// @see Unit::UpdateMuxOwnership
        void UpdateMuxOwnership( HamJet::Types::HJTypes::NodeNumber nodeNumber, HamJet::Types::HJTypes::Discrete muxState ) override
        {
            HamJet::Types::HJTypes::NodeNumber otherNode = nodeNumber == 0 ? 1 : 0;
            _nodeWithMux = muxState == HamJet::Types::HJTypes::Discrete::On ? nodeNumber : otherNode;
            _nodeWithoutMux = muxState == HamJet::Types::HJTypes::Discrete::On ? otherNode : nodeNumber;
        }

    private:
        // Nodes
        DPIUExternalInterfaceNode _nodeA;
        DPIUExternalInterfaceNode _nodeB;

        // Source Owner
        AVX3::DirectPropulsionController* _pdpSystemFunction;

        HamJet::Types::HJTypes::NodeNumber _nodeWithMux = HamJet::Types::HJTypes::NodeNumber::Invalid;
        HamJet::Types::HJTypes::NodeNumber _nodeWithoutMux = HamJet::Types::HJTypes::NodeNumber::Invalid;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
