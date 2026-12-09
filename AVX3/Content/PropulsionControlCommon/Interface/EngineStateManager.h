/// EngineStateManager.
///
/// Static class for monitoring and controlling the state of the engine.
///

#pragma once

// Includes
#include "HJHAL/HAL.h"
#include "RPMSensor.h"
#include "OperatingConditionSTM.h"

#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetReverse.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Gearbox.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "AVX3SystemModel/Layout/RemoteController.h"
#include "AVX3SystemModel/Layout/RemoteDemandController.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Timing/ExpiryTimer.h"

// Defines & Macros

// Types
class TestEngineStateManager;

namespace AVX3
{
    struct EngineStateManagerConfigurationData
    {
        bool EngineStateInputIsFitted;
        bool EngineSpeedInputIsFitted;
    };

    struct EngineStateManagerParameterData
    {
    };

    class EngineStateManager
    {
    public:
        enum class EngineState
        {
            NotFitted,
            IsRunning,
            IsStopped,
            Error
        };

        /// Initialise
        ///
        static void Init( HamJet::Drivers::HWMap::InputPin engineRunningStatePin,
                          HamJet::Drivers::HWMap::CaptureChannel engineRPMSensorChannel,
                          HamJet::Drivers::HWMap::InputPin engineInLocalStatePin );

        /// Get whether the Parameters are supported.
        /// Returns a diagnostic string if they are not, nullptr otherwise.
        ///
        static const char* ParametersAreSupported( EngineStateManagerParameterData& parameters,
                                                   EngineStateManagerConfigurationData& configuration );

        /// @attribute Handler(NewParametersLoaded, Function )
        ///
        static void HandleNewParametersLoaded();

        /// Update the Engine RPM Sensor (if fitted) every 100 ms via the Command SystemTick loop.
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void UpdateEngineRPMSensor();

        /// Update the Engine State every 500 ms via the Command SystemTick loop.
        ///
        /// @attribute Handler(CommandTick, 500)
        ///
        static void UpdateECUBasedEngineState();

        /// check timer expiry
        ///
        /// @attribute Handler(CommandTick, 200)
        ///
        static void Tick();

        /// Actually, we're only interested in the RPM...
        /// @attribute Handler(JetControlSteeringFeedbackUpdated, Function)
        ///
        static void HandleJetControlSteeringFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                             const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Actually, we're only interested in the JHPU Pressure...
        /// @attribute Handler(JetHydraulicOilSensorsUpdated, Function)
        ///
        static void HandleJetHydraulicOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(RemotePropulsionDemandUpdated, Function)
        ///
        static void HandleRemotePropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PropulsionOutputUpdated, Function)
        ///
        static void HandlePropulsionOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PowertrainOutputUpdated, Function)
        ///
        static void HandlePowertrainOutputUpdated( const HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ControlGearboxFeedbackUpdated, Function)
        ///
        static void HandleControlGearboxFeedbackUpdated( HamJet::Models::SystemModels::AVX3::Gearbox& gearbox,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handler for changes to the operating condition to reset state on Stopped
        ///
        /// @attribute Handler(OperatingConditionSTMStateChanged, Function)
        ///
        static void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                             OperatingConditionSTM::State previous, OperatingConditionSTM::State current );

        /// True if engine start inhibited fault is present
        ///
        static bool EngineStartInhibitedFaultIsPresent();

        static EngineState ECUBasedEngineState() { return _ecuBasedEngineState; }

        static HamJet::Types::HJTypes::RPM ECUBasedEngineRPM();

        /// Return true if engine in local is active
        ///
        static bool EngineInLocal() { return _engineInLocal; }

        // Engine Start/Stop: used (if configured) by the Aux Relays to Start/Stop the Engine
        static bool EngineIgnitionRelayIsActive() { return _engineIgnition; }
        static bool EngineStartRelayIsActive() { return _engineStart; }

        /// Get whether the Engine is running. If the Inputs cannot be read, returns false.
        /// This may be called very often, so the implementation should take care not to introduce
        /// any long running functions.
        ///
        static bool EngineIsRunning() { return State() == EngineState::IsRunning; }

        /// Returns true when it has either started or given up.
        ///
        /// Automatically stops running the starter once the Engine has started,
        /// so either this MUST be called until it returns true,
        /// or RestoreIgnition must be called instead when giving up.
        ///
        /// It is safe to call this while the engine is running, it will just return true on the first call.
        ///
        static bool TryToStartEngine();

        /// Returns true when the engine has stopped.
        /// Automatically Restores the normal Ignition on success,
        /// so either this MUST be called until it returns true,
        /// or RestoreIgnition must be called instead when giving up.
        ///
        /// It is safe to call this while the engine is stopped,
        /// it will just return true on the first call.
        ///
        static bool TryToStopEngine();

        /// Call this to give up before TryToStartEngine or TryToStopEngine returns true.
        /// This is required to avoid AVX permanently disabling the ignition, or running the starter
        /// after giving up!
        /// It is safe to call this at any time.
        ///
        static void RestoreNormalIgnition();

        /// We may be configured to not automatically start the Engine before the operator has had a chance to check the Engine.
        /// We detect this condition by checking that we've actually stopped it previously, therefore it should be safe for us to
        /// start it again.
        ///
        static bool AttemptedEngineStopAtLeastOnce() { return _attemptedEngineStopAtLeastOnce; }

    private:
        /// Private constructor as this is a static class
        EngineStateManager() = delete;
        ~EngineStateManager() = delete;

        /// @attribute Trigger(EngineInLocalChanged, Function)
        ///
        static void EngineInLocalChanged();

        /// Update Engine Start Enable output
        ///
        static void UpdateEngineStartEnable();

        /// Get the overall engine state according to either the ECU or Jet
        static EngineState State();

        /// Helper function. NoInputs and Error are not valid.
        ///
        static bool IsValid( EngineState engineState );

        static HamJet::Drivers::HWMap::InputPin _engineRunningStatePin;
        static PulseSequenceBasedRPMSensor _enginePulseRPMSensor;
        static HamJet::Drivers::HWMap::InputPin _engineInLocalStatePin;

        static bool _engineStartEnable;
        static bool _gearboxDemandingNeutral;
        static bool _gearboxFeedbackNeutral;
        static bool _demandOrControlInputAtZero;
        static bool _inBackupOrThrottleShutdown;
        static bool _idleThrottle;
        static HamJet::Types::HJTypes::PercentageLowShorter _minimumThrottle;

        static bool _indicateEngineStartInhibited;

        static EngineState _ecuBasedEngineState;
        static EngineState _jetRPMBasedEngineState;
        static EngineState _jhpuBasedEngineState;

        // This timer is used to give a delay for the jet shaft RPM and jhpu oil pressure to build up
        static HamJet::RTE::Timing::ExpiryTimer _checkEngineStateDelayTimer;

        static HamJet::RTE::Utilities::ChangeDetector<bool> _engineInLocal;

        static bool _engineIgnition;
        static bool _engineStart;
        static bool _attemptedEngineStopAtLeastOnce;

        friend class ::TestEngineStateManager;
    };

}