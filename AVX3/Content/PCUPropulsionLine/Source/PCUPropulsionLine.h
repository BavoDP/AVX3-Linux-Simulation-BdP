/// PCUPropulsionLine-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "PropulsionLineModelManager.h"
#include "BusStatus.h"
#include "RecordedAddressesReporter.h"
#include "AVX3NodeRecords/PCUPropulsionLineNodeRecord.h"
#include "Generated/PCUPropulsionLineDiagnostics.h"

#include "HJNetworkComms/NetworkService.h"
#include "AVX3Types/Types.h"


namespace AVX3
{
    // Types
    class PCUPropulsionLine : public LeaderNode<SingleNetworkMaximumNodes, PropulsionLineModelManager,
                                                PCUPropulsionLineDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        PCUPropulsionLine();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCUPropulsionLineNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCUPropulsionLineNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCUPropulsionLineNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static PCUPropulsionLineNodeRecord::ParametersSection& Parameters();

        static uint8_t GetPropulsionLineBusAddresses( BusStatus::AddressArray& recordedAddresses );

        static uint8_t GetLocalBusAddresses( BusStatus::AddressArray& recordedAddresses );

        /// Checks to see if there are multiple JCUs or multiple PCUs with the same propulsion-line location.
        /// Returns true if there is, false otherwise.
        /// Must be called in the CommandTask context (see NodeTracker::Nodes())
        ///
        static bool CheckDuplicatePropulsionLineLocation();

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

        /// @see Node::HandleNewNodeRecord
        ///
        void HandleNewNodeRecord() override;

    private:
        /// Determine whether the PCUPropulsionLineNode is override-able or not.
        static bool IsOverrideable();
        static const HamJet::RTE::Patterns::Function<bool> _IsOverrideableFunction;

        /// Node Record
        PCUPropulsionLineNodeRecord _nodeRecord;

    };

}
// namespace AVX3
