/// Supervisor for a Hydraulic position controller
/// Imported from bA2 AxisSupervisor
///

// Includes
#include "JetAxisSupervisorSTM.h"
#include "HJDataUtilities/Convert.h"

#include "HJHAL/HAL.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"

#include "HJDataUtilities/BitArithmetic.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Constant Data
namespace
{

// For JCUs, we MUST output valid Feedback at all times - even before we are bound or set-up. This is required for Field Support and Binding to
// be able to distinguish Steering / Reverse / Both JCUs.
// Therefore we must ALWAYS have a Sensor Lookup - even if it doesn't give us accurate values. It just needs to translate valid Sensor Readings
// into valid-looking Positions.
// CCUs do not have this requirement as they are never Steering / Reverse only. But they share the same code so they must come along for the ride.
//
const AVX3::JetAxisSupervisorSTM::SensorLinearityLookup::Point DefaultSensorLookupData[] =
{
    { Ratio::FromConstant( 0.0 ), Position::FromConstant( 0.0 ) },
    { Ratio::FromConstant( 1.0 ), Position::FromConstant( 1.0 ) },
};

}
// anonymouse namespace


// Class Implementation

namespace AVX3
{
    /// Create a new controller and set all of the parameters to decent defaults.
    /// The controller must be initialised by calling Init().
    ///
    JetAxisSupervisorSTM::JetAxisSupervisorSTM( const HALInterface& hal, uint_fast8_t stepInterval ) :
        Controller( stepInterval, hal.CurrentPlusChannel, hal.CurrentMinusChannel ),
        AxisOutput( PercentageUnipolar::Error ),
        SensorValue( Ratio::Error ),
        AxisFeedback( SignalBipolar::Error ),
        // Set default sensor range to 10%..90% of SignalBipolar range
        // These values were originally correct for AVX3 Simulation and JetSims - but they probably aren't now...
        // NOTE that we need non-zero values so that our Virgin Jet-Setup will be able to determine movement for Ideadband determination!
        // ALSO these must be valid at all times so that JCUs ALWAYS send valid Feedback so they can be distinguished between
        // Steering / Reverse / Both.
        Low( Ratio::FromConstant( 0.1 ) ),
        High( Ratio::FromConstant( 0.9 ) ),
        // Set default 'At' threshold to 3%
        // Will get overwritten by node record parameters in real code, but this is the value that will get used for unit tests
        ErrorThreshold( PercentageLowShort::FromConstant( 3 ) ),
        // Set default 'Give Up' threshold to 5s (chosen for historical reasons, it will at least allow some time for a default case)
        // Will get overwritten by node record parameters in real code, but this is the value that will get used for unit tests
        GiveUpOnUnachievedPositionTime( TimeIntervalShort::FromConstant( 5 ) ),
        // 400 ms was the old hard-coded default
        StuckTimeout( 400 ),
        _failedFaults{},
        _degradedFaults{},
        // Start with appropriate Faults disabled (Hydraulic Power is initialised to ABSENT below...)
        _disabledFailedFaults( AxisSupervisorFailedFlagID::Stuck ),
        _disabledDegradedFaults( { AxisSupervisorDegradedFlagID::Disturbed, AxisSupervisorDegradedFlagID::GaveUp } ),
        _isStuck( false ),
        _spGood( false ),
        _pvGood( false ),
        // Start with Hydraulic Power ABSENT (Fault Masks are set accordingly above...)
        _hasHydraulicPower( false ),
        _lastOutput( PercentageUnipolar::FromConstant( 0 ) ),
        _axisPV( Position::FromConstant( 0 ) ),
        _lastAxisPV( Position::FromConstant( 0 ) ),
        _lastIsRamping( false ),
        _positionSensor( hal.SensorChannel, hal.ReferenceChannel, hal.SensorPower12VSelectChannel ),
        // Sensor Lookup must be valid at all times so that JCUs ALWAYS send valid Feedback so they can be distinguished between
        // Steering / Reverse / Both.
        _sensorLookup( DefaultSensorLookupData ),
        _timerFunctor( this, &JetAxisSupervisorSTM::Timeout ),
        _timer( _timerFunctor ),
        _giveUpFunctor( this, &JetAxisSupervisorSTM::RunTimeout ),
        _giveUpTimer( _giveUpFunctor ),
        _spFunctor( this, &JetAxisSupervisorSTM::SPTimeout ),
        _spTimer( _spFunctor )
    {
        // Calculate values derived from configuration values
        ConfigurationUpdated();

        // The machine starts in Invalid and transitions to Off().
        // No need to feed the interpolator as it won't be used until the inputs come good
    }

    /// Called to (re-)calculate the values that are derived from configuration values
    ///
    void JetAxisSupervisorSTM::ConfigurationUpdated()
    {
        // ErrorThreshold is a PercentageLowShort (runs from 0 * Scale, to 25.0 * scale)
        // _atThreshold is a Position (runs from 0.0 * scale to 1.0 * scale)
        _atThreshold = Convert::FractionTo<Position>( ErrorThreshold, ( 100 * PercentageLowShort::Scale ), true );
    }

    bool JetAxisSupervisorSTM::HasFault() const
    {
        return ( _failedFaults.ContainsAnyExcept( _disabledFailedFaults ) ||
                 _degradedFaults.ContainsAnyExcept( _disabledDegradedFaults ) );
    }


    /// Called to initialise the controller. Starts up the state machine.
    ///
    void JetAxisSupervisorSTM::Init( const SensorInterface& sense )
    {
        if ( sense.CurrentSignalTypeSelect != HWMap::ChannelNone )
        {
            // PENDING: We do NOT support current signal type sensor for now.
            HAL::WritePin( sense.CurrentSignalTypeSelect, false, true );
        }
        _positionSensor.Configure( sense.SensorRhigh, sense.SensorRlow,
                                   sense.ReferenceRhigh, sense.ReferenceRlow );

        // Configuration may have been updated so handle it
        ConfigurationUpdated();

        StartMachine();
    }

    void JetAxisSupervisorSTM::SetSensorLookup( const SensorLinearityLookup& sensorLookup )
    {
        if ( sensorLookup.IsValid() )
        {
            _sensorLookup = sensorLookup;
        }
        else
        {
            // Sensor Lookup must be valid at all times so that JCUs ALWAYS send valid Feedback so they can be distinguished between
            // Steering / Reverse / Both.
            SensorLinearityLookup defaultLookup( DefaultSensorLookupData );
            _sensorLookup = defaultLookup;
        }
    }

    void JetAxisSupervisorSTM::SetSensorPower12V( bool select12V )
    {
        _positionSensor.SelectPower12V( select12V );
    }

    void JetAxisSupervisorSTM::SetOperational( bool operational )
    {
        if ( operational )
        {
            // First update the sensor so there is a chance of PVGood
            UpdateSensorValue();
            // Now start
            Start();
        }
        else
        {
            Stop();
        }
    }

    /// Steps the position controller.
    /// Expected to be called every 'Step Interval' (specified in the constructor).
    ///
    bool JetAxisSupervisorSTM::Step( bool dummyStep /*=false*/ )
    {
        bool moved = UpdateSensorValue();

        Position axisSP = _input.Step();

        Controller.Step( axisSP, _axisPV, dummyStep );

        // Check and see how close we are to the target
        Position err = axisSP - _axisPV;
        if ( Abs( err ) < _atThreshold )
        {
            // Close enough
            At();
        }
        else
        {
            NotAt();
        }

        // Update the Fault flags
        DetermineFaults();

        return moved;
    }

    /// Update the supervisor with the latest Output value.
    /// SHOULD be called every 100ms
    /// - Calculates a new SP for the axis controller
    /// - Generates any new events for the FSM
    void JetAxisSupervisorSTM::UpdateOutput( PercentageUnipolar output, bool isRamping,
                                             bool isCommandedChange /* = false */ )
    {
        if ( !isCommandedChange )
        {
            _spTimer.StartOneShot( _SPGrace );
        }

        // Capture the Output value.
        // This is used for Automated Testing via Diagnostics,
        // is recycled through this function when handling IncDec::None and used for setting up the jet
        AxisOutput = output;

        bool rampingChanged = false;
        _lastIsRamping.DetectChange( rampingChanged, isRamping );

        if ( !IsInRange( output ) )
        {
            // Output went bad (or 'Not Fitted')
            _spGood = false;
            _input.MarkInvalid();
            Bad();
        }
        else
        {
            if ( !_spGood )
            {
                // Output has just come good.
                if ( !isCommandedChange )
                {
                    // Reset _lastOutput so that we do not fire a Changed() event as the first good output may not be a "real" change in output.
                    // From bA2 Changeset 19436:
                    //  "Previously the FSM would immediately activate the AxisController as soon as good demand and feedback were seen.
                    //   This could result in an un-commanded action if a fault condition clears whilst the operator is not actively
                    //   manipulating the control inputs."
                    // This feature needs to only apply when the output may not be intentional movement, such as control from a Helm or Lever.
                    // Control from discrete user actions like Inc/Dec button presses needs to not mask the first change.
                    _lastOutput = output;
                }
                _spGood = true;
                CheckGood();
            }
            // This will be our SP.
            // Convert the input Percentage (0.0 - +100.0) to a Position (-0.2 - +1.2) for matching to the PV.
            _input.Feed( Convert::FractionTo<Position>( output, PercentageUnipolar::NominalMaximum ) );

            // We want to prevent movement via un-commanded actions, but allow all commanded actions to immediately resume control of the Jet Axis.
            // See #6517 (http://hamctl/trac/ticket/6517)
            // Due to #7799 (http://hamctl/trac/ticket/7799) we check the changes on ramp-applied output because turning on ramping is a result of
            // user action. Ramping is now ALL done back in the `PropulsionOutputController` - BUT we detect the ramp on/off here...
            // Any changes in this code should also trigger a regression test for #7921 (http://hamctl/trac/ticket/7921) and #8222 (http://hamctl/trac/ticket/8222).
            if ( isCommandedChange ||
                 rampingChanged ||
                // PercentageUnipolar is an unsigned type - so cast to a signed type for Abs()...
                // NOTE that we can simplify the casting as long as PercentageUnipolar::Maximum < INT16_MAX
                 ( Abs( (int16_t)(output - _lastOutput) ) >= _ChangedThreshold.BaseValue() ) )
            {
                // Output has changed enough to count as 'changed' OR a Ramp has been switched On or Off
                _lastOutput = output;
                SomethingChanged();
            }
        }
    }

    /// Read the latest feedback value and updated controller
    /// - Updates the PV of the axis controller
    /// - Calculates our normalised feedback value
    /// - Generates any new events for the FSM
    /// Called by Step()
    bool JetAxisSupervisorSTM::UpdateSensorValue()
    {
        // Update the position sensor reading and get the value
        _positionSensor.Update();
        Ratio sensorRatio = _positionSensor.Value();

        // Capture the feedback value for diagnostic purposes (used for setting up the jet)
        SensorValue = sensorRatio;

        HJTypes::Signal signal = HJTypes::Signal::Error;

        // Ratiometric Sensor ALWAYS returns a valid Ratio unless it has been somehow invalidated...
        if ( IsInRange( sensorRatio ) )
        {
            // Feedback value is not in error, but may still be out of range for our settings

            // Work out the margin (as % of span) that the PV can be past the end-stop limits before counting as an error
            Ratio margin = Ratio( static_cast<Ratio::BaseT>( ( Abs((int32_t)High.BaseValue() - (int32_t)Low.BaseValue()) * _EndstopMargin )
                                                                / 100 ) );

            if ( ( margin < Low ) && (sensorRatio < (Low - margin)) )
            {
                signal = HJTypes::Signal::OutOfRangeLow;
                _axisPV = Position::OutOfRangeLow;
            }
            else if ( sensorRatio > (High + margin) )
            {
                signal = HJTypes::Signal::OutOfRangeHigh;
                _axisPV = Position::OutOfRangeHigh;
            }
            else
            {
                _axisPV = GetPositionFromSensorReading( sensorRatio );
                // Note that Position is from -0.2 to 1.2, Signal is from -20% to +120%
                signal = Convert::ScaleTo<HJTypes::Signal, Position>( _axisPV,
                                                                        Position::Minimum, Position::Maximum,
                                                                        HJTypes::Signal::Minimum, HJTypes::Signal::Maximum );
            }
        }
        else
        {
            // Sensor reading is invalid
            // Leave `signal` as 'Error'... BUT set Feedback to 'Error' so we don't think it has "moved" below
            // PENDING:(WLF:)-Thunky-Jet - Is this right??? Should we leave AxisFeedback alone???
            AxisFeedback = HJTypes::Signal::Error;
        }

        bool moved = false;
        if ( !IsValid( signal ) )
        {
            // Feedback went bad
            _pvGood = false;
            Bad();
            moved = ( signal != AxisFeedback ) ? true : false;
        }
        else
        {
            _pvGood = true;
            CheckGood();

            if ( Abs( _axisPV - _lastAxisPV ) >= _MovedThreshold )
            {
                // PV has changed enough to count as 'moved'
                _lastAxisPV = _axisPV;
                Moved();
                // NOTE - This is expected to also catch the case where the old value was invalid and we have now just gone 'valid'
                moved = true;
            }
        }
        AxisFeedback = signal;
        return moved;
    }

    Position JetAxisSupervisorSTM::GetPositionFromSensorReading( Ratio sensorReading )
    {
        const Ratio extension = Convert::ScaleToNominalRange( sensorReading, Low, High );
        return _sensorLookup.Get( extension );
    }

    void JetAxisSupervisorSTM::CheckGood()
    {
        if ( _pvGood && _spGood )
        {
            Good();
        }
    }

    /// Update the supervisor with the current Hydraulic Power state from the PCUPropulsionLine
    void JetAxisSupervisorSTM::UpdateHydraulicPowerState( bool present )
    {
        if ( present )
        {
            // See if this counts as a "Changed" event - if so, kick the machine...
            if ( !_hasHydraulicPower )
            {
                SomethingChanged();
                // Clear Fault Masks AND any existing Fault Flags
                ClearStuckFault();
                // We kick the machine BEFORE clearing Fault Masks as some of these are state-based,
                // and we want to be in the correct state in case 'DetermineFaults' gets called during this process
                // ('DetermineFaults' is ultimately called in Main Thread).
                EnableFault( AxisSupervisorFailedFlagID::Stuck, true );
                EnableFault( AxisSupervisorDegradedFlagID::Disturbed, true );
                EnableFault( AxisSupervisorDegradedFlagID::GaveUp, true );
            }
            else
            {
                // Ensure the Mask is clear, but leave the Fault Flag as-is
                EnableFault( AxisSupervisorFailedFlagID::Stuck, false );
                EnableFault( AxisSupervisorDegradedFlagID::Disturbed, false );
                EnableFault( AxisSupervisorDegradedFlagID::GaveUp, false );
            }
        }
        else
        {
            DisableFault( AxisSupervisorFailedFlagID::Stuck );
            DisableFault( AxisSupervisorDegradedFlagID::GaveUp );
            DisableFault( AxisSupervisorDegradedFlagID::Disturbed );
        }
        _hasHydraulicPower = present;
    }

    void JetAxisSupervisorSTM::SetupCommandOutput( PercentageUnipolar output )
    {
        UpdateOutput( output, false, true );

        JetSetupCommandToPosition();
    }

    void JetAxisSupervisorSTM::ExitJetSetupPositionCommand()
    {
        if ( _state == State::JetSetupPositionCommand )
        {
            Stop();
        }
        else
        {
            _DEBUG_ASSERT_( false );
        }
    }

    void JetAxisSupervisorSTM::StartMovementTimer()
    {
        _timer.StartOneShot( StuckTimeout );
    }

    void JetAxisSupervisorSTM::StartRecoveryTimer()
    {
        _timer.StartOneShot( _RecoveryTime );
    }

    void JetAxisSupervisorSTM::StartSettlementTimer()
    {
        _timer.StartOneShot( _SettlementTime );
    }

    void JetAxisSupervisorSTM::StartController()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        Controller.Start();
    }

    void JetAxisSupervisorSTM::StopController()
    {
        Trace::WriteLineIf( _Trace, "%s:", __FUNCTION__ );
        _giveUpTimer.Stop();
        Controller.Stop();
    }

    void JetAxisSupervisorSTM::StopSetpointTimer()
    {
        // Required to stop expiry of SetPoint when in Open-Loop control.
        _spTimer.Stop();
    }

    void JetAxisSupervisorSTM::StartRunTimer()
    {
        // Note: Convert will default to 0 if time is out of range, which will result in the timer triggering the callback immediately.
        _giveUpTimer.StartOneShot( Convert::ToInteger<uint32_t>( GiveUpOnUnachievedPositionTime, 1000 ) );
    }

    void JetAxisSupervisorSTM::ClearStuckFault()
    {
        _isStuck = false;
    }

    void JetAxisSupervisorSTM::SetStuckFault()
    {
        // Record that we've been 'Stuck'.
        // This will generate the 'Stuck' Failed Fault Flag in 'DetermineFaults()',
        // BUT this/ is conditioned with the FailedFaultMask by the JCUControl Fault Monitor.
        // It will only cause an actual JCUControl Fault if we have control over the hydraulics
        //  - i.e. we were fully expecting it to move and it's definitely a fault that it didn't...
        _isStuck = true;
    }

    void JetAxisSupervisorSTM::Changed( State previous, State current ) const
    {
        static State last = State::Invalid;
        // Necessary evil for Unit Tests
        (void)previous;
        // Ignore anything in the 'Driving' inner loop to avoid spamming the Trace...
        if ( !SubstateOfDriving( current ) && current != last )
        {
            Trace::WriteLineIf( _Trace, "AxisSupervisor state = 0x%04X", current );
            last = current;
        }
    }

    /// SP hasn't been seen recently
    void JetAxisSupervisorSTM::SPTimeout()
    {
        Debug::WriteLineIf( _Trace && !Debug::TestMode, "%s()", __FUNCTION__ );
        AxisOutput = PercentageUnipolar::Error;
        _spGood = false;
        Bad();
    }

    bool JetAxisSupervisorSTM::PVGood()
    {
        return _pvGood;
    }

    void JetAxisSupervisorSTM::DetermineFaults()
    {
        // ALL these Faults are now masked by the Fault Monitor before generating JCUControl Fault Flags...
        // Only check SetPoint Errors when not Idle and not waiting for SP
        bool checkSP = ( !InOff() && _state != State::WaitingForSP );
        // Only check ProcessVariable Errors when not Idle
        bool checkPV = !InOff();

        // Recalculate the Failed faults from a fresh perspective
        FailedFaultFlags newFaults{};
        if ( _state == State::Error )
        {
            // Can't get into Error State unless something bad has happened
            newFaults.Add( AxisSupervisorFailedFlagID::ControllerError );
        }
        if ( checkPV && !_pvGood )
        {
            // Feedback (PV) only needs to be good when we're running
            newFaults.Add( AxisSupervisorFailedFlagID::PVBad );
        }
        if ( checkPV && !IsInRange( AxisFeedback ) )
        {
            // *Should* only be set when PVBad is also set (converse not true)
            newFaults.Add( AxisSupervisorFailedFlagID::PVError );
        }
        if ( checkSP && !_spGood )
        {
            // Demand (SP) should only be good if we're running and have our REAL address
            newFaults.Add( AxisSupervisorFailedFlagID::SPBad );
        }
        if ( checkSP && !IsInRange( AxisOutput ) )
        {
            // *Should* only be set when SPBad is also set (converse not true)
            newFaults.Add( AxisSupervisorFailedFlagID::SPError );
        }
        if ( _isStuck )
        {
            // This will be masked when we don't have hydraulic power
            newFaults.Add( AxisSupervisorFailedFlagID::Stuck );
        }
        _failedFaults = newFaults;

        // Clear/Set movement-related Flags as appropriate
        if ( _state == State::Achieved )
        {
            _degradedFaults.Remove( AxisSupervisorDegradedFlagID::Disturbed );
            _degradedFaults.Remove( AxisSupervisorDegradedFlagID::GaveUp );
        }
        if ( _state == State::Disturbed )
        {
            _degradedFaults.Add( AxisSupervisorDegradedFlagID::Disturbed );
        }
        if ( _state == State::GaveUp )
        {
            _degradedFaults.Add( AxisSupervisorDegradedFlagID::GaveUp );
        }
    }

}
// namespace AVX3
