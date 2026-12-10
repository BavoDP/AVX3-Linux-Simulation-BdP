/// BIUConsole-specific HMI
///

#pragma once

// Includes
#include <stdint.h>

#include "Node.h"
#include "BIUModelManager.h"
#include "BIUConsoleInputMap.h"
#include "PWMIndicator.h"
#include "TrackbarIndicator.h"
#include "ADCInput.h"
#include "InputButton.h"
#include "AVX3NodeRecords/BIUConsoleNodeRecord.h"
#include "Generated/BIUConsoleDiagnostics.h"

#include "HJNetworkComms/NetworkPort.h"
#include "ISO11783Protocol/Protocol.h"

namespace AVX3
{
    // Types
    class BIUConsole : public FollowerNode<BackupNetworkMaximumNodes, BIUModelManager, BIUConsoleDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        BIUConsole();

        /// Function to determine if a particular button is OK (not Stuck and not Unknown)
        ///
        /// @param   function  The function of the button to check
        ///
        /// @return  True if is IsUp, IsNotFitted, IsPressed or IsHeld. False otherwise.
        ///
        static bool ButtonIsOk( Button::Function function )
        {
            return Button::ButtonIsOk( _buttons, function );
        }

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static BIUConsoleNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static BIUConsoleNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static BIUConsoleNodeRecord::ContextSection& Context();

        /// @attribute Handler(CommandPG, HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupAvailabilityIndication)
        ///
        static void HandleBackupAvailabilityIndicationMessage(HamJet::Protocols::AVX3Protocol::BackupAvailabilityIndication& message,
                                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                              HamJet::Protocols::ISO11783Protocol::Address sourceAddress);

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

        /// ADC Inputs
        static ADCInput _adcInputs[BIUConsoleInputMap::ADCInputCount];

        /// Button Inputs
        static HamJet::RTE::Collections::ReferenceVector<Button, BIUConsoleInputMap::ButtonCount> _buttons;

        /// Node Record
        BIUConsoleNodeRecord _nodeRecord;

    };

}
// namespace AVX3
