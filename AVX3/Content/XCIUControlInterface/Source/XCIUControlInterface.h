/// XCIUControlInterface-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "XCIUControlInterfaceModelManager.h"
#include "AVX3NodeRecords/XCIUControlInterfaceNodeRecord.h"
#include "Generated/XCIUControlInterfaceDiagnostics.h"


namespace AVX3
{
    // Types
    class XCIUControlInterface : public FollowerNode<DualNetworkMaximumNodes,
                                                     XCIUControlInterfaceModelManager,
                                                     XCIUControlInterfaceDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        XCIUControlInterface();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists - check NodeRecordExists before use.
        ///
        static XCIUControlInterfaceNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists - check NodeRecordExists before use.
        ///
        static XCIUControlInterfaceNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists - check NodeRecordExists before use.
        ///
        static XCIUControlInterfaceNodeRecord::ParametersSection& Parameters();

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
        XCIUControlInterfaceNodeRecord _nodeRecord;

    };

}
// namespace AVX3
