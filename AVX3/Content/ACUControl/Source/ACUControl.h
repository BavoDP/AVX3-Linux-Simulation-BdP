/// ACUControl-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "ACUModelManager.h"
#include "AVX3NodeRecords/ACUControlNodeRecord.h"
#include "Generated/ACUControlDiagnostics.h"


namespace AVX3
{
    // Types
    class ACUControl : public FollowerNode<DualNetworkMaximumNodes, ACUModelManager, ACUControlDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        ACUControl();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ACUControlNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ACUControlNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ACUControlNodeRecord::ParametersSection& Parameters();

        /// Get a pointer to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ACUControlNodeRecord::ContextSection& Context();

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

        /// @see Node::HandleNewNodeRecord
        ///
        void HandleNewNodeRecord() override;

    private:
        /// Node Record
        ACUControlNodeRecord _nodeRecord;

    };

}
// namespace AVX3
