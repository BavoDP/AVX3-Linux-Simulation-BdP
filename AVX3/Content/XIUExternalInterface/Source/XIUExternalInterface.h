/// XIUExternalInterface-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "XIUModelManager.h"
#include "AVX3NodeRecords/XIUExternalInterfaceNodeRecord.h"
#include "Generated/XIUExternalInterfaceDiagnostics.h"


namespace AVX3
{
    // Types
    class XIUExternalInterface : public FollowerNode<XIUExternalInterfaceMaximumNodes,
                                                     XIUModelManager,
                                                     XIUExternalInterfaceDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        XIUExternalInterface();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static XIUExternalInterfaceNodeRecord::BindingSection& Binding();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static XIUExternalInterfaceNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static XIUExternalInterfaceNodeRecord::ParametersSection& Parameters();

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
        XIUExternalInterfaceNodeRecord _nodeRecord;

    };

}
// namespace AVX3
