/// ESIUBusGuardian-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "AVX3NodeRecords/ESIUBusGuardianNodeRecord.h"
#include "LeaderUnitHeap.h"


namespace AVX3
{
    // Types
    class ESIUBusGuardian : public InfrastructureNode<SingleNetworkMaximumNodes, VesselAndPropulsionLineLeaderUnitHeap>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        ESIUBusGuardian();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ESIUBusGuardianNodeRecord::ContextSection& Context();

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
        /// @see Node::HandleNewNodeRecord
        ///
        void HandleNewNodeRecord() override;

        /// Node Record
        ESIUBusGuardianNodeRecord _nodeRecord;

    };

}
// namespace AVX3
