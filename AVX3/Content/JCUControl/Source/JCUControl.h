/// JCUControl-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "JetControlModelManager.h"
#include "AVX3NodeRecords/JCUControlNodeRecord.h"
#include "Generated/JCUControlDiagnostics.h"


namespace AVX3
{
    // Types
    class JCUControl : public FollowerNode<SingleNetworkMaximumNodes, JetControlModelManager, JCUControlDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        JCUControl();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static JCUControlNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static JCUControlNodeRecord::ConfigurationSection& Configuration();

        /// Get a pointer to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static JCUControlNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static JCUControlNodeRecord::ParametersSection& Parameters();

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
        JCUControlNodeRecord _nodeRecord;

    };

}
// namespace AVX3
