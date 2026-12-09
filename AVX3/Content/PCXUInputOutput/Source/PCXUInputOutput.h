/// PCXUInputOutput-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "PCXUModelManager.h"
#include "AVX3NodeRecords/PCXUInputOutputNodeRecord.h"
#include "Generated/PCXUInputOutputDiagnostics.h"


namespace AVX3
{
    // Types
    class PCXUInputOutput : public FollowerNode<SingleNetworkMaximumNodes, PCXUModelManager, PCXUInputOutputDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        PCXUInputOutput();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCXUInputOutputNodeRecord::BindingSection& Binding();

        // PENDING: FiFi: TBD!!!
        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        //static PCXUInputOutputNodeRecord::ConfigurationSection& Configuration();

        /// Get a pointer to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCXUInputOutputNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCXUInputOutputNodeRecord::ParametersSection& Parameters();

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
        PCXUInputOutputNodeRecord _nodeRecord;

    };

}
// namespace AVX3
