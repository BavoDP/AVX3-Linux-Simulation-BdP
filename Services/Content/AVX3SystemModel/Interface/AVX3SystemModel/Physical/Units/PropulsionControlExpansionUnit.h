/// A PropulsionControlExpansionUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/IOExpander.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class PropulsionControlExpansionUnit : public Unit
    {
    public:
        using PCXUInputOutputNode = SingleNetworkNode<PropulsionControlExpansionUnit, HamJet::Types::AVX3Types::AppType::PCXUInputOutputNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::PCXUNodesPerUnit;

        PropulsionControlExpansionUnit() :
            _ioNodeA( *this, 0 ),
            _ioNodeB( *this, 1 )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::PCXU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        PCXUInputOutputNode& IONodeA() { return _ioNodeA; }
        PCXUInputOutputNode& IONodeB() { return _ioNodeB; }
        // ...and const overloads of the same
        const PCXUInputOutputNode& IONodeA() const { return _ioNodeA; }
        const PCXUInputOutputNode& IONodeB() const { return _ioNodeB; }

        // Source Owners
        void BindSourceOwner( AVX3::IOExpander& systemFunction )
        {
            _pioExpander = &( systemFunction );
            systemFunction.Bind( this );
        }
        AVX3::IOExpander* IOExpander() const override { return _pioExpander; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pioExpander = nullptr;
        }

        // Context
        // None required. Only the Parent PCU can make any sense of what a PCXU provides, and it KNOWS where it is...
        // Nothing else in the System will have one of these in their System Model. All raw I/O will be available to FST via Diagnostics, and
        // any function-specific feedback (such as JETfighter-specific Feedback) will be provided to the System by the Fire-Fighting Control
        // code in the Propulsion Controller itself...

    private:
        // Nodes
        PCXUInputOutputNode _ioNodeA;
        PCXUInputOutputNode _ioNodeB;

        // Source Owners
        AVX3::IOExpander* _pioExpander;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
