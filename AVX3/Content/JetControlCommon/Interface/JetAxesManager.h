/// Manages the position of the Steering Nozzle and Reverse Duct Axes on a Jet.
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Utilities/LeakyBucket.h"
#include "HamRTime/Diagnostics/LevelDiagnostic.h"

#include "AVX3SystemModel/SystemModel.h"

#include "AVX3Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "ISO11783Comms/PDUBuffer.h"
#include "HJDataUtilities/Convert.h"

#include "OperatingConditionSTM.h"
#include "RateLimitedSender.h"

#include "JetAxisSupervisorSTM.h"


// Types
namespace AVX3
{
    struct JetAxisPositionParameterData
    {
        bool IsFitted;
        HamJet::Types::HJTypes::Gain Kp;
        HamJet::Types::HJTypes::Gain Kd;
        HamJet::Types::HJTypes::ValidatedUInt8 N;
        HamJet::Types::HJTypes::Current IMax;
        HamJet::Types::HJTypes::Current IThreshold;
        HamJet::Types::HJTypes::Current ISlewLimit;
        HamJet::Types::HJTypes::PercentageLowShort ErrorThreshold;
        HamJet::Types::HJTypes::PercentageShort OpenLoopCurrent;
        HamJet::Types::HJTypes::TimeInterval OpenLoopPulseTime;
        HamJet::Types::HJTypes::TimeIntervalShort GiveUpOnUnachievedPositionTime;
        HamJet::Types::HJTypes::Discrete SolenoidPolarityInversion;
        HamJet::Types::HJTypes::Discrete PositionSensorPolarityInversion;
        HamJet::Types::HJTypes::TimeIntervalLowShort StuckTimeout;
    };


    class JetAxesManager
    {
    public:
        /// Initialise the JetAxesManager.
        /// This also initialises all of the Axis Supervisors and all of their Axis Controllers.
        ///
        static void Init( HamJet::Drivers::ConstantCurrentDriver& currentController,
                          HamJet::Drivers::HWMap::OutputPin steeringControlPower,
                          HamJet::Drivers::HWMap::OutputPin reverseControlPower,
                          ErrorNo populationStatus,
                          const JetAxisSupervisorSTM::SensorInterface& steeringSensorConfig,
                          const JetAxisSupervisorSTM::SensorInterface& reverseSensorConfig );

        // Configure the network port(s) for sending the feedback message.
        static void Configure( HamJet::Comms::Network::NetworkPortReference portToSendOn );

        static JetAxisSupervisorSTM Steering;
        static JetAxisSupervisorSTM Reverse;

        static bool CurrentControllerErrorFlag;

        /// Status property - indicates the status of the JetAxesManager
        ///
        /// Returns: ErrorNotInitialised - A node record has NOT been loaded, so parameters are set to defaults
        ///          ErrorInvalid        - A node record has been loaded but some parameters are invalid, so parameters are set to defaults
        ///          ErrorOK             - A node record has been loaded and all parameters are valid, should be operating normally
        ///
        static ErrorNo Status()
        {
            return _status;
        }


        /// Step along the individual Axis Hydraulic Control Loop STMs.
        /// MUST be done on Main Tick for reliable responsiveness.
        ///
        /// @attribute Handler(MainTick, 10)
        static void StepAxisSupervisors();
        static const uint_fast8_t StepInterval = 10;
        static const uint_fast8_t ExpectedUpdateInterval = 100;

        /// Tick along any Axis override current pulses or Jet Set-up.
        /// MUST be done on Command Tick to align with current pulse starting and Jet Set-up control.
        ///
        /// @attribute Handler(CommandTick, 10)
        static void TickAxisOverrrides();

        /// Handle when the PropulsionOutput is updated.
        ///
        /// @attribute Handler(PropulsionOutputUpdated, Function)
        static void HandlePropulsionOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle the Feedback Sync either from the Bound Remote Controller (if we are part of the Remote System),
        /// or the Unbound ControlSyncTriggerProvider (if we are part of the Propulsion-Line System).
        /// If this code is compiled into a CCU it will always be the former case, and into a JCU it will always be the latter.
        /// As we don't need the RemoteController& even in the former case, we can hook one function up to both Triggers.
        ///
        /// @attribute Handler(SyncInputAndFeedback, Function)
        static void HandleFeedbackSync();

        /// @attribute Handler(NewParametersLoaded, Function)
        static void HandleNewParametersLoaded();

        /// Everything has already been checked for Validity - here we check for valid RANGE...
        /// If the 'IsFitted' parameter is false, nothing is checked after that.
        static bool ParametersAreSupported( JetAxisPositionParameterData& steeringParameters,
                                            JetAxisPositionParameterData& reverseParameters );

        /// @attribute Handler(MeasurementsUpdated, Function)
        static void HandleMeasurementsUpdated();

        /// @attribute Handler(AdjustmentItemUpdated, Function)
        static void HandleAdjustmentItemUpdated( HamJet::Types::AVX3Types::AdjustmentsRecordID recordID,
                                                 HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t newValue );

        /// @attribute Handler(AdjustmentsInitialised, Function)
        static void HandleAdjustmentsInitialised();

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

        /// Manually control the Solenoid currents. Node must be 'Non-Participating'
        /// ('Stopped' or have no Leader).
        /// Outputs expire after 'Time' if no new command is received.
        ///
        /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetupCurrentOutput)
        ///
        static bool HandleJetSetupCurrentOutputCommand( const HamJet::Protocols::AVX3Protocol::JetSetupCurrentOutputParameterPairs& fields,
                                                        HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );


        /// Apply a single pulse of current for a defined time.
        /// Publicly available for use by Jet Set-Up state machines.
        static void ApplyCurrentPulse( HamJet::Types::HJTypes::JetAxis axis,
                                       HamJet::Types::HJTypes::CurrentBipolar current,
                                       HamJet::Types::HJTypes::TimeInterval time );

        /// Get whether Hydraulic Power is present.
        /// This is purely what the PropulsionOutputController tells us...
        static bool HydraulicPowerIsPresent() { return _hydraulicPowerIsPresent; }

    private:
        /// Private constructor as this is a static class
        JetAxesManager() = delete;
        ~JetAxesManager() = default;

        static const bool _Trace = false;

        // HAL parameters for reverse and steering
        // NOTE that these must be defined in the Application and are merely linked here...
        static const JetAxisSupervisorSTM::HALInterface _ReverseHAL;
        static const JetAxisSupervisorSTM::HALInterface _SteeringHAL;

        /// Update feedback message with position calculated at last 'Step' and RPM calculated at last 'Update',
        /// and attempt to send it if required.
        ///
        static void SendJetFeedback( bool immediate = false );

        /// Re-initialise the Constant Current Driver device. This is required to be done
        /// when the Mux switches over.
        /// Any errors will be caught by the AxisSupervisor as it polls the device 'Status'.
        ///
        static void ReinitialiseConstantCurrentDriver();

        static void ApplyAxisSupervisorVariables( JetAxisSupervisorSTM& axis, HamJet::Types::HJTypes::Current plusIdeadband,
                                                                              HamJet::Types::HJTypes::Current minusIdeadband,
                                                                              HamJet::Types::HJTypes::Ratio lowPoint,
                                                                              HamJet::Types::HJTypes::Ratio highPoint );

        static bool IDeadbandValuesOK( HamJet::Types::HJTypes::Current plusIdeadband,
                                       HamJet::Types::HJTypes::Current minusIdeadband,
                                       HamJet::Types::HJTypes::Current iMax );

        static bool LimitsOK( HamJet::Types::HJTypes::Ratio lowPoint,
                                          HamJet::Types::HJTypes::Ratio highPoint );

        /// Helper function for HandleAxisUpdate OpenLoop functionality
        /// sets the Solenoid driver currents correctly, according to the percentage drive required
        /// starts the (passed in) timer for the (passed in) pulseTime
        /// if incDec is not Increment or Decrement, no action is performed
        static void StartOpenLoopCurrentPulseAsRequired( AVX3::JetAxisController& controller,
                                                         HamJet::Types::HJTypes::PercentageShort currentPercentage,
                                                         HamJet::Types::HJTypes::TimeInterval pulseTime,
                                                         HamJet::Types::HJTypes::IncDec incDec,
                                                         HamJet::RTE::Timing::ExpiryTimer& timer,
                                                         HamJet::Types::HJTypes::IncDec& openLoopFeedback );

        /// Helper function for HandlexxxOutputUpdated()
        /// Implements both Open and Closed loop functionality for both Steering and Reverse axes
        ///  - the output and incDec parameters are the 'outputs' coming from the PCU sources/system model
        ///  - currentPercentage, pulseTime and timer are used for open loop solenoid pulse generation
        /// There is special handling of closed loop output values around full-extent and 0 - see ApplyClosedLoopIncDecAsRequired()
        static void HandleAxisUpdate( JetAxisSupervisorSTM& axis,
                                      HamJet::Types::HJTypes::PercentageUnipolar output, bool outputIsRamping,
                                      HamJet::Types::HJTypes::IncDec incDec, HamJet::Types::HJTypes::IncDec& lastIncDec,
                                      HamJet::Types::HJTypes::PercentageShort currentPercentage,
                                      HamJet::Types::HJTypes::TimeInterval pulseTime,
                                      HamJet::RTE::Timing::ExpiryTimer& timer,
                                      HamJet::Types::HJTypes::IncDec& openLoopFeedback );

        /// Updates the Open Loop settings by applying the Adjustments to the Open Loop Parameters
        /// If the Adjustments Provider is not initialised, will use unadjusted Parameters
        ///
        /// Use AdjustmentItemID::None to update ALL settings.
        ///
        static void UpdateOpenLoopSettings( HamJet::Types::AVX3Types::AdjustmentItemID itemID );


        static bool _initializePending;
        static ErrorNo _status;

        // Flag to indicate whether we have control of the mux, so that we can tell when we
        // (re)-gain control of it and re-initialise the constant current device.
        static bool _haveMux;
        // Flag to indicate if the Jet has moved (Steering OR Reverse) since the last time we cleared this Flag.
        // Set in StepAxisSupervisors() and cleared by SendJetFeedback().
        static bool _jetMoved;

        // Pointer to the Solenoid Constant-Current Driver
        // Set at initialization and then never changed
        static HamJet::Drivers::ConstantCurrentDriver* _pcurrentController;

        static HamJet::Drivers::HWMap::OutputPin _steeringControlPower;
        static HamJet::Drivers::HWMap::OutputPin _reverseControlPower;

        // Trigger recovery after ~500ms of keeping the mux with the current controller fault.
        // This number is fairly arbitrary, we want a balance of not re-initialising on transient faults,
        // giving the other node a chance to drive before trying, and not spinning re-initialising every 10ms...
        // Note that re-initialising the device can take a few ms to achieve.
        // Stepped at 10ms in StepAxisSupervisors, so 51 steps for 510ms:
        static constexpr uint8_t _CurrentControllerRecoveryIncrement = 5;
        // Once it's healed, reset everything.
        static constexpr uint8_t _CurrentControllerRecoveryDecrement = UINT8_MAX;
        static HamJet::RTE::Utilities::SimpleLeakyBucket _currentControllerRecovery;

        // Threshold that the RPM has to change by to be considered 'changed' for the Jet Feedback Sender
        static constexpr auto _RPMFeedbackChangedThreshold = HamJet::Types::HJTypes::RPM::FromConstant( 100 );

        // Feedback message that gets populated and sent when required
        // ((periodically && on change) || on ControlSync[Feedback] )
        static HamJet::Protocols::AVX3Protocol::LinearJetFeedback _jetFeedback;
        static RateLimitedSender _jetFeedbackSender;
        static HamJet::Comms::Network::NetworkPortReference _sendOn;

        /// Last Inc/Dec states, for change detection
        static HamJet::Types::HJTypes::IncDec _lastSteeringIncDec;
        static HamJet::Types::HJTypes::IncDec _lastReverseIncDec;

        /// This is purely what the PCU tells us...
        static bool _hydraulicPowerIsPresent;

        /// Expiry Timers for open loop pulse duration
        static HamJet::RTE::Timing::ExpiryTimer _steeringOpenLoopExpiry;
        static HamJet::RTE::Timing::ExpiryTimer _reverseOpenLoopExpiry;
        static HamJet::Types::HJTypes::IncDec _steeringOpenLoopFeedback;
        static HamJet::Types::HJTypes::IncDec _reverseOpenLoopFeedback;

        /// Expiry Timer for manually set Solenoid currents
        static HamJet::RTE::Timing::ExpiryTimer _setupCurrentExpiry;
        /// Maximum Expiry Time of manually set Solenoid currents in milli-seconds
        /// As specified in SID ("AVX3_R1_MISC_007_AVX System Implementation Document"): 6.3 - SID-6-1310 (see Table 74)
        static const uint32_t _MaxSetupCurrentExpiryTime = 2000uL;

        static HamJet::Types::HJTypes::PercentageShort _steeringOpenLoopCurrent;
        static HamJet::Types::HJTypes::TimeInterval _steeringOpenLoopPulseTime;
        static HamJet::Types::HJTypes::PercentageShort _reverseOpenLoopCurrent;
        static HamJet::Types::HJTypes::TimeInterval _reverseOpenLoopPulseTime;
    };

}
// namespace AVX3
