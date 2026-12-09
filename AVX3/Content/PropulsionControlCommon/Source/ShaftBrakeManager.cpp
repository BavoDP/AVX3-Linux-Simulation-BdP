/// ShaftBrakeManager.
///
/// Static class for controlling the ShaftBrake.
/// This class exists as we can not make the BaseShaftBrakeSTM
/// classes static due to virtual functions.
/// This class creates an instance of a ShaftBrake and provides static
/// functions to control the ShaftBrake.
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"
#include "HJTypes/Utilities.h"

#include "ShaftBrakeManager.h"
#include "FeedbackManager.h"
#include "ShaftBrakeSTM.h"
#include "BaseShaftBrakeSTM.h"
#include "PowertrainOutput.h"
#include "InterlockOverrideMonitor.h"
#include "PropulsionControlParameters.h"
#include "PropulsionOutputController.h"
#include "EmergencyDisengageMonitor.h"
#include "MuxManager.h"
#include "DIO.h"


using AVX3::ShaftBrakeManager;

using namespace AVX3;
using namespace HamJet::Comms;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Drivers;
using namespace HamJet::Models;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;


// Defines & Macros
using ShaftBrakeConfiguration = HamJet::Types::HJTypes::ShaftBrakeConfiguration;
// Types

// External Functions & Data

// Global data

// Local data

bool ShaftBrakeManager::_isShaftBrakeEngaged = false;
bool ShaftBrakeManager::_isShaftBrakeFailed = false;
bool ShaftBrakeManager::_isShaftBrakeInhibited = false;
bool ShaftBrakeManager::_hasShaftBrakeFollowupFault = false;
bool ShaftBrakeManager::_shaftSpeedAboveThresholdDetected = false;
ShaftBrakeSTM ShaftBrakeManager::_shaftBrake;

// Constant data

// Local Functions

// Class Implementation

void ShaftBrakeManager::HandleNewParametersLoaded()
{
    // PENDING: As we only restart the ShaftBrakeSTM when becoming Operational, this structure only works assuming
    // Parameters are only updated when not Operational. This is currently true, but when/if CAP lands this may change.
    _shaftBrakeConfiguration = PropulsionControlParameters::ShaftBrakeConfiguration();
}
void ShaftBrakeManager::HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                                 OperatingConditionSTM::State previous, OperatingConditionSTM::State current )
{
    if ( psignallingSTM->SubstateOfOperational( current ) && !psignallingSTM->SubstateOfOperational( previous ) )
    {
        // Became Operational

        _shaftBrake.Start( _shaftBrakeConfiguration );
    }
    else if ( psignallingSTM->SubstateOfOperational( previous ) && !psignallingSTM->SubstateOfOperational( current ) )
    {
        // Dropped out of Operational. Put the ShaftBrake STM to stop.

        _shaftBrake.Stop();
    }
    else
    {
        // No relevant change to Operating Condition
    }
}
void ShaftBrakeManager::Tick()
{
    UpdateInputs();
    if ( IsShaftBrakeEngaged() )
    {
        _brakeDisengagedTimer.Stop();
        if ( _shaftBrakeConfiguration == ShaftBrakeConfiguration::Manual )
        {
            // Parameter must be in-range: guaranteed by NRC check
            _brakeEngagedTimer.StartIfNotAlreadyRunning( PropulsionControlParameters::ShaftBrakeEngagementDelay() );
        }
        else
        {
            if ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeFailure ||
                 _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeInhibited )
            {
                // Parameter must be in-range: guaranteed by NRC check
                _brakeEngagedTimer.StartIfNotAlreadyRunning( PropulsionControlParameters::ShaftBrakeMonitorDelay() );
            }
            else if ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeActiveMonitor )
            {
                _brakeEngagedTimer.Stop();
            }
            else if ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeActiveDelay )
            {
                _shaftSpeedAboveThresholdDetected = false;
            }
            else
            {
                _brakeEngagedTimer.StartIfNotAlreadyRunning( _SignalDetectionTime );
            }
        }
        _shaftBrakeFollowupTimer.Stop();

    }
    else
    {
        _brakeEngagedTimer.Stop();
        _brakeDisengagedTimer.StartIfNotAlreadyRunning( _SignalDetectionTime );
        if ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeActiveMonitor )
        {
            _shaftBrakeFollowupTimer.StartIfNotAlreadyRunning( _ShaftBrakeEngagedInactiveDetectionTime );
        }
        else
        {
            _shaftBrakeFollowupTimer.Stop();
        }
    }
    if ( _brakeEngagedTimer.IsExpired() )
    {
        _shaftBrake.InputBrakeEngaged();
    }

    if ( _brakeDisengagedTimer.IsExpired() )
    {
        _shaftBrake.InputBrakeNotEngaged();
    }

    if ( IsShaftBrakeFailed() )
    {
        _brakeNotFailedTimer.Stop();
        _shaftBrake.InputBrakeFailed();
    }
    else
    {
        if ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeFailure )
        {
            _brakeNotFailedTimer.StartIfNotAlreadyRunning( _SignalDetectionTime );
        }
    }
    if ( _brakeNotFailedTimer.IsExpired() )
    {
        _shaftBrake.InputBrakeNotFailed();
    }

    if ( IsShaftBrakeInhibited() )
    {
        _brakeNotInhibitedTimer.Stop();
        _shaftBrake.InputBrakeInhibited();
    }
    else
    {
        if ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeInhibited )
        {
            _brakeNotInhibitedTimer.StartIfNotAlreadyRunning( _SignalDetectionTime );
        }
    }
    if ( _brakeNotInhibitedTimer.IsExpired() )
    {
        _shaftBrake.InputBrakeNotInhibited();
    }

    _shaftBrake.Tick();

    if ( ActivationCriteriaIsMet() )
    {
        _shaftBrake.ActivateShaftBrake();
    }
    if ( DeactivationCriteriaIsMet() )
    {
        _shaftBrake.DeactivateShaftBrake();
    }

    if ( ( PropulsionOutputController::ShaftEngagementDemand() == HamJet::Types::HJTypes::GearboxState::Neutral ) ||
         ( PowertrainOutput::Controller().ShiftWouldBeInhibited() == true ) )
    {
        Trace::WriteLineIf( _Trace, "ShaftEngagementDemandIsNeutralOrShiftInhibited" );
        // The ShiftWouldBeInhibited check here really is only concerned with inhibiting engagement, not disengagement.
        // However, this trigger only has an effect when in ShaftBrakeDeactivate, which means we must be in Neutral.
        // So there's no need to double-check that the Feedback is in Neutral here.
        _shaftBrake.ShaftEngagementDemandIsNeutralOrShiftInhibited();
    }

    if ( PropulsionOutputController::ShaftEngagementDemand() == GearboxState::Drive ||
         PropulsionOutputController::ShaftEngagementDemand() == GearboxState::Backflush )
    {
        Trace::WriteLineIf( _Trace, "GearDemandIsNotNeutral" );
        _shaftBrake.GearDemandIsNotNeutral();
    }

    if ( FeedbackManager::ShaftEngagement() == GearboxState::Neutral )
    {
        Trace::WriteLineIf( _Trace, "Manual-ShaftEngagementFeedbackNeutral" );
        _shaftBrake.ShaftEngagementFeedbackNeutral();
    }
    else if ( FeedbackManager::ShaftEngagement() == GearboxState::Drive ||
              FeedbackManager::ShaftEngagement() == GearboxState::Backflush )
    {
        Trace::WriteLineIf( _Trace, "%s:ShaftEngagementFeedbackNotNeutral", __FUNCTION__ );
        _shaftBrake.ShaftEngagementFeedbackNotNeutral();
    }
    else
    {
        // Do nothing.
    }

    UpdateOutputs();

    _hasShaftBrakeFollowupFault = ( ( _shaftBrakeFollowupTimer.IsExpired() && _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeActiveMonitor ) );

    if ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeActiveMonitor &&
         !ShaftSpeedIsWithinThreshold() )
    {
        // _shaftSpeedAboveThresholdDetected will be cleared only when the the Shaft is rotating within the threshold and
        // engagement of shaft brake is attempted again.
        _shaftSpeedAboveThresholdDetected = true;
        _shaftBrake.ShaftSpeedIsAboveThreshold();
    }

    // Sort out the output monitoring
    // Note that we can only monitor the outputs if we're using an output channel that supports it, but
    // OutputMonitorManager will take care of that for us.
    if ( !MuxManager::HaveMux() || ( _shaftBrake.GetState() != BaseShaftBrakeSTM::State::ShaftBrakeActiveMonitor ) )
    {
        // If we don't have the Mux, there's no way we can do output monitoring
        // Even if we have the Mux, only want to monitor while in the ShaftBrakeActiveMonitor state
        OutputMonitorManager::ResetAndPause( HJTypes::OutputFunction::DriveShaftBrake );
    }
    else
    {
        // Enable monitoring by un-pausing when in the "Shaft Brake Active Monitor" state
        OutputMonitorManager::SetIsPaused( HJTypes::OutputFunction::DriveShaftBrake, false );
    }
}

Discrete ShaftBrakeManager::CheckShaftBrakeActivation( HamJet::Types::HJTypes::ShaftBrakeConfiguration controlMode )
{
    Discrete activationCriteriaIsMet = Discrete::NotFitted;
    switch ( controlMode )
    {
        case ShaftBrakeConfiguration::Auto:
        {
            bool isMet = !InterlockOverrideMonitor::IsInterlockOverrideActive() &&
                !_isShaftBrakeFailed && !_isShaftBrakeInhibited;
            activationCriteriaIsMet = isMet ? Discrete::On : Discrete::Off;
            break;
        }
        case ShaftBrakeConfiguration::EmergencyDisengage:
        {
            bool isMet = EmergencyDisengageIsActive() &&
                !InterlockOverrideMonitor::IsInterlockOverrideActive() &&
                !_isShaftBrakeFailed && !_isShaftBrakeInhibited;
            activationCriteriaIsMet = isMet ? Discrete::On : Discrete::Off;
            break;
        }
        case ShaftBrakeConfiguration::Manual:
        case ShaftBrakeConfiguration::NotFitted:
        {
            // We don't need to worry about activation or deactivation if no shaft brake is fitted
            // or if one is fitted but it is manually controlled
            // Leave activationCriteriaIsMet as Discrete::NotFitted
            break;
        }
    }


    if ( activationCriteriaIsMet == Discrete::On )
    {
        _activationCriteriaTimer.StartIfNotAlreadyRunning( _ShaftBrakeActivationCriteriaMetDelay );
    }
    else if ( activationCriteriaIsMet == Discrete::Off )
    {
        _activationCriteriaTimer.Stop();
    }
    // else no need to start or stop any timers
    return activationCriteriaIsMet;
}

bool ShaftBrakeManager::ActivationCriteriaIsMet()
{
    return ( ( CheckShaftBrakeActivation( _shaftBrakeConfiguration ) == Discrete::On ) && _activationCriteriaTimer.IsExpired() );
}

bool ShaftBrakeManager::DeactivationCriteriaIsMet()
{
    return( ( CheckShaftBrakeActivation( _shaftBrakeConfiguration ) == Discrete::Off ) );
}

bool ShaftBrakeManager::IsShaftBrakeEngaged()
{
    return _isShaftBrakeEngaged;
}

bool ShaftBrakeManager::IsShaftBrakeFailed()
{
    return _isShaftBrakeFailed;
}

bool ShaftBrakeManager::IsShaftBrakeInhibited()
{
    return _isShaftBrakeInhibited;
}

bool ShaftBrakeManager::IsShaftBrakeActive()
{
    bool shaftbrakeActive = false;
    shaftbrakeActive = ( _shaftBrake.SubstateOfManualShaftBrakeActive( _shaftBrake.GetState() ) ) ||
        ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeActiveRequest ) ||
        ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeActiveMonitor );
    return shaftbrakeActive;
}

bool ShaftBrakeManager::GearShiftInhibit()
{

    bool inhibit = false;
    inhibit = ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ManualShaftBrakeActive ) ||
        ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::GearShiftDeny );
    if ( inhibit )
    {
        Trace::WriteLineIf( _Trace, " GearShiftInhibit = %d ", inhibit );
    }
    return inhibit;
}

bool ShaftBrakeManager::IsForcingNeutral()
{
    return ( ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ManualShaftBrakeActiveDisengageGearbox ) ||
             ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::DisengageGearbox ) ) ? true : false;
}

bool ShaftBrakeManager::IsRequestingThrottleShutdown()
{
    return ( ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ManualShaftBrakeActiveDisengageGearbox ) ||
             ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ManualShaftBrakeActive ) ||
             ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::DisengageGearbox ) ||
             ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::GearShiftDeny ) ) ? true : false;
}

bool ShaftBrakeManager::DelayShaftEngagement()
{
    return ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeDeactivateGearRequest ) ? true : false;
}

void ShaftBrakeManager::UpdateInputs()
{
    if ( const auto shaftBrake = DIO::ReadInput( InputFunction::ShaftBrakeEngaged );
         IsFitted( shaftBrake ) )
    {
        _isShaftBrakeEngaged = ( shaftBrake == Discrete::On );
    }
    if ( const auto shaftBrakeFailed = DIO::ReadInput( HJTypes::InputFunction::ShaftBrakeFailed );
         IsFitted( shaftBrakeFailed ) )
    {
        _isShaftBrakeFailed = ( shaftBrakeFailed == Discrete::On );
    }
    if ( const auto shaftBrakeInhibit = DIO::ReadInput( HJTypes::InputFunction::ShaftBrakeInhibit );
         IsFitted( shaftBrakeInhibit ) )
    {
        _isShaftBrakeInhibited = ( shaftBrakeInhibit == Discrete::On );
    }
}

void ShaftBrakeManager::UpdateOutputs()
{
    const BaseShaftBrakeSTM::State state = _shaftBrake.GetState();
    const bool driveShaftBrake = ( state == BaseShaftBrakeSTM::State::ShaftBrakeActiveRequest || state == BaseShaftBrakeSTM::State::ShaftBrakeActiveMonitor );
    (void)DIO::WriteOutputDeferred( HJTypes::OutputFunction::DriveShaftBrake, driveShaftBrake );
}

bool ShaftBrakeManager::ShaftSpeedIsWithinThreshold()
{
    // Parameter must be in-range: guaranteed by NRC check
    const RPM shaftSpeedThresholdTolerance = ( _ShaftBrakeFailureExtraTolerancePercent * PropulsionControlParameters::ShaftBrakeShaftSpeedThreshold() ) / 100;
    const bool shaftSpeedIsBelowLimit = HamJet::Data::Utilities::IsWithinToleranceOrBelow( FeedbackManager::JetShaftSpeed().Value,
                                                                                           PropulsionControlParameters::ShaftBrakeShaftSpeedThreshold(),
                                                                                           shaftSpeedThresholdTolerance );
    return shaftSpeedIsBelowLimit;
}

bool ShaftBrakeManager::EmergencyDisengageIsActive()
{
    return EmergencyDisengageMonitor::IsEmergencyDisengageActive();
}

LinearThrottle ShaftBrakeManager::MaximumSafeThrottle()
{
    const BaseShaftBrakeSTM::State shaftBrakeState = _shaftBrake.GetState();
    if ( shaftBrakeState == BaseShaftBrakeSTM::State::ReduceThrottle ||
         shaftBrakeState == BaseShaftBrakeSTM::State::DisengageGearbox ||
         shaftBrakeState == BaseShaftBrakeSTM::State::ManualShaftBrakeActiveDelay ||
         shaftBrakeState == BaseShaftBrakeSTM::State::ManualShaftBrakeActiveDisengageGearbox )
    {
        return LinearThrottle{ PercentageUnipolar::Minimum };
    }
    else
    {
        return LinearThrottle{ PercentageUnipolar::Maximum };
    }
}

JetShaftRPM ShaftBrakeManager::MaximumSafeRPM()
{
    return JetMechanics::ThrottleOutputToShaftRPMLinear( ShaftBrakeManager::MaximumSafeThrottle() );
}

bool ShaftBrakeManager::ShaftBrakeEngagedFaultIsPresent()
{
    return _shaftBrake.SubstateOfShaftBrakeEngagedFault( _shaftBrake.GetState() );
}

bool ShaftBrakeManager::ShaftBrakeFollowupFaultIsPresent()
{
    return _hasShaftBrakeFollowupFault;
}

bool ShaftBrakeManager::ShaftBrakeFailureFaultIsPresent()
{
    return ( ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::ShaftBrakeFailure ) ||
             ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::NotificationShaftBrakeFailed) );

}

HJTypes::ShaftBrakeStatus ShaftBrakeManager::ShaftBrakeStatus()
{
    BaseShaftBrakeSTM::State state = _shaftBrake.GetState();
    HJTypes::ShaftBrakeStatus status = HJTypes::ShaftBrakeStatus::NotFitted;
    if ( _shaftBrakeConfiguration == ShaftBrakeConfiguration::NotFitted )
    {
        status = HJTypes::ShaftBrakeStatus::NotFitted;
    }
    else if ( IsShaftBrakeActive() )
    {
        status = HJTypes::ShaftBrakeStatus::Active;
    }
    else if ( _shaftBrake.SubstateOfShaftBrakeFailed( state ) ||
              state == BaseShaftBrakeSTM::State::NotificationShaftBrakeFailed )
    {
        status = HJTypes::ShaftBrakeStatus::Failed;
    }
    else if ( ( state == BaseShaftBrakeSTM::State::ManualShaftBrakeInactive ) ||
              ( state == BaseShaftBrakeSTM::State::ShaftBrakeActiveDelay ) ||
              ( state == BaseShaftBrakeSTM::State::ShaftBrakeDeactivateGearRequest ) ||
              ( state == BaseShaftBrakeSTM::State::ShaftBrakeUnavailable ) ||
              ( state == BaseShaftBrakeSTM::State::ShaftBrakeDeactivate ) )
    {
        status = HJTypes::ShaftBrakeStatus::Inactive;
    }
    else if ( state == BaseShaftBrakeSTM::State::ShaftBrakeInhibited )
    {
        status = HJTypes::ShaftBrakeStatus::Inhibited;
    }
    else
    {
        status = HJTypes::ShaftBrakeStatus::Error;
    }
    return status;
}

bool ShaftBrakeManager::ShaftBrakeOutputHasFault()
{
    return HJTypes::Utilities::IsOnOrError( OutputMonitorManager::HasFault( HJTypes::OutputFunction::DriveShaftBrake ) );
}

bool ShaftBrakeManager::DisableFreewheelingDetection()
{
    return ( _shaftBrake.SubstateOfAutoShaftBrakeActive( _shaftBrake.GetState() ) ||
             _shaftBrake.SubstateOfShaftBrakeFailed( _shaftBrake.GetState() ) ||
             ( _shaftBrake.GetState() == BaseShaftBrakeSTM::State::NotificationShaftBrakeFailed ) );
}

