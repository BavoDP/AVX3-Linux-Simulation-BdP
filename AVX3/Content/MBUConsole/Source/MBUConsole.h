/// MBUConsole-specific HMI
///

#pragma once

// Includes
#include <stdint.h>

#include "Node.h"
#include "MBUModelManager.h"
#include "InputButton.h"
#include "ADCInput.h"
#include "GPIOInput.h"
#include "MBUConsoleInputMap.h"
#include "AVX3NodeRecords/MBUConsoleNodeRecord.h"
#include "Generated/MBUConsoleDiagnostics.h"
#include "AVX3SystemModel/Layout/ControlSetContext.h"
#include "RatiometricADCAxis.h"


namespace AVX3
{
    // Types
    class MBUConsole : public FollowerNode<SingleNetworkMaximumNodes, MBUModelManager, MBUConsoleDiagnostics>
    {
    public:
        /// Initialise node specific behaviour and HMI
        ///
        MBUConsole();

        /// Function to determine if a particular ADC button is OK (not Stuck and not Unknown)
        ///
        /// @param   function  The function to check
        ///
        /// @return  True if is IsUp, IsNotFitted, IsPressed or IsHeld. False otherwise.
        ///
        static bool ButtonIsOk( Button::Function function )
        {
            if ( function == Button::Function::TakeControl )
            {
                // Note that if the TakeControlButton is NotFitted, then it will remain default-initialised, which will return "OK".
                return _takeControlButton.ButtonIsOk();
            }
            else
            {
                return Button::ButtonIsOk( _otherButtons, function );
            }
        }

        /// Get a reference to the Binding Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static MBUConsoleNodeRecord::BindingSection& Binding();

        /// Get a reference to the Context Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static MBUConsoleNodeRecord::ContextSection& Context();

        /// Get a reference to the Configuration Section of this node's NodeRecord.
        /// CAUTION: Will TRACE_ASSERT if no valid Node Record exists,
        /// check NodeRecordExists before use.
        ///
        static MBUConsoleNodeRecord::ConfigurationSection & Configuration();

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

        /// Hardware Inputs
        static ADCInput _adcInputs[MBUConsoleInputMap::ADCInputCount];
        static GPIOInput _gpioInputs[MBUConsoleInputMap::GPIOInputCount];

        /// Button Inputs. Note that the buttons vector holds BOTH the ADC Buttons and the GPIOButtons, one after the other
        static InputButton _takeControlButton;
        static HamJet::RTE::Collections::ReferenceVector<Button,
            (uint32_t)MBUConsoleInputMap::ADCButtonCount + (uint32_t)MBUConsoleInputMap::GPIOButtonCount - 1> _otherButtons;

        /// Node Record
        MBUConsoleNodeRecord _nodeRecord;

        /// Local Context
        HamJet::Models::SystemModels::AVX3::ExtendedControlSetContext _localContext;

    };

}
// namespace AVX3
