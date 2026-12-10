/// HRIURemoteInterface-specific Node application
///

#pragma once

// Includes
#include "Node.h"
#include "HRUModelManager.h"
#include "ExternalButton.h"
#include "RecordedAddressesReporter.h"
#include "AVX3NodeRecords/HRIURemoteInterfaceNodeRecord.h"
#include "Generated/HRIURemoteInterfaceDiagnostics.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"


namespace AVX3
{
    // Types

    enum class SwitchID
    {
        HRJUPluggedIn = 0,
        Count
    };


    class HRIURemoteInterface : public FollowerNode<SingleNetworkMaximumNodes, HRUModelManager, HRIURemoteInterfaceDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        HRIURemoteInterface();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static HRIURemoteInterfaceNodeRecord::BindingSection& Binding();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static HRIURemoteInterfaceNodeRecord::ContextSection& Context();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static HRIURemoteInterfaceNodeRecord::ConfigurationSection & Configuration();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static HRIURemoteInterfaceNodeRecord::ParametersSection& Parameters();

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

        static bool GetRecordedAddresses( HamJet::Drivers::HWMap::CANPort port,
                                          uint8_t portIndex,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                          RecordedAddressesReporter::AddressArray& recordedAddresses,
                                          uint8_t& recordedAddressesCount );

        /// Node Record
        HRIURemoteInterfaceNodeRecord _nodeRecord;

        /// Local Context
        HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext _localContext;

        // Note that as we have different consumers of the buttons, we create a few different "views" of the same underlying objects.
        // Firstly, we need a vector of all the ExternalButtons, which gives the RemoteInterfaceManager access to the Set function.
        static constexpr uint32_t _ExternalButtonCount = 3;
        static HamJet::RTE::Collections::ReferenceVector<ExternalButton, _ExternalButtonCount> _allButtons;

        // Secondly, we create another view for the Axis and Button Monitors, which is based on references to Buttons.
        static constexpr uint32_t _OtherButtonCount = _ExternalButtonCount - 1;
        static HamJet::RTE::Collections::ReferenceVector<Button, _OtherButtonCount> _otherButtons;

    };

}
// namespace AVX3
