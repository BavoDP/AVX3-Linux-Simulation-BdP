/// VDRIUExternalInterface-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "VDRIUExternalInterfaceModelManager.h"
#include "AVX3NodeRecords/VDRIUExternalInterfaceNodeRecord.h"
#include "Generated/VDRIUExternalInterfaceDiagnostics.h"


namespace AVX3
{
    // Types
    class VDRIUExternalInterface : public FollowerNode<DualNetworkMaximumNodes, VDRIUExternalInterfaceModelManager,
                                                       VDRIUExternalInterfaceDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        VDRIUExternalInterface();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static VDRIUExternalInterfaceNodeRecord::BindingSection& Binding();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static VDRIUExternalInterfaceNodeRecord::ParametersSection& Parameters();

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
        VDRIUExternalInterfaceNodeRecord _nodeRecord;

    };

}
// namespace AVX3
