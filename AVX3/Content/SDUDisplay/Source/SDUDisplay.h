/// SDUDisplay-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "DisplayModelManager.h"
#include "BacklightIndicator.h"
#include "AVX3NodeRecords/SDUDisplayNodeRecord.h"
#include "Generated/SDUDisplayDiagnostics.h"
#include "HJProtocol/Protocol.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"


namespace AVX3
{
    // Types
    class SDUDisplay : public FollowerNode<DualNetworkMaximumNodes, DisplayModelManager, SDUDisplayDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        SDUDisplay();

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Get a pointer to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUDisplayNodeRecord::BindingSection& Binding();

        /// Get a pointer to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUDisplayNodeRecord::ConfigurationSection& Configuration();

        /// Get a pointer to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUDisplayNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUDisplayNodeRecord::ParametersSection& Parameters();

        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function )
        ///
        static void HandleSystemModelUpdated();

        /// @attribute Handler(AreaIlluminationUpdated, Function)
        ///
        static void HandleAreaIlluminationUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Tick used to check if we have seen any programming boot message recently
        ///
        /// @attribute Handler(CommandTick, 1000)
        ///
        static void Tick();

        /// This is an EXTRA Handler for 'BootMessage' parameter group.
        /// The Linux SDUDisplay has a special unlock key to enable Wi-Fi with a fixed passkey (the lower 4 digits
        /// of the unit GUID mashed with the private algorithm).
        /// The purpose of this is for automated programming and testing of an SDUCom distribution over Wi-Fi.
        /// PENDING: This is a security hole so this should be reviewed for inclusion before releasing software to production!
        ///
        /// @attribute Handler(CommandPG, HamJet::Protocols::HJProtocol::PGNumber::PGNBootMessage)
        ///
        static void HandleBootMessage( HamJet::Protocols::HJProtocol::BootMessage& message,
                                       HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                       HamJet::Protocols::ISO11783Protocol::Address sourceAddress );

        static const bool AllowWifiBackdoor = true;

        /// The Linux SDUDisplay has a special unlock key to enable Wi-Fi with a fixed passkey (the lower 5 digits
        /// of the unit GUID mashed with the private algorithm).
        /// The purpose of this is for automated programming and testing of an SDUCom distribution over Wi-Fi.
        /// PENDING: This is a security hole so this should be reviewed for inclusion before releasing software to production!
        /// Key is 5 ASCII readable bytes.
        /// "WIFI N(able)"
        static constexpr char SDUWifiBackdoorKey[] = "WIFIN";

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

        /// Indicators
        BacklightIndicator _backlight;

        /// Node Record
        SDUDisplayNodeRecord _nodeRecord;

        // Set to 20 seconds, this is to give the SDU console enough time to reboot and
        // start passing boot message though
        static constexpr uint32_t _CheckForProgrammingTime = 20000;
        static HamJet::RTE::Timing::ExpiryTimer _checkForProgrammingTimer;

    };

}
