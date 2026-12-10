/// DPIUExternalInterface-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "DPIUModelManager.h"
#include "AVX3NodeRecords/DPIUExternalInterfaceNodeRecord.h"
#include "Generated/DPIUExternalInterfaceDiagnostics.h"


namespace AVX3
{
    // Types
    class DPIUExternalInterface : public FollowerNode<SingleNetworkMaximumNodes, DPIUModelManager, DPIUExternalInterfaceDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        DPIUExternalInterface();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static DPIUExternalInterfaceNodeRecord::BindingSection& Binding();

        // PENDING: DP: TBD!!!
        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        //static DPIUExternalInterfaceNodeRecord::ConfigurationSection& Configuration();

        /// Get a pointer to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static DPIUExternalInterfaceNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static DPIUExternalInterfaceNodeRecord::ParametersSection& Parameters();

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
        DPIUExternalInterfaceNodeRecord _nodeRecord;

    };

}
// namespace AVX3
