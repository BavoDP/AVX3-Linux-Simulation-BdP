/// CIUConsole-specific HMI
///

#pragma once

// Includes
#include <stdint.h>

#include "Node.h"
#include "CIUModelManager.h"
#include "InputButton.h"
#include "ADCInput.h"
#include "CIUConsoleInputMap.h"
#include "AVX3NodeRecords/CIUConsoleNodeRecord.h"
#include "Generated/CIUConsoleDiagnostics.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"


namespace AVX3
{
    // Types
    class CIUConsole : public FollowerNode<SingleNetworkMaximumNodes, CIUModelManager, CIUConsoleDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        CIUConsole();

        /// Function to determine if a particular button is OK (not Stuck and not Unknown)
        ///
        /// @param   ciuButton  The CIU button to check
        ///
        /// @return  True if is IsUp, IsNotFitted, IsPressed or IsHeld. False otherwise.
        ///
        static bool ButtonIsOk( CIUConsoleInputMap::CIUButton ciuButton )
        {
            return (ciuButton < CIUConsoleInputMap::CIUButton::ButtonCount ) ? _buttons[ciuButton].ButtonIsOk() : false;
        }

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static CIUConsoleNodeRecord::BindingSection& Binding();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static CIUConsoleNodeRecord::ConfigurationSection& Configuration();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static CIUConsoleNodeRecord::ContextSection& Context();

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
        static ADCInput _adcInputs[CIUConsoleInputMap::ADCInputCount];

        /// Button Inputs
        static InputButton _buttons[CIUConsoleInputMap::ButtonCount];

        /// Node Record
        CIUConsoleNodeRecord _nodeRecord;

        /// Local Context
        HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext _localContext;
    };

}
// namespace AVX3
