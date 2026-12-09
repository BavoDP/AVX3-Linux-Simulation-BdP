/// Local Demand Controller
///
/// Static class to handle Button presses on the Local Control Panel,
/// PropulsionFeedback messages from the PCUPropulsionLine
/// and generate LocalPropulsionDemand messages
///
/// Periodically sends LocalPropulsionDemand messages.
///
///

#pragma once

//Includes
#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"
#include "AVX3SystemModel/SystemModel.h"
#include "HJNetworkComms/NetworkPort.h"
#include "RateLimitedSender.h"
#include "ControlPanel.h"

namespace AVX3
{
    class LocalDemandController
    {
    public:
        /// @attribute Handler(SystemNetwork0Established, Function)
        ///
        static void HandleSystemNetwork0Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// @attribute Handler(SystemNetwork1Established, Function)
        ///
        static void HandleSystemNetwork1Established( HamJet::Comms::Network::NetworkPortReference networkReference );

        /// Handle the System Model being updated
        ///
        /// @attribute Handler(SystemModelUpdated, Function )
        ///
        static void HandleSystemModelUpdated();

        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Handle the Control Panel Inc-Dec button events
        ///
        /// @attribute Handler(ControlPanelIncDecButtonEvent, Function)
        ///
        static void HandleControlPanelIncDecButtonEvent( HamJet::Types::HJTypes::ButtonEvent steeringIncrementButtonEvent,
                                                         HamJet::Types::HJTypes::ButtonEvent steeringDecrementButtonEvent,
                                                         HamJet::Types::HJTypes::ButtonEvent reverseIncrementButtonEvent,
                                                         HamJet::Types::HJTypes::ButtonEvent reverseDecrementButtonEvent,
                                                         HamJet::Types::HJTypes::ButtonEvent rpmIncrementButtonEvent,
                                                         HamJet::Types::HJTypes::ButtonState rpmIncrementButtonState,
                                                         HamJet::Types::HJTypes::ButtonEvent rpmDecrementButtonEvent,
                                                         HamJet::Types::HJTypes::ButtonState rpmDecrementButtonState );

        /// Handle Gearbox button events
        ///
        /// @attribute Handler(ControlPanelGearboxButtonEvent, Function)
        ///
        static void HandleControlPanelGearboxButtonEvent( HamJet::Types::HJTypes::ButtonEvent buttonEvent );

        /// Handle Requesting Local changes
        ///
        /// @attribute Handler(RequestingLocalChanged, Function)
        ///
        static void HandleRequestingLocalChanged();

        /// Handle PropulsionLineModeUpdated function.
        ///
        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );


        /// Handle ControlShaftEngagementFeedbackUpdated function.
        ///
        /// @attribute Handler(ControlShaftEngagementFeedbackUpdated, Function)
        ///
        static void HandleControlShaftEngagementFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// HandlePowertrainOutputUpdated function.
        ///
        /// @attribute Handler(PowertrainOutputUpdated, Function)
        ///
        static void HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(GearboxDemandSTMSignal, Function)
        ///
        static void HandleGearboxDemandStateSignal( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                    AVX3::GearboxDemandSTM::Signal signal );

        /// Tick the state machine along. Required so that the ExpiryTimers are checked.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// Get the Local Gearbox Demand
        ///
        static HamJet::Types::HJTypes::GearboxState GearboxDemand();

        static ControlPanel& LocalControlPanel() { return _controlPanel; }

    private:
        static const bool _Trace = false;

        LocalDemandController() = delete;

        /// Notify other classes that the Gearbox Demand has changed.
        ///
        /// @attribute Trigger(GearboxDemandChanged, Function)
        ///
        static void GearboxDemandChanged();

        /// Send a LocalDemand message to the System Networks.
        ///
        static void SendLocalDemand();

        // Networks
        static HamJet::Comms::Network::NetworkPortReference _systemNetwork0Reference;
        static HamJet::Comms::Network::NetworkPortReference _systemNetwork1Reference;

        // Control Panel Demands
        static GearboxDemandSTM _gearboxDemandStateMachine;
        static ControlPanel _controlPanel;
        static HamJet::Types::AVX3Types::PropulsionLineMode _propulsionLineMode;

        static bool _localDemandPending;
    };

} // namespace AVX3
