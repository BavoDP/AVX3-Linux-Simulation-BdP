/// A CombinedControlUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetReverse.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{

class CombinedControlUnit : public Unit
{
public:
    using CCUControlNode = DualNetworkNode<CombinedControlUnit, HamJet::Types::AVX3Types::AppType::CCUControlNode>;
    static constexpr uint32_t NodeCount = SystemConstraints::CCUNodesPerUnit;

    CombinedControlUnit() :
        _controlNodeA( *this, 0 ),
        _controlNodeB( *this, 1 ),
        _premoteController( nullptr ),
        _pjetSteering( nullptr ),
        _pjetReverse( nullptr ),
        _platchedPropulsionLineLeader( nullptr ),
        _reportedLocation( HamJet::Types::HJTypes::PropulsionLineLocation::Unknown ),
        _sourcesAreEnabled( true )
    { }

    HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::CCU; }

    Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
    const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

    // Nodes
    CCUControlNode& ControlNodeA() { return _controlNodeA; }
    CCUControlNode& ControlNodeB() { return _controlNodeB; }
    // ...and const overloads of the same
    const CCUControlNode& ControlNodeA() const { return _controlNodeA; }
    const CCUControlNode& ControlNodeB() const { return _controlNodeB; }

    // Source Owner (may be linked to other Source Owners too)
    void BindSourceOwner( AVX3::RemoteController& remoteController )
    {
        _premoteController = &(remoteController);
        remoteController.Bind( this );

        // PENDING:(WLF:) TBD!!!
        //// Some Nodes need to do this so they can latch to a Leader CCU without being a Member.
        //// For Nodes that are members of the Vessel Group (and use the Membership Manager to
        //// track their leading CCU), this will have no side-effects.
        //RegisterLeaderNode( this->_controlNode );
    }
    AVX3::RemoteController* RemoteController() const override { return _premoteController; }

    void BindSourceOwner( AVX3::PropulsionLine& propulsionLine )
    {
        _ppropulsionLine = &(propulsionLine);
        propulsionLine.Bind( this );
    }
    AVX3::PropulsionLine* PropulsionLine() const override { return _ppropulsionLine; }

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
        _premoteController = nullptr;
        _ppropulsionLine = nullptr;
        _pjetSteering = nullptr;
        _pjetReverse = nullptr;
    }

    // Context
    /// 'Reported Location' is what the Unit thinks its location is and is taken from Feedback messages.
    /// The Parent Propulsion-Line  has a 'Bound Location' - which is set according to the Binding Data.
    HamJet::Types::HJTypes::PropulsionLineLocation ReportedLocation() const override { return _reportedLocation; }
    void SetReportedLocation( HamJet::Types::HJTypes::PropulsionLineLocation reportedLocation ) { _reportedLocation = reportedLocation; }

    // Latching
    /// Used for Nodes that aren't Members of the Propulsion Group (which in a CCU-based system is ALL of them) to determine latched Propulsion-Line
    /// Leadership. Nodes that are members of the Vessel Group use the MembershipManager to track the CCUControl Node leading the Vessel.
    /// Update the latching state and get whether the Node given is the one we're latched to based on historical latching and present
    /// LeadershipState.
    /// There is one Leader Node per PropulsionLine.
    /// NOTE: NodeIsLatchedPropulsionLineLeader( nullptr ) will return true when we're not latched, false when we are.
    ///
    bool NodeIsLatchedPropulsionLineLeader( const CCUControlNode* pnode );

    /// @see Unit::MuxOwningNode
    const Node* MuxOwningNode() const override { return NodeByNumber( _nodeWithMux ); }
    /// @see Unit::UpdateMuxOwnership
    void UpdateMuxOwnership( HamJet::Types::HJTypes::NodeNumber nodeNumber, HamJet::Types::HJTypes::Discrete muxState ) override
    {
        HamJet::Types::HJTypes::NodeNumber otherNode = nodeNumber == 0 ? 1 : 0;
        _nodeWithMux = muxState == HamJet::Types::HJTypes::Discrete::On ? nodeNumber : otherNode;
    }

    /// Set the source condition of ALL sources to Enabled/Disabled.
    /// Used when a CCUControl isn't Active or Stand-down and is not sending sources messages
    void SetSourcesEnabled( bool enabled );

private:
    // Nodes
    CCUControlNode _controlNodeA;
    CCUControlNode _controlNodeB;

    // Source Owner(s)
    AVX3::RemoteController* _premoteController;
    AVX3::PropulsionLine* _ppropulsionLine;
    AVX3::JetSteering* _pjetSteering;
    AVX3::JetReverse* _pjetReverse;

    // Latching: Note NodeTracker handles 50ms LeadershipStatus
    CCUControlNode* _platchedPropulsionLineLeader;

    // Context
    HamJet::Types::HJTypes::PropulsionLineLocation _reportedLocation;

    bool _sourcesAreEnabled;
    HamJet::Types::HJTypes::NodeNumber _nodeWithMux = HamJet::Types::HJTypes::NodeNumber::Invalid;

};

}
// namespace HamJet::Models::SystemModels::AVX3
