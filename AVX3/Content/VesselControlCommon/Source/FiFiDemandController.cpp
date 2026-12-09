/// Static class to control FiFi demand
///

// Includes
#include "FiFiDemandController.h"

#include <algorithm>

#include "HJTypes/Utilities.h"
#include "SystemModelBase/PropulsionLineMap.h"
#include "AVX3SystemModel/Caster.h"
#include "HamRTime/Utilities/ChangeDetection.h"

#include "Utilities.h"
#include "SystemModelManager.h"
#include "RateLimitedSender.h"
#include "Transfer.h"
#include "RemoteActionMonitor.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "Node.h"
#include "Synchronisation.h"

#include "VesselControlParameters.h"
#include "ControlModeManager.h"
#include "FireFightingIndex.h"


using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Models::System;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Data::Utilities;


// Defines & Macros

// Global Data

// Local Data

// Constant Data

// Local Functions

// Class Implementation
LatchingButtonStateReceiver<FiFiDemandController::ButtonID> FiFiDemandController::_onOffButton[SystemConstraints::MaximumFireFightingControlSetsPerControlStation];
LatchingButtonStateReceiver<FiFiDemandController::ButtonID> FiFiDemandController::_throttleIdleButton[SystemConstraints::MaximumFireFightingControlSetsPerControlStation];
FireFightingControlSet* FiFiDemandController::_pactiveControlSet[SystemConstraints::MaximumFireFightingControlSetsPerControlStation];

ControlStation* FiFiDemandController::_pinControlStation = nullptr;
PropulsionLineSpecific< HamJet::RTE::Utilities::ChangeDetector<bool> > FiFiDemandController::_fifiRequestInputIsActive( false );
PropulsionLineSpecific< JETfighterRequestDeniedReason > FiFiDemandController::_vesselFiFiDenialReason( JETfighterRequestDeniedReason::None );
HamJet::RTE::Utilities::ChangeDetector<bool> FiFiDemandController::_inThrustHold( false );
HamJet::RTE::Utilities::ChangeDetector<bool> FiFiDemandController::_inAdvancedControlMode( false );
HamJet::RTE::Utilities::ChangeDetector<bool> FiFiDemandController::_relevantHRIUFaultIsActive( false );

FiFiDemand FiFiDemandController::_demand;

void FiFiDemandController::SendFiFiDemand( bool changed/*=false*/ )
{
    if ( DEPRECATEDVesselControlParameters::FFSIsFitted() &&
         OperatingConditionManager::IsOperational() &&
         LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        static RateLimitedSender sender;
        // Slow rate or on change
        sender.Send( &_demand, changed );
    }
}

bool FiFiDemandController::UpdateDenialReasonAndFiFiAllowedField()
{
    HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, __FUNCTION__ );

    if ( auto* pinControlSet = Transfer::ControlSetInControl();
         pinControlSet != nullptr )
    {
        if ( const auto* poperatingPosition = pinControlSet->ParentOperatingPosition();
             ( poperatingPosition != nullptr ) && poperatingPosition->FiFiIsAllowed() )
        {
            if ( ( pinControlSet->Type() == ControlSetType::ThreeAxis ) &&
                 !DEPRECATEDVesselControlParameters::FiFiIsAllowedInThreeAxisControl() )
            {
                _vesselFiFiDenialReason.SetAll( JETfighterRequestDeniedReason::ThreeAxisInControl );
            }
            else if ( _relevantHRIUFaultIsActive )
            {
                _vesselFiFiDenialReason.SetAll( JETfighterRequestDeniedReason::OtherCriteriaNotMet );
            }
            else if ( _inAdvancedControlMode || _inThrustHold )
            {
                if ( DEPRECATEDVesselControlParameters::AdvancedControlsOnlyUseOuterPropulsionLines() )
                {
                    // Inner and centre are OK. They are un-utilised.
                    _vesselFiFiDenialReason.SetAll( JETfighterRequestDeniedReason::None );
                    _vesselFiFiDenialReason[PropulsionLineLocation::PortOuter] = JETfighterRequestDeniedReason::OtherCriteriaNotMet;
                    _vesselFiFiDenialReason[PropulsionLineLocation::StarboardOuter] = JETfighterRequestDeniedReason::OtherCriteriaNotMet;
                }
                // PENDING: FiFi: for post Phase 1, all jets can be allowed for shared engine FiFi in advanced control.
                else
                {
                    _vesselFiFiDenialReason.SetAll( JETfighterRequestDeniedReason::OtherCriteriaNotMet );
                }
            }
            else
            {
                _vesselFiFiDenialReason.SetAll( JETfighterRequestDeniedReason::None );
            }
        }
        else
        {
            _vesselFiFiDenialReason.SetAll( JETfighterRequestDeniedReason::NotSupportedOperatingPosition );
        }
    }
    else
    {
        // No-one is in control - Set to Error so we stop requesting and no notifications raised.
        _vesselFiFiDenialReason.SetAll( JETfighterRequestDeniedReason::Error );
    }

    const SystemModel& systemModel = SystemModelManager::Instance().SystemModel();
    static_assert( FiFiDemand::FiFiAllowedCapacity >= SystemConstraints::MaximumPropulsionLines,
                   "Not enough space in FiFiDemand::FiFiAllowed to cover all propulsion lines!" );
    // Set message fields from the propulsion lines in System Model
    bool changed = false;
    for ( const auto& iterator : systemModel.PropulsionLines() )
    {
        if ( const auto location = iterator.Item().BoundLocation();
             IsValid( location ) )
        {
            bool& fifiAllowedField = _demand.FiFiAllowed[PropulsionLineMap::Index( location )];
            bool fifiIsAllowed = ( _vesselFiFiDenialReason[location] == JETfighterRequestDeniedReason::None );
            changed = changed || ( fifiAllowedField != fifiIsAllowed );
            fifiAllowedField = fifiIsAllowed;
        }
    }
    return changed;
}

bool FiFiDemandController::IsSynchronised()
{
    bool isSynchronised = true;
    if ( SystemModelManager::Exists() &&
         DEPRECATEDVesselControlParameters::FFSIsFitted() )
    {
        SystemModelManager& modelManager = SystemModelManager::Instance();
        RemoteController* ppeer = modelManager.PeerRemoteController();
        if ( ( ppeer != nullptr ) &&
             ( ppeer->RemoteDemandController() != nullptr ) )
        {
            // Propulsion-Lines
            // Check all PropulsionLines
            auto& propulsionLines = modelManager.SystemModel().PropulsionLines();
            for ( uint_fast8_t i = 0; ( i < propulsionLines.Count() ) && isSynchronised; i++ )
            {
                const PropulsionLineLocation location = propulsionLines.Item( i ).BoundLocation();
                isSynchronised &= (
                    // Request State
                    Synchronisation::ValueIsAligned(
                        _demand.RequestingFiFi[i],
                        ppeer->RemoteDemandController()->RequestingFiFi( location ).Latched() )
                    );
            }
        }
        else
        {
            // We can't compare for Synchronisation
            // PENDING: What to do?
            // Currently returns 'true' as there is nothing to synchronise against, so we
            // should proceed as if all is well.
        }
    }
    return isSynchronised;
}

void FiFiDemandController::HandleFiFiDemandUpdated( RemoteDemandController& remoteDemandController,
                                                    const SourceEvents& eventFlags )
{
    // We only care about Updates
    if ( eventFlags.LatchedSourceUpdated )
    {
        // Synchronise with the Active Leader if we're "Not Leading the Vessel" (i.e. Standby or Reserve).
        if ( !LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            for ( const auto& iterator : SystemModelManager::Instance().SystemModel().PropulsionLines() )
            {
                const auto location = iterator.Item().BoundLocation();
                if ( const auto peerRequestState = remoteDemandController.RequestingFiFi( location ).Latched();
                     peerRequestState.has_value() )
                {
                    _demand.RequestingFiFi[PropulsionLineMap::Index( location )] = peerRequestState.value();
                }
            }
        }
    }
}

void FiFiDemandController::HandleFiFiButtonInputUpdated( FireFightingControlSet& fifiControlSet,
                                                         const SourceEvents& eventFlags )
{
    // Only handle events from the latched source
    if ( eventFlags.LatchedSourceUpdated || eventFlags.LatchedSourceExpired )
    {
        if ( ( _pinControlStation == nullptr ) ||
             ( _pinControlStation != fifiControlSet.ParentControlStation() ) )
        {
            // No one is in control or this FiFi control set is not at the in control station. Ignore.
            return;
        }

        if ( const auto location = fifiControlSet.TargetPropulsionLine();
             IsValid( location ) )
        {
            const auto plineIndex = PropulsionLineMap::Index( location );
            // If source is expired or invalid, update button with IsUnknown will prevent any event to be triggered on the next valid update
            switch ( _onOffButton[plineIndex].Update( fifiControlSet.OnOffInput().Value( ButtonState::IsUnknown ), fifiControlSet.BoundUnit()->UnitGUID() ) )
            {
                case ButtonEvent::ShortPress:
                case ButtonEvent::LongPress:
                {
                    // When not yet requesting Fifi, then check for denied conditions before processing the button event
                    if ( const auto denialReason = _demand.RequestingFiFi[plineIndex] ? JETfighterRequestDeniedReason::None
                                                                                      : _vesselFiFiDenialReason[location];
                         denialReason == JETfighterRequestDeniedReason::None )
                    {
                        // Toggle request
                        _demand.RequestingFiFi[plineIndex] = !_demand.RequestingFiFi[plineIndex];
                        SendFiFiDemand( true );
                    }
                    else
                    {
                        RemoteActionMonitor::JETfighterRequestIsDenied( denialReason, location );
                    }
                    break;
                }
                case ButtonEvent::Stuck:
                    // NOTE! This is never reached! See #9812
                    if ( _demand.RequestingFiFi[plineIndex] )
                    {
                        // Cancel request if button is stuck!
                        _demand.RequestingFiFi[plineIndex] = false;
                        SendFiFiDemand( true );
                    }
                    break;
                default:
                    if ( fifiControlSet.OnOffInput().IsDysfunctional() && _demand.RequestingFiFi[plineIndex] )
                    {
                        // Cancel active request if button becomes dysfunctional
                        _demand.RequestingFiFi[plineIndex] = false;
                        SendFiFiDemand( true );
                    }
                    break;
            }

            // If source is expired or invalid, update button with IsUnknown will prevent any event to be triggered on the next valid update
            switch ( _throttleIdleButton[plineIndex].Update( fifiControlSet.ThrottleIdleInput().Value( ButtonState::IsUnknown ), fifiControlSet.BoundUnit()->UnitGUID() ) )
            {
                case ButtonEvent::ShortPress:
                case ButtonEvent::LongPress:
                {
                    FiFiThrottleIdleRequested( location );
                    break;
                }
                default:
                    // Do nothing.
                    break;
            }
        }
    }
}

void FiFiDemandController::HandleFiFiThrottleInputUpdated( FireFightingControlSet& fifiControlSet,
                                                           const SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceUpdated || eventFlags.LatchedSourceExpired )
    {
        // Cache the throttle input. This is in case we miss the next update from the control set and
        // we don't want to apply the last received Rate Of Change update.
        if ( const auto location = fifiControlSet.TargetPropulsionLine();
             IsValid( location ) )
        {
            uint32_t fifiIndex = FireFightingIndex::FindIndex( fifiControlSet.ParentControlStation()->ParentArea()->Index(),
                                                               fifiControlSet.ParentControlStation()->Index(),
                                                               location );
            if ( fifiIndex < SystemConstraints::MaximumFireFightingControlSets )
            {
                _throttleInput[fifiIndex] = fifiControlSet.ThrottleInput().Value( SignalBipolar::Error );
            }
        }
    }
    // else, ignore
}

void FiFiDemandController::HandleControlTransferredOrReasserted()
{
    bool changed = false;
    bool cancelAllFiFiRequest = true;
    if ( auto* pinControlSet = Transfer::ControlSetInControl();
         pinControlSet != nullptr )
    {
        // In-Control set might have changed, check this criteria.
        // Denial reason is updated after this anyways, so not using the return value.
        (void) CheckRelevantHRIUFaults( pinControlSet );

        if ( UpdateDenialReasonAndFiFiAllowedField() )
        {
            changed = true;
        }

        // Are we still in the same control station?
        // Cancel all requests if we have changed to a different control station.
        if ( ( pinControlSet->ParentOperatingPosition() != nullptr ) &&
             ( pinControlSet->ParentOperatingPosition()->ParentControlStation() != nullptr ) )
        {
            auto* pinControlStation = pinControlSet->ParentOperatingPosition()->ParentControlStation();
            if ( _pinControlStation != pinControlStation )
            {
                _pinControlStation = pinControlStation;
            }
            else
            {
                cancelAllFiFiRequest = false;
            }
        }
        else
        {
            _pinControlStation = nullptr;
        }
    }

    if ( cancelAllFiFiRequest )
    {
        std::fill( std::begin( _demand.RequestingFiFi ), std::end( _demand.RequestingFiFi ), false );
        changed = true;
    }

    SendFiFiDemand( changed );
}

void FiFiDemandController::HandleFFSStatusUpdated( FFSController& ffsController, const SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceUpdated || eventFlags.LatchedSourceExpired )
    {
        if ( const auto* ppropulsionLine = ffsController.Parent();
             ppropulsionLine != nullptr )
        {
            if ( const auto location = ppropulsionLine->BoundLocation();
                 IsValid( location ) )
            {
                bool demandChanged = false;
                const auto plineIndex = PropulsionLineMap::Index( location );
                if ( _demand.RequestingFiFi[plineIndex] )
                {
                    const auto fifiState = ffsController.State().Value( JETfighterState::Unknown );
                    // We only use the FFCU if we're actually 'Active' (i.e. not in Priming or Pump Station Mode).
                    // With no FFCU assigned the Remote *Fi-Fi* Throttle Demand gets set to Idle.
                    if ( fifiState == JETfighterState::Active )
                    {
                        // We got it! We are 'Active'!
                        // NOTE that we don't assign the Control Set while in 'Priming' or 'Pump Station Mode' - in that state the FFCU does not control
                        // the throttle and it is determined internally by the Propulsion Controller...
                        const auto fifiControlSetIndex = FireFightingIndex::FindIndex( _pinControlStation->AreaIndex(), _pinControlStation->Index(), location );
                        _pactiveControlSet[plineIndex] = FireFightingIndex::ItemIfExists( fifiControlSetIndex );
                    }
                    else
                    {
                        // If we transition from 'Active' to 'Priming' or 'Pump Station Mode' we need to un-assign the Control Set.
                        // The throttle will be determined internally by the Propulsion Controller, but the Remote Controller needs
                        // to send Remote Demands in case the Propulsion Controller gets kicked into Throttle Shutdown.
                        _pactiveControlSet[plineIndex] = nullptr;

                        // If we have successfully got it, but then lost it completely then we need to stop requesting.
                        // This can happen if the P-Line decides to kick us out (e.g. it went into Backup, or Engine Local, etc.).
                        // However if we've only gone to 'Priming' or 'Pump Station Mode', then we stay requesting...
                        // We also stop requesting when request is denied. In both scenario, denied request and P-Line kick us out,
                        // a valid denial reason is sent and JETfighter has gone to `Unavailable`.
                        if ( const auto deniedReason = ffsController.RequestDeniedReason().Value( JETfighterRequestDeniedReason::Error );
                             HJTypes::Utilities::JETfighterIsUnavailable( fifiState ) && ( deniedReason != JETfighterRequestDeniedReason::None ) )
                        {
                            _demand.RequestingFiFi[plineIndex] = false;
                            demandChanged = true;
                        }
                    }
                }
                else
                {
                    // Not requesting
                    _pactiveControlSet[plineIndex] = nullptr;
                }

                // This Handler also process the input state change of InputFunction::FiFiRequest.
                // This is edge-triggered and sets RequestingFiFi when going "Off" -> "On".
                bool inputChanged = false;
                _fifiRequestInputIsActive[location].DetectChange( inputChanged, ffsController.FiFiRequestInputIsActive().Value( false ) );
                if ( inputChanged )
                {
                    if ( _fifiRequestInputIsActive[location] )
                    {
                        if ( const auto denialReason = _demand.RequestingFiFi[plineIndex] ? JETfighterRequestDeniedReason::None
                                                                                          : _vesselFiFiDenialReason[location];
                            denialReason == JETfighterRequestDeniedReason::None )
                        {
                            _demand.RequestingFiFi[plineIndex] = true;
                            demandChanged = true;
                        }
                        else
                        {
                            RemoteActionMonitor::JETfighterRequestIsDenied( denialReason, location );
                        }
                    }
                    else
                    {
                        _demand.RequestingFiFi[plineIndex] = false;
                        demandChanged = true;
                    }
                }

                SendFiFiDemand( demandChanged );
            }
        }
    }
}

void FiFiDemandController::HandleControlModeAndActionUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceExpired || eventFlags.LatchedSourceUpdated )
    {
        bool changed = false;
        _inAdvancedControlMode.DetectChange( changed,
                                             HJTypes::Utilities::IsAdvancedControl( remoteController.ControlMode().Value( ControlMode::Invalid ) ) );

        _inThrustHold.DetectChange( changed,
                                    remoteController.ControlMode().Equals( ControlMode::Thrust ) && remoteController.ControlAction().Equals( ControlAction::Holding ) );

        if ( changed )
        {
            SendFiFiDemand( UpdateDenialReasonAndFiFiAllowedField() );
        }
    }
}

void FiFiDemandController::HandleNodeFaultsChanged( const HamJet::Models::SystemModels::AVX3::Node& node,
                                                    ISO11783Protocol::Address sourceAddress, NetworkPortReference sourceNetwork )
{
    if ( node.Type() != AVX3Types::AppType::HRIURemoteInterfaceNode )
    {
        // Not a fault flag change in HRIURemoteInterfaceNode.
        // Not interested.
        return;
    }

    if ( CheckRelevantHRIUFaults( Transfer::ControlSetInControl() ) )
    {
        SendFiFiDemand( UpdateDenialReasonAndFiFiAllowedField() );
    }
}

bool FiFiDemandController::CheckRelevantHRIUFaults( const RemoteControlSet* pinControlSet )
{
    bool relevantHRIUFaultIsActive = false;

    if ( pinControlSet != nullptr )
    {
        if ( const auto* pinControlHRIU = Caster::Cast<HandheldRemoteInterfaceUnit>( pinControlSet->BoundUnit() );
            ( pinControlHRIU != nullptr ) )
        {
            // Check both in-control and not-in-control faults.
            // Even if the HRIU is wrong about being In Control, we have to second-guess it here.
            constexpr HamJet::RTE::Collections::Flags RelevantHRIUFaults(
                {
                    AVX3Types::HRIURemoteInterfaceFaultFlagID::FailsafeDisconnected,
                    AVX3Types::HRIURemoteInterfaceFaultFlagID::InControlFailsafeDisconnected,
                    AVX3Types::HRIURemoteInterfaceFaultFlagID::RemoteJoystickComms,
                    AVX3Types::HRIURemoteInterfaceFaultFlagID::InControlRemoteJoystick
                } );

            relevantHRIUFaultIsActive = pinControlHRIU->InterfaceNodeA().FaultIsPresent( RelevantHRIUFaults ) ||
                                        pinControlHRIU->InterfaceNodeB().FaultIsPresent( RelevantHRIUFaults );
        }
        // else, in-control set is not HRU, failsafe is not applicable, default to false
    }
    // else, no one is in-control, failsafe is not applicable, default to false

    bool changed = false;
    _relevantHRIUFaultIsActive.DetectChange( changed, relevantHRIUFaultIsActive );

    return changed;
}

void FiFiDemandController::HandleSystemModelUpdated()
{
    // Set everything back to initial conditions
    _pinControlStation = nullptr;
    std::fill( std::begin( _pactiveControlSet ), std::end( _pactiveControlSet ), nullptr );

    // Set to PG default
    _demand = {};

    for ( uint_fast8_t i = 0; i < NUM_ELEMS( _onOffButton ); i++ )
    {
        _onOffButton[i].Unlatch();
        _throttleIdleButton[i].Unlatch();
    }

}

std::optional<PercentageBipolar> FiFiDemandController::ActiveFiFiThrottleControlInput( PropulsionLineLocation location )
{
    if ( IsValid( location ) )
    {
        if ( uint32_t plineIndex = PropulsionLineMap::Index( location );
             ( nullptr != _pactiveControlSet[plineIndex] ) )
        {
            uint32_t fifiIndex = FireFightingIndex::FindIndex( _pactiveControlSet[plineIndex]->ParentControlStation()->ParentArea()->Index(),
                                                               _pactiveControlSet[plineIndex]->ParentControlStation()->Index(),
                                                               location );

            PercentageBipolar throttleInput = PercentageBipolar::Error;
            if ( fifiIndex < SystemConstraints::MaximumFireFightingControlSets )
            {
                if ( const auto& sensitivity = DEPRECATEDVesselControlParameters::FFSThrottleSensitivityFactor( location );
                     IsInRange( _throttleInput[fifiIndex] ) && IsInRange( sensitivity ) )
                {
                    // Apply Deadband and sensitivity
                    throttleInput = Convert::TypeTo<PercentageBipolar>( Utilities::ApplyDeadband( _throttleInput[fifiIndex], ThrottleInputDeadband ) );
                    throttleInput = Convert::MultiplyByRatio( throttleInput, sensitivity, true );

                    // Clear the cached throttle input.
                    // This is rate of change input, we don't want the consumer to apply this more than once. Set to zero!
                    _throttleInput[fifiIndex] = Zero<SignalBipolar>;
                }
                // else, throttle input is not usable. Leave it as is and we will default to Error.
            }

            return throttleInput;
        }
    }
    return std::nullopt;
}

void FiFiDemandController::UpdateFiFiControlSetThrottleDemand( PropulsionLineLocation location, PercentageShorter demand )
{
    if ( auto index = PropulsionLineMap::Index( location );
         index >= 0 )
    {
        static HamJet::RTE::Utilities::ChangeDetectorWithTolerance<PercentageShorter> demandValue[FiFiDemand::FiFiControlSetThrottleDemandCapacity] =
        {
            { PercentageShorter::NotFitted, PercentageShorter::FromConstant( 1u ), IsInRange },
            { PercentageShorter::NotFitted, PercentageShorter::FromConstant( 1u ), IsInRange },
            { PercentageShorter::NotFitted, PercentageShorter::FromConstant( 1u ), IsInRange },
            { PercentageShorter::NotFitted, PercentageShorter::FromConstant( 1u ), IsInRange },
            { PercentageShorter::NotFitted, PercentageShorter::FromConstant( 1u ), IsInRange },
            { PercentageShorter::NotFitted, PercentageShorter::FromConstant( 1u ), IsInRange }
        };
        bool changed = false;
        demandValue[index].DetectChange( changed, demand );

        // Changed or not, always update our message
        _demand.FiFiControlSetThrottleDemand[index] = demand;
        SendFiFiDemand( changed );
    }
}
