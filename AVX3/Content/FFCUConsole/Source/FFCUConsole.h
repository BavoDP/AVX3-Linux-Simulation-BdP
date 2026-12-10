/// FFCUConsole-specific Node application
///

#pragma once

// Includes
#include "FFCUModelManager.h"
#include "FFCUConsoleInputMap.h"
#include "Generated/FFCUConsoleDiagnostics.h"

#include "Node.h"
#include "InputButton.h"
#include "OperatingConditionManager.h"

#include "AVX3NodeRecords/FFCUConsoleNodeRecord.h"
#include "AVX3SystemModel/Layout/RemoteController.h"


namespace AVX3
{
    // Types

    class FFCUConsole : public FollowerNode<SingleNetworkMaximumNodes, FFCUModelManager, FFCUConsoleDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        FFCUConsole();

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
        static FFCUConsoleNodeRecord::BindingSection& Binding();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static FFCUConsoleNodeRecord::ContextSection& Context();

        /// @attribute Handler(InControlSetUpdated, Function)
        ///
        static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

        static bool ThisStationIsInControl() { return _thisStationIsInControl; }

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

        /// Button Inputs
        static HamJet::RTE::Collections::ReferenceVector<Button, FFCUConsoleInputMap::ButtonCount> _buttons;
        static inline bool _thisStationIsInControl;

        /// Node Record
        FFCUConsoleNodeRecord _nodeRecord;

    };

}
// namespace AVX3
