/// PCUBackupControl-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "BackupModelManager.h"
#include "RecordedAddressesReporter.h"
#include "AVX3NodeRecords/PCUBackupControlNodeRecord.h"
#include "Generated/PCUBackupControlDiagnostics.h"

#include "HJNetworkComms/NetworkService.h"


namespace AVX3
{
    // Types
    class PCUBackupControl : public LeaderNode<DualNetworkMaximumNodes,
                                               BackupModelManager,
                                               PCUBackupControlDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        PCUBackupControl();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCUBackupControlNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCUBackupControlNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCUBackupControlNodeRecord::ParametersSection& Parameters();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCUBackupControlNodeRecord::ContextSection& Context();

        static bool GetRecordedAddresses( HamJet::Drivers::HWMap::CANPort port,
                                          uint8_t portIndex,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                          RecordedAddressesReporter::AddressArray& recordedAddresses,
                                          uint8_t& recordedAddressesCount );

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
        PCUBackupControlNodeRecord _nodeRecord;

    };

}
// namespace AVX3
