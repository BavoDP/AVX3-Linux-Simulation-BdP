/// A VesselControlUnit in the System Model
///
#pragma once

#pragma once

// Includes
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Physical/Units/Unit.h"


// Types
namespace HamJet {
namespace Models {
namespace SystemModels {
namespace AVX3
{

    class VesselControlUnit : public Unit
    {
    public:
        using VCUControlNode = DualNetworkNode<VesselControlUnit, HamJet::Types::AVX3Types::AppType::VCUControlNode>;
        using VCUGateKeeperNode = SingleNetworkNode<VesselControlUnit, HamJet::Types::AVX3Types::AppType::VCUGateKeeperNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::VCUNodesPerUnit;

        VesselControlUnit() :
            _controlNode( *this, 0 ),
            _gateKeeperNode( *this, 1 ),
            _premoteController( nullptr ),
            _sourcesAreEnabled( true )
        { }

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::VCU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) override;
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const override;

        // Nodes
        VCUControlNode& ControlNode() { return _controlNode; }
        VCUGateKeeperNode& GateKeeperNode() { return _gateKeeperNode; }
        // ...and const overloads of the same
        const VCUControlNode& ControlNode() const { return _controlNode; }
        const VCUGateKeeperNode& GateKeeperNode() const { return _gateKeeperNode; }

        // Source Owner (may be linked to other Source Owners too)
        void BindSourceOwner( AVX3::RemoteController& remoteController )
        {
            _premoteController = &( remoteController );
            remoteController.Bind( this );

            // Some Nodes need to do this so they can latch to a Leader VCU without being a Member.
            // For Nodes that are members of the Vessel Group (and use the Membership Manager to
            // track their leading VCU), this will have no side-effects.
            RegisterLeaderNode( this->_controlNode );
        }
        AVX3::RemoteController* RemoteController() const override { return _premoteController; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _premoteController = nullptr;
        }

        /// Set the source condition of ALL sources (except the Remote Unit Monitor) to Enabled/Disabled.
        /// Used when a VCUControl isn't Active or Standdown and not sending sources messages
        /// NOTE: Ignores Control Method as that is irrelevant here. We're either disabling
        /// EVERYTHING, or we're re-enabling - which means we don't actually know what the
        /// current Control Method is as that Source is still disabled.
        ///
        void SetSourcesEnabled( bool enabled );

        // Latching
        /// Only used in Nodes that aren't Members of the Remote System (Nodes that are can check against their own Membership).
        /// Update the latching state and get whether the Node given is the one we're latched to
        /// based on historical latching and present LeadershipState.
        /// There is one only ONE Leader VCUControlNode per System, therefore this could be
        /// static, but is not so as to keep the same interface as the PropulsionControlUnit
        /// (which is the Propulsion-Line Leader).
        /// Note: NodeIsLatchedLeader(nullptr) will return true when we're not latched, false when we are
        ///
        bool NodeIsLatchedLeader( VCUControlNode* pnode );

        static void ResetLeaderLatching();

        // Returns the currently latched leading VCU Control node
        // could be nullptr
        static VCUControlNode* LatchedLeaderNode();

    private:
        // Nodes
        VCUControlNode _controlNode;
        VCUGateKeeperNode _gateKeeperNode;

        // Source Owner
        AVX3::RemoteController* _premoteController;

        bool _sourcesAreEnabled;

        // Latching
        /// Add a node to the array of Nodes that could be Leaders (that is Nodes bound to the System).
        /// At most _MaximumVCUs may be registered.
        /// It is safe to re-register a node, it will simply have no effect.
        /// ResetLeaderlatching() will reset the registered nodes so that if the System Model
        /// is rebuilt, the new Leader Nodes can be tracked.
        ///
        static void RegisterLeaderNode( VCUControlNode& node );

        // Keep static pointers to all the VCUControlNodes (registered using RegisterLeaderNode)
        // so that we can find the one to latch to.
        static const uint8_t _MaximumVesselLeaderNodes = 2;
        static VCUControlNode* _pleaderNodes[_MaximumVesselLeaderNodes];
        // If we're not latched to anything this will be set to _MaximumVesselLeaderNodes.
        static uint8_t _latchedIndex;
    };

}
}
}
}
