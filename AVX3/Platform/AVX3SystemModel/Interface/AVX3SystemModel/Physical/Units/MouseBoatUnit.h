/// A MouseBoatUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/Area/ControlStation.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class MouseBoatUnit : public Unit
    {
    public:
        using MBUConsoleNode = SingleNetworkNode<MouseBoatUnit, HamJet::Types::AVX3Types::AppType::MBUConsoleNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::MBUNodesPerUnit;

        MouseBoatUnit() :
            _consoleNodeA( *this, 0 ),
            _consoleNodeB( *this, 1 ),
            _pthreeAxisControlSet( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::MBU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        MBUConsoleNode& ConsoleNodeA() { return _consoleNodeA; }
        MBUConsoleNode& ConsoleNodeB() { return _consoleNodeB; }
        // ...and const overloads of the same
        const MBUConsoleNode& ConsoleNodeA() const { return _consoleNodeA; }
        const MBUConsoleNode& ConsoleNodeB() const { return _consoleNodeB; }

        // Source Owners
        void BindSourceOwner( AVX3::ThreeAxisControlSet& threeAxisControlSet )
        {
            _pthreeAxisControlSet = &(threeAxisControlSet);
            threeAxisControlSet.Bind( this );
        }
        AVX3::ThreeAxisControlSet* ThreeAxisControlSet() const override { return _pthreeAxisControlSet; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pthreeAxisControlSet = nullptr;
        }

        // Context
        HamJet::Models::SystemModels::AVX3::ControlStation* ControlStation() const;

    private:
        // Nodes
        MBUConsoleNode _consoleNodeA;
        MBUConsoleNode _consoleNodeB;

        // Source Owners
        AVX3::ThreeAxisControlSet* _pthreeAxisControlSet;

    };

}
