/// A PropulsionControlUnit in the System Model
///
#pragma once

#pragma once

// Includes
#include "HamRTime/Collections/Vector.h"

#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/Area/SharedGearboxInput.h"
#include "AVX3SystemModel/SystemConstraints.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class PropulsionControlUnit : public Unit
    {
    public:
        using PCUPropulsionLineNode = DualNetworkNode<PropulsionControlUnit, HamJet::Types::AVX3Types::AppType::PCUPropulsionLineNode>;
        using PCUBackupControlNode = DualNetworkNode<PropulsionControlUnit, HamJet::Types::AVX3Types::AppType::PCUBackupControlNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::PCUNodesPerUnit;

        PropulsionControlUnit() :
            _propulsionLineNodeA( *this, 0 ),
            _propulsionLineNodeB( *this, 1 ),
            _backupControlNode( *this, 2 ),
            _ppropulsionLine( nullptr ),
            _reportedLocation( HamJet::Types::HJTypes::PropulsionLineLocation::Unknown ),
            _platchedPropulsionLineNode( nullptr )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::PCU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber );
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const;

        // Nodes
        PCUPropulsionLineNode& PropulsionLineNodeA() { return _propulsionLineNodeA; }
        PCUPropulsionLineNode& PropulsionLineNodeB() { return _propulsionLineNodeB; }
        PCUBackupControlNode& BackupControlNode() { return _backupControlNode; }
        // ...and const overloads of the same
        const PCUPropulsionLineNode& PropulsionLineNodeA() const { return _propulsionLineNodeA; }
        const PCUPropulsionLineNode& PropulsionLineNodeB() const { return _propulsionLineNodeB; }
        const PCUBackupControlNode& BackupControlNode() const { return _backupControlNode; }

        // Source Owners
        void BindSourceOwner( AVX3::PropulsionLine& propulsionLine )
        {
            _ppropulsionLine = &propulsionLine;
            propulsionLine.Bind( this );
        }
        AVX3::PropulsionLine* PropulsionLine() const override { return _ppropulsionLine; }

        // "Shared" Gearbox Inputs - these are BOUND to PCUs, but LINKED to Control Stations
        void BindSourceOwner( AVX3::SharedGearboxInput& sharedGearboxInput )
        {
            _sharedGearboxInputs.Add( sharedGearboxInput );
            sharedGearboxInput.Bind( this );
        }
        AVX3::SharedGearboxInput* SharedGearboxInput( HamJet::Types::HJTypes::AreaIndex area,
                                                      HamJet::Types::HJTypes::ControlStationIndex controlStation ) const override;

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _ppropulsionLine = nullptr;
            _sharedGearboxInputs.Clear();
        }

        // Context
        /// 'Reported Location' is what the Unit thinks its location is and is taken from Feedback messages.
        /// The Parent Propulsion-Line  has a 'Bound Location' - which is set according to the Binding Data.
        HamJet::Types::HJTypes::PropulsionLineLocation ReportedLocation() const override { return _reportedLocation; }
        void SetReportedLocation( HamJet::Types::HJTypes::PropulsionLineLocation reportedLocation ) { _reportedLocation = reportedLocation; }

        // Latching
        /// Only used in Nodes that aren't Members of the Propulsion System (Nodes that are can check against their own Membership).
        /// Update the latching state and get whether the Node given is the one we're latched to
        /// based on historical latching and present LeadershipState.
        /// There is one Leader PCUPropulsionLineNode per PropulsionControlUnit.
        /// Note: NodeIsLatchedLeader(nullptr) will return true when we're not latched, false when we are
        ///
        bool NodeIsLatchedLeader( const PCUPropulsionLineNode* pnode );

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
        PCUPropulsionLineNode _propulsionLineNodeA;
        PCUPropulsionLineNode _propulsionLineNodeB;
        PCUBackupControlNode _backupControlNode;

        // Source Owners
        AVX3::PropulsionLine* _ppropulsionLine;
        // "Shared" Gearbox Inputs - these are BOUND to PCUs, but LINKED to Control Stations
        HamJet::RTE::Collections::ReferenceVector<AVX3::SharedGearboxInput, SystemConstraints::MaximumControlStations> _sharedGearboxInputs;

        // Context
        HamJet::Types::HJTypes::PropulsionLineLocation _reportedLocation;

        HamJet::Types::HJTypes::NodeNumber _nodeWithMux = HamJet::Types::HJTypes::NodeNumber::Invalid;

        // Latching: Note NodeTracker handles 50ms LeadershipStatus
        PCUPropulsionLineNode* _platchedPropulsionLineNode;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
