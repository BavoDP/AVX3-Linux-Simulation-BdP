/// A FireFightingControlUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/FireFightingControlSet.h"
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class FireFightingControlUnit : public Unit
    {
    public:
        using FFCUConsoleNode = SingleNetworkNode<FireFightingControlUnit, HamJet::Types::AVX3Types::AppType::FFCUConsoleNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::FFCUNodesPerUnit;

        FireFightingControlUnit() :
            _consoleNodeA( *this, 0 ),
            _consoleNodeB( *this, 1 ),
            _pfifiControlSet( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::FFCU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        FFCUConsoleNode& ConsoleNodeA() { return _consoleNodeA; }
        FFCUConsoleNode& ConsoleNodeB() { return _consoleNodeB; }
        // ...and const overloads of the same
        const FFCUConsoleNode& ConsoleNodeA() const { return _consoleNodeA; }
        const FFCUConsoleNode& ConsoleNodeB() const { return _consoleNodeB; }

        // Source Owners
        void BindSourceOwner( AVX3::FireFightingControlSet& systemFunction )
        {
            _pfifiControlSet = &( systemFunction );
            systemFunction.Bind( this );
        }
        AVX3::FireFightingControlSet* FireFightingControlSet() const override { return _pfifiControlSet; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pfifiControlSet = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const;
        HamJet::Types::HJTypes::PropulsionLineLocation Location() const;

    private:
        // Nodes
        FFCUConsoleNode _consoleNodeA;
        FFCUConsoleNode _consoleNodeB;

        // Source Owners
        AVX3::FireFightingControlSet* _pfifiControlSet;

    };

}
// namespace HamJet::Models::SystemModels::AVX3
