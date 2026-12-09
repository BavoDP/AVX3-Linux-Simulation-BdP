/// Controls the mode and RPM or Power or Torque of a single electric machine.
/// Actioning outputs and obtaining feedback is deferred to an ElectricMachineInterface class,
/// the concrete type of which will depend what type of system we're talking to.
/// Also monitors for various types of control fault.
///

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"

#include "ESIUControlInterfaceParameters.h"

#include "ElectricMachineController.h"

using namespace AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Data::Utilities;

using HamJet::Protocols::ISO11783Protocol::AddressGlobal;


ElectricMachineController::ElectricMachineController( ElectricMachineInterface& emInterface,
                                                      AvailableElectricMachineModesFunctor& availableElectricMachineModes ) :
    _emInterface{ emInterface },
    _availableElectricMachineModes{ availableElectricMachineModes }
{
}

void ElectricMachineController::CheckForCorrectMode()
{
    const auto modeFeedback = _feedback.Mode;
    const bool inCorrectModeNow = modeFeedback == _outputTracker.LastModeOutput();
    const bool modeFeedbackChanged = modeFeedback != _lastModeFeedback;

    _outputTracker.UpdateFeedback( modeFeedback, _feedback.InLocal );

    if ( inCorrectModeNow || _feedback.InLocal )
    {
        _unexpectedlyChangedMode.Decrement();
    }
    else if ( modeFeedbackChanged &&
              !_outputTracker.HasOutputRecentlyChangedTo( modeFeedback ) &&
              modeFeedback != ElectricMachineMode::Unknown )
    {
        // Detect an unexpected change if:
        //   - We're not in the correct mode AND
        //   - The feedback has changed AND
        //   - We didn't recently request a change to that mode AND
        //   - The Feedback isn't Unknown (we raise the "ModeUnknown" fault for Unknown mode, not "Unexpectedly Entered Mode")
        // The leaky bucket will instantly fault, and only start emptying when we're in the correct mode
        //
        // MJF: There's a potential race condition here. If the ESE is killed and then restarted, then the feedback changes from
        // ::Unknown to ::Off. Previously this was causing a Control Fault Alarm, as our Mode Output was ::RPM when comms were lost.
        // However, we now set the Mode Output to ::Off as of r40466, so it's unlikely that we'll see it unless the ECS is connected
        // with a non-Off mode.
        _unexpectedlyChangedMode.Increment();
        _modeUnexpectedlyEntered = modeFeedback;
    }
    // else we're still in the masked period following a mode output change, or we're already flagging a follow-up fault
    _lastModeFeedback = modeFeedback;
}

void ElectricMachineController::CheckRPM()
{
    // Only check for RPM control related faults when the electric machine is in RPM mode, not in Local,
    // and we have a valid output and valid feedback
    const auto rpmFeedback = _feedback.RPM;

    if ( ( _feedback.Mode == ElectricMachineMode::RPM ) &&
         !_feedback.InLocal &&
         IsInRange( _lastRPMOutput ) && IsInRange( rpmFeedback ) &&
         IsInRange( ESIUControlInterfaceParameters::ElectricMachineRPMFollowUpWaitTime() ) )
    {
        // Don't count a change from NotFitted as a change
        const bool rpmFeedbackChanged = !Equals( rpmFeedback, _lastDifferentRPMFeedback, RPMFeedbackChangeThreshold ) &&
            IsInRange( _lastDifferentRPMFeedback );
        const uint32_t followUpTimeMs = Convert::ToInteger<uint32_t>( ESIUControlInterfaceParameters::ElectricMachineRPMFollowUpWaitTime(), 1000 );

        if ( rpmFeedbackChanged || !IsInRange( _lastDifferentRPMFeedback ) )
        {
            // Only update Last Changed RPM Feedback if it changed over threshold. This ensures we don't miss slow changes
            Trace::WriteLineIf( _Trace, "Feedback changed %u -> %u", _lastDifferentRPMFeedback, rpmFeedback );
            _lastDifferentRPMFeedback = rpmFeedback;
        }

        const bool rpmOutputChanged = !Equals( _lastRPMOutput, _lastDifferentRPMOutput, RPMOutputChangeThreshold );
        if ( rpmOutputChanged )
        {
            // Only update Last Changed RPM Output when we detect a change to prevent missing slow changes
            _lastDifferentRPMOutput = _lastRPMOutput;
            _rpmOutputStableTimer.Start( followUpTimeMs );
        }

        const auto rpmMatchThreshold = ( rpmFeedback > _lastRPMOutput ) ? RPMTooHighThreshold : RPMTooLowThreshold;
        const bool rpmMatches = Equals( rpmFeedback, _lastRPMOutput, rpmMatchThreshold );

        if ( rpmMatches )
        {
            // RPM matches demand! Stop any running timer and let the bucket drain out
            _rpmFollowUpTimer.Stop();
            _rpmChangeTimer.Stop();
            _unexpectedlyChangedRPM.Decrement();
        }
        else
        {
            if ( rpmOutputChanged )
            {
                // Output changed above threshold - (re)-start the timer
                _rpmFollowUpTimer.Start( followUpTimeMs );
            }

            if ( !_rpmFollowUpTimer.IsRunning() &&
                 _rpmOutputStableTimer.IsExpired() &&
                 !_outputTracker.HasOutputRecentlyChanged() )
            {
                // Not waiting for a follow up, and the RPM and mode output has been stable for longer than the expected follow up time.
                // if the RPM no longer matches that means it unexpectedly changed
                _unexpectedlyChangedRPM.Increment();
            }

            // Since we restart the timer whenever the output changes, we could never report "failed to follow
            // up" if the output never settled, so we also need to catch cases where the machine isn't
            // responding at all
            if ( rpmFeedbackChanged )
            {
                _rpmChangeTimer.Stop();
            }
            else
            {
                _rpmChangeTimer.StartIfNotAlreadyRunning( followUpTimeMs );
            }
        }

        // Note: The same RPMTooLowThreshold as rpmMatches above, but only for reductions in RPM,
        // and only if a power limit is active.
        if ( _emInterface.PropulsionPowerLimitIsActive() &&
             !IsWithinToleranceOrAbove( rpmFeedback, _lastRPMOutput, RPMTooLowThreshold ) )
        {
            _powerLimitIsReducingRPM.Increment();
        }
        else
        {
            _powerLimitIsReducingRPM.Decrement();
        }
    }
    else
    {
        // Not controlling RPM. Stop the follow-up timer and let the buckets drain out
        _rpmFollowUpTimer.Stop();
        _rpmChangeTimer.Stop();
        _unexpectedlyChangedRPM.Decrement();
        _powerLimitIsReducingRPM.Decrement();
    }

}

void ElectricMachineController::Tick()
{
    if ( _outputControllerExpiry.IsExpired() )
    {
        Trace::WriteLineIf( _Trace, "%s - Output Controller %s Expiry Is Expired", __FUNCTION__, ToString( _emInterface.Location() ) );

        ClearActiveOutput();
    }

    // Tick the electric machine interface
    _emInterface.Tick();
}

void ElectricMachineController::SendFeedback( NetworkPortReference networkReference )
{
    ElectricMachineFeedback& message = _feedback;

    _emInterface.PopulateElectricMachineFeedback( message );
    message.Location = _emInterface.Location();
    message.PowerLimitIsActive = _emInterface.PropulsionPowerLimitIsActive();

    if ( ESIUControlInterfaceParameters::ElectricMachineInvertRotationSense() )
    {
        message.RPM = AdditiveInverse( message.RPM );
        message.Torque = AdditiveInverse( message.Torque );
    }

    // Check for correct mode & RPM related faults before checking the
    // allowed modes as the allowed modes can depend on faults
    CheckForCorrectMode();
    CheckRPM();

    const auto allowedModes = _availableElectricMachineModes( _emInterface.Location() );
    message.OffModeIsAvailable = allowedModes.Contains( ElectricMachineMode::Off );
    message.RPMModeIsAvailable = allowedModes.Contains( ElectricMachineMode::RPM );
    message.PowerModeIsAvailable = allowedModes.Contains( ElectricMachineMode::Power );
    message.TorqueModeIsAvailable = allowedModes.Contains( ElectricMachineMode::Torque );

    NetworkService::Send( &message, networkReference );
}

void ElectricMachineController::SetOutput( ElectricMachineMode mode, RPMBipolar rpm,
                                           PowerUltraHighBipolar power, TorqueBipolar torque )
{
    _lastRPMOutput = rpm;
    ElectricMachineMode& outputMode = mode;
    if ( ESIUControlInterfaceParameters::ElectricMachineInvertRotationSense() )
    {
        rpm = AdditiveInverse( rpm );
        torque = AdditiveInverse( torque );
    }
    if ( _emInterface.SetElectricMachineOutput( outputMode, rpm, power, torque ) )
    {
        _outputControllerExpiry.Start( OutputExpiryTime );
    }
    // http://hamctl/trac/ticket/10234
    // Moved the start of timer here , so that It will take the actual mode output
    // which has been detemined after considering mode availability and the mode feedback.
    _outputTracker.UpdateOutput( outputMode );
}

void ElectricMachineController::ClearActiveOutput()
{
    if ( _outputControllerExpiry.IsRunning() )
    {
        Trace::WriteLineIf( _Trace, "%s - Clearing Command for %s", __FUNCTION__, ToString( _emInterface.Location() ) );

        SetOutput( ElectricMachineMode::Off, RPMBipolar::NotFitted,
                   PowerUltraHighBipolar::NotFitted, TorqueBipolar::NotFitted );

        _outputControllerExpiry.Stop();
    }
}

bool ElectricMachineController::RPMUnknown() const
{
    // PENDING: We could add some grace time (possibly using the ModeRecentlyChangedTimer) to handle a possible race condition
    // where the Mode changes before the Feedback is available.
    const auto& feedback = _feedback;
    if ( feedback.InLocal )
    {
        // Anything goes when In Local:
        return false;
    }

    if ( feedback.Mode == ElectricMachineMode::Off ||
         feedback.Mode == ElectricMachineMode::NotFitted ||
         feedback.Mode == ElectricMachineMode::Unknown )
    {
        // It is OK for RPM to go NotFitted when the Electric Machine is not being driven, as long as it comes back as soon as
        // the Mode changes.
        return !IsValid( feedback.RPM );
    }
    else
    {
        return !IsInRange( feedback.RPM );
    }
}

bool ElectricMachineController::PowerChangedUnexpectedly() const
{
    // PENDING: SEHX IPA: To determine algorithm
    return false;
}

bool ElectricMachineController::PowerNotFollowingUp() const
{
    // PENDING: SEHX IPA: To determine algorithm
    return false;
}

bool ElectricMachineController::PowerUnknown() const
{
    // PENDING: We could add some grace time (possibly using the ModeRecentlyChangedTimer) to handle a possible race condition
    // where the Mode changes before the Feedback is available.
    if ( _feedback.InLocal )
    {
        // We may not even have the ability to control Power ourselves, but the EM may be put in Power Mode
        // by the ECS's Local Controller. There's no point in raising an Alarm on this. Anything goes when In Local:
        return false;
    }

    if ( _feedback.Mode == ElectricMachineMode::Power )
    {
        return !IsInRange( _feedback.Power );
    }
    else
    {
        // It is OK for Power to go NotFitted when the Electric Machine is not being driven in Power mode, especially when no Power control
        // is Fitted, as long as it comes back as soon as the Mode changes.
        return !IsValid( _feedback.Power );
    }
}

bool ElectricMachineController::TorqueChangedUnexpectedly() const
{
    // PENDING: SEHX IPA: To determine algorithm
    return false;
}

bool ElectricMachineController::TorqueNotFollowingUp() const
{
    // PENDING: SEHX IPA: To determine algorithm
    return false;
}

bool ElectricMachineController::TorqueUnknown() const
{
    // PENDING: We could add some grace time (possibly using the ModeRecentlyChangedTimer) to handle a possible race condition
    // where the Mode changes before the Feedback is available.
    if ( _feedback.InLocal )
    {
        // We may not even have the ability to control Torque ourselves, but the EM may be put in Torque Mode
        // by the ECS's Local Controller. There's no point in raising an Alarm on this. Anything goes when In Local:
        return false;
    }

    if ( _feedback.Mode == ElectricMachineMode::Torque )
    {
        return !IsInRange( _feedback.Torque );
    }
    else
    {
        // It is OK for Torque to go NotFitted when the Electric Machine is not being driven in Torque mode, especially when no Torque control
        // is Fitted, as long as it comes back as soon as the Mode changes.
        return !IsValid( _feedback.Torque );
    }
}

bool ElectricMachineController::ModeUnknown() const
{
    // Mask during transitions - sometimes the mode will transiently enter Unknown during a transition (on Danfoss systems at least)
    return !_outputTracker.HasOutputRecentlyChanged() &&
           ( _feedback.Mode == ElectricMachineMode::Unknown );
}

bool ElectricMachineController::EnteredModeUnexpectedly( ElectricMachineMode mode ) const
{
    // No need to mask here - we only increment the _unexpectedlyChangedMode bucket when a transition
    // hasn't happened recently.
    return _unexpectedlyChangedMode.IsFaulty() && ( _modeUnexpectedlyEntered == mode );
}

bool ElectricMachineController::FailedToEnterMode( ElectricMachineMode mode ) const
{
    return _outputTracker.FailedToEnterMode() && ( _outputTracker.LastModeOutput() == mode );
}

bool ElectricMachineController::PowerLimitIsReducingRPM() const
{
    return _powerLimitIsReducingRPM.IsFaulty();
}

bool ElectricMachineController::RPMNotFollowingUp() const
{
    if ( _rpmFollowUpTimer.IsExpired() )
    {
        Trace::WriteLineIf( _Trace, "Follow up Timer expired" );
    }
    if ( _rpmChangeTimer.IsExpired() )
    {
        Trace::WriteLineIf( _Trace, "No RPM Change" );
    }
    return _rpmFollowUpTimer.IsExpired() || _rpmChangeTimer.IsExpired();
}

// Mode Output Tracker implementation:

void ElectricMachineController::ModeOutputTracker::UpdateOutput( ElectricMachineMode output )
{
    if ( output != _lastModeOutput )
    {
        _lastModeOutput = output;
        StartFollowUpTimer( output );
    }
}

void ElectricMachineController::ModeOutputTracker::StartFollowUpTimer( ElectricMachineMode output )
{
    if ( IsInRange( ESIUControlInterfaceParameters::ElectricMachineModeChangeWaitTime() ) )
    {
        const uint32_t modeChangeWaitTimeMs = Convert::ToInteger<uint32_t>( ESIUControlInterfaceParameters::ElectricMachineModeChangeWaitTime(), 1000 );
        _modeFollowUpTimer.Start( modeChangeWaitTimeMs );
        if ( auto* ptimer = TimerFor( output );
             ptimer != nullptr )
        {
            ptimer->Start( modeChangeWaitTimeMs );
        }
    }
}

void ElectricMachineController::ModeOutputTracker::UpdateFeedback( ElectricMachineMode feedback, bool inLocal )
{
    if ( feedback == _lastModeOutput || inLocal )
    {
        _modeFollowUpTimer.Stop();
    }

    if ( !inLocal && _wasInLocal && ( feedback != _lastModeOutput ) )
    {
        // Left local. If not in the correct mode, restart the appropriate follow up timer
        StartFollowUpTimer( _lastModeOutput );
    }
    _wasInLocal = inLocal;

    // Stop any expired Mode Recently Changed Timer
    for ( auto& timer : _modeOutputRecentlyChangedToTimers )
    {
        if ( timer.IsExpired() )
        {
            timer.Stop();
        }
    }
}

bool ElectricMachineController::ModeOutputTracker::HasOutputRecentlyChangedTo( ElectricMachineMode mode ) const
{
    if ( const auto* ptimer = TimerFor( mode );
         ptimer != nullptr )
    {
        return ptimer->IsActive();
    }
    return false;
}

bool ElectricMachineController::ModeOutputTracker::HasOutputRecentlyChanged() const
{
    for ( const auto& timer : _modeOutputRecentlyChangedToTimers )
    {
        if ( timer.IsActive() )
        {
            return true;
        }
    }
    return false;
}

ElectricMachineMode ElectricMachineController::ModeOutputTracker::LastModeOutput() const
{
    return _lastModeOutput;
}

ExpiryTimer* ElectricMachineController::ModeOutputTracker::TimerFor( ElectricMachineMode mode )
{
    return const_cast<ExpiryTimer*>( const_cast<const ElectricMachineController::ModeOutputTracker&>( *this ).TimerFor( mode ) );
}

const ExpiryTimer* ElectricMachineController::ModeOutputTracker::TimerFor( ElectricMachineMode mode ) const
{
    static_assert( (uint32_t)ElectricMachineMode::Off == 1 &&
                   (uint32_t)ElectricMachineMode::Torque == _OutputModes );
    if ( mode < ElectricMachineMode::Off || mode > ElectricMachineMode::Torque )
    {
        return nullptr;
    }
    return &_modeOutputRecentlyChangedToTimers[(uint32_t)mode-1];
}
