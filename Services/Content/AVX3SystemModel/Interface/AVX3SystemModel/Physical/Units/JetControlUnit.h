/// A JetControlUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetReverse.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class JetControlUnit : public Unit
    {
    public:
        using JCUControlNode = SingleNetworkNode<JetControlUnit, HamJet::Types::AVX3Types::AppType::JCUControlNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::JCUNodesPerUnit;

        JetControlUnit() :
            _controlNodeA( *this, 0 ),
            _controlNodeB( *this, 1 ),
            _pjetSteering( nullptr ),
            _pjetReverse( nullptr ),
            _reportedLocation( HamJet::Types::HJTypes::PropulsionLineLocation::Unknown )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::JCU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber );
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const;

        // Nodes
        JCUControlNode& ControlNodeA() { return _controlNodeA; }
        JCUControlNode& ControlNodeB() { return _controlNodeB; }
        // ...and const overloads of the same
        const JCUControlNode& ControlNodeA() const { return _controlNodeA; }
        const JCUControlNode& ControlNodeB() const { return _controlNodeB; }

        // Source Owners
        void BindSourceOwner( AVX3::JetSteering& systemFunction )
        {
            _pjetSteering = &(systemFunction);
            systemFunction.Bind( this );
        }
        AVX3::JetSteering* JetSteering() const override { return _pjetSteering; }

        void BindSourceOwner( AVX3::JetReverse& systemFunction )
        {
            _pjetReverse = &(systemFunction);
            systemFunction.Bind( this );
        }
        AVX3::JetReverse* JetReverse() const override { return _pjetReverse; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _pjetSteering = nullptr;
            _pjetReverse = nullptr;
        }

        // Context
        /// 'Reported Location' is what the Unit thinks its location is and is taken from Feedback messages.
        /// The Parent Propulsion-Line  has a 'Bound Location' - which is set according to the Binding Data.
        HamJet::Types::HJTypes::PropulsionLineLocation ReportedLocation() const override { return _reportedLocation; }
        void SetReportedLocation( HamJet::Types::HJTypes::PropulsionLineLocation reportedLocation ) { _reportedLocation = reportedLocation; }

        /// @see Unit::MuxOwningNode
        const Node* MuxOwningNode() const override { return NodeByNumber( _nodeWithMux ); }
        /// @see Unit::UpdateMuxOwnership
        void UpdateMuxOwnership( HamJet::Types::HJTypes::NodeNumber nodeNumber, HamJet::Types::HJTypes::Discrete muxState ) override
        {
            HamJet::Types::HJTypes::NodeNumber otherNode = nodeNumber == 0 ? 1 : 0;
            _nodeWithMux = muxState == HamJet::Types::HJTypes::Discrete::On ? nodeNumber : otherNode;
        }

    private:
        // Nodes
        JCUControlNode _controlNodeA;
        JCUControlNode _controlNodeB;

        // Source Owners
        AVX3::JetSteering* _pjetSteering;
        AVX3::JetReverse* _pjetReverse;

        // Context
        HamJet::Types::HJTypes::PropulsionLineLocation _reportedLocation;

        HamJet::Types::HJTypes::NodeNumber _nodeWithMux = HamJet::Types::HJTypes::NodeNumber::Invalid;

    };

}
