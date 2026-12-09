/// Interface to a Danfoss electric machine via the Danfoss ECS Model
///

#include "DanfossECSTypes/Types.h"
#include "HJTypes/Types.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJDataUtilities/Convert.h"

#include "DanfossECSModelManager.h"
#include "ElectricalSystemDirector.h"
#include "ESIUControlInterface.h"
#include "OperatingConditionManager.h"
#include "MembershipManager.h"
#include "PulsedOutput.h"

#include "SystemModelBase/PropulsionLineMap.h"
#include "DanfossElectricMachineInterface.h"

#include "ESIUControlInterfaceParameters.h"
#include "PulsedOutput.h"
using namespace AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Timing;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

using HJTypes::Discrete;
using HJTypes::ElectricMachineMode;
using HJTypes::RPMBipolar;
using HJTypes::PowerUltraHighBipolar;
using HJTypes::PropulsionLineLocation;
using HJTypes::TorqueBipolar;

using DanfossECSTypes::PropulsionMode;
using DanfossECSTypes::RemoteControlStatus;


DanfossElectricMachineInterface::DanfossElectricMachineInterface( PropulsionLineLocation location ) :
    ElectricMachineInterface( location ),
    _forceReferencesZeroTimer(),
    _lastKnownMode( ElectricMachineMode::Unknown ),
    _remoteControlRequest{},
    _tickCounter( 0 ),
    _liveCounter( 0 )
{}

void DanfossElectricMachineInterface::Tick()
{
    // PENDING: These are uint16_t Registers but are being treated as booleans.
    // If these can be confirmed to be boolean registers (the signal list has them as uint16_t) then we can do away with this
    // hoop-jumping.
    constexpr uint16_t notRequestingControl = 0;
    constexpr uint16_t requestingControl = 1;

    // Access value before Tick (see RepeatingPulsedOutput::Tick):
    const uint16_t registerState = ( _remoteControlRequest.Value() == Discrete::On ) ? requestingControl : notRequestingControl;

    _remoteControlRequest.Tick();

    auto* pelectricPropulsionLine = DanfossECSModelManager::Instance().SystemModel().FindElectricPropulsionLine( _location );
    if ( pelectricPropulsionLine != nullptr )
    {
        pelectricPropulsionLine->RemoteControlRequest().WriteIfNeeded( registerState );
        pelectricPropulsionLine->RCSRequestControl().WriteIfNeeded( registerState );
        if ( ( _tickCounter % _TicksPerLiveCounterIncrement ) == 0 )
        {
            pelectricPropulsionLine->LiveCounter().WriteIfNeeded( _liveCounter++ );
        }
    }
    _tickCounter++;
}

bool DanfossElectricMachineInterface::PropulsionPowerLimitIsActive() const
{
    const auto* pelectricPropulsionLine = DanfossECSModelManager::Instance().SystemModel().FindElectricPropulsionLine( _location );
    return ( pelectricPropulsionLine != nullptr ) &&
           pelectricPropulsionLine->PropulsionPowerLimitIsActive();
}

bool DanfossElectricMachineInterface::SetElectricMachineOutput( ElectricMachineMode& mode, RPMBipolar rpm,
                                                                PowerUltraHighBipolar power, TorqueBipolar torque )
{
    auto* pelectricPropulsionLine = DanfossECSModelManager::Instance().SystemModel().FindElectricPropulsionLine( _location );
    if ( pelectricPropulsionLine == nullptr || !ElectricalSystemDirector::Exists() )
    {
        return false;
    }

    // Default to all references zero and mode Off
    auto modeCommand = PropulsionMode::PropOff;
    auto rpmReference = Zero<DanfossECSTypes::RPM>;
    auto torqueReference = Zero<DanfossECSTypes::Torque>;
    auto powerReference = Zero<DanfossECSTypes::Power>;

    HJTypes::ElectricMachineMode modeFeedback = pelectricPropulsionLine->ModeFeedback();

    // PENDING: These are uint16_t Registers but are being treated as booleans.
    // The .Equals() functions therefore work in terms of bool -> uint16_t conversions, but to treat this register
    // as "truthy" we instead want to use the uint16_t -> bool conversion, by getting the .Value().
    // .Equals( true ) or .Equals( 1 ) are not strictly equivalent if the value is non-zero but not exactly 1.
    // If these can be confirmed to be boolean registers (the signal list has them as uint16_t) then we can do away with this
    // hoop-jumping.
    // If neither register is fitted, default to assuming "true", so that this check is totally ignored.
    // If one register is fitted, use that value.
    // If both registers are fitted, use the logical OR.
    bool propulsionIsReadyOrAlreadyRunning = !( pelectricPropulsionLine->RCSPropulsionReady().HasValue() ||
                                                pelectricPropulsionLine->RCSPropulsionRunning().HasValue() );
    if ( pelectricPropulsionLine->RCSPropulsionReady().HasValue() )
    {
        propulsionIsReadyOrAlreadyRunning = propulsionIsReadyOrAlreadyRunning || pelectricPropulsionLine->RCSPropulsionReady().Value();
    }
    if ( pelectricPropulsionLine->RCSPropulsionRunning().HasValue() )
    {
        propulsionIsReadyOrAlreadyRunning = propulsionIsReadyOrAlreadyRunning || pelectricPropulsionLine->RCSPropulsionRunning().Value();
    }

    // Keep the Mode Off if:
    //    - Mode Feedback doesn't match the Demand AND
    //    - Either we can detect DC-Link Status, and it isn't ready, OR
    //    - The Propulsion is definitely not ready nor already running (based on what Sources are fitted)
    const auto dcLinkStatus = ElectricalSystemDirector::Instance().DCLinkStatus();
    // If the DC-Link is Pending Offline, don't set Off just yet: it may come back Online as part of an automatic fault response from Danfoss.
    const bool dcLinkIsOfflineOrUnknown = ( dcLinkStatus != HJTypes::OperationalStatus::Online ) &&
                                          ( dcLinkStatus != HJTypes::OperationalStatus::PendingOffline );
    if ( ( modeFeedback != mode ) &&
         ( dcLinkIsOfflineOrUnknown ||
           !propulsionIsReadyOrAlreadyRunning ) )
    {
        mode = ElectricMachineMode::Off;
    }

    // Determine if we need to force the references to zero, for example
    // for a brief time following a mode change from Off or to Torque mode
    bool forceReferencesZero = ShouldForceReferencesZero( modeFeedback );

    bool success = true;

    switch ( mode )
    {
    case ElectricMachineMode::Power:
    {
        DanfossECSTypes::Power powerDemand;
        success = Convert::TypeTo( power, powerDemand, true );
        if ( success )
        {
            modeCommand = PropulsionMode::PropPTO;
            if ( !forceReferencesZero )
            {
                rpmReference = pelectricPropulsionLine->SafeRPMReference();
                torqueReference = pelectricPropulsionLine->SafeTorqueReference();
                powerReference = powerDemand;
            }
            // else leave references at zero
        }
        // else leave mode at Off references at zero
        break;
    }
    case ElectricMachineMode::RPM:
    {
        DanfossECSTypes::RPM rpmDemand;
        // Only set the RPM Reference to a non-zero value once the ECS has actually transitioned to a mode other than PropOff or Unknown
        success = Convert::TypeTo( rpm, rpmDemand, true );
        if ( success )
        {
            modeCommand = PropulsionMode::PropPTI;
            if ( !forceReferencesZero )
            {
                rpmReference = rpmDemand;
                powerReference = pelectricPropulsionLine->SafePowerReference();
                torqueReference = pelectricPropulsionLine->SafeTorqueReference();
            }
            // else leave references at zero
        }
        // else leave mode at Off references at zero
        break;
    }
    case ElectricMachineMode::Torque:
    {
        DanfossECSTypes::Torque torqueDemand;
        success = Convert::TypeTo( torque, torqueDemand );
        if ( success )
        {
            modeCommand = PropulsionMode::PropPTIBoost;
            if ( !forceReferencesZero )
            {
                rpmReference = pelectricPropulsionLine->SafeRPMReference();
                powerReference = pelectricPropulsionLine->SafePowerReference();
                torqueReference = torqueDemand;
            }
            // else leave references at zero
        }
        // else leave mode at Off references at zero
        break;
    }
    case ElectricMachineMode::Off:
    {
        // Leave mode at Off and all references Zero
        // Reset the uncommanded drop-out flag
        break;
    }
    default:
    {
        _DEBUG_ASSERT_( false );
        success = false;
        // Leave at Off and all references Zero
        break;
    }
    }

    {
        const bool requiresControl = ( mode == HJTypes::ElectricMachineMode::Power ||
                                       mode == HJTypes::ElectricMachineMode::RPM ||
                                       mode == HJTypes::ElectricMachineMode::Torque );

        // Always request control when Operational. Otherwise, only request control when Stopped based on whether we actually require it:
        const bool requestControl = ( OperatingConditionManager::IsOperational() || ( MembershipManager::IsStopped() && requiresControl ) );
        UpdateRemoteControlRequest( *pelectricPropulsionLine, requestControl );
    }

    pelectricPropulsionLine->RPMReference().WriteIfNeeded( rpmReference );
    pelectricPropulsionLine->PowerReference().WriteIfNeeded( powerReference );
    pelectricPropulsionLine->TorqueReference().WriteIfNeeded( torqueReference );

    // Aria-like Mode Control:
    pelectricPropulsionLine->ModeCommand().WriteIfNeeded( modeCommand );

    // "New-philosophy" registers for basic EM control (a la EVM)
    if ( modeCommand == PropulsionMode::PropPTI )
    {
        SetRCSStart( *pelectricPropulsionLine, true );
    }
    else
    {
        // Only PTI mode is supported by this interface - for any other mode, turn the motor off
        SetRCSStart( *pelectricPropulsionLine, false );
    }

    return success;
}

void DanfossElectricMachineInterface::SetRCSStart( HamJet::Models::System::DanfossECS::ElectricPropulsionLine& pline, bool wantStart )
{
    using PulseTimeTickCount = uint32_t;
    static_assert( ( DanfossECS::PulseInactiveTimeMs / ExpectedTickRate ) <= std::numeric_limits<PulseTimeTickCount>::max() );

    static_assert( std::is_same_v<HJTypes::TimeIntervalUltraHigh, decltype( ESIUControlInterfaceParameters::ElectricMachineModeChangeWaitTime() )>, "Below assumes the type is TimeIntervalUltraHigh" );
    // TimeIntervalUltraHigh is in seconds, with a scale of 1:
    static_assert( HJTypes::TimeIntervalUltraHigh::Scale == 1 );
    static_assert( ( ( HJTypes::TimeIntervalUltraHigh::Maximum * 1000 ) / ExpectedTickRate ) <= std::numeric_limits<PulseTimeTickCount>::max());

    constexpr PulseTimeTickCount inativePulseTimeInTicks = ( DanfossECS::PulseInactiveTimeMs / ExpectedTickRate );

    static HamJet::Models::System::PropulsionLineSpecific<RepeatingPulsedOutput<PulseTimeTickCount>> rcsStarts;

    auto& rcsStart = rcsStarts[pline.Location()];
    bool propulsionIsRunning = pline.RCSPropulsionRunning().Value();

    // If the Mode Change Wait Time Parameter is Not Fitted, set indefinitely
    if ( wantStart && !propulsionIsRunning && IsInRange( ESIUControlInterfaceParameters::ElectricMachineModeChangeWaitTime() ) )
    {
        const uint32_t pulseActiveTimeMs =  Convert::ToInteger<uint32_t>( ESIUControlInterfaceParameters::ElectricMachineModeChangeWaitTime(), 1000 ) ;
        PulseTimeTickCount activePulseTimeInTicks = ( pulseActiveTimeMs / ExpectedTickRate );
        rcsStart.SetRepeatingPulse( true, activePulseTimeInTicks, inativePulseTimeInTicks );
    }
    else
    {
        rcsStart.SetIndefinitely( wantStart );
    }

    pline.RCSStart().WriteIfNeeded( rcsStart.Value() == HJTypes::Discrete::On );
    pline.RCSStop().WriteIfNeeded( rcsStart.Value() == HJTypes::Discrete::Off );

    rcsStart.Tick();
}

void DanfossElectricMachineInterface::PopulateElectricMachineFeedback( HamJet::Protocols::AVX3Protocol::ElectricMachineFeedback& message )
{
    // PENDING - This is currently only used with the XCP interface
    // We may wish to use it in the future, e.g. on systems without AC Isolators
    message.GearboxInterlock = false;

    auto* pelectricPropulsionLine = DanfossECSModelManager::Instance().SystemModel().FindElectricPropulsionLine( _location );
    if ( pelectricPropulsionLine == nullptr )
    {
        // Not Fitted is considered valid, so these will latch immediately
        _rpmFeedback.Update( RPMBipolar::NotFitted );
        _powerFeedback.Update( PowerUltraHighBipolar::NotFitted );
        _torqueFeedback.Update( TorqueBipolar::NotFitted );

        message.Mode = ElectricMachineMode::NotFitted;
        message.InLocal = false;
    }
    else
    {
        _rpmFeedback.Update( pelectricPropulsionLine->RPMFeedback().ValueAs<HJTypes::RPMBipolar>() );
        _powerFeedback.Update( pelectricPropulsionLine->PowerFeedback().ValueAs<HJTypes::PowerUltraHighBipolar>() );
        _torqueFeedback.Update( pelectricPropulsionLine->TorqueFeedback().ValueAs<HJTypes::TorqueBipolar>() );

        message.Mode = pelectricPropulsionLine->ModeFeedback();
        message.InLocal = pelectricPropulsionLine->IsInLocal();
    }

    message.RPM = _rpmFeedback.Value();
    message.Power = _powerFeedback.Value();
    message.Torque = _torqueFeedback.Value();
}

bool DanfossElectricMachineInterface::ShouldForceReferencesZero( ElectricMachineMode modeFeedback )
{
    // We need to force the references to zero:
    //    - If the mode is Off OR
    //    - If the mode changed from Off less than 500 ms ago OR
    //    - The mode is Torque and it's been less than 500 ms since it changed from a mode other than RPM

    switch ( modeFeedback )
    {
    case ElectricMachineMode::Power:
    case ElectricMachineMode::RPM:
        if ( _lastKnownMode == ElectricMachineMode::Off )
        {
            // Force references zero if the mode changed from Off less than 500ms ago
            _forceReferencesZeroTimer.Start( _ForceReferencesZeroAfterChangeMs );
        }
        break;
    case ElectricMachineMode::Torque:
        // Force references zero if it's been less than 500 ms since it changed from mode other than RPM,
        // or less than 500 ms since changing from Off

        // So if we came from any mode other than RPM (or Torque), start the timer, even if its already running
        // But if the last mode was Power or Torque, leave the timer as is, allowing any existing delay to complete
        if ( ( _lastKnownMode != ElectricMachineMode::RPM ) && ( _lastKnownMode != ElectricMachineMode::Torque ) )
        {
            _forceReferencesZeroTimer.Start( _ForceReferencesZeroAfterChangeMs );
        }
        break;
    case ElectricMachineMode::Unknown:
        // Unknown can occur during transitions
        // Just leave the timer as-is
        break;
    case ElectricMachineMode::NotFitted:
    case ElectricMachineMode::Off:
        // Stop the timer - we'll handle these cases explicitly below
        _forceReferencesZeroTimer.Stop();
        break;
    }

    if ( modeFeedback != ElectricMachineMode::Unknown )
    {
        _lastKnownMode = modeFeedback;
    }

    if ( _forceReferencesZeroTimer.IsExpired() )
    {
        _forceReferencesZeroTimer.Stop();
    }

    // Force references to zero when the timer is Active, or the mode is Off, NotFitted, or Unknown.
    return ( _forceReferencesZeroTimer.IsActive() ||
             ( modeFeedback == ElectricMachineMode::Off ) ||
             ( modeFeedback == ElectricMachineMode::NotFitted ) ||
             ( modeFeedback == ElectricMachineMode::Unknown ) );
}


void DanfossElectricMachineInterface::UpdateRemoteControlRequest( const DanfossECS::ElectricPropulsionLine& electricPropulsionLine,
                                                                  bool requestControl )
{
    if ( requestControl && electricPropulsionLine.RemoteControlStatus().NotEquals( RemoteControlStatus::RemoteControlActive ) )
    {
        // Fitted, and we want control, but we don't have it:
        if ( electricPropulsionLine.RemoteControlStatus().Equals( RemoteControlStatus::LocalControlActive ) )
        {
            // Set false in preparation, we expect for the Propulsion-Line to go to WaitingForRemoteControl
            // once it exits Local. In the best case, this means we won't need to rely on the repeating pulse at all.
            _remoteControlRequest.SetIndefinitely( false );
        }
        else
        {
            // Either WaitingForRemoteControl, or some unrecognised status. If we got here from Local, the very first
            // tick should be a rising edge. If not, the next rising edge in 2s should help us not get permanently stuck.
            _remoteControlRequest.SetRepeatingPulse( true, _PulseTimeInTicks );
        }
    }
    else
    {
        // The Register is either Not Fitted or it is already showing RemoteControlActive, or we don't want to request control.
        // Just directly follow the requestControl state.
        _remoteControlRequest.SetIndefinitely( requestControl );
    }

    // Ticking and setting the Request is handled by Tick(), to maintain both the requirement to Tick at a reliable rate and
    // the relative ordering of .Tick() and .Value().
}
