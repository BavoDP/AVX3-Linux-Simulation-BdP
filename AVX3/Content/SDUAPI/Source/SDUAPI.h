/// SDUAPI-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "APIModelManager.h"
#include "AVX3NodeRecords/SDUAPINodeRecord.h"
#include "Generated/SDUAPIDiagnostics.h"


namespace AVX3
{
    // Types
    class SDUAPI : public FollowerNode<DualNetworkMaximumNodes, APIModelManager, SDUAPIDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        SDUAPI();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUAPINodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUAPINodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUAPINodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUAPINodeRecord::ParametersSection& Parameters();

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
        SDUAPINodeRecord _nodeRecord;

    };

}
// namespace AVX3
