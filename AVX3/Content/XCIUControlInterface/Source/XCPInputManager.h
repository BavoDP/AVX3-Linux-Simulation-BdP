/// Manages the XCP messages that come IN from the J1939/ISO11783 External Network relating to
/// a full External Control Station.
///
/// From '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
///     External control is assumed to be lost if no [in-range] control messages are received for that function for five seconds.
///     Loss of control is handled by stopping in the current position for steering and reverse, staying in the current gear for the gearbox, and
///     returning to idle for throttle.
///     Control loss on one function does not propagate to other functions. For example, engine control will continue if steering control
///     disappears but engine demand remains.
///
///     An invalid signal shall be ignored for steering, reverse, and transmission demands.
///     An invalid signal will cause an immediate throttle shutdown to idle for any throttle demands.
///
///     Any invalid signal will prevent transfer to external control.
///
///     The system will automatically unlock on loss of all external control.
///
/// NOTE that contrary to '86218_b HamiltonJet External Control Protocol' : 3.9.2 Transfer Demand, attempts to Take Control via XCP are
/// implemented as "Rising-edge triggered" rather than "Level triggered". I.e. - if an interlock stops control from transferring,
/// the external system will need to toggle the 'In Control' field to gain control once the interlock clears.
///
/// See also: 'JACM XCI integration (version 0.6)' : 2.1 State Diagram
///
/// From 'JACM XCI integration (version 0.6)' : 2.5.31 Station Keeping Enable (520311) + 2.5.32 Virtual Anchor Enable (520312)
///     Once in this mode:
///         (a) The JETanchor Demand( PGN 65307 ) must continually be transmitted with this SPN enabled for the system to remain in
///             [virtual anchor / station keeping] mode and if no JETanchor demand PGN is received for five seconds the XCI will return to normal
///             steering / reverse and throttle controls.
///
/// PENDING:(WLF:) [NEXT-ToDo] - Make this configurable between Fail-Safe (Fail to Idle) / Fail-Set (Fail to Maintain) / Fail-SK (Station Keep)
/// Refer: "\\HAMCTL\Information Libraries\Activities Library\Asset Activities\Control Systems\AVX3\Development\Design\2021-02 XCP in AVX\Work\References\MECS XCP Application notes.pdf"
///

#pragma once

// Includes
#include "XCProtocol/Protocol.h"
#include "TransfluidSystemModel/CommandStation.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "HJNetworkComms/NetworkPort.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Timing/ExpiryTimer.h"

#include "RateLimitedSender.h"
#include "OperatingConditionSTM.h"
#include "VirtualButton.h"


// Defines

// Types

namespace AVX3
{

    /// Manages the XCP messages that come IN from the J1939/ISO11783 External Network.
    ///
    class XCPInputManager
    {
    public:

        /// Handle the System Model being updated by an attempt to load a NodeRecord
        /// @attribute Handler(SystemModelUpdated, Function)
        static void HandleSystemModelUpdated();

        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

        // ===== "Receive"-triggered 'Handle' Functions =====

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNVesselThrustDemand)
        static void HandleVesselThrustDemand( const HamJet::Protocols::XCProtocol::VesselThrustDemand& message,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNWaterjetSteeringDemand)
        static void HandleSteeringDemand( const HamJet::Protocols::XCProtocol::WaterjetSteeringDemand& message,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNWaterjetReverseDemand)
        static void HandleReverseDemand( const HamJet::Protocols::XCProtocol::WaterjetReverseDemand& message,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNEngineDemand)
        static void HandleEngineDemand( const HamJet::Protocols::XCProtocol::EngineDemand& message,
                                        HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNTransmissionDemand)
        static void HandleTransmissionDemand( const HamJet::Protocols::XCProtocol::TransmissionDemand& message,
                                              HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNTransferDemand)
        static void HandleTransferDemand( const HamJet::Protocols::XCProtocol::TransferDemand& message,
                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNAdvancedControlDemand)
        static void HandleAdvancedControlsDemand( const HamJet::Protocols::XCProtocol::AdvancedControlDemand& message,
                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNIdleRPMDemand)
        static void HandleIdleRPMDemand( const HamJet::Protocols::XCProtocol::IdleRPMDemand& message,
                                         HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNVesselHeadingAndVelocityDemand)
        static void HandleVesselHeadingAndVelocityDemand( const HamJet::Protocols::XCProtocol::VesselHeadingAndVelocityDemand& message,
                                                          HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNVesselHeadingAndSurgeThrustDemand)
        static void HandleVesselHeadingAndSurgeThrustDemand( const HamJet::Protocols::XCProtocol::VesselHeadingAndSurgeThrustDemand& message,
                                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// @attribute Handler(CommandPG, HamJet::Protocols::XCProtocol::PGNumber::PGNVesselYawThrustAndVelocityDemand)
        static void HandleVesselYawThrustAndVelocityDemand( const HamJet::Protocols::XCProtocol::VesselYawThrustAndVelocityDemand& message,
                                                            HamJet::Comms::Network::NetworkPortReference sourceNetwork );


        // ===== Triggered 'Send' (on the AVX-side) Functions ====

        /// @attribute Handler(CommandTick, 100)
        static void TickControlInputs();

        /// @attribute Handler(CommandTick, 100)
        static void TickButtonInputs();

        /// @attribute Handler(CommandTick, 100)
        static void TickStationOverrides();

        /// When In-Control, we send Control Input messages immediately on receipt of a FeedbackSync message
        /// @attribute Handler(FeedbackSync, Function)
        static void HandleFeedbackSync( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController );


        // ===== System Model 'Update' Handlers =====

        /// Handle when the In-Control Set source is updated or expires, etc.
        /// @attribute Handler(InControlSetUpdated, Function)
        static void HandleInControlSetUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                               const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle when the Control Transfer Locked source is updated or expires, etc.
        /// @attribute Handler(ControlTransferLockedUpdated, Function)
        static void HandleControlTransferLockedUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle when the Vessel Velocity Feedback source is updated or expires, etc.
        /// Required for Surge Acceleration Limiting
        ///
        /// @attribute Handler(HeadingAndVelocityFeedbackUpdated, Function)
        static void HandleHeadingAndVelocityFeedbackUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle when the Sources of the Transfluid Command Station are updated or expired, etc.
        /// @attribute Handler(CommandStationUpdated, Function)
        static void HandleCommandStationUpdated( HamJet::Models::System::Transfluid::CommandStation& updatee,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        // ===== Configuration =====
        static bool ExternalControlStationIsFitted() { return _externalControlStationIsFitted; }

        // ===== State Reporting =====

        /// Report the Gearbox State currently being requested by the XCP-side
        ///
        static HamJet::Types::XCTypes::TransmissionGear RequestedGearboxState( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Report the Engine Throttle currently being requested by the XCP-side
        ///
        static HamJet::Types::XCTypes::PercentageSingleSided RequestedEngineThrottle( HamJet::Types::HJTypes::PropulsionLineLocation location );

        /// Check if there are any weird things stopping a Transfer to the incoming demand.
        ///
        static bool TransferDemandWillBeDenied();

        /// Check if the demand currently being received is In-Range.
        ///
        static bool DemandIsInRange();

        /// Check if the currently selected demand is at Zero-Speed+Idle for Targeted control OR is Centered for Three-Axis control.
        ///
        static bool DemandAtZeroSpeedIdleOrCentred();

        /// Check if the Demand currently being provided matches the current Feedback.
        /// Also provides detail about the 'match' (if any).
        /// NOTE If the selected demand is Three-Axis this will always return false - Three-Axis demand can never be 'Matched'.
        ///
        static bool DemandMatchesFeedback( HamJet::Types::XCTypes::TransferDetail& detail );

        /// Check if we have not seen a valid ("in-range") demand signal for ANY one or more of the control surfaces for >= 'Control Lost Expiry Time'.
        ///
        static bool AnyControlSignalLost();

        /// Check if the 'Targeted' Engine Demand has expired.
        /// Will only be true if we are currently in 'Targeted' Control (SRT). If we are in Thrust or Navigation Control this
        /// returns 'false' (not expected so not expired).
        ///
        static bool EngineDemandIsExpired( HamJet::Protocols::ISO11783Protocol::Address xcpAddress );

    private:
        // Private constructor as this is a static class
        XCPInputManager() = delete;
        ~XCPInputManager() = default;

        static constexpr bool _Trace = true;

        // General Functions
        static void UpdateTransmissionDemand( uint_fast8_t instance, HamJet::Types::XCTypes::TransmissionGear requestedGear );
        static void UpdateTransmissionDemand( HamJet::Types::HJTypes::PropulsionLineLocation location, HamJet::Types::HJTypes::GearboxState requestedState );
        static void UpdateEngineDemand( uint_fast8_t instance, HamJet::Types::XCTypes::PercentageSingleSided requestedThrottle );
        static uint_fast8_t ToGearboxButtonIndex( HamJet::Types::HJTypes::PropulsionLineLocation location );
        static HamJet::Types::AVX3Types::BoundButtonFunction ToGearboxButtonFunction( HamJet::Types::HJTypes::PropulsionLineLocation location );

        // Update the Navigation Control 'Velocity' Input through the surge acceleration ramp.
        // Passing `nullptr` for either of the values will use the existing Velocity Input value in that place.
        // If the current Control Input Mode does not specifically include *Velocity*, nothing will be changed.
        static void UpdateNavigationVelocityInputViaRamp( HamJet::Types::HJTypes::SignalBipolar* pstartValue,
                                                          HamJet::Types::HJTypes::SignalBipolar* ptargetValue,
                                                          bool rampOn );

        static bool _externalControlStationIsFitted;

        static bool _navigationInControl;
        static bool _threeAxisInControl;
        static bool _targetedInControl;
        static bool _standardInControl;
        static bool _controlLocked;

        enum class ControlInputType : uint8_t
        {
            None,
            Standard,
            ThreeAxis,
            Targeted,
            // This may be any of: Heading & Velocity; Heading and Surge Thrust; or Yaw Thrust and Velocity.
            // Check the NavigationControlSet Control Mode to be sure...
            HeadingAndVelocity
        };
        static ControlInputType _lastReceivedDemandType;

        // Used where we need to have one of something for EVERY Propulsion-Line
        static constexpr uint32_t _TargetedTrackerCapacity = HamJet::Models::SystemModels::AVX3::SystemConstraints::MaximumPropulsionLines;


        static VirtualButton _skButton;
        static VirtualButton _vaButton;

        using GearboxButtonInput = ChangeDetectingVirtualButton<HamJet::Types::HJTypes::GearboxState>;
        static HamJet::Models::System::PropulsionLineSpecific<GearboxButtonInput> _gearboxButtons;
        static HamJet::Models::System::PropulsionLineSpecific<HamJet::Types::XCTypes::TransmissionGear> _gearboxRequestedStates;
        static HamJet::Models::System::PropulsionLineSpecific<HamJet::Types::XCTypes::PercentageSingleSided> _engineRequestedThrottles;

        static RateLimitedSender _buttonSender;
        static RateLimitedSender _stationOverridesSender;

        class ControlInputTracker : public VirtualButton
        {
        public:
            ControlInputTracker() = delete;

            explicit ControlInputTracker( HamJet::Types::HJTypes::ControlSetType type,
                                 HamJet::Types::HJTypes::PropulsionLineLocation target = HamJet::Types::HJTypes::PropulsionLineLocation::Unknown) :
                _message( nullptr, 0, HamJet::Types::HJTypes::ButtonState::IsUp, type, target, HamJet::Types::HJTypes::ControlMode::Invalid, nullptr, 0 ),
                _axisHasChanged( false )
            { }

            /// Update a specific Axis from a received XCP input value (if it is in-range). Out-of-range values are completely ignored.
            /// This will re-kick the 'Control Lost' Timer if the value is in-range.
            ///
            /// NOTE: XCP Demand Types are all -100<=>+100 % - there is no over-range - so this will never go outside Nominal limits
            void Update( uint_fast8_t axisIndex, HamJet::Types::HJTypes::SignalBipolar newValue );

            /// Check whether a specific Axis from a received XCP input value has expired
            bool IsExpired( uint_fast8_t axisIndex );

            /// Manually set all Axes to specific values.
            /// Does NOT touch the 'Control Lost' Timers.
            ///
            void Set( HamJet::Types::HJTypes::SignalBipolar axis0,
                      HamJet::Types::HJTypes::SignalBipolar axis1,
                      HamJet::Types::HJTypes::SignalBipolar axis2 );

            /// Read the current value of a specific Axis
            ///
            /// NOTE: XCP Demand Types are all -100<=>+100 % - there is no over-range - so this will never go outside Nominal limits
            HamJet::Types::HJTypes::SignalBipolar Value( uint_fast8_t axisIndex ) const;

            /// Update the current Input Mode for this Control Set
            void Update( HamJet::Types::HJTypes::ControlMode inputMode );
            /// Manually set the current Input Mode for this Control Set (doesn't count as a 'change')
            void Set( HamJet::Types::HJTypes::ControlMode inputMode );
            /// Read the current value of the Input mode
            HamJet::Types::HJTypes::ControlMode InputMode() const { return _message.InputControlMode; }

            void Tick();

            /// PENDING: Combine this set of functionality with the Transfer.h function as they are checking for the same conditions.
            /// This has not been done now as the Transfer function are based on control sets and not control inputs
            ///
            /// Check if ALL of the demands are In-Range.
            ///
            bool DemandIsInRange() const;

            /// Check if the received demand is at Zero-Speed and Idle for Targeted control
            ///
            bool TargetedDemandIsZeroSpeedIdle() const;

            /// Check if the received demand is centered for Three-Axis control
            ///
            bool ThreeAxisDemandIsCentered() const;

            /// Check if the received Targeted Reverse and Throttle demand matches the current Propulsion-Line Feedback
            ///
            bool TargetedDemandIsMatched( HamJet::Types::HJTypes::PercentageBipolarShortish reverseFeedback, HamJet::Types::HJTypes::Signal throttleFeedback ) const;

            /// Check if the received "Navigation" Heading and Velocity demand matches the current Vessel Feedback
            ///
            bool NavigationDemandIsMatched( HamJet::Types::HJTypes::AngleDegreesShortish headingFeedback, HamJet::Types::HJTypes::VelocityBipolar velocityFeedback ) const;

            /// Check if the specified Control Input should be counted as 'Lost'.
            /// External control is assumed to be lost if no [in-range] control messages are received for that function for 'Control Lost Expiry Time'.
            bool ControlLost( uint_fast8_t axisIndex ) const;

            /// Check if ALL of the Control Inputs should be counted as 'Lost'.
            /// External control is assumed to be lost if no [in-range] control messages are received for that function for 'Control Lost Expiry Time'.
            bool AllControlLost() const;

            /// Check if ANY of the Control Inputs should be counted as 'Lost'.
            /// External control is assumed to be lost if no [in-range] control messages are received for that function for 'Control Lost Expiry Time'.
            bool AnyControlLost() const;

            void Send( bool immediately = false );

            HamJet::Types::HJTypes::ControlSetType Type() const { return _message.ControlType; }
            HamJet::Types::HJTypes::PropulsionLineLocation Target() const { return _message.Target; }

            enum AxisMapping : uint_fast8_t
            {
                // 'Targeted' Control Input mapping
                Steering = 0,
                Reverse,
                Throttle,
                // 'Three-Axis' Control Input mapping
                Surge = HamJet::Data::Utilities::Enum::Value( HamJet::Types::HJTypes::ThreeAxisInput::Surge ),
                Sway = HamJet::Data::Utilities::Enum::Value( HamJet::Types::HJTypes::ThreeAxisInput::Sway ),
                Yaw = HamJet::Data::Utilities::Enum::Value( HamJet::Types::HJTypes::ThreeAxisInput::Yaw ),
                // 'Navigation' Control Input mapping
                Velocity = 0,
                RateOfTurnLimit,
                Heading,
                // 'Standard' Control Input mapping
                // For the XCIU, it must match a DLU for Reverse and Throttle (which uses the first two Positions)
                PortLever = 0,
                StarboardLever = 1,
                StandardSteering = Yaw,
            };

            // PENDING:(WLF:) [NEXT-ToDo] This needs to be configurable...
            //  From '86218_b HamiltonJet External Control Protocol' : 4.1 Fault Handling
            //      External control is assumed to be lost if no [in-range] control messages are received for that function for five seconds.
            //  From #7794: http://hamctl/trac/ticket/7794
            //      Demand is lost if the XCIU has not seen a valid ("in-range") demand for ANY one or more of the control surfaces
            //      for >= 5 seconds.
            static constexpr uint32_t ControlLostExpiryTime = 5000;

        private:
            HamJet::Protocols::AVX3Protocol::ControlInput _message;
            bool _axisHasChanged;

            RateLimitedSender _sender;
            HamJet::RTE::Timing::ExpiryTimer _controlLostTimers[HamJet::Protocols::AVX3Protocol::ControlInput::PositionCapacity];

            static void DetectChange( bool& changedFlag, HamJet::Types::HJTypes::SignalBipolar value,
                                                         HamJet::Types::HJTypes::SignalBipolar newValue );
            // NOTE: There is a desire to keep the External Control Set behaviour "no different to that of another control set on the vessel".
            // The threshold for 'movement' of CIU/MBU/xJU-based Axes is expressed in Field Value - whereas External Control Sets work
            // exclusively in Signals. So we are matching here to the same threshold as 'ExternalAxis' used in HRIURemoteInterface...
            static constexpr HamJet::Types::HJTypes::SignalBipolar _MovedLimit =
                                                        HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::SignalBipolar>( 2 );
        };

        static ControlInputTracker _standardControlInput;
        static ControlInputTracker _throttleControlInput;
        static ControlInputTracker _navigationControlInput;
        static ControlInputTracker _vesselThrustInput;
        // Need to have one of these for every Propulsion-Line
        // PENDING - Making _perJetInput a FixedSizeVector instead of using a Heap and a ReferenceVector in tandem would save a
        //           little memory and prevent this duplication and manual book-keeping (and subsequent error), but that would
        //           require supporting non-default constructible objects.
        static constexpr uint32_t _RequiredTargetedInputTrackerHeapSize = sizeof( ControlInputTracker ) * _TargetedTrackerCapacity;
        static uint8_t _targetedInputTrackerMemory[_RequiredTargetedInputTrackerHeapSize];
        static HamJet::RTE::Memory::Heap _targetedInputTrackerHeap;

        using TrackerVector = HamJet::RTE::Collections::ReferenceVector<ControlInputTracker, _TargetedTrackerCapacity>;
        static TrackerVector _perJetInput;
        // Points at the specific Targeted Input Tracker that will control the RemoteControlSet 'TakeControl' Button
        static ControlInputTracker* _ptargetedTakeControlInput;

        static HamJet::RTE::Utilities::ChangeDetector<bool> _externalTakeControlTracker;
        static HamJet::RTE::Utilities::ChangeDetector<bool> _externalLockControlTracker;
        static HamJet::RTE::Utilities::ChangeDetector<bool> _externalSKTracker;
        static HamJet::RTE::Utilities::ChangeDetector<bool> _externalVATracker;
        static HamJet::RTE::Utilities::ChangeDetector<bool> _externalAutopilotAllowedTracker;
        static HamJet::RTE::Utilities::ChangeDetector<HamJet::Types::HJTypes::PercentageShort> _externalIdleRPMTracker;
        static bool _stationOverridesChanged;

        // Velocity Input gets ramped as a 'Signal, Bipolar'
        using HamJetRampType = HamJet::Types::HJTypes::SignalBipolar;
        using RampableVelocity = HamJet::Data::Utilities::RampableHamJetType<HamJetRampType>;
        // The ramp for ramping Velocity Input - the actual value used is still stored in the `ControlInputTracker::_message`
        static RampableVelocity _velocityRamp;
        // The current Vessel Surge Velocity Feedback as a 'Signal, Bipolar'
        static HamJetRampType _currentVelocity;
        static HamJet::RTE::Timing::ExpiryTimer _navigationControlInputTimer;
        static HamJet::RTE::Timing::ExpiryTimer _vesselInputTimer;
        static HamJet::RTE::Timing::ExpiryTimer _targetedInputTimer;
        // Used to keep control at the most recently received Input Type - Targeted or Three-Axis or Navigation - for Transfer purposes
        // The 450 ms is my own invention - seemed reasonable...
        static constexpr uint32_t _InputTimerExpiryTime = 450;

        static HamJet::RTE::Timing::ExpiryTimer _transferDemandTimer;
        static HamJet::RTE::Timing::ExpiryTimer _jetAnchorDemandTimer;
        static HamJet::RTE::Timing::ExpiryTimer _initialDemandGraceTimer;
        // Allow 5 seconds after start-up (as per #7794)
        static constexpr uint32_t _InitialDemandLostGraceTime = 5000;

    };

}
// namespace AVX3
