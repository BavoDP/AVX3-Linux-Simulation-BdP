/// VDRIUBusGuardian
///

#pragma once

// Includes
#include "Node.h"
#include "AVX3NodeRecords/VDRIUBusGuardianNodeRecord.h"


namespace AVX3
{
    // Types
    class VDRIUBusGuardian : public InfrastructureNode<SingleNetworkMaximumNodes>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        VDRIUBusGuardian();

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
        VDRIUBusGuardianNodeRecord _nodeRecord;

    };

}
// namespace AVX3
