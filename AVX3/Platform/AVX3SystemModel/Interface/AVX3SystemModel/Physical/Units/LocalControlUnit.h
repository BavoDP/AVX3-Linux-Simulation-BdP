/// A LocalControlUnit in the System Model
///
/// @file LocalControlUnit.h
/// @date 21/11/2018
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/LocalDemandController.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class LocalControlUnit : public Unit
    {
    public:
        using LCULocalControlNode = DualNetworkNode<LocalControlUnit, HamJet::Types::AVX3Types::AppType::LCULocalControlNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::LCUNodesPerUnit;

        LocalControlUnit() :
            _localControlNode( *this, 0 ),
            _plocalDemandController( nullptr ),
            _reportedLocation( HamJet::Types::HJTypes::PropulsionLineLocation::Unknown )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::LCU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Node
        LCULocalControlNode& LocalControlNode() { return _localControlNode; }
        // ...and const overloads of the same
        const LCULocalControlNode& LocalControlNode() const { return _localControlNode; }

        // Source Owners
        void BindSourceOwner( AVX3::LocalDemandController& localDemandController )
        {
            _plocalDemandController = &( localDemandController );
            localDemandController.Bind( this );
        }
        AVX3::LocalDemandController* LocalDemandController() const override { return _plocalDemandController; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _plocalDemandController = nullptr;
        }

        // Context
        /// 'Reported Location' is what the Unit thinks its location is and is taken from Feedback messages.
        /// The Parent Propulsion-Line  has a 'Bound Location' - which is set according to the Binding Data.
        HamJet::Types::HJTypes::PropulsionLineLocation ReportedLocation() const override { return _reportedLocation; }
        void SetReportedLocation( HamJet::Types::HJTypes::PropulsionLineLocation reportedLocation ) { _reportedLocation = reportedLocation; }

    private:
        // Nodes
        LCULocalControlNode _localControlNode;

        // Source Owners
        AVX3::LocalDemandController* _plocalDemandController;

        // Context
        HamJet::Types::HJTypes::PropulsionLineLocation _reportedLocation;
    };

}
