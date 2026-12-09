/// Manages the jet setup process
///

#pragma once

// Includes
#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "NMEA2000Comms/Commander.h"
#include "ISO11783Comms/PDUBuffer.h"

#include "AVX3SystemModel/SystemModel.h"

#include "OperatingConditionSTM.h"
#include "RateLimitedSender.h"

#include "FindMovementSTM.h"
#include "FindEndStopSTM.h"
#include "CaptureEndStopSTM.h"
#include "GoToPositionSTM.h"
#include "JetAxisSupervisorSTM.h"

// Types
namespace AVX3
{
    class JetSetupSlave
    {
    public:

        /// Handler for changes to the operating condition
        ///
        /// @param psignallingSTM  Pointer to the STM calling the trigger
        /// @param previous        The Previous state of the STM
        /// @param current         The Current state of the STM
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous,
                                                             OperatingConditionSTM::State current );

        /// Handler for changes to the Propulsion-Line Mode (which may be from this Node via Loop-back)
        ///
        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handler for Jet Setup Command
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetup)
        ///
        static bool HandleJetSetupCommand( const HamJet::Protocols::AVX3Protocol::JetSetupParameterPairs& fields,
                                           HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

        /// Apply current pulse
        ///
        static void ApplyCurrentPulse( HamJet::Types::HJTypes::CurrentBipolar current, HamJet::Types::HJTypes::TimeInterval time );

        /// Tick JetSetup. This is called by JetAxesManager when stepping the axis supervisors IF a Jet Setup is in progress.
        ///
        static void TickJetSetup( bool lastAppliedCurrentExpired );

        /// Return the sensor value of the measuring axis.
        ///
        static HamJet::Types::HJTypes::Ratio JetAxisSensorValue();

        /// Return true if jet setup is in progress.
        ///
        static bool JetSetupInProgress() { return _jetSetupInProgress; }

        /// Get the Axis Supervisor of the measuring axis.
        ///
        static JetAxisSupervisorSTM& MeasuringAxisSupervisor();

    private:
        /// Private constructor as this is a static class
        JetSetupSlave() = delete;
        ~JetSetupSlave() = default;

        /// Result Callback
        ///
        static void StepResultCallback( HamJet::Types::AVX3Types::JetSetupResult result );

        /// Return true if any of the step state machines is in the running state.
        ///
        static bool Running();

        /// Cancel all state machines!
        ///
        static void CancelAllStateMachines();

        static const bool _Trace = false;

        static constexpr uint_fast8_t _MeasureIDeadbandPulseTime = 2;
        static constexpr uint_fast8_t _MeasureEndStopsPulseTime = 1;

        static HamJet::Types::HJTypes::JetAxis _measuringAxis;
        static HamJet::Types::HJTypes::Ratio _recordedSensorValue;
        static HamJet::Types::AVX3Types::JetSetupStep _activeStep;
        static HamJet::Types::AVX3Types::JetSetupMeasurement _activeProcedure;

        // Jet Setup step result callback handlers
        static HamJet::RTE::Patterns::Function<void, HamJet::Types::AVX3Types::JetSetupResult> _findMovementResultCallback;
        static HamJet::RTE::Patterns::Function<void, HamJet::Types::AVX3Types::JetSetupResult> _findEndStopResultCallback;
        static HamJet::RTE::Patterns::Function<void, HamJet::Types::AVX3Types::JetSetupResult> _captureEndStopResultCallback;
        static HamJet::RTE::Patterns::Function<void, HamJet::Types::AVX3Types::JetSetupResult> _goToPositionResultCallback;

        // Jet Setup Steps
        static FindMovementSTM _findMovementSTM;
        static FindEndStopSTM _findEndStopSTM;
        static CaptureEndStopSTM _captureEndStopSTM;
        static GoToPositionSTM _goToPositionSTM;

        // Report JetSetup Status
        static HamJet::Protocols::AVX3Protocol::JetSetup _jetSetup;
        static RateLimitedSender _jetSetupSender;

        static bool _jetSetupInProgress;
        static HamJet::Types::AVX3Types::JetSetupResult _lastStepResult;
    };

}
