/// A NetworkTeeUnit in the System Model
///

#pragma once

// Includes
#include "AVX3SystemModel/Physical/Units/Unit.h"
#include "AVX3SystemModel/Layout/RemoteNetworkExtender.h"
#include "AVX3SystemModel/SystemConstraints.h"


// Types
namespace HamJet::Models::SystemModels::AVX3
{
    class NetworkTeeUnit : public Unit
    {
    public:
        using NTUMonitorNode = SingleNetworkNode<NetworkTeeUnit, HamJet::Types::AVX3Types::AppType::NTUMonitorNode>;
        static constexpr uint32_t NodeCount = SystemConstraints::NTUNodesPerUnit;

        NetworkTeeUnit() :
            _monitorNode( *this, 0 )
        {}

        HamJet::Types::AVX3Types::UnitType Type() const override { return HamJet::Types::AVX3Types::UnitType::NTU; }

        Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber );
        const Node* NodeByNumber( HamJet::Types::HJTypes::NodeNumber nodeNumber ) const;

        // Nodes
        NTUMonitorNode& MonitorNode() { return _monitorNode; }
        // ...and const overloads of the same
        const NTUMonitorNode& MonitorNode() const { return _monitorNode; }

        // Source Owners
        void BindSourceOwner( AVX3::RemoteNetworkExtender& remoteNetworkExtender )
        {
            _premoteNetworkExtender = &( remoteNetworkExtender );
            remoteNetworkExtender.Bind( this );
        }
        AVX3::RemoteNetworkExtender* RemoteNetworkExtender() const override { return _premoteNetworkExtender; }

        void UnbindSystemFunctions() override
        {
            // Make sure we properly divorce any existing System Functions so we're free to bind again...
            _premoteNetworkExtender = nullptr;
        }

    private:
        // Nodes
        NTUMonitorNode _monitorNode;

        // Source Owners
        AVX3::RemoteNetworkExtender* _premoteNetworkExtender;
    };

}
// namespace HamJet::Models::SystemModels::AVX3
