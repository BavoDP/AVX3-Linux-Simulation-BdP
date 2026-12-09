/// Manages the control mode
///

#pragma once

// Includes
#include "HamRTime/Timing/Timer.h"
#include "HJTypes/Types.h"
#include "NMEA2000Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkPort.h"
#include "AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "AVX3SystemModel/Layout/RemoteErrorController.h"
#include "AVX3SystemModel/Layout/AdvancedController.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "ControlModeSTM.h"
#include "ButtonReceiver.h"


// Defines

// Types
class TestThreeAxisControlSetProcessor;

namespace AVX3
{
    class ControlModeManager
    {
    public:

        /// Get the current Control Mode.
        ///
        static HamJet::Types::HJTypes::ControlMode ControlMode();

        /// Get the current Control Action.
        ///
        static HamJet::Types::HJTypes::ControlAction ControlAction();

        /// Get the current Control Method.
        ///
        static HamJet::Types::HJTypes::ControlMethod ControlMethod();

        static bool StationKeepingIsAvailable();

        static bool VirtualAnchorIsAvailable();

        static bool HeadingAndVelocityIsAvailable();

        /// Return true if the given state is a sub-state of Three Axis.
        /// See BaseControlModeSTM::SubstateOfThreeAxis(...)
        ///
        static bool IsSubstateOfThreeAxis( AVX3::ControlModeSTM::State state );

        /// Return true if the given state is a sub-state of Thrust Hold.
        /// See BaseControlModeSTM::SubstateOfThrustHolding(...)
        ///
        static bool IsSubstateOfThreeAxisThrustHolding( AVX3::ControlModeSTM::State state);

        /// Return true if the given state is a sub-state of Virtual Anchor.
        /// See BaseControlModeSTM::SubstateOfVirtualAnchor(...)
        ///
        static bool IsSubstateOfVirtualAnchor( AVX3::ControlModeSTM::State state );

        /// Return true if the given state is a sub-state of Station Keeping.
        /// See BaseControlModeSTM::SubstateOfStationKeeping(...)
        ///
        static bool IsSubstateOfStationKeeping( AVX3::ControlModeSTM::State state );

        /// Return true if the given state is a sub-state of Velocity Hold.
        /// See BaseControlModeSTM::SubstateOfVelocityHolding(...)
        ///
        static bool IsSubstateOfVelocityHolding( AVX3::ControlModeSTM::State state );

        /// Return true if the given state is a sub-state of Advanced Control External.
        /// See BaseControlModeSTM::SubstateOfAdvancedControlExternal(...)
        ///
        static bool IsSubstateOfAdvancedControlExternal( AVX3::ControlModeSTM::State state );

        /// Returns true if the given state is a sub-state of the Thrust Vector region.
        /// See BaseControlModeSTM::SubstateOfThrustVector(...)
        static bool IsSubstateOfThrustVector( AVX3::ControlModeSTM::State state );

        /// Return true if the given state is a sub-state of Three Axis External.
        /// See BaseControlModeSTM::SubstateOfThreeAxisExternal(...)
        ///
        static bool IsSubstateOfThreeAxisExternal( AVX3::ControlModeSTM::State state );

        /// Return true if the given state is a sub-state of Heading And Velocity.
        /// See BaseControlModeSTM::SubstateOfHeadingAndVelocity(...)
        ///
        static bool IsSubstateOfHeadingAndVelocity( AVX3::ControlModeSTM::State state );

        /// Returns true if the current state is considered part of the 'Advanced Control' region.
        /// Basically ANY Advanced Control Mode EXCEPT for Advanced Control External ( // PENDING:(WLF:) Is that right??? ).
        ///
        static bool InAdvancedControl();

        /// Returns true if the current state is considered to be 'Three-Axis'.
        /// For symmetry with InAdvancedControl, this is "Three Axis Thrust" but NOT for "Three Axis External"
        /// ( // PENDING:(NE:) Is that right??? ).
        ///
        static bool InThreeAxis();

        /// Check if our the Peer RemoteController is Synchronised with us
        /// when it comes to our local class variable
        ///
        static bool IsSynchronised();

        /// Handle ControlModeSTM State Change
        ///
        /// @attribute Handler(ControlModeSTMStateChanged, Function)
        ///
        static void HandleControlModeSTMStateChanged( AVX3::ControlModeSTM::State previous, AVX3::ControlModeSTM::State current );

        /// Trigger the state machine when the Control-Set In-Control has been changed or re-asserted by Transfer
        ///
        /// @attribute Handler(ControlTransferredOrReasserted, Function)
        ///
        static void HandleControlTransferredOrReasserted();


        /// ControlMode and ControlAction have been updated
        ///
        /// @attribute Handler(ControlModeAndActionUpdated, Function)
        ///
        static void HandleControlModeAndActionUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Vessel Speed has been updated
        ///
        /// @attribute Handler(HeadingAndVelocityFeedbackUpdated, Function)
        ///
        static void HandleHeadingAndVelocityFeedbackUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Advanced Control Input has been updated
        ///
        /// @attribute Handler(AdvancedControlInputUpdated, Function)
        ///
        static void HandleAdvancedControlInputUpdated( HamJet::Models::SystemModels::AVX3::AdvancedController& advancedController,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(StandardControlDualInputUpdated, Function)
        ///
        static void HandleStandardDualInputUpdated( HamJet::Models::SystemModels::AVX3::DualInput& dualInput,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(StandardControlSteeringInputUpdated, Function)
        ///
        static void HandleStandardSteeringInputUpdated( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ThreeAxisControlInputsUpdated, Function)
        ///
        static void HandleThreeAxisInputsUpdated( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(TargetedControlInputsUpdated, Function)
        ///
        static void HandleTargetedInputsUpdated( HamJet::Models::SystemModels::AVX3::TargetedControlSet& controlSet,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(NavigationControlInputsUpdated, Function)
        ///
        static void HandleNavigationInputsUpdated( HamJet::Models::SystemModels::AVX3::NavigationControlSet& controlSet,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ThreeAxisButtonInputsUpdated, Function)
        ///
        static void HandleThreeAxisButtonInputsUpdated( HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet& controlSet,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(TakeControlInputUpdated, Function)
        ///
        static void HandleTakeControlInputUpdated( HamJet::Models::SystemModels::AVX3::RemoteControlSet& controlSet,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(RemoteErrorListUpdated, Function)
        ///
        static void HandleRemoteErrorListUpdated( HamJet::Models::SystemModels::AVX3::RemoteErrorController& remoteErrorController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PropulsionLineErrorListUpdated, Function)
        ///
        static void HandlePropulsionLineErrorListUpdated( HamJet::Models::SystemModels::AVX3::PropulsionErrorController& propulsionErrorController,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(FFSStatusUpdated, Function)
        ///
        static void HandleFFSStatusUpdated( const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a change in a Node's Faults
        ///
        /// @attribute Handler(NodeFaultsChanged, Function)
        ///
        static void HandleNodeFaultsChanged( const HamJet::Models::SystemModels::AVX3::Node& node,
                                             HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                             HamJet::Comms::Network::NetworkPortReference sourceNetwork );

        /// Tick the state machine along. Required so that the ExpiryTimers are checked.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        /// Handle a command to set a specific Control Mode (via a DEPRECATED Control Sync Command).
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        ///
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNDEPRECATEDControlSync)
        ///
        static bool HandleDEPRECATEDControlSyncCommand( const HamJet::Protocols::AVX3Protocol::DEPRECATEDControlSyncParameterPairs& fields,
                                                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle a command to set a specific Control Mode (via a Control Sync Command).
        ///
        /// @param fields   reference to the Parameter Pairs defining the command
        /// @param ack      acknowledgement message that can be filled out by the function
        ///
        /// @return         whether or not to send the acknowledgement.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync)
        ///
        static bool HandleControlSyncCommand( const HamJet::Protocols::AVX3Protocol::ControlSyncParameterPairs& fields,
                                              HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Handle cancellation of 'Override'
        ///
        /// @attribute Handler(OverrideCancelled, Function)
        ///
        static void HandleOverrideCancelled();

        /// Handle when new Parameters are Loaded
        ///
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();


        /// Accessor for Propulsion-Line Criteria being met
        ///
        static bool PropulsionLineCriteriaIsMet() { return _controlModeStateMachine.PropulsionLineCriteriaIsMet(); }

        /// Accessor for Standard Control Criteria being met (Control-Input + Propulsion-Line)
        ///
        static bool StandardControlCriteriaIsMet() { return _controlModeStateMachine.StandardControlCriteriaIsMet(); }

        /// Accessor for Navigation Control Criteria being met (Propulsion-Line + Advanced Controller)
        ///
        static bool NavigationControlCriteriaIsMet() { return _controlModeStateMachine.NavigationControlCriteriaIsMet(); }

        /// Accessor for ALL Advanced Control Modes Criteria being met (all of them)
        ///
        static bool AdvancedControlCriteriaIsMet() { return _controlModeStateMachine.AdvancedControlCriteriaIsMet(); }

        /// Accessor for Auto-Tune being completed
        ///
        static bool AutoTuneHasCompleted() { return _controlModeStateMachine.AutoTuneHasCompleted(); }

    private:
        // Private constructor as this is a static class
        ControlModeManager() = delete;
        ~ControlModeManager() = default;

        static constexpr bool _Trace = false;

        // Helper functions for checking advanced control criteria
        static bool JETanchorControlModesAreAvailable();

        static const HamJet::Types::AVX3Types::PropulsionLineErrorID _RelevantPropulsionLineErrorIDsForPropulsionLineCriteria[];
        static const HamJet::Types::AVX3Types::PropulsionLineErrorID _RelevantPropulsionLineErrorIDsForAdvancedControlCriteria[];
        static const HamJet::Types::AVX3Types::RemoteErrorID _RelevantRemoteErrorIDsForPropulsionLineCriteria[];
        static const HamJet::Types::AVX3Types::RemoteErrorID _RelevantRemoteErrorIDsForAdvancedControlCriteria[];

        static HamJet::Types::HJTypes::ControlMode _controlMode;
        static HamJet::Types::HJTypes::ControlAction _controlAction;
        static HamJet::Types::HJTypes::ControlMethod _controlMethod;

        static ControlModeSTM _controlModeStateMachine;

        static ButtonStateReceiver _holdToggleButton;
        static ButtonStateReceiver _takeControlButton;
        static ButtonStateReceiver _virtualAnchorButton;
        static ButtonStateReceiver _stationKeepingButton;

        static bool _advancedControlFunctionsAreAvailable;
        static bool _inControlInputsAreInRange;
        static bool _advancedControlInputsAreFunctional;
        static bool _relevantPropulsionLineErrorPresentInPropulsionLineErrorList;
        static bool _relevantAdvancedControlErrorPresentInPropulsionLineErrorList;
        static bool _relevantPropulsionLineErrorPresentInRemoteErrorList;
        static bool _relevantAdvancedControlErrorPresentInRemoteErrorList;
        static bool _allPropulsionLinesAreInRemote;
        static bool _allPropulsionLinesAreInDrive;
        static bool _emergencyDisengageIsPresent;
        static bool _engineInLocal;
        static bool _electricMachineInLocal;
        static bool _acuPowerFaultIsPresent;
        static bool _anyPropulsionLineIsInElectric;
        static bool _anyUtilisedPropulsionLineIsInFiFiActivated;

        static HamJet::Models::System::PropulsionLineSpecific<bool> _propulsionLineCriteriaIsIgnored;

        static void UpdateCriteria();

        static void HandleStandardInputsUpdated( HamJet::Models::SystemModels::AVX3::StandardControlSet& controlSet );
        static bool NavigationInputsAreInRange( HamJet::Models::SystemModels::AVX3::NavigationControlSet& controlSet );

        friend class ::TestThreeAxisControlSetProcessor;
    };

}