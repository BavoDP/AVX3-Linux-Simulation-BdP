/// XCIUBusGuardian-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "AVX3NodeRecords/XCIUBusGuardianNodeRecord.h"


namespace AVX3
{
    // Types
    class XCIUBusGuardian : public InfrastructureNode<SingleNetworkMaximumNodes>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        XCIUBusGuardian();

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
        XCIUBusGuardianNodeRecord _nodeRecord;

    };

}
// namespace AVX3
