/// SDUConsole-specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "ConsoleModelManager.h"
#include "SDUConsoleInputMap.h"
#include "ADCInput.h"
#include "InputButton.h"
#include "AVX3NodeRecords/SDUConsoleNodeRecord.h"
#include "Generated/SDUConsoleDiagnostics.h"


namespace AVX3
{

    // Types
    class SDUConsole : public FollowerNode<SingleNetworkMaximumNodes, ConsoleModelManager, SDUConsoleDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        SDUConsole();

        /// Function to determine if a particular SDU button is OK (not Stuck and not Unknown) based
        /// on the physical button.
        ///
        /// @param   sduButton The SDU button of the button to check
        ///
        /// @return  True if button is IsUp, IsNotFitted, IsPressed or IsHeld.
        ///          False otherwise.
        ///
        static bool ButtonIsOk( SDUConsoleInputMap::SDUButton sduButton )
        {
            auto* pbutton = _buttons.ItemIfExists( sduButton );
            return ( pbutton != nullptr ) ? pbutton->ButtonIsOk() : false;
        }

        /// @see Node::NetworkStackDependentInit
        ///
        void NetworkStackDependentInit() override;

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUConsoleNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUConsoleNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUConsoleNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static SDUConsoleNodeRecord::ParametersSection& Parameters();

        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function )
        ///
        static void HandleSystemModelUpdated();

        /// Re-initialise internal variables from the current Parameters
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

        // ADC Inputs
        static ADCInput _adcInputs[SDUConsoleInputMap::ADCInputCount];

        // Button Inputs
        static HamJet::RTE::Collections::ReferenceVector<Button, SDUConsoleInputMap::ButtonCount> _buttons;

        /// Node Record
        SDUConsoleNodeRecord _nodeRecord;

    };

}
// namespace AVX3
