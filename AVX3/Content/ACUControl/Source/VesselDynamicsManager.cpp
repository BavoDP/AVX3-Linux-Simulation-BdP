/// The Vessel Dynamics Manager
///
/// Provides a number of Advanced Controls Methods to
/// achieve the Advanced Control Modes of the system.
///
/// Produces a Vessel Control Input in the form of a Vessel Thrust
/// Vector using a closed loop Vessel Dynamics Controller
/// on a Vessel Set Point, the Vessel Velocity, and User's Manoeuvring Input.
///

//Includes
#include "VesselDynamicsManager.h"
#include "VesselKinematicsMonitor.h"
#include "ACUModelManager.h"
#include "ACUControlParameters.h"
#include "MembershipManager.h"
#include "OperatingConditionManager.h"
#include "ACUControlMeasurements.h"
#include "ACUControlAdjustmentsCache.h"
#include "RateLimitedSender.h"
#include "Generated/NetworkMap.h"

#include "ExtendedBehaviourRules.h"

#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Caster.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/WrapFilter.h"
#include "HamRTime/Math/Math.h"

#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"

#include "HJNetworkComms/NetworkService.h"

#include "HJThrustModels/Matrices.h"

using namespace AVX3;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE::Math;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Protocols::NMEA2000Protocol;
using namespace HamJet::Models::Control;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Comms::Network;
using namespace HamJet::Comms::ISO11783;
using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;

// Defines & Macros

// Types

// Local Data

// Constant Data

// Local Functions
namespace
{
    // This is required because of an artifact of AVX which is different from other control systems - namely the Reverse Duct Throttle Protection.
    // Exclusively to AVX (and a reflection of HTX jets which AVX operates on), the RDTP must be active any time the reverse duct is in the stream.
    // Thus, care needs to be taken at full thrust to not inadvertently deploy the reverse duct in order to create the correct thrust as this will be
    // throttle limited. This effect can be rather significant and cause a planing vessel to drop off the plane and have an aggressively 'spluttery'
    // throttle.
    // The current solution is to prevent a thrust demand being made which is likely to deploy the reverse duct to begin with, with the thought that
    // its best to not lose a lot of surge in order to get a very large amount of yaw. Experience on HJDemonstrator has shown this to be better.
    // For the steering allocation method there are two areas of interest. The first is within the area where the resulting throttle is less than the
    // RDTP - where deploying the reverse duct has no consequence, and second is where the resulting throttle is above the RDTP.
    // It is assumed that the controllerThrust is below the RDTP, thus the first case is catered for. The second case means limiting the yaw thrust
    // to below the linear interpolation of ( 0, 0 ) and ( maxSurge, maxYaw ) when the surge is above the controllerThrust max so that the throttle
    // is dominated by the surge request, not yaw. Unfortunately this linear interpolation is not this simple when deadrise is involved, hence the
    // margin. Surge is also limited for completeness for the same reason to avoid the RDTP, sway is super complicated and not necessary yet.
    // Avoiding the RDTP in this manner has shown that in only some small occurrences does this result in a small reduction of thrust, mostly often it
    // results in either the same or a lot more thrust.
    //
    // Just to emphasise, this is only true for the steering allocation method in AVX.
    //
    void FullThrustSteeringAllocationLimiter( float& surge,
                                              float& sway,
                                              float& yaw,
                                              const HJTypes::VesselThrustAllocationEnvelope& maximumThrust,
                                              const HJTypes::VesselThrustAllocationEnvelope& controllerThrust )
    {
        if ( IsFinite( surge ) )
        {
            surge = Limit( surge, -Convert::ToFloat( controllerThrust.SurgeAsternMax ), Convert::ToFloat( maximumThrust.SurgeAheadMax ) );
        }
        float margin = Convert::ToFloat( ACUControlParameters::FullThrustSteeringAllocationLimiterMargin() );
        if ( IsFinite( yaw ) && IsFinite( margin ) )
        {
            float yawLimit = ( 1.0f - margin ) *
                             ( ( surge > Convert::ToFloat( controllerThrust.SurgeAheadMax ) ) ? ( ( surge / Convert::ToFloat( maximumThrust.SurgeAheadMax ) ) *
                                                                                                  Convert::ToFloat( maximumThrust.YawMax ) )
                                                                                              : Convert::ToFloat( controllerThrust.YawMax ) );
            yaw = LimitBipolar( yaw, yawLimit );
        }
    }
}

// Class Implementation

StandardControlSet* VesselDynamicsManager::_pstandardInControlSet = nullptr;
ThreeAxisControlSet* VesselDynamicsManager::_pthreeAxisInControlSet = nullptr;
NavigationControlSet* VesselDynamicsManager::_pnavigationInControlSet = nullptr;
float VesselDynamicsManager::_thrustScalingFactor = NAN;
HJTypes::ControlMode VesselDynamicsManager::_controlMode = HJTypes::ControlMode::Invalid;
HJTypes::ControlAction VesselDynamicsManager::_controlAction = HJTypes::ControlAction::Invalid;
HJTypes::ControlAllocationMethod VesselDynamicsManager::_inUseAllocationMethod = HJTypes::ControlAllocationMethod::Steering;
bool VesselDynamicsManager::_inAdvancedControlMode = false;
NetworkPortReference VesselDynamicsManager::_networkReference( NoNetwork );

VesselSetPoint VesselDynamicsManager::_vesselSetPoint;
VesselVelocity VesselDynamicsManager::_vesselVelocity;
ManoeuvringInput VesselDynamicsManager::_standardInput;
ManoeuvringInput VesselDynamicsManager::_threeAxisInput;
ManoeuvringInput VesselDynamicsManager::_navigationInput;
VesselDynamicsController VesselDynamicsManager::_controller;

HysteresisFilter<HamJet::Types::HJTypes::Velocity> VesselDynamicsManager::_inHighSpeedMode;

ManoeuvringInput VesselDynamicsManager::_commandInput;
CommandedThrust VesselDynamicsManager::_commandThrust;
CommandedThrustAndYawVelocity VesselDynamicsManager::_commandThrustAndYawVelocity;

HamJet::RTE::Timing::Stopwatch VesselDynamicsManager::_maximumThrustTimer;

VesselDynamicsManager::AdvancedControlSetupCommandType VesselDynamicsManager::_activeCommandType( AdvancedControlSetupCommandType::None );

HamJet::RTE::Timing::ExpiryTimer VesselDynamicsManager::_advancedControlSetupInputExpiry;


void VesselDynamicsManager::Init()
{
}

void VesselDynamicsManager::HandleAllInternalNetworksEstablished( NetworkPortReference networkReference )
{
    _networkReference = networkReference;
}

void VesselDynamicsManager::Tick()
{
    // Don't send anything if not Operational
    if ( !OperatingConditionManager::IsOperational() )
    {
        return;
    }

    // ALWAYS sent on every Tick - at the On-Change rate when in an Advanced Controls mode, slow otherwise.
    SendAdvancedControlsSetpointStatus( _inAdvancedControlMode );

    // 'Extended Feedback Messages' are required when Overridden in Advanced Controls Tuning (i.e. when in "Advanced Control External" mode)
    if ( bool sendFast = ExtendedBehaviourRules::ExtendedFeedbackMessagesShouldBeSent( MembershipManager::IsOverridden(), _controlMode );
         sendFast || ACUControlParameters::SendExtendedVesselDynamicsMessages() )
    {
        // Send these on every Tick when Overridden and in 'Advanced Control External' Mode; OR on slow rate when required by the system layout
        // (i.e. - when an XCIU is fitted).
        SendGPSDataMessages( sendFast );
    }
}

void VesselDynamicsManager::HandleMeasurementsUpdated()
{
    {
        HJTypes::VesselAxisControlGains surgeGains = ACUControlMeasurements::SurgeGains();
        _controller.SetSurgeGains( Convert::ToFloat( surgeGains.PositionKp ),
                                   Convert::ToFloat( surgeGains.RateKp ),
                                   Convert::ToFloat( surgeGains.RateKi ),
                                   Convert::ToFloat( surgeGains.RateKaw ),
                                   Convert::ToFloat( surgeGains.RateKff ),
                                   0.0f, // Intentionally set to zero, don't use feedforward when going aft.
                                   Convert::ToFloat( surgeGains.RateKfftb ),
                                   VesselKinematicsMonitor::ControlTimeStep );
    }
    {
        HJTypes::VesselAxisControlGains swayGains = ACUControlMeasurements::SwayGains();
        _controller.SetSwayGains( Convert::ToFloat( swayGains.PositionKp ),
                                  Convert::ToFloat( swayGains.RateKp ),
                                  Convert::ToFloat( swayGains.RateKi ),
                                  Convert::ToFloat( swayGains.RateKaw ),
                                  VesselKinematicsMonitor::ControlTimeStep );
    }
    {
        HJTypes::VesselAxisControlGains yawGains = ACUControlMeasurements::YawGains();
        _controller.SetYawGains( Convert::ToFloat( yawGains.PositionKp ),
                                 Convert::ToFloat( yawGains.RateKp ),
                                 Convert::ToFloat( yawGains.RateKi ),
                                 Convert::ToFloat( yawGains.RateKaw ),
                                 Convert::ToFloat( yawGains.RateKff ),
                                 Convert::ToFloat( yawGains.RateKff ),
                                 Convert::ToFloat( yawGains.RateKfftb ),
                                 VesselKinematicsMonitor::ControlTimeStep );
    }

    _vesselSetPoint.InitialiseFilters( ACUControlMeasurements::VesselSetPointFilterTimeConstants(), VesselKinematicsMonitor::ControlTimeStep );
    _vesselVelocity.InitialiseFilters( ACUControlMeasurements::VesselVelocityFilterTimeConstants(), VesselKinematicsMonitor::ControlTimeStep );
    _threeAxisInput.InitialiseFilters( ACUControlMeasurements::ThreeAxisInputFilterTimeConstants(), VesselKinematicsMonitor::ControlTimeStep );

    // Ensure no left-over state, and that if we're never stepped after this
    // we've at least set Thrusts to Zero (to avoid SourceFunctionality Faults)
    _controller.StepZeroThrustControl( ACUControlMeasurements::VesselThrustAllocationEnvelope( _inUseAllocationMethod ) );
}

void VesselDynamicsManager::HandleNewParametersLoaded()
{
    HJTypes::GainSuperHighLong antiSwayGain = ACUControlParameters::AntiSway();
    float rateKp = Convert::ToFloat( antiSwayGain );
    _controller.SetAntiSwayGains( rateKp );

    _standardInput.InitialiseFilters( ACUControlParameters::StandardInputFilterTimeConstants(), VesselKinematicsMonitor::ControlTimeStep );
}

bool VesselDynamicsManager::MeasurementsAreOK()
{
    bool thrustEnvelopesAreValid = true;
    for ( int i = 0; ( ( i < (int)HJTypes::ControlAllocationMethod::Count ) && thrustEnvelopesAreValid ); i++ )
    {
        thrustEnvelopesAreValid &= IsInRange( ACUControlMeasurements::VesselThrustAllocationEnvelope( (HJTypes::ControlAllocationMethod)i ) );
        thrustEnvelopesAreValid &= IsInRange( ACUControlMeasurements::ControllerThrustAllocationEnvelope( (HJTypes::ControlAllocationMethod)i ) );
    }

    return ( thrustEnvelopesAreValid &&
             IsInRange( ACUControlParameters::MaximumJETanchorSurgeVelocity() ) &&
             IsInRange( ACUControlMeasurements::MaximumSurgeAheadVelocity() ) &&
             IsInRange( ACUControlMeasurements::MaximumSurgeAsternVelocity() ) &&
             IsInRange( ACUControlMeasurements::MaximumSwayVelocity() ) &&
             IsInRange( ACUControlMeasurements::MaximumYawVelocity() ) &&
             VesselAxisControlGainsOK( ACUControlMeasurements::SurgeGains() ) &&
             VesselAxisControlGainsOK( ACUControlMeasurements::SwayGains() ) &&
             VesselAxisControlGainsOK( ACUControlMeasurements::YawGains() ) );
}

bool VesselDynamicsManager::VesselAxisControlGainsOK( const HJTypes::VesselAxisControlGains& gains )
{
    // The feedforward gains (Kff, Kfftb) need only be valid to accept NotFitted as OK.
    // This is because advanced controls is functional without feedforward (and feedfoward is not always used anyway).

    return IsInRange( gains.PositionKp ) &&
           IsInRange( gains.RateKp ) &&
           IsInRange( gains.RateKi ) &&
           IsInRange( gains.RateKaw ) &&
           IsValid( gains.RateKfftb ) &&
           IsValid( gains.RateKff );
}

void VesselDynamicsManager::HandleControlModeAndActionUpdated( RemoteController& remoteController,
                                                               const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLastSeenLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }
    Source<HJTypes::ControlMode>& controlModeSource = remoteController.ControlMode();
    Source<HJTypes::ControlAction>& controlActionSource = remoteController.ControlAction();

    HJTypes::ControlMode previousControlMode = _controlMode;
    HJTypes::ControlAction previousControlAction = _controlAction;

    _controlMode = controlModeSource.Value( HJTypes::ControlMode::Thrust );
    _controlAction = controlActionSource.Value( HJTypes::ControlAction::Manoeuvring );

    // Conditional behaviour based on a change of mode or action
    bool modeChanged = ( _controlMode != previousControlMode );
    bool actionChanged = ( _controlAction != previousControlAction );
    if ( modeChanged || actionChanged )
    {
        Trace::WriteLineIf( _Trace, "%s: Mode => %s; Action => %s", __FUNCTION__,
                                HJTypes::ToString( _controlMode ), HJTypes::ToString( _controlAction ) );

        _inAdvancedControlMode = ( ( _controlMode == HJTypes::ControlMode::Velocity ) ||
                                   ( _controlMode == HJTypes::ControlMode::VirtualAnchor ) ||
                                   ( _controlMode == HJTypes::ControlMode::StationKeeping ) ||
                                   ( _controlMode == HJTypes::ControlMode::StabilisedHelm ) ||
                                   ( _controlMode == HJTypes::ControlMode::HeadingAndVelocity ) ||
                                   // PENDING:(WLF:) Not Supported (YET...)
                                   // ( _controlMode == HJTypes::ControlMode::HeadingAndSurgeThrust ) ||
                                   // ( _controlMode == HJTypes::ControlMode::YawThrustAndVelocity ) ||
                                   ( _controlMode == HJTypes::ControlMode::AdvancedControlExternal ) );

        // On Exit:
        if ( ( previousControlMode == HJTypes::ControlMode::Velocity ) &&
             ( previousControlAction == HJTypes::ControlAction::Holding ) )
        {
            _threeAxisInput.SetHold( false );
        }
        else if ( modeChanged &&
                  ( previousControlMode == HJTypes::ControlMode::AdvancedControlExternal ) )
        {
            ClearAndStopLastAdvancedControlSetupCommand();
        }
        else
        {
            // Nothing else to do On Exit
        }

        // On Entry:
        if ( _controlAction == HJTypes::ControlAction::Manoeuvring )
        {
            switch ( _controlMode )
            {
            case HJTypes::ControlMode::Velocity:
                // No such thing as Velocity Manoeuvring (currently)
                _DEBUG_ASSERT_( false );
                // Clear the SetPoint just to be safe
                _vesselSetPoint.Clear();
                break;
            case HJTypes::ControlMode::VirtualAnchor:
                if ( !modeChanged )
                {
                    // Capture a new, tracking set point for entering Virtual Anchor Manoeuvring
                    // from Virtual Anchor Holding
                    _vesselSetPoint.Capture( HJTypes::SetpointType::Tracking );
                }
                else
                {
                    // Keep the existing set point, but update its type
                    _vesselSetPoint.ChangeType( HJTypes::SetpointType::Tracking );
                }
                break;
            case HJTypes::ControlMode::StationKeeping:
                _vesselSetPoint.ChangeType( HJTypes::SetpointType::Tracking );
                break;
            case HJTypes::ControlMode::AdvancedControlExternal:
                // Clear the SetPoint so a new one can be captured at the current position when we receive the first command
                _vesselSetPoint.Clear();
                break;
            case HJTypes::ControlMode::HeadingAndVelocity:
                _vesselSetPoint.CaptureHeadingOnly();
                break;
            case HJTypes::ControlMode::StabilisedHelm:
            case HJTypes::ControlMode::Thrust:
            case HJTypes::ControlMode::ThreeAxisExternal:
            // PENDING:(WLF:) Not Supported (YET...)
            case HJTypes::ControlMode::HeadingAndSurgeThrust:
            case HJTypes::ControlMode::YawThrustAndVelocity:
            default:
                // Clear the SetPoint when changing to a mode that doesn't require one.
                _vesselSetPoint.Clear();
                break;
            }
        }
        else if ( _controlAction == HJTypes::ControlAction::Holding )
        {
            switch ( _controlMode )
            {
            case HJTypes::ControlMode::Velocity:
                // We just entered velocity hold. Clear the SetPoint - we no longer need it.
                _vesselSetPoint.Clear();
                _threeAxisInput.SetHold( true );
                break;
            case HJTypes::ControlMode::VirtualAnchor:
                _vesselSetPoint.Capture( HJTypes::SetpointType::Mooring );
                break;
            case HJTypes::ControlMode::StationKeeping:
                _vesselSetPoint.Capture( HJTypes::SetpointType::PositionAndHeading );
                break;
            case HJTypes::ControlMode::StabilisedHelm:
                if ( previousControlAction == HJTypes::ControlAction::Transiting )
                {
                    _vesselSetPoint.CapturePositionAndKeepHeading();
                }
                else
                {
                    _vesselSetPoint.Capture( HJTypes::SetpointType::PositionAndHeading );
                }
                break;
            case HJTypes::ControlMode::HeadingAndVelocity:
                // Leave the SetPoint where it was - it may still be useful for display...
                break;
            case HJTypes::ControlMode::AdvancedControlExternal:
                // No such thing as Advanced Control External Holding (currently)
                _DEBUG_ASSERT_( false );
                // Clear the SetPoint just to be safe
                _vesselSetPoint.Clear();
                break;
            case HJTypes::ControlMode::Thrust:
            case HJTypes::ControlMode::ThreeAxisExternal:
                // PENDING:(WLF:) Not Supported (YET...)
            case HJTypes::ControlMode::HeadingAndSurgeThrust:
            case HJTypes::ControlMode::YawThrustAndVelocity:
            default:
                // Clear the SetPoint when changing to a mode that doesn't require one.
                _vesselSetPoint.Clear();
                break;
            }
        }
        else if ( _controlAction == HJTypes::ControlAction::Transiting )
        {
            switch ( _controlMode )
            {
            case HJTypes::ControlMode::StabilisedHelm:
                if ( previousControlAction != HJTypes::ControlAction::Holding )
                {
                    _vesselSetPoint.CaptureHeadingOnly();
                }
                else
                {
                    _vesselSetPoint.ClearPositionAndKeepHeading();
                }
                break;
            default:
                // Clear the SetPoint when changing to a mode that doesn't require one.
                _vesselSetPoint.Clear();
                break;
            }
        }
        else
        {
            // Clear the SetPoint when changing to a mode that doesn't require one.
            _vesselSetPoint.Clear();
        }
    }
}

void VesselDynamicsManager::UpdateModeBehaviours()
{
    (void)_inHighSpeedMode.Update( Convert::FloatTo<HJTypes::Velocity>( _vesselVelocity.IsAstern() ? 0.0f : _vesselVelocity.SpeedOverWater() ),
                                   ACUControlParameters::LowSpeedModeMaximumVelocity(),
                                   ACUControlParameters::HighSpeedModeMinimumVelocity(),
                                   &IsInRange );
}

void VesselDynamicsManager::UpdateAllocationMethod( HJTypes::ControlMode controlMode, HJTypes::ControlAction controlAction )
{
    switch ( controlMode )
    {
    case HJTypes::ControlMode::VirtualAnchor:
            _inUseAllocationMethod = ( controlAction == HJTypes::ControlAction::Holding ) ? HJTypes::ControlAllocationMethod::Steering
                                                                                          : HJTypes::ControlAllocationMethod::Both;
        break;
    case HJTypes::ControlMode::StationKeeping:
    case HJTypes::ControlMode::AdvancedControlExternal:
    case HJTypes::ControlMode::Velocity:
        _inUseAllocationMethod = HJTypes::ControlAllocationMethod::Both;
        break;
    case HJTypes::ControlMode::StabilisedHelm:
    case HJTypes::ControlMode::HeadingAndVelocity:
        _inUseAllocationMethod = _inHighSpeedMode.Get() ? HJTypes::ControlAllocationMethod::Steering
                                                        : HJTypes::ControlAllocationMethod::Both;
        break;
    case HJTypes::ControlMode::Thrust:
    case HJTypes::ControlMode::ThreeAxisExternal:
    // PENDING:(WLF:) Not Supported (YET...)
    case HJTypes::ControlMode::HeadingAndSurgeThrust:
    case HJTypes::ControlMode::YawThrustAndVelocity:
    default:
        // Unhandled case or we shouldn't actually be doing advanced controls, force default.

        // This is a hack - we default to something valid so that on the first transition into
        // AC the VCU has a valid Control Allocation. UGH! The VCU should be giving the ACU enough time to
        // create the first actual demand!

        _inUseAllocationMethod = HJTypes::ControlAllocationMethod::Steering;
        break;
    }
}

void VesselDynamicsManager::HandleFeedbackSync( RemoteController& remoteController )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }

    bool usingMaximumThrust = _inAdvancedControlMode &&
                              IsFinite( _thrustScalingFactor ) &&
                              ( _thrustScalingFactor < 1.0f );

    if ( usingMaximumThrust && !_maximumThrustTimer.IsRunning() )
    {
        _maximumThrustTimer.Start();
    }
    else if ( !usingMaximumThrust && _maximumThrustTimer.IsRunning() )
    {
        _maximumThrustTimer.Reset();
    }
    else
    {
        // Do nothing, leave the timer as it is
    }

    // ALWAYS sent on every Feedback Sync when in ANY Advanced Controls Mode
    SendVesselControlInput( _inAdvancedControlMode );
    SendVesselVelocityFeedback( _inAdvancedControlMode );

    // 'Extended Advanced Control Messages' are required when Overridden in ANY Advanced Controls Mode
    bool sendExtras = ExtendedBehaviourRules::ExtendedAdvancedControlMessagesShouldBeSent( MembershipManager::IsOverridden(), _controlMode );
    if ( sendExtras )
    {
        SendVesselControllerDetails();
    }

    if ( MembershipManager::IsOverridden() )
    {
        // Send the Vessel Velocity Feedback from the Kinematics Monitor for the VesselOrigin, GPS and GPSToVesselOrigin frames
        // This is used in the VesselOrigin stage of Field Support
        VesselVelocityFeedback msg;
        msg.Yaw = HJTypes::AngularVelocityBipolar::NotFitted;
        // NOTE that we use 'RawHeading' as that is the one that 'wraps' from 359.999 <=> 0.0 (and therefore never goes negative)
        // The `WrapFilter` filters OUT the wraps and keeps the total number (from -ve Infinity <=> +ve Infinity) - not the other way around...
        msg.Heading = Convert::FloatTo<HJTypes::AngleDegreesShortish>( RadiansToDegrees( VesselKinematicsMonitor::RawHeading() ) );
        if ( VesselKinematicsMonitor::GetVelocityFeedback( AVX3Types::FrameReference::VesselOrigin, msg.Surge, msg.Sway ) )
        {
            msg.Reference = AVX3Types::FrameReference::VesselOrigin;
            NetworkService::Send( &msg, _networkReference );
        }
        if ( VesselKinematicsMonitor::GetVelocityFeedback( AVX3Types::FrameReference::GPS, msg.Surge, msg.Sway ) )
        {
            msg.Reference = AVX3Types::FrameReference::GPS;
            NetworkService::Send( &msg, _networkReference );
        }
        if ( VesselKinematicsMonitor::GetVelocityFeedback( AVX3Types::FrameReference::GPSToVesselOrigin, msg.Surge, msg.Sway ) )
        {
            msg.Reference = AVX3Types::FrameReference::GPSToVesselOrigin;
            NetworkService::Send( &msg, _networkReference );
        }
    }

    // 'Extended Feedback Messages' are required when Overridden in Advanced Controls Tuning (i.e. when in "Advanced Control External" mode)
    if ( ExtendedBehaviourRules::ExtendedFeedbackMessagesShouldBeSent( MembershipManager::IsOverridden(), _controlMode ) )
    {
        SendVesselAccelerationFeedback();
        SendRollPitchYawAngles();
        SendRollPitchYawVelocities();
    }
}

void VesselDynamicsManager::HandleInControlSetUpdated( RemoteController& remoteController,
                                                       const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( !MembershipManager::IsLeader( *remoteController.BoundUnit() ) )
    {
        return;
    }
    if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceInvalidated )
    {
        _pstandardInControlSet = nullptr;
        _pthreeAxisInControlSet = nullptr;
        _pnavigationInControlSet = nullptr;
    }
    else if ( eventFlags.LatchedSourceUpdated )
    {
        _pstandardInControlSet = Caster::Cast<StandardControlSet>( remoteController.RemoteControlSetInControl() );
        _pthreeAxisInControlSet = Caster::Cast<ThreeAxisControlSet>( remoteController.RemoteControlSetInControl() );
        _pnavigationInControlSet = Caster::Cast<NavigationControlSet>( remoteController.RemoteControlSetInControl() );
    }
    else
    {
        // Unhandled 'status' Flag - do nothing
    }
}

void VesselDynamicsManager::HandleThrustScalingFactorUpdated( RemoteController& remoteController,
                                                              const SourceEvents& eventFlags )
{
    // Only follow our current Leader...
    // Updates can only come from a Bound Unit - no need to check for BoundUnit() == nullptr
    if ( MembershipManager::IsLeader( *remoteController.BoundUnit() ) )
    {
        if ( const auto ThrustScalingFactor = remoteController.ThrustScalingFactor().Latched();
             ThrustScalingFactor.has_value() && IsInRange( ThrustScalingFactor.value() ) )
        {
            _thrustScalingFactor = Convert::ToFloat( ThrustScalingFactor.value() );
        }
        else
        {
            // If Invalid, OOR or Expired assume no thrust scaling factor
            _thrustScalingFactor = 1.0f;
        }
    }
}

void VesselDynamicsManager::HandleVesselKinematicsUpdated()
{
    _standardInput.Update( _pstandardInControlSet );
    _threeAxisInput.Update( _pthreeAxisInControlSet );
    _navigationInput.Update( _pnavigationInControlSet, _controlMode );
    if ( IsInRange( _navigationInput.Heading() ) )
    {
        float headingOffset = DegreesToRadians( Convert::ToFloat( _navigationInput.Heading() ) ) - _vesselSetPoint.Heading();
        _vesselSetPoint.Move( 0, 0, headingOffset );
    }
    _vesselSetPoint.UpdateError();
    _vesselVelocity.Update();

    StepController();
}

void VesselDynamicsManager::CheckAdvancedControlSetupCommandState()
{
    bool inAdvancedControlSetup = ( _controlMode == HJTypes::ControlMode::AdvancedControlExternal );

    if ( inAdvancedControlSetup && _advancedControlSetupInputExpiry.IsExpired() )
    {
        Trace::WriteLine( "VesselDynamicsManager AdvancedControlSetupInput Expired!" );

        ClearAndStopLastAdvancedControlSetupCommand();
    }
}

bool VesselDynamicsManager::HandleAdvancedControlSetupVelocityInputCommand( const AdvancedControlSetupVelocityInputParameterPairs& fields,
                                                                            AcknowledgeGroupFunction& ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( _controlMode != HJTypes::ControlMode::AdvancedControlExternal )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !IsInRange( fields.SurgeVelocity.GetValue() ) || !IsInRange( fields.SwayVelocity.GetValue() ) ||
              !IsInRange( fields.YawVelocity.GetValue() ) || !IsInRange( fields.Time.GetValue() ) ||
              ( fields.Time.GetValue() > _AdvancedControlSetupInputMaxExpiryTime ) )
    {
        // Not a valid Velocity Demand or Time or Time too big to be taken seriously
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;

        // Stop and fall back to zero velocity on invalid value
        ClearAndStopLastAdvancedControlSetupCommand();
    }
    else
    {
        // Everything is awesome.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        if ( _activeCommandType != AdvancedControlSetupCommandType::Velocity )
        {
            ClearAndStopLastAdvancedControlSetupCommand();
        }

        _commandInput.Update( fields );

        // Start command timer.
        static_assert( HJTypes::TimeInterval::Scale == 1000, "Invalid assumption that 'Time, Interval' is effectively in ms" );
        _advancedControlSetupInputExpiry.Start( fields.Time.GetValue() );
        _activeCommandType = AdvancedControlSetupCommandType::Velocity;
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool VesselDynamicsManager::HandleAdvancedControlSetupThrustInputCommand( const AdvancedControlSetupThrustInputParameterPairs& fields,
                                                                          AcknowledgeGroupFunction & ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( _controlMode != HJTypes::ControlMode::AdvancedControlExternal )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !IsInRange( fields.SurgeThrust.GetValue() ) ||
              !IsInRange( fields.SwayThrust.GetValue() ) ||
              !IsInRange( fields.YawThrust.GetValue() ) ||
              !IsInRange( fields.Time.GetValue() ) ||
              ( fields.Time.GetValue() > _AdvancedControlSetupInputMaxExpiryTime ) )
    {
        // Not a valid Thrust Demand or Time or Time too big to be taken seriously
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;

        // Stop and fall back to zero thrust on invalid value
        ClearAndStopLastAdvancedControlSetupCommand();
    }
    else
    {
        // Everything is awesome.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        if ( _activeCommandType != AdvancedControlSetupCommandType::Thrust )
        {
            ClearAndStopLastAdvancedControlSetupCommand();
        }

        _commandThrust.SurgeThrust = fields.SurgeThrust.GetValue();
        _commandThrust.SwayThrust = fields.SwayThrust.GetValue();
        _commandThrust.YawThrust = fields.YawThrust.GetValue();

        // Start command timer.
        static_assert( HJTypes::TimeInterval::Scale == 1000, "Invalid assumption that 'Time, Interval' is effectively in ms" );
        _advancedControlSetupInputExpiry.Start( fields.Time.GetValue() );
        _activeCommandType = AdvancedControlSetupCommandType::Thrust;
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool VesselDynamicsManager::HandleAdvancedControlSetupThrustAndYawVelocityInputCommand(
                                                                        const AdvancedControlSetupThrustAndYawVelocityInputParameterPairs& fields,
                                                                        AcknowledgeGroupFunction& ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( _controlMode != HJTypes::ControlMode::AdvancedControlExternal )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !IsInRange( fields.SurgeThrust.GetValue() ) ||
              !IsInRange( fields.SwayThrust.GetValue() ) ||
              !IsInRange( fields.YawVelocity.GetValue() ) ||
              !IsInRange( fields.Time.GetValue() ) ||
              ( fields.Time.GetValue() > _AdvancedControlSetupInputMaxExpiryTime ) )
    {
        // Not a valid Thrust and Yaw Velocity Demand or Time too big to be taken seriously
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;

        // Stop and fall back to zero thrust on invalid value
        ClearAndStopLastAdvancedControlSetupCommand();
    }
    else
    {
        // Everything is awesome.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        if ( _activeCommandType != AdvancedControlSetupCommandType::ThrustAndYawVelocity )
        {
            ClearAndStopLastAdvancedControlSetupCommand();
        }

        _commandThrustAndYawVelocity.SurgeThrust = fields.SurgeThrust.GetValue();
        _commandThrustAndYawVelocity.SwayThrust = fields.SwayThrust.GetValue();
        _commandThrustAndYawVelocity.YawVelocity = fields.YawVelocity.GetValue();

        // Start command timer.
        static_assert( HJTypes::TimeInterval::Scale == 1000, "Invalid assumption that 'Time, Interval' is effectively in ms" );
        _advancedControlSetupInputExpiry.Start( fields.Time.GetValue() );
        _activeCommandType = AdvancedControlSetupCommandType::ThrustAndYawVelocity;
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool VesselDynamicsManager::HandleAdvancedControlSetupPositionInputCommand( const AdvancedControlSetupPositionInputParameterPairs& fields,
                                                                            AcknowledgeGroupFunction & ack )
{
    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( _controlMode != HJTypes::ControlMode::AdvancedControlExternal )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !IsInRange( fields.SurgeDistance.GetValue() ) || !IsInRange( fields.SwayDistance.GetValue() ) ||
              !IsInRange( fields.HeadingRotateAngle.GetValue() ) || !IsInRange( fields.Time.GetValue() ) ||
              ( fields.Time.GetValue() > _AdvancedControlSetupPositionInputMaxExpiryTime ) )
    {
        // Not a valid Position Demand or Time or Time too big to be taken seriously
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;

        // Stop and clear set point position on invalid value
        ClearAndStopLastAdvancedControlSetupCommand();
    }
    else
    {
        if ( _activeCommandType != AdvancedControlSetupCommandType::Position )
        {
            ClearAndStopLastAdvancedControlSetupCommand();
        }

        // It is intended that this command can move the Position from both the current position OR from the
        // previous Set Point. An Invalid (Cleared) Set Point is used to identify when it is moved from the
        // current position and is the responsibility of the VesselDynamicsManager to have done this already.
        if ( !_vesselSetPoint.IsValid() )
        {
            // Capture the current location so we have a valid Set Point to offset from.
            _vesselSetPoint.Capture( HJTypes::SetpointType::PositionAndHeading );
        }

        _vesselSetPoint.Move( Convert::ToFloat<HJTypes::DistanceSuperHighBipolarLong>( fields.SurgeDistance.GetValue() ),
                              Convert::ToFloat<HJTypes::DistanceSuperHighBipolarLong>( fields.SwayDistance.GetValue() ),
                              DegreesToRadians( Convert::ToFloat<HJTypes::AngleDegreesBipolar>( fields.HeadingRotateAngle.GetValue() ) ) );

        if ( _vesselSetPoint.IsValid() )
        {
            // Everything is awesome.
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

            // Start command timer.
            static_assert( HJTypes::TimeInterval::Scale == 1000, "Invalid assumption that 'Time, Interval' is effectively in ms" );
            _advancedControlSetupInputExpiry.Start( fields.Time.GetValue() );
            _activeCommandType = AdvancedControlSetupCommandType::Position;
        }
        else
        {
            // The moved set point is invalid.
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
            _vesselSetPoint.Clear();
        }
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool VesselDynamicsManager::MaximumThrustTime( HJTypes::TimeIntervalUltraHigh& maximumThrustTime )
{
    if ( _maximumThrustTimer.IsRunning() )
    {
        uint32_t maximumThrustTimeSeconds = _maximumThrustTimer.ElapsedMilliseconds() / 1000;
        HJTypes::TimeIntervalUltraHigh rawTimeInterval = Convert::IntegerTo<HJTypes::TimeIntervalUltraHigh>( maximumThrustTimeSeconds );

        if ( IsInRange( rawTimeInterval ) )
        {
            maximumThrustTime = rawTimeInterval;
        }
        else
        {
            maximumThrustTime = HJTypes::TimeIntervalUltraHigh::Maximum;
        }
    }
    else
    {
        maximumThrustTime = HJTypes::TimeIntervalUltraHigh::Minimum;
    }
    return true;
}

HamJet::Types::HJTypes::AngleDegreesBipolar AVX3::VesselDynamicsManager::SetPointHeadingDelta()
{
    return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( RadiansToDegrees( _vesselSetPoint.HeadingDelta() ) );
}

HamJet::Types::HJTypes::AngleDegreesBipolar AVX3::VesselDynamicsManager::SetPointHeadingError()
{
    return Convert::FloatTo<HJTypes::AngleDegreesBipolar>( RadiansToDegrees( _vesselSetPoint.HeadingError() ) );
}

HamJet::Types::HJTypes::DistanceSuperHighBipolarLong AVX3::VesselDynamicsManager::SetPointSurgeError()
{
    return Convert::FloatTo<HJTypes::DistanceSuperHighBipolarLong>( _vesselSetPoint.SurgeError() );
}

HamJet::Types::HJTypes::DistanceSuperHighBipolarLong AVX3::VesselDynamicsManager::SetPointSwayError()
{
    return Convert::FloatTo<HJTypes::DistanceSuperHighBipolarLong>( _vesselSetPoint.SwayError() );
}

void VesselDynamicsManager::ClearAndStopLastAdvancedControlSetupCommand()
{
    switch ( _activeCommandType )
    {
    case AdvancedControlSetupCommandType::Velocity:
        _commandInput.Clear();
        break;
    case AdvancedControlSetupCommandType::Thrust:
        _commandThrust.Clear();
        break;
    case AdvancedControlSetupCommandType::ThrustAndYawVelocity:
        _commandThrustAndYawVelocity.Clear();
        break;
    case AdvancedControlSetupCommandType::Position:
        // Position uses _vesselSetPoint, but be careful when clearing it as it is not a setup specific
        // variable and may be in use.
        _vesselSetPoint.Clear();
        break;
    default:
        // Invalid Command Type.
        break;
    }

    _advancedControlSetupInputExpiry.Stop();
    _activeCommandType = AdvancedControlSetupCommandType::None;
}

void VesselDynamicsManager::StepController()
{
    UpdateModeBehaviours();
    UpdateAllocationMethod( _controlMode, _controlAction );
    HJTypes::VesselThrustAllocationEnvelope maximumThrust = ACUControlMeasurements::VesselThrustAllocationEnvelope( _inUseAllocationMethod );
    HJTypes::VesselThrustAllocationEnvelope controllerThrust = ACUControlMeasurements::ControllerThrustAllocationEnvelope( _inUseAllocationMethod );
    MaximumVesselVelocity maximumVelocity = MaximumVelocity();
    MaximumVesselVelocity maximumJETanchorVelocity = MaximumJETanchorVelocity();

    // The _thrustScalingFactor at this point should be the last value we got from the VCU.
    // This should match the value the VCU applied to the Inputs in our last message.
    // PENDING: The effect on the controller of these values being out of sync has not yet been investigated.
    // In CTL, all this was done in one class rather than across a distributed system, so be wary...

    if ( VesselKinematicsMonitor::Status != ErrorOK )
    {
        // No Advanced Controls
        _controller.Deactivate();
        _inUseAllocationMethod = HJTypes::ControlAllocationMethod::Steering;
    }
    else if ( _controlAction == HJTypes::ControlAction::Holding )
    {
        switch ( _controlMode )
        {
        case HJTypes::ControlMode::Thrust:
        case HJTypes::ControlMode::ThreeAxisExternal:
            _controller.StepZeroThrustControl( maximumThrust );
            break;
        case HJTypes::ControlMode::Velocity:
            // The difference between Velocity and VelocityHold is that the input will be held constant, the control is the same.
            // The input is set to Hold (or not) on ControlMode change in HandleLeadersControlModeUpdated.
            _controller.StepVelocityControl( _threeAxisInput, _vesselVelocity, _thrustScalingFactor, maximumThrust, controllerThrust, maximumJETanchorVelocity );
            break;
        case HJTypes::ControlMode::VirtualAnchor:
            _controller.StepMooringControl( _vesselSetPoint, _vesselVelocity, _thrustScalingFactor, maximumThrust, controllerThrust, maximumJETanchorVelocity );
            break;
        case HJTypes::ControlMode::StationKeeping:
            _controller.StepPositionAndHeadingControl( _vesselSetPoint, _vesselVelocity, _thrustScalingFactor, maximumThrust, controllerThrust, maximumJETanchorVelocity );
            break;
        case HJTypes::ControlMode::HeadingAndVelocity:
            // Heading & Velocity 'Holding' is a safe fall-back state - it means we cannot control to a Heading and/or Velocity, but we have
            // NOWHERE else to drop back to. The best we can do is drop to Zero / Null Thrust and warn the User...
            _controller.StepZeroThrustControl( maximumThrust );
            break;
        case HJTypes::ControlMode::AdvancedControlExternal:
            // We don't expect to Hold an External Input
        case HJTypes::ControlMode::StabilisedHelm:
            // PENDING:(WLF:) Not Supported (YET...)
        case HJTypes::ControlMode::HeadingAndSurgeThrust:
        case HJTypes::ControlMode::YawThrustAndVelocity:
        default:
            // Not using the controller.
            _controller.Deactivate();
            break;
        }
    }
    else if ( _controlAction == HJTypes::ControlAction::Manoeuvring )
    {
        // If we have a valid Set-Point, and we manoeuvre too far from it in any Control Mode except External Input, clear it.
        // This will cause the SDUDisplay to stop showing the set-point tracking screen and show the not-tracking screen instead.
        if ( ( _vesselSetPoint.IsValid() ) &&
             ( _vesselSetPoint.DistanceErrorSquared() > _ManoeuvringSetPointRelevanceThresholdSquared ) &&
             ( _controlMode != HJTypes::ControlMode::AdvancedControlExternal ) )
        {
            _vesselSetPoint.Clear();
        }

        switch ( _controlMode )
        {
        case HJTypes::ControlMode::Thrust:
        case HJTypes::ControlMode::ThreeAxisExternal:
            _controller.StepZeroThrustControl( maximumThrust );
            break;
        case HJTypes::ControlMode::AdvancedControlExternal:
            switch ( _activeCommandType )
            {
            case AdvancedControlSetupCommandType::Velocity:
                _controller.StepVelocityControl( _commandInput, _vesselVelocity, _thrustScalingFactor, maximumThrust, controllerThrust, maximumJETanchorVelocity );
                break;
            case AdvancedControlSetupCommandType::Position:
                _controller.StepPositionAndHeadingControl( _vesselSetPoint, _vesselVelocity, _thrustScalingFactor, maximumThrust, controllerThrust, maximumJETanchorVelocity );
                break;
            case AdvancedControlSetupCommandType::Thrust:
                _controller.StepThrustControl( _commandThrust, maximumThrust, controllerThrust );
                break;
            case AdvancedControlSetupCommandType::ThrustAndYawVelocity:
                _controller.StepThrustAndYawVelocityControl( _commandThrustAndYawVelocity, _vesselVelocity, _thrustScalingFactor, maximumThrust, controllerThrust, maximumJETanchorVelocity );
                break;
            default:
                // No active command from External Input, or an unrecognised command.
                // Go to zero thrust
                _controller.StepZeroThrustControl( maximumThrust );
                break;
            }
            break;
        case HJTypes::ControlMode::VirtualAnchor:
        case HJTypes::ControlMode::StationKeeping:
            // All manoeuvring is done in velocity mode
            // The difference between Velocity and VelocityHold is that the input will be held constant, the control is the same.
            // The input is set to Hold (or not) on ControlMode change in HandleLeadersControlModeUpdated.
            _controller.StepVelocityControl( _threeAxisInput, _vesselVelocity, _thrustScalingFactor, maximumThrust, controllerThrust, maximumJETanchorVelocity );
            break;
        case HJTypes::ControlMode::HeadingAndVelocity:
            if ( _inHighSpeedMode.Get() )
            {
                _controller.StepHeadingAndSurgeVelocityControl( _vesselSetPoint, _navigationInput, _vesselVelocity, _thrustScalingFactor,
                                                                maximumThrust, controllerThrust, maximumVelocity,
                                                                ( HJTypes::ControlAllocationMethod::Steering == _inUseAllocationMethod ) ? &FullThrustSteeringAllocationLimiter
                                                                                                                                         : static_cast<VesselDynamicsController::ThrustPostProcessor*>( nullptr ) );
            }
            else
            {
                _controller.StepHeadingAndVelocityControl( _vesselSetPoint, _navigationInput, _vesselVelocity, _thrustScalingFactor, maximumThrust, controllerThrust, maximumVelocity );
            }
            break;
        case HJTypes::ControlMode::Velocity:
            // No such thing as Velocity Manoeuvring (currently)
            _DEBUG_ASSERT_( false );
            [[fallthrough]];
        case HJTypes::ControlMode::StabilisedHelm:
        // PENDING:(WLF:) Not Supported (YET...)
        case HJTypes::ControlMode::HeadingAndSurgeThrust:
        case HJTypes::ControlMode::YawThrustAndVelocity:
        default:
            // No Advanced Controls
            _controller.Deactivate();
            break;
        }
    }
    else if ( _controlAction == HJTypes::ControlAction::Transiting )
    {
        switch ( _controlMode )
        {
        case HJTypes::ControlMode::Thrust:
        case HJTypes::ControlMode::ThreeAxisExternal:
            _controller.StepZeroThrustControl( maximumThrust );
            break;
        case HJTypes::ControlMode::StabilisedHelm:
        default:
            // No Advanced Controls
            _controller.Deactivate();
            break;
        }
    }
    else
    {
        // No Advanced Controls
        _controller.Deactivate();
    }
}

MaximumVesselVelocity VesselDynamicsManager::MaximumVelocity()
{
    float maximumSurgeAheadVelocity = Convert::ToFloat( ACUControlMeasurements::MaximumSurgeAheadVelocity() );
    float maximumSurgeAsternVelocity = Convert::ToFloat( ACUControlMeasurements::MaximumSurgeAsternVelocity() );

    float maximumSwayVelocity = Convert::ToFloat( ACUControlMeasurements::MaximumSwayVelocity() );

    float maximumYawVelocity = Convert::ToFloat( ACUControlMeasurements::MaximumYawVelocity() );

    MaximumVesselVelocity maximumVelocity = { maximumSurgeAheadVelocity, maximumSurgeAsternVelocity, maximumSwayVelocity, maximumYawVelocity };
    return maximumVelocity;
}

MaximumVesselVelocity VesselDynamicsManager::MaximumJETanchorVelocity()
{
    HJTypes::Velocity fsdVelocity = GainAppliedVelocity();
    float maximumSurgeAheadVelocity = Min( Convert::ToFloat( ACUControlParameters::MaximumJETanchorSurgeVelocity() ),
                                           Convert::ToFloat( Min( ACUControlMeasurements::MaximumSurgeAheadVelocity(),
                                                                  fsdVelocity ) ) );
    float maximumSurgeAsternVelocity = Min( Convert::ToFloat( ACUControlParameters::MaximumJETanchorSurgeVelocity() ),
                                            Convert::ToFloat( Min( ACUControlMeasurements::MaximumSurgeAsternVelocity(),
                                                                   fsdVelocity ) ) );

    // NOTE that the maximum velocity MUST be achievable to avoid winding up the controller,
    // so therefore we take the minimum of what AutoTune has measured as our maximum, and what
    // the Velocity Gain wants. This is also how Systems have defined Velocity Gain to work
    // (see Systems Team SYSML "3Axis Controls.vsd/ACT Gain")
    float maximumSwayVelocity = Convert::ToFloat( Min( ACUControlMeasurements::MaximumSwayVelocity(), fsdVelocity ) );

    // NOTE that Gain is NOT applied to Yaw Velocity - this is as per Systems Team agreement,
    // and is consistent with Thrust Mode (where Z-Axis Throttle does not have Gain applied).
    float maximumYawVelocity = Convert::ToFloat( ACUControlMeasurements::MaximumYawVelocity() );

    MaximumVesselVelocity maximumVelocity = { maximumSurgeAheadVelocity, maximumSurgeAsternVelocity, maximumSwayVelocity, maximumYawVelocity };
    return maximumVelocity;
}

HamJet::Types::HJTypes::Velocity VesselDynamicsManager::GainAppliedVelocity()
{
    // How I got these numbers (by Wolfgang Hill)
    // According to the Systems Design, Gain sets the maximum velocity thusly:
    //  Gain    %   Velocity( knots )   m/s
    //   0      0       3.0             1.543
    //   1     25       4.0             2.028
    //   2     50       5.0             2.616
    //   3     75       6.5             3.314
    //   4    100       8.0             4.122
    //
    // I put the Gain (%) and the Velocity (m/s) into an Excel spreadsheet, plotted a graph,
    // and applied trend-lines - both Linear and 2nd-order Polynomial. The 2nd-Order Polynomial
    // gave a maximum error of +/- 0.1 knots.
    // This equation is:
    //      y = 0.088 * x^2 + 16.92 * x + 1550
    //
    static_assert( HJTypes::PercentageShort::Scale == 1, "Gain scale Assumption incorrect - check the Velocity calculation!" );
    static_assert( HJTypes::Velocity::Scale == 1000, "Velocity scale Assumption incorrect - check the Velocity calculation!" );

    // NOTE: Gain from Adjustments is ALWAYS in-range - it defaults to '0' when invalid
    //       Gain from Override may be 'Not-Fitted' or 'OK' or 'OutOfLimit' or something otherwise valid...
    HJTypes::PercentageShort gain = DetermineGain();
    // For Gain 'Not-Fitted' or 'OK' or 'OutOfLimit' - set to MAXIMUM - FULL NOISE!!! JUST SEND IT!!! I.e. we allow the maximum velocity range
    gain = IsInRange( gain ) ? gain
                             : HJTypes::PercentageShort( HJTypes::PercentageShort::Maximum );
    HJTypes::Velocity velocity( ( ( gain * gain * 88uL ) / 1000uL ) + ( ( 1692uL * gain ) / 100uL ) + 1550uL );
    return velocity;
}

HJTypes::PercentageShort VesselDynamicsManager::DetermineGain()
{
    HJTypes::PercentageShort override = HJTypes::PercentageShort::Error;
    if ( _pthreeAxisInControlSet != nullptr )
    {
        override = _pthreeAxisInControlSet->ThreeAxisGainOverride().Value( HJTypes::PercentageShort::Error );
    }
    // 'Not-Fitted', 'OK', and 'Out-Of-Limit' are valid values for the override - calling code must handle these...
    return IsValid( override ) ? override
                               : ACUControlAdjustmentsCache::Gain();
}


void VesselDynamicsManager::SendVesselControlInput( bool immediately )
{
    static RateLimitedSender controlInputSender;

    VesselControlInput controlInput;
    controlInput.Surge = _controller.SurgeThrust();
    controlInput.Sway = _controller.SwayThrust();
    controlInput.Yaw = _controller.YawThrust();
    controlInput.ControlAllocationMethod = _inUseAllocationMethod;

    controlInputSender.SendAsRequired( &controlInput, immediately, false, _networkReference );
}

void VesselDynamicsManager::SendAdvancedControlsSetpointStatus( bool useOnChangeRate )
{
    static RateLimitedSender setpointStatusSender;
    AdvancedControlsSetpointStatus message( HJTypes::DistanceLowBipolar::NotFitted, HJTypes::DistanceLowBipolar::NotFitted,
                                            HJTypes::AngleDegreesBipolarShortish::NotFitted, HJTypes::AngleDegreesBipolarShortish::NotFitted,
                                            HJTypes::SetpointType::None );
    if ( _vesselSetPoint.IsValid() )
    {
        message.SetpointErrorSurge = Convert::FloatTo<HJTypes::DistanceLowBipolar>( _vesselSetPoint.SurgeError(), false, HJTypes::DistanceLowBipolar::NotFitted );
        message.SetpointErrorSway = Convert::FloatTo<HJTypes::DistanceLowBipolar>( _vesselSetPoint.SwayError(), false, HJTypes::DistanceLowBipolar::NotFitted );
        // The SetPoint reports the heading error and delta as radians from -pi to pi.
        // We need -180 to +180 degrees for AngleDegreesBipolarShortish.
        message.SetpointErrorYaw = Convert::FloatTo<HJTypes::AngleDegreesBipolarShortish>( RadiansToDegrees( _vesselSetPoint.HeadingError() ), false, HJTypes::AngleDegreesBipolarShortish::NotFitted );
        message.SetpointDeltaYaw = Convert::FloatTo<HJTypes::AngleDegreesBipolarShortish>( RadiansToDegrees( _vesselSetPoint.HeadingDelta() ), false, HJTypes::AngleDegreesBipolarShortish::NotFitted );

        message.SetpointType = _vesselSetPoint.Type();
    }

    // Send the message at the OnChanged rate when in an Advanced Controls mode, slow otherwise.
    setpointStatusSender.Send( &message, useOnChangeRate, _networkReference );
}

bool VesselDynamicsManager::SendLinearVesselControllerDetails( const AxisController* pcontroller, HJTypes::VesselAxis axis, float maximumPositiveThrust, float maximumNegativeThrust )
{
    AdvancedControlsLinearRateVesselControllerDetails msg( axis,
                                                           HJTypes::VelocityBipolar::NotFitted,
                                                           HJTypes::SignalBipolarShortish::NotFitted,
                                                           HJTypes::SignalBipolarShortish::NotFitted );

    if ( pcontroller != nullptr )
    {
        if ( IsFinite( pcontroller->RateError() ) )
        {
            msg.RateError = Convert::FloatTo<HJTypes::VelocityBipolar>( pcontroller->RateError(), true );
        }

        if ( IsFinite( maximumPositiveThrust ) &&
             IsFinite( maximumNegativeThrust ) )
        {
            if ( IsFinite( pcontroller->RateProportionalTerm() ) )
            {
                float maximumThrust = ( pcontroller->RateProportionalTerm() >= 0.0f ) ? maximumPositiveThrust : maximumNegativeThrust;
                msg.RateProportionalTerm = Convert::FloatTo<HJTypes::SignalBipolarShortish>( pcontroller->RateProportionalTerm() /
                                                                                             maximumThrust * 100.0f, true );
            }
            if ( IsFinite( pcontroller->RateIntegralTerm() ) )
            {
                float maximumThrust = ( pcontroller->RateIntegralTerm() >= 0.0f ) ? maximumPositiveThrust : maximumNegativeThrust;
                msg.RateIntegralTerm = Convert::FloatTo<HJTypes::SignalBipolarShortish>( pcontroller->RateIntegralTerm() /
                                                                                         maximumThrust * 100.0f, true );
            }
        }
    }

    // The rate of these is controlled by the FeedbackSync Trigger, and whether we send or not is conditioned by other factors
    // such as the 'Overridden' flag. Therefore we don't need a RateLimitedSender as the rate can never exceed the FeedbackSync rate.
    return NetworkService::Send( &msg, _networkReference );
}

bool VesselDynamicsManager::SendAngularVesselControllerDetails( const AxisController* pcontroller, HJTypes::VesselAxis axis, float maximumThrust )

{
    AdvancedControlsAngularRateVesselControllerDetails msg( axis,
                                                            HJTypes::AngularVelocityBipolar::NotFitted,
                                                            HJTypes::SignalBipolarShortish::NotFitted,
                                                            HJTypes::SignalBipolarShortish::NotFitted );

    if ( pcontroller != nullptr )
    {
        if ( IsFinite( pcontroller->RateError() ) )
        {
            msg.RateError = Convert::FloatTo<HJTypes::AngularVelocityBipolar>( pcontroller->RateError(), true );
        }

        if ( IsFinite( maximumThrust ) )
        {
            if ( IsFinite( pcontroller->RateProportionalTerm() ) )
            {
                msg.RateProportionalTerm = Convert::FloatTo<HJTypes::SignalBipolarShortish>( pcontroller->RateProportionalTerm() /
                                                                                             maximumThrust * 100.0f, true );
            }
            if ( IsFinite( pcontroller->RateIntegralTerm() ) )
            {
                msg.RateIntegralTerm = Convert::FloatTo<HJTypes::SignalBipolarShortish>( pcontroller->RateIntegralTerm() /
                                                                                         maximumThrust * 100.0f, true );
            }
        }
    }

    // The rate of these is controlled by the FeedbackSync Trigger, and whether we send or not is conditioned by other factors
    // such as the 'Overridden' flag. Therefore we don't need a RateLimitedSender as the rate can never exceed the FeedbackSync rate.
    return NetworkService::Send( &msg, _networkReference );
}

void VesselDynamicsManager::SendVesselControllerDetails()
{
    HJTypes::VesselThrustAllocationEnvelope controllerThrust = ACUControlMeasurements::ControllerThrustAllocationEnvelope( _inUseAllocationMethod );

    (void)SendLinearVesselControllerDetails( _controller.ActiveSurgeController(),
                                             HJTypes::VesselAxis::Surge,
                                             Convert::ToFloat( controllerThrust.SurgeAheadMax ),
                                             Convert::ToFloat( controllerThrust.SurgeAsternMax ) );
    (void)SendLinearVesselControllerDetails( _controller.ActiveSwayController(),
                                             HJTypes::VesselAxis::Sway,
                                             Convert::ToFloat( controllerThrust.SwayMax ),
                                             Convert::ToFloat( controllerThrust.SwayMax ) );
    (void)SendAngularVesselControllerDetails( _controller.ActiveYawController(),
                                              HJTypes::VesselAxis::Yaw,
                                              Convert::ToFloat( controllerThrust.YawMax ) );
}

void VesselDynamicsManager::SendVesselVelocityFeedback( bool sendFastRate )
{
    static RateLimitedSender sender;

    VesselVelocityFeedback message;
    // Don't rely on the default - it may change...
    message.Reference = AVX3Types::FrameReference::ControlledVesselOrigin;
    message.Surge = Convert::FloatTo<HJTypes::VelocityBipolar>( _vesselVelocity.Surge(), false, HJTypes::VelocityBipolar::NotFitted );
    message.Sway = Convert::FloatTo<HJTypes::VelocityBipolar>( _vesselVelocity.Sway(), false, HJTypes::VelocityBipolar::NotFitted );
    message.Yaw = Convert::FloatTo<HJTypes::AngularVelocityBipolar>( _vesselVelocity.Yaw(), false, HJTypes::AngularVelocityBipolar::NotFitted );

    // NOTE that we use 'RawHeading' as that is the one that 'wraps' from 359.999 <=> 0.0 (and therefore never goes negative)
    // The `WrapFilter` filters OUT the wraps and keeps the total number (from -ve Infinity <=> +ve Infinity) - not the other way around...
    message.Heading = Convert::FloatTo<HJTypes::AngleDegreesShortish>( RadiansToDegrees( VesselKinematicsMonitor::RawHeading() ), false, HJTypes::AngleDegreesShortish::NotFitted );

    // Given this is called on the 100 ms Feedback Sync Trigger - we use `sendImmediately` rather than `changed` to trigger the send...
    sender.SendAsRequired( &message, sendFastRate, false, _networkReference );
}

void VesselDynamicsManager::SendVesselAccelerationFeedback()
{
    VesselAccelerationFeedback accelerationFeedback;
    accelerationFeedback.Surge = VesselKinematicsMonitor::SurgeAcceleration();
    accelerationFeedback.Sway = VesselKinematicsMonitor::SwayAcceleration();
    accelerationFeedback.Heave = VesselKinematicsMonitor::HeaveAcceleration();

    NetworkService::Send( &accelerationFeedback, _networkReference );
}

void VesselDynamicsManager::SendRollPitchYawAngles()
{
    RollPitchYawAngles rollPitchYaw;
    rollPitchYaw.Roll = Convert::FloatTo<HJTypes::AngleRadiansBipolar>( VesselKinematicsMonitor::RawRoll(), false, HJTypes::AngleRadiansBipolar::NotFitted );
    rollPitchYaw.Pitch = Convert::FloatTo<HJTypes::AngleRadiansBipolar>( VesselKinematicsMonitor::RawPitch(), false, HJTypes::AngleRadiansBipolar::NotFitted );
    rollPitchYaw.Yaw = Convert::FloatTo<HJTypes::AngleRadians>( VesselKinematicsMonitor::RawHeading(), false, HJTypes::AngleRadians::NotFitted );

    NetworkService::Send( &rollPitchYaw, _networkReference );
}

void VesselDynamicsManager::SendGPSDataMessages( bool sendFastRate )
{
    static RateLimitedSender sender;

    GeographicCoordinates positionMessage;
    positionMessage.Latitude = VesselKinematicsMonitor::Latitude();
    positionMessage.Longitude = VesselKinematicsMonitor::Longitude();

    // Use the `RateLimitedSender` as a "gate" for the other GPS Data Feedback Messages
    // And given this is called on a 100 ms Periodic - we use `sendImmediately` rather than `changed` to trigger the send...
    if ( sender.SendAsRequired( &positionMessage, sendFastRate, false, _networkReference ) )
    {
        NorthEastVelocity velocityMessage;
        velocityMessage.NorthVelocity = VesselKinematicsMonitor::NorthVelocity();
        velocityMessage.EastVelocity = VesselKinematicsMonitor::EastVelocity();

        NetworkService::Send( &velocityMessage, _networkReference );
    }
}

void VesselDynamicsManager::SendRollPitchYawVelocities()
{
    RollPitchYawVelocities rollPitchYaw;
    rollPitchYaw.Roll = VesselKinematicsMonitor::RollVelocity();
    rollPitchYaw.Pitch = VesselKinematicsMonitor::PitchVelocity();
    rollPitchYaw.Yaw = Convert::FloatTo<HJTypes::AngularVelocityBipolar>( VesselKinematicsMonitor::RawYawVelocity(), false, HJTypes::AngularVelocityBipolar::NotFitted );

    NetworkService::Send( &rollPitchYaw, _networkReference );
}
