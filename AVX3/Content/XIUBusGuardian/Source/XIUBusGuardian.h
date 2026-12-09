/// XIUBusGuardian-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "AVX3NodeRecords/XIUBusGuardianNodeRecord.h"


namespace AVX3
{
    // Types
    class XIUBusGuardian : public InfrastructureNode<SingleNetworkMaximumNodes>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        XIUBusGuardian();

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
        XIUBusGuardianNodeRecord _nodeRecord;

    };

}
// namespace AVX3
