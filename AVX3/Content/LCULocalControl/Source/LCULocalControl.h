/// LCULocalControl specific HMI
///

#pragma once

// Includes
#include "Node.h"
#include "LCULocalControlInputMap.h"
#include "ADCInput.h"
#include "InputButton.h"
#include "LCULocalControlModelManager.h"
#include "AVX3NodeRecords/LCULocalControlNodeRecord.h"
#include "Generated/LCULocalControlDiagnostics.h"
#include "LCULocalControlIndicatorMap.h"
#include "PWMIndicator.h"
#include "TrackbarIndicator.h"
#include "HJNetworkComms/NetworkService.h"


namespace AVX3
{
    // Types
    class LCULocalControl : public FollowerNode<DualNetworkMaximumNodes,
                                                LCULocalControlModelManager,
                                                LCULocalControlDiagnostics>
    {
    public:
        /// Initialise the Hardware on this node
        ///
        LCULocalControl();

        /// Function to determine if a particular button is ok (not Stuck and not Unknown)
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
        static LCULocalControlNodeRecord::BindingSection& Binding();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static LCULocalControlNodeRecord::ContextSection& Context();

        /// Get a reference to the Parameters Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static LCULocalControlNodeRecord::ParametersSection& Parameters();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static LCULocalControlNodeRecord::ConfigurationSection& Configuration();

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

        /// ADC Inputs
        static ADCInput _adcInputs[LCULocalControlInputMap::ADCInputCount];

        /// Button Inputs
        static HamJet::RTE::Collections::ReferenceVector<Button, LCULocalControlInputMap::ButtonCount> _buttons;

        /// Node Record
        LCULocalControlNodeRecord _nodeRecord;

    };

}
// namespace AVX3
