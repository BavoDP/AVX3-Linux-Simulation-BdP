/// Manages the mode and RPM or Power or Torque of the electric machines.
/// interfaced by the electrical system interface
///

#pragma once

#include <stdint.h>

#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3SystemModel/Layout/Source/UpdatableSource.h"

#include "NMEA2000Protocol/Protocol.h"

#include "DanfossElectricMachineInterface.h"
#include "ElectricMachineController.h"
#include "HJECSElectricMachineInterface.h"
#include "OperatingConditionSTM.h"
#include "XCPElectricMachineInterface.h"

namespace AVX3
{

    class ElectricMachineManager
    {
    public:
        /// Handle the System Model being updated. We use this to re-initialise
        /// rather than NewParametersLoaded as we need the SystemModel to know what
        /// electric machines we need to interface with. We rely on this being called *after*
        /// NewParametersLoaded.
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// Handle when the PropulsionOutput is updated
        ///
        /// @attribute Handler(ElectricMachineOutputUpdated, Function)
        ///
        static void HandleElectricMachineOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Manually command the Electric Machine Output
        /// Only obeyed when stopped
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricMachineOutput)
        ///
        static bool HandleElectricMachineOutputCommand(
            const HamJet::Protocols::AVX3Protocol::ElectricMachineOutputParameterPairs& fields,
            HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handler for changes to the Operating Condition to clear any commands on existing Stopped
        ///
        /// @param psignallingSTM    Pointer to the OperatingConditionSTM
        /// @param previous          The previous state of the state machine
        /// @param current           The current (new) state of the state machine
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

        /// @attribute Handler(AllInternalNetworksEstablished, Function)
        ///
        static void HandleAllInternalNetworksEstablished( HamJet::Comms::Network::NetworkPortReference networkReference );


        /// Send the feedback message(s).
        /// ALWAYS send at 100 ms period when we are Bound.
        ///
        /// @attribute Handler(SyncInputAndFeedback, Function)
        ///
        static void SendFeedback();

        /// Tick the manager - check for command expiries and check for uncommanded drop-outs,
        /// and tick the interfaces
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();
        static_assert( ElectricMachineInterface::ExpectedTickRate == 100 );

        static bool RPMChangedUnexpectedly( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static bool RPMNotFollowingUp( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static bool RPMUnknown( HamJet::Types::HJTypes::PropulsionLineLocation location );

        static bool PowerChangedUnexpectedly( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static bool PowerNotFollowingUp( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static bool PowerUnknown( HamJet::Types::HJTypes::PropulsionLineLocation location );

        static bool TorqueChangedUnexpectedly( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static bool TorqueNotFollowingUp( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static bool TorqueUnknown( HamJet::Types::HJTypes::PropulsionLineLocation location );

        static bool ModeUnknown( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Did the electric machine unexpectedly change mode?
        /// If present, these get cleared when the mode feedback matches the command
        /// again, or the electric machine unexpectedly changed mode again
        ///
        static bool EnteredModeUnexpectedly( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                             HamJet::Types::HJTypes::ElectricMachineMode mode );

        /// Did the electric machine fail to follow up on a mode change within a reasonable time?
        /// If present, these get cleared when the mode command changes again, or the electric machine follows up
        ///
        static bool FailedToEnterMode( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                       HamJet::Types::HJTypes::ElectricMachineMode mode );

        /// @see ElectricMachineController::PowerLimitIsReducingRPM
        ///
        static bool PowerLimitIsReducingRPM( HamJet::Types::HJTypes::PropulsionLineLocation location );

    private:
        static constexpr bool _Trace = false;

        /// @attribute Trigger(ElectricMachineModeOutputUpdated, Function)
        ///
        static void ElectricMachineModeOutputUpdated( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                      HamJet::Types::HJTypes::ElectricMachineMode currentMode );

        static constexpr bool IsAllowedOutputMode( HamJet::Types::HJTypes::ElectricMachineMode mode );

        using ElectricMachineInterfaceBuilder = HamJet::Data::Utilities::Builder<ElectricMachineInterface,
            DanfossElectricMachineInterface, HJECSElectricMachineInterface, XCPElectricMachineInterface, XCPElectricMachineInterfaceFlagBased>;

        struct PropulsionLineData
        {
        public:
            void Init( HamJet::Types::HJTypes::ElectricalSystemInterfaceType interfaceType,
                       HamJet::Types::HJTypes::PropulsionLineLocation location,
                       ElectricMachineController::AvailableElectricMachineModesFunctor& availableElectricMachineModes );

            void Reset();

            bool IsInitialised() { return _controller.has_value(); }

            /// Get the Controller. MUST check IsInitialised first (or be sure the instance is initialised!)
            ElectricMachineController& Controller() { return _controller.value(); }

        private:
            std::optional<ElectricMachineController> _controller;

            // We hold this here rather than as a member of the ElectricMachineController because
            // that means ElectricMachineController doesn't need to know about the concrete implementations
            // of ElectricMachineInterface which makes it easier to inject mocks for unit testing.
            ElectricMachineInterfaceBuilder _electricMachineInterface{};
        };
        static inline HamJet::Models::System::PropulsionLineSpecific<PropulsionLineData> _propulsionLines{};

        static inline HamJet::Comms::Network::NetworkPortReference _networkReference{ HamJet::Comms::Network::NoNetwork };
    };

}
