/// ESIUControlInterface-specific HMI
///

#pragma once

// Includes
#include "AVX3NodeRecords/ESIUControlInterfaceNodeRecord.h"

#include "Generated/ESIUControlInterfaceDiagnostics.h"
#include "Node.h"

#include "ESIUControlInterfaceModelManager.h"
#include "ElectricalSystemManager.h"
#include "DanfossElectricalSystemManager.h"
#include "XCPElectricalSystemManager.h"


namespace AVX3
{
    // Types
    class ESIUControlInterface : public FollowerNode<DualNetworkMaximumNodes,
                                                   ESIUControlInterfaceModelManager,
                                                   ESIUControlInterfaceDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        ESIUControlInterface();

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ESIUControlInterfaceNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ESIUControlInterfaceNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ESIUControlInterfaceNodeRecord::ParametersSection& Parameters();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static ESIUControlInterfaceNodeRecord::ContextSection& Context();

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

        /// @see Node::SystemConstraintsExceededImplementation
        ///
        /// This Node has extra System Models for the various Electrical Interfaces, which have their own constraints that can be exceeded.
        ///
        bool SystemConstraintsExceededImplementation() override;


    private:
        /// @see Node::HandleNewNodeRecord
        ///
        void HandleNewNodeRecord() override;

        /// Node Record
        ESIUControlInterfaceNodeRecord _nodeRecord;

    };

}
// namespace AVX3
