/// Supervisor for a Hydraulic position controller.
/// Imported from bA2 AxisSupervisor
///

#pragma once

// Includes
#include "Interpolator.h"
#include "JetAxisController.h"
#include "RatiometricSensor.h"
#include "Generated/BaseJetAxisSupervisorSTM.h"

#include "HJHAL/HAL.h"

#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/Lookup.h"

#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Timing/Timer.h"
#include "HamRTime/Utilities/CheckedFixed.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Collections/Flags.h"

#include "AVX3Types/Types.h"
#include "HJTypes/Types.h"

#include <stdint.h>


// Defines

/// Forward declaration of the Unit Test class
class TestJetAxisSupervisor;


// Types

namespace AVX3
{

    /// A supervisor for a position control loop that controls hydraulics.
    ///
    class JetAxisSupervisorSTM : public BaseJetAxisSupervisorSTM
    {
    public:

        /// HAL Interface for controlling the Hydraulics
        struct HALInterface
        {
            HamJet::Drivers::HWMap::ADCChannel SensorChannel;
            HamJet::Drivers::HWMap::ADCChannel ReferenceChannel;
            HamJet::Drivers::HWMap::OutputPin SensorPower12VSelectChannel;
            HamJet::Drivers::HWMap::ConstantCurrentChannel CurrentPlusChannel;
            HamJet::Drivers::HWMap::ConstantCurrentChannel CurrentMinusChannel;
        };

        /// Sensor Interface for the Position Sensor
        /// Resistor-divider values are uint16_t so they can be ANY Resistance range.
        struct SensorInterface
        {
            uint16_t SensorRhigh;
            uint16_t SensorRlow;
            uint16_t ReferenceRhigh;
            uint16_t ReferenceRlow;
            HamJet::Drivers::HWMap::OutputPin CurrentSignalTypeSelect;
        };

        /// Create a new controller and set all of the parameters to decent defaults.
        /// The controller must be initialised by calling Init().
        ///
        JetAxisSupervisorSTM( const HALInterface& hal, uint_fast8_t stepInterval );

        // Get a (linear) Position from a Ratiometric Sensor Ratio
        using SensorLinearityLookup = HamJet::Data::Utilities::OneWayLookup<
            HamJet::Types::HJTypes::Ratio,
            HamJet::Types::HJTypes::Position,
            15>;

        /// Called to initialise the controller.
        /// Starts up the state machine.
        ///
        void Init( const SensorInterface& sense );

        /// Copy the given Sensor Lookup for use by this Axis Supervisor to linearise the feedback.
        /// NOTE: If the supplied Lookup is not valid; a default will be installed instead (to enable valid output during Binding / Set-up).
        /// Sensor Lookup must be valid at all times so that JCUs ALWAYS send valid Feedback so they can be distinguished between
        /// Steering / Reverse / Both.
        ///
        void SetSensorLookup( const SensorLinearityLookup& sensorLookup );

        /// Set sensor power 12V select
        ///
        void SetSensorPower12V( bool select12V );

        /// Start/Stop the supervisor.
        /// Named for the operating mode of the node.
        ///
        void SetOperational( bool operational );

        /// The actual hydraulic controller.
        /// Public for access by Settings and Diagnostics.
        JetAxisController Controller;


        // Control Functions

        /// Steps the position controller.
        /// Expected to be called every 'Step Interval' (specified in the constructor).
        ///
        /// @param dummyStep    'true' to calculate everything, but bypass actually writing drive currents to the Constant Current device
        ///
        /// @return     'true' if the Position has 'moved' and should trigger a re-send of Feedback.
        ///             This may be due to an actual movement or a change of error state.
        ///
        bool Step( bool dummyStep =false );

        /// Update the supervisor with the latest Output value.
        /// SHOULD be called every 100ms
        /// MUST be called after ExitOpenLoop when transitioning out of Open-Loop control.
        /// - Calculates a new SP for the axis controller
        /// - Generates any new events for the FSM
        /// - After recovery from a fault the first Update will be ignored to stop unintended movement,
        ///   UNLESS isAlwaysIntentional=true, which MUST be set if in a Closed-Loop Inc/Dec style of control,
        ///   where all Output changes are always due to intentional user action.
        ///   Without this, the first press after recovery from a fault, and subsequent button presses in the
        ///   same direction would be ignored until the first press in the other direction!
        /// http://hamctl/trac/ticket/6102
        /// http://hamctl/trac/ticket/6492
        /// NOTE that a change in output will not be counted as "Something Changed" during a continuous 'Ramp'.
        /// A change in the "Is Ramping" state is always counted as "Something Changed".
        /// http://hamctl/trac/ticket/7921
        ///
        void UpdateOutput( HamJet::Types::HJTypes::PercentageUnipolar output, bool isRamping,
                           bool isCommandedChange = false );

        /// Update the supervisor with the current hydraulic power state from the PCUPropulsionLine.
        /// Hydraulic power becoming 'present' will kick the AxisSupervisor state machine into a new attempt to achieve position.
        /// This essentially just controls whether errors are raised when the jet doesn't move as we expect.
        ///
        void UpdateHydraulicPowerState( bool present );

        /// Command to a position. This is used in jet setup.
        ///
        void SetupCommandOutput( HamJet::Types::HJTypes::PercentageUnipolar output );

        /// Exit the Jet Setup Position Command state.
        ///
        void ExitJetSetupPositionCommand();

        /// Output
        HamJet::Types::HJTypes::PercentageUnipolar AxisOutput;

        /// Field value of the position sensor (ratiometric)
        /// The sensor range is greater than the axis range (hydraulic cylinder length)
        HamJet::Types::HJTypes::Ratio SensorValue;

        /// SensorValue converted to axis position
        HamJet::Types::HJTypes::Signal AxisFeedback;

        // Configuration values

        /// Update our derived values when configuration values are updated
        ///
        void ConfigurationUpdated();

        /// ConfigurationIsOk property - indicates whether the configuration values of the Axis Supervisor are OK
        ///
        bool ConfigurationIsOk() const { return _configurationIsOk; }
        void SetConfigurationIsOk( bool configurationIsOk ) { _configurationIsOk = configurationIsOk; }

        /// The low limit for the position sensor as a field value (SensorValue)
        /// Defines hard to port or bucket fully down
        HamJet::Types::HJTypes::Ratio Low;
        /// The high limit for the position sensor as a field value (SensorValue)
        /// Defines hard to starboard or bucket fully up
        HamJet::Types::HJTypes::Ratio High;

        /// The margin of PV error within which the hydraulic controller is considered to have achieved position.
        /// Expressed as a percentage of the Axis span.
        HamJet::Types::HJTypes::PercentageLowShort ErrorThreshold;

        /// Time Interval to give up controlling if the set point hasn't
        /// been reached.
        HamJet::Types::HJTypes::TimeIntervalShort GiveUpOnUnachievedPositionTime;

        /// Time in ms that the PV must move within.
        /// Longer than this and it is 'stuck'
        uint16_t StuckTimeout;

        static_assert( (uint8_t)HamJet::Types::AVX3Types::AxisSupervisorDegradedFlagID::Number <= 16,
                       "Incorrect assumption about size of AxisSupervisorDegradedFlagID" );
        static_assert( (uint8_t)HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID::Number <= 16,
                       "Incorrect assumption about size of AxisSupervisorFailedFlagID" );

        // AxisSupervisor Faults are conditioned with its Faults Masks...
        // 'Failed' Flags = In 'Error' state; PV in error; SP lost or in error; 'Stuck'
        // 'Degraded' Flags = In 'Disturbed' state; in 'Gave Up' state
        bool HasFault() const;

        // Faults
        using FailedFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID>;
        using DegradedFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::AVX3Types::AxisSupervisorDegradedFlagID>;
        FailedFaultFlags FailedFaults() const { return _failedFaults; }
        DegradedFaultFlags DegradedFaults() const { return _degradedFaults; }

        bool IsStuck() const
        {
            return _failedFaults.Contains( HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID::Stuck ) &&
                   !_disabledFailedFaults.Contains( HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID::Stuck );
        }

        bool HasSensorFault() const
        {
            // These faults are currently NEVER disabled - but let's be future-proof...
            return ( _failedFaults.Contains( HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID::PVBad ) &&
                     !_disabledFailedFaults.Contains( HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID::PVBad ) ) ||
                   ( _failedFaults.Contains( HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID::PVError ) &&
                     !_disabledFailedFaults.Contains( HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID::PVError ) );
        }

        void DisableFault( HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID failedFlagID )
        {
            _disabledFailedFaults.Add( failedFlagID );
        }

        void DisableFault( HamJet::Types::AVX3Types::AxisSupervisorDegradedFlagID degradedFlagID )
        {
            _disabledDegradedFaults.Add( degradedFlagID );
        }

        void EnableFault( HamJet::Types::AVX3Types::AxisSupervisorFailedFlagID failedFlagID, bool clearFault = true )
        {
            if ( clearFault )
            {
                _failedFaults.Remove( failedFlagID );
            }
            _disabledFailedFaults.Remove( failedFlagID );
        }

        void EnableFault( HamJet::Types::AVX3Types::AxisSupervisorDegradedFlagID degradedFlagID, bool clearFault = true )
        {
            if ( clearFault )
            {
                _degradedFaults.Remove( degradedFlagID );
            }
            _disabledDegradedFaults.Remove( degradedFlagID );
        }

        /// Sets the polarity of the Solenoid Drive
        void SetSolenoidPolarityInversion( HamJet::Types::HJTypes::Discrete solenoidPolarityInversion )
        {
            Controller.SetSolenoidPolarityInversion( solenoidPolarityInversion );
        }
        HamJet::Types::HJTypes::Discrete SolenoidPolarityInversion() { return Controller.SolenoidPolarityInversion(); }

        /// Sets the polarity of the Position Sensor
        void SetPositionSensorValueInversion( HamJet::Types::HJTypes::Discrete positionSensorPolarityInversion )
        {
            _positionSensor.ValueInversion = positionSensorPolarityInversion;
        }
        HamJet::Types::HJTypes::Discrete PositionSensorValueInversion() { return _positionSensor.ValueInversion; }

        /// Called whenever SP or PV are set. Kicks the state machine if both SP and PV are good.
        ///
        void CheckGood();

        HamJet::Types::HJTypes::Position GetPositionFromSensorReading( HamJet::Types::HJTypes::Ratio sensorReading );

    private:
        /// True to turn debug/trace messages on.
        static const bool _Trace = false;


        // The various timeouts used in the Axis Supervisor FSM and input expiry

        /// Time to try and fix a disturbance before firing off the disturbed fault.
        /// PENDING: (CHL) Jet can move a long way in the wrong direction in this time
        static const uint_fast16_t _RecoveryTime = 2000;

        /// Time to keep driving in the settling stage where the control is close enough.
        static const uint_fast16_t _SettlementTime = 1000;

        // PENDING: AX: #6843 (500ms -> 5s) This is a hacked fix for now. FIX IT LATER!!!
        // PENDING:(WLF:)-JETSETUP:- To be replaced with SourceManager built-in Source expiry...
        /// Maximum time between demand updates. Past this we assume the sensor has failed and stop.
        /// PENDING: Not strictly needed as if the SP stops then the Interpolator will maintain the old value.
        static const uint_fast32_t _SPGrace = 1000 * 5;

        /// Amount the SP has to change to count as 'changed'
        static constexpr auto _ChangedThreshold = HamJet::Types::HJTypes::PercentageUnipolar::FromConstant( 1 );

        /// Amount the PV has to change to count as 'moved'
        static constexpr auto _MovedThreshold = HamJet::Types::HJTypes::Position::FromConstant( 0.01 );

        /// Margin in % of span that the PV can be past the end-stop limits before counting as an error
        static constexpr uint_fast8_t _EndstopMargin = 5;


        // Faults
        FailedFaultFlags _failedFaults;
        DegradedFaultFlags _degradedFaults;

        FailedFaultFlags _disabledFailedFaults;
        DegradedFaultFlags _disabledDegradedFaults;


        // Internal Functions

        /// Re-evaluate the complete set of Fault Flag Diagnostics for this supervisor.
        void DetermineFaults();

        /// Notify of state machine changes - required by our standard state machine implementation.
        /// Just used for tracing...
        void Changed( State previous, State current ) const override;

        /// IStateMachine Emit() function implementation.
        void Emit( Signal signal ) const override { (void)signal; };

        void SPTimeout();

        /// Read the latest feedback value and updated controller
        /// - Updates the PV of the axis controller
        /// - Calculates our normalised feedback value
        /// - Generates any new events for the FSM
        /// Called by Step()
        ///
        /// @return     'true' if the Sensor has 'moved' and should trigger a re-send of Feedback.
        ///             This may be due to an actual movement or a change of error state.
        bool UpdateSensorValue();

        bool PVGood() override;

        void ClearStuckFault() override;
        void SetStuckFault() override;
        void StartController() override;
        void StartSettlementTimer() override;
        void StartMovementTimer() override;
        void StartRecoveryTimer() override;
        void StartRunTimer() override;
        void StopController() override;
        void StopSetpointTimer() override;


        // Error Tolerance setting converted to scale factor of JetAxisController::Position
        HamJet::Types::HJTypes::Position _atThreshold;

        // Internal fault tracking (just to simplify fault determination)
        bool _isStuck;

        bool _spGood;
        bool _pvGood;
        bool _hasHydraulicPower;

        HamJet::Types::HJTypes::PercentageUnipolar _lastOutput;
        HamJet::Types::HJTypes::Position _axisPV;
        HamJet::Types::HJTypes::Position _lastAxisPV;
        HamJet::RTE::Utilities::ChangeDetector<bool> _lastIsRamping;
        // Status flag for configuration values
        bool _configurationIsOk;

        // Interpolates between the 100 ms demand and 10 ms loop tick (for determining SP)
        Interpolator _input;

        RatiometricSensor _positionSensor;
        SensorLinearityLookup _sensorLookup;

        // Our various Timer callback functors
        HamJet::RTE::Patterns::Functor<JetAxisSupervisorSTM, void> _timerFunctor;
        HamJet::RTE::Timing::Timer _timer;

        HamJet::RTE::Patterns::Functor<JetAxisSupervisorSTM, void> _giveUpFunctor;
        HamJet::RTE::Timing::Timer _giveUpTimer;

        HamJet::RTE::Patterns::Functor<JetAxisSupervisorSTM, void> _spFunctor;
        HamJet::RTE::Timing::Timer _spTimer;

        // Expose our internals to TestAxisSupervisor to allow it to fake timer ticks and fire private FSM events
        // PENDING (NE)
        friend class ::TestJetAxisSupervisor;
    };
}
