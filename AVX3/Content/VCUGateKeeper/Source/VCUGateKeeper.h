/// VCUGateKeeper-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "AVX3NodeRecords/VCUGateKeeperNodeRecord.h"


namespace AVX3
{
    // Types
    class VCUGateKeeper : public InfrastructureNode<SingleNetworkMaximumNodes>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        VCUGateKeeper();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

    protected:
        /// @see Node::NodeRecordStructure
        ///
        HamJet::Data::Utilities::IPackable& NodeRecordStructure() override { return _nodeRecord; }

        /// @see Node::CheckNodeRecordContent
        ///
        bool CheckNodeRecordContent() override;

        /// @see Node::NodeRecordVesselKey
        ///
        HamJet::Types::HJTypes::Key32 NodeRecordVesselKey() override;

    private:
        /// Node Record
        VCUGateKeeperNodeRecord _nodeRecord;

    };

}
// namespace AVX3
