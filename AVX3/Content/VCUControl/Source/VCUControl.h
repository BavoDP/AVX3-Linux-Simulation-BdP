/// VCUControl-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "RemoteModelManager.h"
#include "ExtensionFrameFilters.h"
#include "BusStatus.h"
#include "AVX3NodeRecords/VCUControlNodeRecord.h"
#include "Generated/VCUControlDiagnostics.h"

#include "HJNetworkComms/NetworkPort.h"


namespace AVX3
{
    // Types
    class VCUControl : public LeaderNode<DualNetworkMaximumNodes,
                                         RemoteModelManager,
                                         VCUControlDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        VCUControl();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static VCUControlNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static VCUControlNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static VCUControlNodeRecord::ParametersSection& Parameters();

        /// Get a reference to the SystemRingBusCrossSegmentUnits Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static VCUControlNodeRecord::SystemRingBusCrossSegmentUnitsSection& SystemRingBusCrossSegmentUnits();

        static uint8_t GetSystemRingBusAddresses( BusStatus::AddressArray& recordedAddresses );

        static uint8_t GetExtensionBusAddresses( BusStatus::AddressArray& recordedAddresses );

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
        /// VCUControl specific function to determine whether the node is overrideable or not
        static bool IsOverrideable();
        static const HamJet::RTE::Patterns::Function<bool> _IsOverrideableFunction;

        /// Node Record
        VCUControlNodeRecord _nodeRecord;


    };

}
// namespace AVX3
