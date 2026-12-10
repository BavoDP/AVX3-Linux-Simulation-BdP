/// A SupportToolUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class SupportToolUnit : public Unit
    {
    public:
        using STUSupportNode = SupportNode<SupportToolUnit, HamJet::Types::AVX3Types::AppType::ExternalSupportNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::STUNodesPerUnit;

        SupportToolUnit() :
            _supportNode( *this, 0 )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::STU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        STUSupportNode& ExternalSupportNode() { return _supportNode; }
        // ...and const overloads of the same
        const STUSupportNode& ExternalSupportNode() const { return _supportNode; }

        // System Functions
        // --- NONE! ---
        void UnbindSystemFunctions() override {}

    private:
        // Nodes
        STUSupportNode _supportNode;

        // Source Owners
        // --- NONE! ---

    };

}
