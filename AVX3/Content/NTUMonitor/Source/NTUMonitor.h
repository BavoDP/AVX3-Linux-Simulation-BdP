/// NTUMonitor-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "NTUMonitorUnitHeap.h"
#include "AVX3NodeRecords/NTUMonitorNodeRecord.h"
#include "BusStatus.h"

#include "HJNetworkComms/NetworkPort.h"

namespace AVX3
{
    // Types
    class NTUMonitor : public InfrastructureNode<DualNetworkMaximumNodes, NTUMonitorUnitHeap>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        NTUMonitor();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static NTUMonitorNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static NTUMonitorNodeRecord::ContextSection& Context();

        /// Get a reference to the Expected Units Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static NTUMonitorNodeRecord::ExpectedUnitsSection& ExpectedUnits();

        static uint8_t GetCrossBusAddresses( BusStatus::AddressArray& recordedAddresses );

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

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
        NTUMonitorNodeRecord _nodeRecord;

    };

}
// namespace AVX3
