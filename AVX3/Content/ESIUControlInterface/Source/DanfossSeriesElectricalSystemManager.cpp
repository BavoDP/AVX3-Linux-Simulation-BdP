#include <algorithm>

#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "HamRTime/Collections/IncrementIterator.h"
#include "HJTypes/Utilities.h"

#include "DanfossECSModelManager.h"
#include "ESIUControlInterfaceParameters.h"
#include "EthernetMuxManager.h"
#include "MembershipManager.h"
#include "SystemModelManager.h"
#include "ChargeControllerDirector.h"

#include "DanfossSeriesElectricalSystemManager.h"
#include "ElectricalSystemDirector.h"
#include "EnergyStorageSystemDirector.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Models::System::DanfossECS;

using AVX3Types::ElectricalSystemPowerMode;
using AVX3Types::GensetContributionStrategy;
using HJTypes::Discrete;
using HJTypes::OperationalStatus;
using HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup;

namespace
{
    // The genset power after which we report being in GensetMaximum mode when we see the Genset running
    // while in Electric mode. This essentially distinguishes between the genset being online incorrectly
    // and being online due to e.g. too low SOC
    static constexpr DanfossECSTypes::Power gensetPowerThresholdForFeedback = DanfossECSTypes::Power::FromConstant( 5'000 );
    struct OperationalStatusIs
    {
        OperationalStatus Target;

        template<typename T>
        bool operator()( const ConstVectorIterator<T>& iter ) const
        {
            return iter.Item().OperationalStatus() == Target;
        }
    };

    template<typename BatteryStringGroupCheck>
    bool AnyBatteryStringGroup( const BatteryStringGroupCheck& condition )
    {
        const auto* pess = DanfossECSModelManager::Instance().SystemModel().EnergyStorageSystem();
        if ( pess == nullptr )
        {
            return false;
        }

        const auto& batteryStringGroups = pess->BatteryStringGroups();
        return std::any_of( batteryStringGroups.begin(), batteryStringGroups.end(),
                            condition );
    }

    template<typename BatteryStringGroupCheck>
    uint32_t CountBatteryStringGroups( const BatteryStringGroupCheck& condition )
    {
        const auto* pess = DanfossECSModelManager::Instance().SystemModel().EnergyStorageSystem();
        if ( pess == nullptr )
        {
            return 0;
        }

        const auto& batteryStringGroups = pess->BatteryStringGroups();
        return std::count_if( batteryStringGroups.begin(), batteryStringGroups.end(),
                             condition );
    }

    bool AnyBatteryStringGroupIsDischarging()
    {
        // PENDING - what should this be?
        // This is (currently) only used for distinguishing between GensetMax and DieselElectric
        // when in a fall-back from Electric. We need a small threshold as even when Danfoss isn't
        // trying to discharge we sometimes see a bit of current flow, depending on how well tuned
        // the converters are.
        const DanfossECSTypes::Power dischargeThreshold = DanfossECSTypes::Power::FromConstant( -1'000 );

        return AnyBatteryStringGroup( [dischargeThreshold]( const auto& iter )
        {
            const auto& bsg = iter.Item();
            // Danfoss reports positive power when the battery is charging
            return bsg.Power().HasValue() ? bsg.Power().Value() < dischargeThreshold : false;
        } );
    }

    // Terminology note for usage of the below functions:
    // "Fault Free" here means there is no component-level fault that prevents connection, while
    // "Can Be Connected" means that it is both "Fault Free" and the Module State signals that it can be connected.
    //
    // We are not Fully In Mode until all Fault Free string groups are connected, but Resets aren't available until those String Groups Can Be Connected.
    // This is so we can raise the correct Alarms if Danfoss give up on trying to connect a string group and Trip the Module State,
    // without any component-level fault being raised. Without this distinction we would raise no Alarm, even though a Module is Tripped.
    // If a component-level fault caused the failure to connect, we will have already raised a specific Alarm for that fault,
    // and will consider ourselves Fully In Mode until that fault clears. A trade-off to being able to raise the Alarm is that we will now consider ourselves
    // Not Fully In Mode in this scenario, but that behaviour is at least now consistent.
    // We still will not attempt to do a Mode Reset until after the Module State has been reset to a state where we can retry the connection.
    //
    // PENDING: Take care when comparing this terminology to the convenience functions in the Energy Storage System Model,
    // and the Parallel Hybrid Electrical System Manager, as the terminology is similar but merges the two meanings.
    // We need to separate these concepts to solve a specific issue with Series Hybrid on F2569.
    // As an interim measure, this Manager does not use the Energy Storage System Model functions to avoid confusion and maintain internal consistency.
    // In future we should rationalise this across the board, as what's correct for Series Hybrid is likely also correct for Parallel Hybrid,
    // and as it stands there are now separate diverging implementations (some of which are unused anyway).

    // Returns true if any string group is in a state where it could be connected to the DC-Link, but isn't.
    // Returns false if all string groups are already connected, or if all disconnected string groups have a connection preventing fault.
    // Only considers component level faults, not the Module State.
    bool AnyFaultFreeBatteryStringGroupIsNotConnected()
    {
        return AnyBatteryStringGroup( []( const auto& iter )
                                      {
                                          const auto& bsg = iter.Item();
                                          return ( bsg.OperationalStatus() != HJTypes::OperationalStatus::Online ) &&
                                                 !bsg.HasConnectionPreventingFault();
                                       } );
    }

    // Returns true if any string group is in a state where it could be connected to the DC-Link
    // Returns false if all string groups are already connected, or if all
    // disconnected string groups aren't in a state to be connected.
    // Considers the ModuleState in addition to component level faults.
    bool AnyBatteryStringGroupCanBeConnected()
    {
        return AnyBatteryStringGroup( [] ( const auto& iter )
        {
            return iter.Item().CanBeConnected();
        } );
    }

    bool AnyBatteryStringGroupConnected()
    {
        // PENDING - Is this sufficient?
        return AnyBatteryStringGroup( OperationalStatusIs{ HJTypes::OperationalStatus::Online } );
    }

    bool AnyOnlineBatteryStringGroupDeadFlat()
    {
        // We refer to the ESS directly here as well as relying on the flag from Danfoss because
        //   - This reduces the chance of race conditions between the Corvus and Danfoss Modbus when raising low SOC
        //     alarms, where we raise a different alarm depending on if the genset started or not.
        //   - If Danfoss are using the wrong values for the SOC limits, and they are lower than the intended limits,
        //     this ensures we still show alarms at the correct SOC levels.
        return EnergyStorageSystemDirector::AnyConnectedBatteryStringIsDeadFlat() ||
               AnyBatteryStringGroup( [] ( const ConstVectorIterator<BatteryStringGroup>& iter )
                                      {
                                          return iter.Item().OperationalStatus() == HJTypes::OperationalStatus::Online &&
                                                 iter.Item().V2Warnings().Contains( DanfossECSTypes::BatteryStringGroupWarningFlagID::SOCLowLow );
                                      } );
    }

    bool AnyOnlineBatteryStringGroupFlat()
    {
        // We refer to the ESS directly here as well as relying on the flag from Danfoss here for symmetry with
        // AnyOnlineBatteryStringGroupDeadFlat, although the reasons given there don't really apply here, because this is only
        // used to decide when we allow a reset to stop forcing Diesel-Electric.
        // PENDING - Should we just rely on the ESS here?
        return EnergyStorageSystemDirector::AnyConnectedBatteryStringIsFlat() ||
               AnyBatteryStringGroup( [] ( const ConstVectorIterator<BatteryStringGroup>& iter )
                                      {
                                          return iter.Item().OperationalStatus() == HJTypes::OperationalStatus::Online &&
                                                 iter.Item().V2Warnings().Contains( DanfossECSTypes::BatteryStringGroupWarningFlagID::SOCLow );
                                      } );
    }

    bool AllOnlineBatteryStringsAboveFlat()
    {
        return !AnyOnlineBatteryStringGroupFlat();
    }

    bool AtRiskOfBlackout()
    {
        // There are so many faulted or offline Battery String Groups that the entire ESS can no longer provide enough power.
        // Danfoss refer to this as "a failure in the system jeopardizing DC link stability"
        // (Fullers F2569 604293.F2569.100 Functional description Rev.E)
        // When this occurs, Danfoss start the Genset automatically to ensure adequate production for stability of the DC-Link.
        //
        // PENDING: This doesn't yet align with Danfoss' actual behaviour.
        // We are attempting to get Danfoss to align with our expectations, but if we agree on any changes
        // we may need to revisit this implementation.
        // If Danfoss run the Genset too early, while we think the ESS is still available,
        // we will Alarm that it started unexpectedly and not allow the maximum genset power.
        // This shouldn't be a problem as our expectation reflects the actual capabilities of the ESS.
        // The most significant failure mode (total ESS disconnection) is always covered by this check.

        // PENDING: Should be made a Parameter for future Series Hybrid vessels with a different ESS layout.
        static constexpr uint32_t minimumStringGroupsForStableDCLink = 3;
        return CountBatteryStringGroups( OperationalStatusIs{ HJTypes::OperationalStatus::Online } ) < minimumStringGroupsForStableDCLink;
    }

    HJTypes::PowerUltraHighBipolar RequiredPropulsionPower( HJTypes::PropulsionLineLocation location )
    {
        auto& systemModel = SystemModelManager::Instance().SystemModel();
        if ( const auto* poutputController = systemModel.FindPropulsionOutputController( location );
             poutputController != nullptr )
        {
            // We have this one bound:
            return poutputController->ElectricMachinePowerOutput().Value( HJTypes::PowerUltraHighBipolar::Error );
        }
        else
        {
            // Try to defer to a Peer (will return NotFitted if no Peer has the Location bound)
            return EthernetMuxManager::RequiredPropulsionPower( location );
        }
    }

    // Returns the sum of the demanded Electric Machine Power Output.
    // We determine Genset Power based on what we *want*, not what we're getting,
    // as what we're getting may be limited by the Genset power, creating a vicious cycle.
    // Note that PowerUltraHigh goes to 65MW: Overflow is not a concern when summing here (assuming we don't intend to support
    // 10 Propulsion-Lines all with HT1000)
    HJTypes::PowerUltraHigh TotalPropulsionPowerConsumption()
    {
        // When not controlling Power directly, the Propulsion Controller determines the theoretical Power based on the RPM Output,
        // the impeller rating, and the Gearbox ratio (if fitted).
        // Power is conserved (ignoring losses) through a Gearbox, but RPM and Torque are not.
        // So we depend on the Propulsion Controllers here rather than attempting to infer this from RPM ourselves.
        //
        // For Vessel ESIUs, this is simply the sum over all Bound Propulsion-Lines
        // For non-Redundant Propulsion-Line ESIUs, this involves only the local Propulsion-Line
        // In both cases this is the same method: the sum over the bound Propulsion-Lines.
        // For Redundant Propulsion-Line ESIUs, it works the same with the exception that it can defer to its Peer Propulsion-Line(s),
        // for Propulsion-Lines that are not Bound.
        auto total = Zero<HJTypes::PowerUltraHigh>;

        // We can't always rely on our set of Bound Locations, so try all possibilities.
        // Any that are Not Fitted to us or our Peers will simply be ignored.
        // PENDING: It might be nice to have a fault (along the lines of SourceFunctionality) when the ESIU doesn't know the required
        // power for a propulsion-line that it thinks it should. To achieve this, we'd need to add the set of relevant locations to the Node Record.
        // If we did this, we wouldn't need to check every possible location, only the relevant ones.
        for ( const auto location : MakeRangeExclusive( HJTypes::PropulsionLineLocation::PortOuter,
                                                        HJTypes::PropulsionLineLocation::Count ) )
        {
            const auto powerOutput = RequiredPropulsionPower( location );
            if ( IsInRange( powerOutput ) )
            {
                total = total + Convert::TypeTo<HJTypes::PowerUltraHigh>( powerOutput );
            }
            // else: Ignore this PropulsionLine, assume it's consuming no power.
            // PENDING: Series Hybrid FMEA work may inform a different response.
        }
        return total;
    }

    bool GensetCanBeStarted()
    {
        const auto* pgenset = DanfossECSModelManager::Instance().SystemModel().Genset();
        if ( pgenset == nullptr )
        {
            return false;
        }
        return pgenset->CanBeStarted();
    }

    bool GensetIsOnline()
    {
        const auto* pgenset = DanfossECSModelManager::Instance().SystemModel().Genset();
        if ( pgenset == nullptr )
        {
            return false;
        }
        return pgenset->OperationalStatus() == OperationalStatus::Online;
    }

    // Determines whether the system state matches with the given mode to the maximum
    // extent possible, and with enough of the right producers online to reasonably say we are in that mode.
    //   - For modes including a Genset (Hybrid, Diesel-Electric), the Genset must be online,
    //     even if it has a fault that would prevent this.
    //   - For modes including ESS operation, at least one battery string group must be online,
    //     and all string groups that don't have a fault preventing them from connecting must be online.
    //     This means that we do consider that we are "Fully In Mode" if we're in electric mode with some strings not
    //     connected due to a fault. As soon as that fault clears, we will no longer consider ourselves to be fully in mode, until it reconnects.
    // Note that a Genset running while in a mode that doesn't require it is still "Fully In Mode" - stopping a running Genset is not achieved by Mode Resets
    // but by either:
    // Commanding a mode that does need the Genset, then going back
    // Waiting for SOCfull
    // PENDING: Writing the "Stop Charging" command register to manually stop the Genset, once above SOClowLow
    NotFullyInModeFlags CheckFullyInMode( DanfossECSTypes::SeriesMode mode )
    {
        const bool anyBatteryStringGroupConnected = AnyBatteryStringGroupConnected();
        const bool anyFaultFreeStringGroupsNotConnected = AnyFaultFreeBatteryStringGroupIsNotConnected();

        NotFullyInModeFlags result{};
        switch ( mode )
        {
            case DanfossECSTypes::SeriesMode::Off:
            {
                if ( ElectricalSystemDirector::Instance().DCLinkStatus() != OperationalStatus::Offline )
                {
                    result.Add( NotFullyInModeFlagID::DCLinkNotOffline );
                }
                break;
            }
            case DanfossECSTypes::SeriesMode::Electric:
            case DanfossECSTypes::SeriesMode::ShoreCharging:
            {
                if ( !anyBatteryStringGroupConnected )
                {
                    result.Add( NotFullyInModeFlagID::NoBatteryStringGroupConnected );
                }
                if ( anyFaultFreeStringGroupsNotConnected )
                {
                    result.Add( NotFullyInModeFlagID::FaultFreeBatteryStringNotConnected );
                }
                break;
            }
            case DanfossECSTypes::SeriesMode::Hybrid:
            {
                if ( !anyBatteryStringGroupConnected )
                {
                    result.Add( NotFullyInModeFlagID::NoBatteryStringGroupConnected );
                }
                if ( anyFaultFreeStringGroupsNotConnected )
                {
                    result.Add( NotFullyInModeFlagID::FaultFreeBatteryStringNotConnected );
                }
                if ( !GensetIsOnline() )
                {
                    result.Add( NotFullyInModeFlagID::GensetNotRunning );
                }
                break;
            }
            case DanfossECSTypes::SeriesMode::DieselElectric:
            {
                // Even though DieselElectric doesn't require the ESS, it will still attempt to connect any
                // available Battery String Groups. The difference here between Hybrid and DieselElectric is
                // that in the case where all Battery String Groups are not connectable, DieselElectric can
                // still be considered "FullyInMode" as long as the Genset is online.
                if ( anyFaultFreeStringGroupsNotConnected )
                {
                    result.Add( NotFullyInModeFlagID::FaultFreeBatteryStringNotConnected );
                }
                if ( !GensetIsOnline() )
                {
                    result.Add( NotFullyInModeFlagID::GensetNotRunning );
                }
                break;
            }
        }

        return result;
    }

    bool IsFullyInMode( DanfossECSTypes::SeriesMode mode )
    {
        const auto notFullyInModeFlags = CheckFullyInMode( mode );
        return notFullyInModeFlags.IsEmpty();
    }

    bool ResetIsAvailable( DanfossECSTypes::SeriesMode vesselModeFeedback, bool gensetIsInFaultResponseMode )
    {
        // We use the vessel mode feedback here as this is what a Reset command will attempt to reset to
        switch ( vesselModeFeedback )
        {
        case DanfossECSTypes::SeriesMode::Off:
            return AnyBatteryStringGroupConnected() || GensetIsOnline();
        case DanfossECSTypes::SeriesMode::Electric:
        case DanfossECSTypes::SeriesMode::ShoreCharging:
            // The second condition is unlikely to happen, but if for some reason the Genset is running while in Electric mode,
            // and Danfoss is not running it due to a fault response, a reset could stop the genset.
            // This occurred in testing if the ESE failed to stop the genset when expected
            return AnyBatteryStringGroupCanBeConnected() || ( GensetIsOnline() && !gensetIsInFaultResponseMode );
        case DanfossECSTypes::SeriesMode::Hybrid:
        case DanfossECSTypes::SeriesMode::DieselElectric:
            // Even though DieselElectric doesn't require the ESS, it will still attempt to connect any
            // available Battery String Groups. So here, the criteria is the same as Hybrid.
            return AnyBatteryStringGroupCanBeConnected() || GensetCanBeStarted();
        }
        _DEBUG_ASSERT_( false );
        return false;

    }

    bool ModeEqualsAny( const Discretionary<DanfossECSTypes::SeriesMode>& mode,
                        Span<const DanfossECSTypes::SeriesMode*> candidates )
    {
        if ( !mode.HasValue() )
        {
            return false;
        }
        const auto value = mode.Value();
        return std::any_of( candidates.begin(), candidates.end(),
                            [&value]( const DanfossECSTypes::SeriesMode& candidate )
                            {
                                return value == candidate;
                            } );
    }
}

DanfossSeriesElectricalSystemManager::DanfossSeriesElectricalSystemManager() :
    DanfossElectricalSystemManager{},
    _seriesHybridOutputCommandTimer{},
    _becameOperationalGraceTimer{},
    _ecsCommandingAllowedTimer{},
    _lastValidGensetPower{ Zero<DanfossECSTypes::Power> },
    _useStartRulesForFeedback{ false },
    _gensetWarmUpRequested{ false },
    _output{},
    _stmCommandResultHandler{ this, &DanfossSeriesElectricalSystemManager::HandleSTMCommandResult },
    _fullyInModeFunctor{ IsFullyInMode },
    _modeSTM{ _stmCommandResultHandler, _fullyInModeFunctor },
    _ecsIsOnline{ false }
{
    // We assume there is only one Energy Storage System per Electrical System Scope.
    // This is all that is currently supported, and is protected by node record content checks.

    const auto* pess = ElectricalSystemLookup::FirstEnergyStorageSystem( Scope() );
    if ( pess != nullptr )
    {
        for ( uint8_t stringIndex = 0; stringIndex < pess->StringCount(); stringIndex++ )
        {
            _batteryStringMonitors.Add( BatteryStringMonitor{ stringIndex, pess->StringGroupContaining( stringIndex ) } );
        }
    }

}

void DanfossSeriesElectricalSystemManager::TickInstance()
{
    // We perform all the same logic here even if we don't have the Mux: We will accept all demands, and we need to make sure we update the state
    // to reflect what has happened assuming our Peer has done the job. If our Peer has not yet done the job, and we get the Mux, we'll seamlessly take over.
    // The only difference is we won't actually write to the ECS Modbus Registers without the Mux.

    // Update the DC-Link blackout grace timer, even if there is a command running.
    if ( ( _modeSTM.DesiredMode() == DanfossECSTypes::SeriesMode::Off ) ||
         ( _modeSTM.CurrentVesselMode().Equals( DanfossECSTypes::SeriesMode::Off ) ) )
    {
        // It's not a blackout if we want to go Off.
        // If the ECS has gone Off on its own, we also don't give it any grace, because it is not going to try to recover when Off.
        // http://hamctl/trac/ticket/10583
        // This also comes into effect if we lose comms with the ECS, due to the CurrentVesselMode and DCLinkStatus having no value.
        // The grace period will first apply to allow the ECS to restore comms, then:
        // * If comms are restored:
        //   - DC-Link Online: continue as normal (temporary comms loss).
        //   - DC-Link Offline and ECS is not in Off mode: allow remainder of grace period for recovery (potentially recoverable).
        //   - DC-Link Offline and ECS is in Off mode: end the grace period early and require a Start operation (reboot or crash).
        // * If comms remain lost and the grace timer expires:
        //   - Report the DC-Link Status as Unknown.
        //   - Once comms are restored, the same Online/Offline logic as above applies, except there is no longer any grace period.
        _dcLinkBlackoutGraceTimer.Stop();
    }
    else if ( InstantaneousDCLinkStatus() == OperationalStatus::Online )
    {
        // Keep this Timer primed as long as we are online: it will start to decay once we go Offline.
        _dcLinkBlackoutGraceTimer.Start( _DCLinkBlackoutGraceTime );
    }
    // else: Do nothing.

    // Clean up expired timers:
    if ( _dcLinkBlackoutGraceTimer.IsExpired() )
    {
        _dcLinkBlackoutGraceTimer.Stop();
    }

    if ( MembershipManager::IsStopped() && _seriesHybridOutputCommandTimer.IsActive() )
    {
        // There is a Command running, in which case just leave everything as-is.
        return;
    }

    // Use the ECS LiveCounter state to determine whether the ECS is online and functional.
    // We still continue to update the state machine when comms are lost, but we disallow entering "commanding" states.
    bool ecsIsOnline = !ECSTimeout();
    bool ecsOnlineChanged = ecsIsOnline != _ecsIsOnline;
    _ecsIsOnline = ecsIsOnline;

    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
    if ( psystemControl == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return;
    }

    const auto batteryDischargeIsAllowed = ( _pelectricalSystemController != nullptr ) ?
        _pelectricalSystemController->BatteryDischargeIsAllowed().Value( Discrete::Error ) :
        Discrete::Error;

    const auto gensetContributionStrategy = ( _pelectricalSystemController != nullptr ) ?
        _pelectricalSystemController->GensetContributionDemand().Value( GensetContributionStrategy::Error ) :
        GensetContributionStrategy::Error;

    if ( _becameOperationalGraceTimer.IsActive() &&
         ( !HJTypes::Utilities::IsOffOrOn( batteryDischargeIsAllowed ) ||
           !IsValid( gensetContributionStrategy ) ) )
    {
        // Demands are invalid, but we only recently became operational
        // Wait until either we can see demands, or we're sure they're invalid
        // before doing anything
        return;
    }

    // Don't update the output if the online status has just changed because the state machine needs to transition to
    // its WaitingForFeedback state, and updating the output will immediately assign a desired mode.
    if ( !ecsOnlineChanged )
    {
        // Update the STM even if we don't have the mux: We'll keep track of the ECS state, but won't write commands
        // unless we have the Mux.
        _output.Update( ecsIsOnline,
                        DCLinkStatus(),
                        psystemControl->AllowedVesselModes(),
                        CurrentStartStopOperation(),
                        batteryDischargeIsAllowed, gensetContributionStrategy,
                        TotalPropulsionPowerConsumption(),
                        _gensetWarmUpRequested,
                        _batteryMonitor.ForceDieselElectric() );
    }
    auto hybridOutput = _output.Output();

    if ( _gensetWarmUpRequested && !_output.GensetWarmUpIsActive() )
    {
        // A fault condition, timer expiry, or mode that means we can't action genset Warm-Up is present.
        // We don't strictly need to check the request first, as setting an already false variable to false would have no effect.
        // But this way makes it possible to set a breakpoint.
        _gensetWarmUpRequested = false;
    }

    if ( ( hybridOutput.has_value() &&
           ( hybridOutput->Mode() != _modeSTM.DesiredMode() ) ) ||
         ChargeControllerDirector::PlugIsLocked() )
    {
        // Desired mode changed, or we need Shore Charging: allow ECS commanding.
        // In practice that means while the Shore Charging plug is locked, Mode transitions to
        // Shore Charging will be continually retried.
        //
        // PENDING: If the Genset is running due to a Danfoss fault/low SOC response,
        // we aren't already in a Hybrid Mode, and the Danfoss implementation of Shore Charging Mode works the same as Electric,
        // Danfoss will not turn the Genset off even if we retry.
        // While the Plug is Locked, the usual workaround of going to a Hybrid Mode then back again will not be possible.
        // If this is the case, we need to implement something to manually Stop the Genset here.
        // For now, this can be worked around by stopping charging, removing the plug, then going to a Hybrid mode (or Engine Warmup).
        //
        // PENDING: Currently this can occur not-in-response to a user action, e.g., if the DC-Link goes offline then the
        // desired mode will go to Off and we'll allow commanding again. Perhaps we should be differentiating between
        // async operations and user operations?
        AllowECSCommanding();
    }

    // Reminder: CurrentVesselMode is the mode the ECS thinks the vessel in
    //           VesselModeFeedback is the last mode command the ECS (possibly) acted on
    //           and is the mode we'll try and reset to if we issue a mode command
    //           PENDING - Confirm with Danfoss that this is fully correct
    const auto& currentVesselMode = psystemControl->CurrentVesselMode();
    const auto& vesselModeFeedback = psystemControl->VesselModeFeedback();

    if ( GetStartStopOperationStatus() == StartStopOperationStatus::Pending )
    {
        // Check to see if we are demanding the mode required to action
        // the start/stop operation - if so, we can assume the operation is in progress
        if ( const auto operation = CurrentStartStopOperation();
             operation.has_value() )
        {
            const auto vesselModeCommand = _modeSTM.VesselModeCommand();
            switch ( operation.value() )
            {
                case StartStopType::SwitchboardStart:
                    if ( vesselModeCommand == DanfossECSTypes::SeriesMode::Electric )
                    {
                        BeganStartStopCommand();
                    }
                    break;
                case StartStopType::GensetStart:
                    if ( vesselModeCommand == DanfossECSTypes::SeriesMode::Hybrid ||
                         vesselModeCommand == DanfossECSTypes::SeriesMode::DieselElectric )
                    {
                        BeganStartStopCommand();
                    }
                    break;
                case StartStopType::Stop:
                    if ( vesselModeCommand == DanfossECSTypes::SeriesMode::Off )
                    {
                        BeganStartStopCommand();
                    }
                    break;
            }
        }
    }
    else
    {
        // No action required right now
    }

    // Set an error if the mode changed unexpectedly
    if ( _modeSTM.ModeChangeUnexpectedly() )
    {
        _modeControlFaultMap[currentVesselMode.Value()].ModeChangedUnexpectedly = true;
    }

    // Are we in a fault response mode where Danfoss force the genset to run?
    //
    // This includes the following:
    // - Running the Genset in Electric Mode (Desired or Current) to prevent blackout
    // - Running the Genset in any Mode to charge batteries at SOClow
    // - Running the Genset in a Hybrid Mode with the batteries faulted
    //   - The Genset Contribution Strategy no longer applies as we can no longer pull the balance from the batteries
    //
    // It does not include cases where the DC-Link is not yet Online:
    //   - During the first phase of a Genset Start: we use the Parameterised power for that.
    //   - The Genset is started manually while Off: the Energy Storage System won't be available, but that isn't a fault in this case.
    // Note we check for " == Offline", rather than " != Online" here, because we need to include PendingOffline during the blackout prevention grace time.

    // This variable is re-used later on for the Genset Monitor, so not inlined for the check:
    const bool engineIsOnline = ( GensetEngineStatus() == OperationalStatus::Online );

    constexpr DanfossECSTypes::SeriesMode gensetOfflineModes[] =
    {
        DanfossECSTypes::SeriesMode::Off,
        DanfossECSTypes::SeriesMode::Electric,
        DanfossECSTypes::SeriesMode::ShoreCharging
    };

    constexpr DanfossECSTypes::SeriesMode gensetOnlineModes[] =
    {
        DanfossECSTypes::SeriesMode::Hybrid,
        DanfossECSTypes::SeriesMode::DieselElectric
    };

    // PENDING: Designated initialisers
    BatteryFaultResponseMonitor::BatteryFaultResponseConditions conditions{};
    conditions.DCLinkIsOffline = DCLinkStatus() == OperationalStatus::Offline;
    conditions.ModeRequiresGenset = ModeEqualsAny( currentVesselMode, gensetOnlineModes );
    conditions.GensetEngineIsOnline = engineIsOnline;
    conditions.LowSOC = AnyOnlineBatteryStringGroupDeadFlat();
    conditions.FullSOC = EnergyStorageSystemDirector::AllConnectedBatteryStringsAreFull();
    conditions.AtRiskOfBlackout = AtRiskOfBlackout();
    conditions.ShoreChargingPlugIsLocked = ChargeControllerDirector::PlugIsLocked();

    const bool inFaultResponseMode = _batteryMonitor.Update( conditions );

    _modeSTM.Update(
        {
            currentVesselMode,
            vesselModeFeedback,
            psystemControl->ModeResetFeedback(),
            psystemControl->VesselModeChangeNotCompleted().NotEquals( 0 ),
            psystemControl->VesselStatusWord1().Contains( DanfossECSTypes::VesselStatus1FlagID::ModeTimeout )
        },
        hybridOutput.has_value() ? hybridOutput->Mode() : std::optional<DanfossECSTypes::SeriesMode>{},
        psystemControl->AllowedVesselModes(),
        vesselModeFeedback.HasValue() ? ResetIsAvailable( vesselModeFeedback.Value(), inFaultResponseMode ) : false,
        ECSCommandingIsAllowed(),
        ecsIsOnline );

    // In desired mode - clear all faults
    if ( _modeSTM.GetState() == DanfossVesselModeControlSTM::State::InDesiredMode )
    {
        _modeControlFaultMap = {};
        _commandFailedFaults = {};
    }

    const auto gensetOutput = hybridOutput.has_value() ? hybridOutput->GensetPower() : DanfossECSTypes::Power::Invalid;
    // gensetPower is always valid: we never write Invalid to Danfoss
    auto gensetPower = IsValid( gensetOutput ) ? gensetOutput : _lastValidGensetPower;

    // If Danfoss are running the Genset due to their Battery Fault Response, allow them to use the entire available power from the Genset.
    //
    // This needs to happen regardless of the Desired or Current Vessel Mode, because the Genset Contribution Strategy
    // is set based on user demand only, ignoring whether the mode transition has occurred or the producer is actually available.
    // This means it is designed to work in ideal scenarios, and we need to account for the less ideal scenarios here.
    if ( inFaultResponseMode )
    {
        gensetPower = DanfossSeriesHybridOutput::GensetMaximumPower();
    }

    _lastValidGensetPower = gensetPower;

    if ( EthernetMuxManager::HasMux() &&
         _modeSTM.InRunning() )
    {
        if ( !_modeSTM.InNotFullyFunctional() )
        {
            // Only write if we actually have the Mux (and the STM has gone to Running) otherwise assume our Peer is going to action this,
            // as they should have seen the same signal from the Vessel Controller as we did.

            psystemControl->SeriesModeCommand().WriteIfNeeded( _modeSTM.VesselModeCommand() );
            psystemControl->ModeResetCommand().WriteIfNeeded( _modeSTM.ModeResetCommand() );
            psystemControl->GensetPowerLimitForConstantLoadMode().WriteIfNeeded( gensetPower );

            // Jussi advised us to write zero to this register "Just In Case"
            psystemControl->MinimumNumberOfGensetsCommand().WriteIfNeeded( 0 );
        }
        else
        {
            // If we're NotFullyFunctional, i.e., the ECS is Offline, or we're waiting for its feedback to sync, then
            // clear the write status on mode control registers. If we don't do this then we can write a register while
            // the ECS is unreachable, which won't be written until it comes back online. This means we can start the
            // system immediately even though the original command has timed out.
            psystemControl->SeriesModeCommand().ClearWriteStatus();
            psystemControl->ModeResetCommand().ClearWriteStatus();
            psystemControl->GensetPowerLimitForConstantLoadMode().ClearWriteStatus();
            psystemControl->MinimumNumberOfGensetsCommand().ClearWriteStatus();
        }
    }


    Trace::WriteLineIf( _Debug && _ecsCommandingAllowedTimer.IsRunning() && _ecsCommandingAllowedTimer.IsExpired(),
                        "%s Commanding timer expired", __FUNCTION__ );
    _ecsCommandingAllowedTimer.StopIfExpired();
    _becameOperationalGraceTimer.StopIfExpired();

    // We cache this here to make sure that the feedback keeps assuming a start is in progress
    // until the STM has handled the fact that it has completed
    const auto currentlyActiveStartStop = CurrentStartStopOperation();
    _useStartRulesForFeedback = currentlyActiveStartStop == StartStopType::SwitchboardStart ||
                                currentlyActiveStartStop == StartStopType::GensetStart;

    const bool expectGensetDueToLowSOC = _batteryMonitor.ExpectGensetDueToLowSOC();
    const bool expectGensetDueToBatteryFault = _batteryMonitor.ExpectGensetDueToBlackoutRisk();

    if ( _modeSTM.InNotFullyFunctional() )
    {
        // We don't have reliable comms to the ECS (or are waiting for stable feedback).
        // Reset the Genset Monitor so that we re-evaluate properly when we come online.
        // This stops us erroneously raising "Genset Stopped Unexpectedly" if we lose comms to the ECS.
        // It does mean we will forget seeing the Genset Start/Stop unexpectedly immediately
        // before we lose comms, but we should still catch up properly once comms are restored.
        _gensetMonitor = {};
    }
    else
    {
        const auto* pgenset = DanfossECSModelManager::Instance().SystemModel().Genset();
        const bool gensetFault = ( pgenset != nullptr ) && pgenset->HasFault();
        const bool gensetInLocal = ( pgenset != nullptr ) && pgenset->IsInLocal();

        // Reason to be online
        const bool hasReasonToBeOnline = ModeEqualsAny( currentVesselMode, gensetOnlineModes ) ||
                                         ModeEqualsAny( vesselModeFeedback, gensetOnlineModes ) ||
                                         expectGensetDueToLowSOC ||
                                         expectGensetDueToBatteryFault ||
                                         gensetInLocal;

        // Reason to be offline
        const bool hasReasonToBeOffline = ModeEqualsAny( currentVesselMode, gensetOfflineModes ) ||
                                          ModeEqualsAny( vesselModeFeedback, gensetOfflineModes ) ||
                                          gensetFault ||
                                          gensetInLocal;

        _gensetMonitor.Update( engineIsOnline,
                               hasReasonToBeOnline,
                               hasReasonToBeOffline,
                               currentVesselMode.Equals( DanfossECSTypes::SeriesMode::Electric ),
                               expectGensetDueToLowSOC,
                               expectGensetDueToBatteryFault );
    }

    for ( auto& batteryStringMonitor : _batteryStringMonitors )
    {
        batteryStringMonitor.Update( _gensetMonitor.State() );
    }
}

void DanfossSeriesElectricalSystemManager::HandleEnteredOperational()
{
    _becameOperationalGraceTimer.Start( _BecameOperationalGraceTime );
}

void DanfossSeriesElectricalSystemManager::HandleEnergyStorageSystemReset()
{
    if ( AllOnlineBatteryStringsAboveFlat() )
    {
        // Allow the reset to cancel the low SOC response as long as all connected (online) strings are above flat (i.e. SOClow).
        // The fault response is based on "dead flat" (SOClowlow) so this should give enough of a margin to avoid
        // ping-ponging the response state
        _batteryMonitor.CancelForceDieselElectric();
    }
}

OperationalStatus DanfossSeriesElectricalSystemManager::DCLinkStatus() const
{
    const auto status = InstantaneousDCLinkStatus();
    if ( ( status == OperationalStatus::Offline ) &&
         _dcLinkBlackoutGraceTimer.IsActive() )
    {
        return OperationalStatus::PendingOffline;
    }
    else
    {
        return status;
    }
}

OperationalStatus DanfossSeriesElectricalSystemManager::HouseLoadStatus() const
{
    if ( const auto& houseLoads = DanfossECSModelManager::Instance().SystemModel().ACHouseLoads();
         houseLoads.Count() > 0 )
    {
        // Aggregate: We could use std::max with a custom comparator to be more computationally efficient,
        // but we expect the size to be small (often 1).
        if ( std::any_of( houseLoads.begin(), houseLoads.end(), OperationalStatusIs{ OperationalStatus::Online } ) )
        {
            return OperationalStatus::Online;
        }
        else if ( std::any_of( houseLoads.begin(), houseLoads.end(), OperationalStatusIs{ OperationalStatus::PendingOnline } ) )
        {
            return OperationalStatus::PendingOnline;
        }
        else if ( std::any_of( houseLoads.begin(), houseLoads.end(), OperationalStatusIs{ OperationalStatus::PendingOffline } ) )
        {
            return OperationalStatus::PendingOffline;
        }
        else if ( std::any_of( houseLoads.begin(), houseLoads.end(), OperationalStatusIs{ OperationalStatus::Offline } ) )
        {
            return OperationalStatus::Offline;
        }
        else
        {
            // Note: ACHouseLoad::OperationalStatus() never returns NotFitted.
            // If an ACHouseLoad is present in the collection, it must be fitted, after all.
            // The only way for this function to return NotFitted is if no ACHouseLoads are fitted.
            // Therefore, by process of elimination, if we get here all are Invalid or an unhandled value:
            return OperationalStatus::Invalid;
        }
    }

    return OperationalStatus::NotFitted;
}

OperationalStatus DanfossSeriesElectricalSystemManager::GensetEngineStatus() const
{
    if ( const auto* pgenset = DanfossECSModelManager::Instance().SystemModel().Genset();
         pgenset != nullptr )
    {
        return pgenset->EngineOperationalStatus();
    }

    return OperationalStatus::NotFitted;
}

OperationalStatus DanfossSeriesElectricalSystemManager::GensetInverterStatus() const
{
    if ( const auto* pgenset = DanfossECSModelManager::Instance().SystemModel().Genset();
         pgenset != nullptr )
    {
        return pgenset->InverterOperationalStatus();
    }

    return OperationalStatus::NotFitted;
}

Discrete DanfossSeriesElectricalSystemManager::SwitchboardAvailability() const
{
    // Danfoss Mode Availability tells us all we need to know. A Switchboard Start is always Electric.
    Discrete status = Discrete::NotFitted;
    if ( const auto* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
         psystemControl != nullptr )
    {
        status = ( psystemControl->AllowedVesselModes().Contains( DanfossECSTypes::ModeStatusFlagID::Electric ) ) ?
            Discrete::On :
            Discrete::Off;
    }

    return status;
}

Discrete DanfossSeriesElectricalSystemManager::GensetAvailability() const
{
    // Danfoss Mode Availability tells us all we need to know.
    // We can do a Genset Start in Hybrid, or a partial Start (propulsion only) using Diesel Electric, if Hybrid
    // isn't available.
    // We ignore ChargeControllerDirector::PlugIsLocked() here:
    // The SeriesHybridOutput checks that for us when in normal operation, but it will still perform a Genset Start if one is requested.
    constexpr ModeStatusFlags gensetStartModes (
    {
        DanfossECSTypes::ModeStatusFlagID::Hybrid,
        DanfossECSTypes::ModeStatusFlagID::DieselElectric
    } );

    Discrete status = Discrete::NotFitted;
    if ( const auto* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();
         psystemControl != nullptr )
    {
        status = ( psystemControl->AllowedVesselModes().ContainsAny( gensetStartModes ) ) ?
            Discrete::On :
            Discrete::Off;
    }

    return status;
}

ElectricalSystemPowerMode DanfossSeriesElectricalSystemManager::ElectricalSystemPowerModeFeedback() const
{
    auto determineGensetMode = [] ( GensetContributionStrategy gensetContribution, bool isEngaging )
    {
        // Currently we only support two Genset power modes, as indicated by the GensetContributionStrategy.
        //  0 => GensetNominal,
        //  1 => GensetMaximum
        // If further modes are added, they need to be handled here.
        // Must be kept aligned with the hard-coded mapping in SeriesHybridVesselPowerManager
        static_assert( GensetContributionStrategy::Maximum == 1 );
        switch ( gensetContribution )
        {
        case GensetContributionStrategy{ 0 }:
            return isEngaging ? ElectricalSystemPowerMode::EngagingGensetNominal :
                                ElectricalSystemPowerMode::GensetNominal;
        case GensetContributionStrategy{ 1 }:
            return isEngaging ? ElectricalSystemPowerMode::EngagingGensetMaximum :
                                ElectricalSystemPowerMode::GensetMaximum;
        default:
            _DEBUG_ASSERT_INFO_( false, "Unexpected GensetContributionStrategy!" );
            return ElectricalSystemPowerMode::Invalid;
        }
    };

    auto findPowerMode = [&]( DanfossECSTypes::SeriesMode commandedMode,
                              DanfossECSTypes::SeriesMode modeFeedback,
                              GensetContributionStrategy gensetContribution,
                              DanfossECSTypes::Power gensetPowerFeedback,
                              bool isEngaging,
                              bool startIsInProgress,
                              bool gensetWarmUpIsInProgress,
                              bool dcLinkIsEnergised, bool gensetIsOnline,
                              bool anyStringIsOnline, bool anyStringIsDischarging )
        -> AVX3Types::ElectricalSystemPowerMode
    {
        // We can't just rely on the feedback from Danfoss here as emergency actions taken to
        // avoid a blackout won't necessarily be reflected in the feedback. So we determine
        // the mode ourselves based on what Danfoss tell us and the actual system state.
        // Refer to http://hamctl/svn/FutureProducts/Hybrid/Software%20Architecture/DanfossECSVesselModeControl.pdf

        if ( !dcLinkIsEnergised )
        {
            // If the DC-Link if Off, the system is off no matter what Danfoss says.
            // Note if the DC-Link is Pending Offline, this means the mode feedback will temporarily display Off.
            // If the DC-Link comes back Online as part of an automatic fault response from Danfoss, we will return to the normal feedback.
            return ElectricalSystemPowerMode::Off;
        }
        else if ( startIsInProgress )
        {
            return ElectricalSystemPowerMode::Off;
        }
        else if ( isEngaging &&
                  !( gensetWarmUpIsInProgress && commandedMode == DanfossECSTypes::SeriesMode::Hybrid ) )
        {
            // Handle engaging states first. If we're engaging Hybrid for a genset warm-up,
            // we don't reflect this in the feedback
            // Additionally, if we're starting, we show Off until the DC-Link is up
            switch ( commandedMode )
            {
            case DanfossECSTypes::SeriesMode::Electric:
                return ElectricalSystemPowerMode::EngagingElectric;
            case DanfossECSTypes::SeriesMode::Hybrid:
            {
                static_assert( AVX3Types::GensetContributionStrategy::Maximum == 1 );
                if ( gensetContribution.IsInRange() )
                {
                    return determineGensetMode( gensetContribution, true );
                }
                // This can happen if we change desired mode in the middle of a transition to Hybrid
                // which clears the GensetContributionStrategy
                // In this case, feedback back EngagingGensetNominal won't be far from the truth
                return ElectricalSystemPowerMode::EngagingGensetNominal;
            }
            case DanfossECSTypes::SeriesMode::DieselElectric:
                return ElectricalSystemPowerMode::EngagingDieselElectric;
            case DanfossECSTypes::SeriesMode::Off:
                return ElectricalSystemPowerMode::EngagingOff;
            case DanfossECSTypes::SeriesMode::ShoreCharging:
                // We treat shore-charging as a sub-mode of Electric.
                // If we were already in Electric, we should just report Electric as it's no change as far as our mode is concerned.
                // If we're engaging shore-charging from any other mode, we report EngagingElectric as once
                // the transition is done we'll report Electric
                if ( modeFeedback == DanfossECSTypes::SeriesMode::Electric )
                {
                    return ElectricalSystemPowerMode::Electric;
                }
                else
                {
                    return ElectricalSystemPowerMode::EngagingElectric;
                }
            // No default case as we want the compiler to warn us if we have an un-handled mode
            }
            // Can only get here if there is an un-handled case in the switch
            _DEBUG_ASSERT_( false );
            return ElectricalSystemPowerMode::Invalid;
        }
        else if ( gensetIsOnline )
        {
            // Genset running.. This could either be Diesel-Electric, Hybrid,
            // genset warm-up, or a fall-back in Electric mode
            switch ( modeFeedback )
            {
            case DanfossECSTypes::SeriesMode::DieselElectric:
                return ElectricalSystemPowerMode::DieselElectric;
            case DanfossECSTypes::SeriesMode::Hybrid:
                if ( gensetWarmUpIsInProgress )
                {
                    return ElectricalSystemPowerMode::Electric;
                }
                else if ( anyStringIsOnline )
                {
                    if ( IsInRange( gensetContribution ) )
                    {
                        return determineGensetMode( gensetContribution, false );
                    }
                    else if ( gensetPowerFeedback < gensetPowerThresholdForFeedback )
                    {
                        // Genset is online but we're not asking for any power, and not generating much
                        // This probably means a Hybrid -> Electric transition failed
                        // Report Electric mode
                        return ElectricalSystemPowerMode::Electric;
                    }
                    else
                    {
                        // Genset is online and generating power even though we're not asking for any
                        // This must be a fall-back, report Genset Max
                        return ElectricalSystemPowerMode::GensetMaximum;

                    }
                }
                else
                {
                    return ElectricalSystemPowerMode::DieselElectric;
                }
            case DanfossECSTypes::SeriesMode::Electric:
            // Danfoss shouldn't be normally be in Shore Charging mode while the genset is running.
            // The only exception is if the genset emergency-started while in Shore Charging mode.
            // If that happens we'll quickly stop charging and return to the user selected mode, but
            // until that has happened we continue to treat it the same as Electric.
            case DanfossECSTypes::SeriesMode::ShoreCharging:
                if ( anyStringIsDischarging )
                {
                    if ( gensetPowerFeedback < gensetPowerThresholdForFeedback )
                    {
                        // Genset is online but we're not asking for any power, and not generating much
                        // Report Electric mode
                        return ElectricalSystemPowerMode::Electric;
                    }
                    else
                    {
                        // Genset is online and generating power even though we're not asking for any
                        // This must be a fall-back, report Genset Max
                        return ElectricalSystemPowerMode::GensetMaximum;
                    }
                }
                // Genset is online and no strings are discharging even though we're in Electric
                // Probably the SOC is too low or there is a battery fault and Danfoss have taken action - report Diesel-Electric
                return ElectricalSystemPowerMode::DieselElectric;
            case DanfossECSTypes::SeriesMode::Off:
                // Genset online and the DC-Link energised but Danfoss report Off.
                // This doesn't make much sense, so report Invalid
                return ElectricalSystemPowerMode::Invalid;
            // No default case as we want the compiler to warn us if we have an un-handled mode
            }
            // Can only get here if there is an un-handled case in the switch
            _DEBUG_ASSERT_( false );
            return ElectricalSystemPowerMode::Invalid;
        }
        else if ( anyStringIsOnline )
        {
            // Genset not running but strings online - must be Electric
            return ElectricalSystemPowerMode::Electric;
        }
        else
        {
            // Nonsense: DC-Link is up but no genset or strings online
            // This can sometimes happen because registers are not all updated at the same time
            return ElectricalSystemPowerMode::Invalid;
        }
    };

    auto powerMode = ElectricalSystemPowerMode::Invalid;

    const auto& danfossModel = DanfossECSModelManager::Instance().SystemModel();
    if ( const SystemControl* psystemControl = danfossModel.SystemControl();
         psystemControl != nullptr )
    {
        const auto& modeCommand = psystemControl->SeriesModeCommand();
        auto modeFeedback = psystemControl->CurrentVesselMode();

        auto gensetPowerFeedback = danfossModel.Genset() != nullptr ? danfossModel.Genset()->PowerFeedback().ValueOr( DanfossECSTypes::Power::Invalid ) :
                                                                      DanfossECSTypes::Power::Invalid;

        if ( !modeCommand.IsDysfunctional() && modeFeedback.HasValue() )
        {
            bool isEngaging = _modeSTM.InModeTransitioning() || _modeSTM.InModeReset();
            bool gensetWarmUpIsInProgress = _output.GensetWarmUpIsActive();

            bool anyStringIsOnline = ( EnergyStorageSystemStatus() == Discrete::On );

            auto hybridOutput = _output.Output();
            auto gensetContribution = hybridOutput.has_value() ? hybridOutput->Strategy() : AVX3Types::GensetContributionStrategy::Error;

            powerMode = findPowerMode( modeCommand.Value( {} ),
                                       modeFeedback.Value(),
                                       gensetContribution,
                                       gensetPowerFeedback,
                                       isEngaging,
                                       _useStartRulesForFeedback,
                                       gensetWarmUpIsInProgress,
                                       DCLinkStatus() == OperationalStatus::Online,
                                       GensetIsOnline(),
                                       anyStringIsOnline,
                                       AnyBatteryStringGroupIsDischarging() );

        }
    }

    return powerMode;
}

Discrete DanfossSeriesElectricalSystemManager::GensetWarmUpStatus() const
{
    // We don't have a way to signal WarmUp not being available except to mark the Status as Not Fitted.
    // We need to check ChargeControllerDirector::PlugIsLocked() too, as the SeriesHybridOutput will check that
    // and would refuse to action a Genset WarmUp, even if we did allow requesting it.
    // Therefore WarmUp is temporarily Not Fitted while a Shore Charging Plug is Locked, even if otherwise fitted.
    if ( !ESIUControlInterfaceParameters::GensetWarmUpIsFitted() ||
         ChargeControllerDirector::PlugIsLocked() )
    {
        return Discrete::NotFitted;
    }
    return _output.GensetWarmUpIsActive() ? Discrete::On : Discrete::Off;
}

void DanfossSeriesElectricalSystemManager::AnyResetRequestHandled()
{
    Trace::WriteLineIf( _Debug, "%s", __FUNCTION__ );
    AllowECSCommanding();
}

bool DanfossSeriesElectricalSystemManager::HandleCommand( const HamJet::Protocols::AVX3Protocol::ElectricalSystemSeriesHybridOutputParameterPairs& fields,
                                                          HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    SystemControl* psystemControl = DanfossECSModelManager::Instance().SystemModel().SystemControl();

    if ( fields.Number() < fields.MaxNumber() )
    {
        // Incomplete command - not all fields specified
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else if ( !MembershipManager::IsStopped() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( psystemControl == nullptr )
    {
        // Can happen if we don't have a valid node record
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorUnknown;
    }
    else if ( !EthernetMuxManager::HasMux() )
    {
        // We depend on the Commander choosing to command the ESIU with the Mux.
        // We can't just choose to ignore the Mux for Commands as the uncommanded Peer with the Mux may
        // still overwrite what we're commanded to do.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
    }
    else
    {
        // Everything is awesome.
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        // We don't check any of the values - just blindly write them!
        psystemControl->SeriesModeCommand().WriteIfNeeded( static_cast<DanfossECSTypes::SeriesMode>( fields.SeriesHybridModeCommand.GetValue() ) );
        psystemControl->GensetPowerLimitForConstantLoadMode().WriteIfNeeded( static_cast<DanfossECSTypes::Power>( fields.GensetPowerReference.GetValue() ) );
        psystemControl->ModeResetCommand().WriteIfNeeded( static_cast<DanfossECSTypes::ModeResetCommand>( fields.ModeResetCommand.GetValue() ) );

        _seriesHybridOutputCommandTimer.Start( _CommandExpiryTime );
    }

    // This is a Command - we ALWAYS send an Ack
    return true;
}

bool DanfossSeriesElectricalSystemManager::IsReadyForShoreCharging() const
{
    // In addition to the Energy Storage System being connected to the DC-Link, Danfoss need to be in Shore Charging mode
    // to disable the Genset and configure their DC-DC Converters to accept shore power.
    // We independently check that the Genset has actually been disabled, but we only check that the Inverters are Offline.
    // The Genset Engine may still be running in cooldown, but this shouldn't be an issue for Shore Charging.
    // "As long as DC distribution voltage is above of generator back-induced voltage x sqrt(2) there will be no current flowing
    // from generator to DC distribution. In engine cooldown the engine is supposed to run idle speed (800rpm, I reckon) which means
    // generator AC voltage of 200V roughly. Need to double check, but JuPa believes transition to Shore Charging to be ok
    // once genset converters are offline regardless of engine status"
    return _modeSTM.CurrentVesselMode().Equals( DanfossECSTypes::SeriesMode::ShoreCharging ) &&
           ( EnergyStorageSystemStatus() == HJTypes::Discrete::On ) &&
           ( GensetInverterStatus() == OperationalStatus::Offline );
}

void DanfossSeriesElectricalSystemManager::HandleGensetWarmUpRequest( const GensetWarmUpRequest& request )
{
    if ( Scope() != request.Scope )
    {
        // Not for us to action
        return;
    }

    _gensetWarmUpRequested = request.WarmUp;
}

void DanfossSeriesElectricalSystemManager::HandleSTMCommandResult( DanfossVesselModeControlSTM::CommandResult result )
{
    // Important: requires the caller to call this function with the correct state of the VesselModeCommand
    const auto commandedMode = _modeSTM.VesselModeCommand();
    if ( result != AVX3::DanfossVesselModeControlSTM::CommandResult::ModeCommandSucceeded &&
         result != AVX3::DanfossVesselModeControlSTM::CommandResult::ResetCommandSucceeded )
    {
        // Route any non-success results here, but be aware that only a selection are actually tracked in this structure.
        _modeControlFaultMap[commandedMode].SetFault( result, true );

        if ( result == DanfossVesselModeControlSTM::CommandResult::ResetCommandFailed ||
             result == DanfossVesselModeControlSTM::CommandResult::ModeCommandFailed )
        {
            // Command failed, store the reason(s) why to raise the relevant Error(s)
            _commandFailedFaults = CheckFullyInMode( commandedMode );
        }
        else if ( result == DanfossVesselModeControlSTM::CommandResult::ResetCommandStarted ||
                  result == DanfossVesselModeControlSTM::CommandResult::ModeCommandStarted )
        {
            // Clear faults every time a new Reset or Mode command begins, in addition to when we achieve Fully In Mode:
            // this means that if we re-try or try something else, we will re-trigger even if it fails for the same reason.
            _modeControlFaultMap = {};
            _commandFailedFaults = {};
        }
        // else: Nothing more to do
    }

    if ( GetStartStopOperationStatus() == StartStopOperationStatus::CommandInProgress )
    {
        if ( const auto operation = CurrentStartStopOperation();
             operation.has_value() )
        {
            // We ignore the actual reported result of the transition here
            // and use the actual DC-Link status
            EndedStartStopCommand( DCLinkHasFollowedUp( operation.value() ) );
        }
        else
        {
            // Should never happen
            _DEBUG_ASSERT_( false );
            return;
        }
    }
}

void DanfossSeriesElectricalSystemManager::AllowECSCommanding()
{
    // We don't allow commanding if we've lost comms to the ECS, or we're still waiting for feedback to synchronise.
    if ( !_modeSTM.InNotFullyFunctional() )
    {
        // If the timeout is OOR, we ALWAYS allow commanding
        if ( IsInRange( ESIUControlInterfaceParameters::ElectricalSystemModeCommandAllowedTimeout() ) )
        {
            auto timeoutMs = Convert::ToInteger<uint32_t>( ESIUControlInterfaceParameters::ElectricalSystemModeCommandAllowedTimeout(), 1'000 );
            _ecsCommandingAllowedTimer.Start( timeoutMs );
            Trace::WriteLineIf( _Debug, "%s: Allowing commanding for %u ms", __FUNCTION__, timeoutMs );
        }
        else
        {
            Trace::WriteLineIf( _Debug, "%s: Commanding is ALWAYS allowed", __FUNCTION__ );
        }
    }
}

bool DanfossSeriesElectricalSystemManager::ECSCommandingIsAllowed() const
{
    return !IsInRange( ESIUControlInterfaceParameters::ElectricalSystemModeCommandAllowedTimeout() ) ||
           _ecsCommandingAllowedTimer.IsActive();
}

OperationalStatus DanfossSeriesElectricalSystemManager::InstantaneousDCLinkStatus() const
{
    // Due to hysteresis and a slow Voltage discharge rate,
    // the DC-Link Status takes longer to go to Off than we will be able to wait.
    // Instead, consider the producers directly.
    const auto ess = EnergyStorageSystemStatus();
    // We only look at the inverters: It doesn't matter here if the Engine is running or not.
    const auto genset = GensetInverterStatus();

    if ( ( ess == Discrete::NotFitted ) &&
         ( genset == OperationalStatus::NotFitted ) )
    {
        _DEBUG_ASSERT_( false );
        return OperationalStatus::NotFitted;
    }

    if ( ( ess == Discrete::Error ) &&
         ( genset == OperationalStatus::Invalid ) )
    {
        return OperationalStatus::Invalid;
    }

    // If the ESS is Off, it's all up to the Genset.
    // PENDING: Consider ESS Pending Online and Pending Offline states.
    return ( ess == Discrete::On ) ? OperationalStatus::Online : genset;
}

bool DanfossSeriesElectricalSystemManager::BatteryStringNotificationStateIs( const BatteryStringCycler& cycler, BatteryStringNotificationState state ) const
{
    uint32_t stringIndex = Convert::ToInteger<uint32_t>( cycler.String() );
    if ( const auto* pstringMonitor = _batteryStringMonitors.ItemIfExists( stringIndex );
         pstringMonitor != nullptr )
    {
        return pstringMonitor->State() == state;
    }
    return false;
}

bool DanfossSeriesElectricalSystemManager::CommandToModeNotAccepted( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const
{
    return _modeControlFaultMap[mode].ModeCommandNotAccepted;
}

bool DanfossSeriesElectricalSystemManager::CommandToModeTimedOut( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const
{
    return _modeControlFaultMap[mode].ModeCommandTimedOut;
}


bool DanfossSeriesElectricalSystemManager::ResetToModeNotAccepted( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const
{
    return _modeControlFaultMap[mode].ResetCommandNotAccepted;
}

bool DanfossSeriesElectricalSystemManager::ResetToModeTimedOut( HamJet::Types::DanfossECSTypes::SeriesMode mode ) const
{
    return _modeControlFaultMap[mode].ResetCommandTimedOut;
}

bool DanfossSeriesElectricalSystemManager::ChangedToModeUnexpectedly( HamJet::Types::DanfossECSTypes::SeriesMode mode) const
{
    return _modeControlFaultMap[mode].ModeChangedUnexpectedly;
}

bool DanfossSeriesElectricalSystemManager::DCLinkFailedToGoOffline() const
{
    return _commandFailedFaults.Contains( NotFullyInModeFlagID::DCLinkNotOffline );
}

bool DanfossSeriesElectricalSystemManager::EnergyStorageSystemFailedToConnect() const
{
    return _commandFailedFaults.Contains( NotFullyInModeFlagID::NoBatteryStringGroupConnected );
}

bool DanfossSeriesElectricalSystemManager::EnergyStorageSystemFailedToFullyConnect() const
{
    return _commandFailedFaults.Contains( NotFullyInModeFlagID::FaultFreeBatteryStringNotConnected );
}

bool DanfossSeriesElectricalSystemManager::GeneratorFailedToStart() const
{
    return _commandFailedFaults.Contains( NotFullyInModeFlagID::GensetNotRunning );
}

bool DanfossSeriesElectricalSystemManager::GeneratorStartedUnexpectedly() const
{
    return _gensetMonitor.State() == GensetMonitorState::GensetOnlineUnexpectedly;
}

bool DanfossSeriesElectricalSystemManager::GeneratorStoppedUnexpectedly() const
{
    return _gensetMonitor.State() == GensetMonitorState::GensetOfflineUnexpectedly;
}

bool DanfossSeriesElectricalSystemManager::GeneratorStartedDueToBatteryFault() const
{
    return _gensetMonitor.State() == GensetMonitorState::GensetOnlineDueToBatteryFault;
}

bool DanfossSeriesElectricalSystemManager::BatteryStringIsDeadFlatAndGeneratorStarted( const BatteryStringCycler& cycler ) const
{
    return BatteryStringNotificationStateIs( cycler, BatteryStringNotificationState::DeadFlatAndGensetStarted );
}

bool DanfossSeriesElectricalSystemManager::BatteryStringIsDeadFlatAndGeneratorAlreadyRunningOrFailedToStart( const BatteryStringCycler& cycler ) const
{
    return BatteryStringNotificationStateIs( cycler, BatteryStringNotificationState::DeadFlatAndGensetAlreadyRunningOrFailedToStart );
}

bool DanfossSeriesElectricalSystemManager::BatteryStringIsFlat( const BatteryStringCycler& cycler ) const
{
    return BatteryStringNotificationStateIs( cycler, BatteryStringNotificationState::Flat );
}

void DanfossSeriesElectricalSystemManager::GensetMonitor::Update( bool engineIsOnline,
                                                                  bool hasReasonToBeOnline,
                                                                  bool hasReasonToBeOffline,
                                                                  bool inElectric,
                                                                  bool batteryIsDeadFlat,
                                                                  bool batteryFaultFlag )
{
    const bool onlineChanged = ( engineIsOnline != _wasOnline ) ||
                               ( _state == GensetMonitorState::Unknown );
    _wasOnline = engineIsOnline;

    auto gensetOnlineDueToLowSOCBatteryFault = [&]( void )
                                                {
                                                    _gensetLowSOCStartTimer.Stop();
                                                    if ( inElectric && batteryFaultFlag )
                                                    {
                                                        _state = GensetMonitorState::GensetOnlineDueToBatteryFault;
                                                        _gensetMonitorTimer.Stop();
                                                        return true;
                                                    }
                                                    if ( inElectric && batteryIsDeadFlat )
                                                    {
                                                        _state = GensetMonitorState::GensetOnlineDueToLowSOC;
                                                        _gensetMonitorTimer.Stop();
                                                        return true;
                                                    }
                                                    return false;
                                                };
    if ( onlineChanged )
    {
        if ( engineIsOnline )
        {
            // offline/Unknown -> online
            if ( gensetOnlineDueToLowSOCBatteryFault() )
            {
            }
            else if ( hasReasonToBeOnline )
            {
                _state = GensetMonitorState::GensetOnline;
                _gensetMonitorTimer.Stop();
            }
            else
            {
                _state = GensetMonitorState::GensetOnlinePendingReason;
                _gensetMonitorTimer.Start( _GensetMonitorTimeout );
            }
        }
        else
        {
            // online/Unknown -> offline
            if ( hasReasonToBeOffline )
            {
                _state = GensetMonitorState::GensetOffline;
                _gensetMonitorTimer.Stop();
            }
            else
            {
                _state = GensetMonitorState::GensetOfflinePendingReason;
                _gensetMonitorTimer.Start( _GensetMonitorTimeout );
            }
        }
    }
    else
    {
        switch ( _state )
        {
            case GensetMonitorState::GensetOnlinePendingReason:
                if ( hasReasonToBeOnline ||
                     _gensetMonitorTimer.IsExpired() )
                {
                    if ( !gensetOnlineDueToLowSOCBatteryFault() )
                    {
                        _gensetMonitorTimer.Stop();
                        _state = ( hasReasonToBeOnline ) ?
                                 GensetMonitorState::GensetOnline :
                                 GensetMonitorState::GensetOnlineUnexpectedly;
                    }
                }
                // else: Keep waiting for a reason
                break;
            case GensetMonitorState::GensetOfflinePendingReason:
                if ( hasReasonToBeOffline )
                {
                    _state = GensetMonitorState::GensetOffline;
                    _gensetMonitorTimer.Stop();
                }
                else if ( _gensetMonitorTimer.IsExpired() )
                {
                    _state = GensetMonitorState::GensetOfflineUnexpectedly;
                    _gensetMonitorTimer.Stop();
                }
                // else: Keep waiting for a reason
                break;
            case GensetMonitorState::GensetOnline:
            case GensetMonitorState::GensetOffline:
                // If we lose the reason to stay Offline/Online and Genset failed to Stop/Start.
                // We dont need to detect "Failed to Stop" / "Failed to Start"
                break;
            case GensetMonitorState::GensetOnlineDueToLowSOC:
            case GensetMonitorState::GensetOnlineDueToBatteryFault:
                // Hold this state while in Electric
                if ( inElectric && engineIsOnline )
                {
                    _gensetMonitorTimer.Stop();
                }
                else if ( !inElectric )
                {
                    if ( !_gensetMonitorTimer.IsActive() )
                    {
                        _state = GensetMonitorState::GensetOnlinePendingReason;
                        _gensetMonitorTimer.Start( _GensetMonitorTimeout );
                    }
                }
                else
                {
                    // No Change
                }
                break;
            case GensetMonitorState::GensetOfflineUnexpectedly:
                if ( hasReasonToBeOffline )
                {
                    _state = GensetMonitorState::GensetOffline;
                }
                break;
            case GensetMonitorState::GensetOnlineUnexpectedly:
                if ( hasReasonToBeOnline )
                {
                    _state = GensetMonitorState::GensetOnline;
                }
                break;
            case GensetMonitorState::WaitingForGensetStartDueToLowSOC:
                if ( !inElectric )
                {
                    // No longer in electric. We know the genset isn't running
                    // otherwise we'd have advanced to GensetOnlineDueToLowSOC
                    if ( hasReasonToBeOffline )
                    {
                        _state = GensetMonitorState::GensetOffline;
                        _gensetMonitorTimer.Stop();
                    }
                    else if ( _gensetMonitorTimer.IsExpired() )
                    {
                        _state = GensetMonitorState::GensetOfflinePendingReason;
                        _gensetMonitorTimer.Start( _GensetMonitorTimeout );
                    }
                }
                else if ( _gensetLowSOCStartTimer.IsExpired() )
                {
                    // Genset did not start in time
                    // We could trigger a "Failed to Start Genset" fault here, but currently that is covered
                    // by other alarms
                    _state = GensetMonitorState::GensetOffline;
                    _gensetLowSOCStartTimer.Stop();
                }
                else
                {
                    // No Change
                }
                break;
            default:
                break;
        }
    }
    if ( batteryIsDeadFlat && !_wasLowSOC && inElectric && !engineIsOnline )
    {
        // Just went low SOC while Genset is Off in Electric mode
        // Wait to see the Genset start
        _state = GensetMonitorState::WaitingForGensetStartDueToLowSOC;
        _gensetLowSOCStartTimer.Start( _GensetStartTimeout );
    }
    //Trace::WriteLine( "GensetMonitor state %u", _state );
    _wasLowSOC = batteryIsDeadFlat;
}

void DanfossSeriesElectricalSystemManager::BatteryStringMonitor::Update( GensetMonitorState gensetState )
{
    if ( IsDeadFlat() )
    {
        if ( _state != BatteryStringNotificationState::DeadFlatAndGensetStarted &&
             _state != BatteryStringNotificationState::DeadFlatAndGensetAlreadyRunningOrFailedToStart )
        {
            if ( gensetState == GensetMonitorState::WaitingForGensetStartDueToLowSOC )
            {
                // Don't update anything until we're out of this state
            }
            else if ( gensetState == GensetMonitorState::GensetOnlineDueToLowSOC )
            {
                // Genset started due to low SOC, advance the state
                _state = BatteryStringNotificationState::DeadFlatAndGensetStarted;
            }
            else
            {
                _state = BatteryStringNotificationState::DeadFlatAndGensetAlreadyRunningOrFailedToStart;
            }
        }
        // else just stay latched in the Dead Flat state that we originally entered
    }
    else if ( EnergyStorageSystemDirector::BatteryStringIsFlat( _stringIndex ) )
    {
        if ( _state == BatteryStringNotificationState::Ok )
        {
            // Just went Flat, advance the state
            _state = BatteryStringNotificationState::Flat;
        }
        // Otherwise already Flat, or we've latched one of the Dead Flat states
    }
    else
    {
        // Everything is awesome, was can clear any latched state now
        _state = BatteryStringNotificationState::Ok;
    }
}

bool DanfossSeriesElectricalSystemManager::BatteryStringMonitor::IsDeadFlat() const
{
    if ( EnergyStorageSystemDirector::BatteryStringIsDeadFlat( _stringIndex ) )
    {
        // Easy case - the ESS is telling us that this battery string is dead flat.
        return true;
    }
    else
    {
        // The ESS is not telling us that this battery string is dead flat, however
        // if Danfoss report SOClowlow for this string group, we need to check that we're detecting
        // BatteryStringIsDeadFlat for at least one of the strings in the group,
        // otherwise we need to report the error for all strings in the group -to avoid the situation where
        // a mismatch in SOC configuration between Danfoss and us causes no alarm to appear.
        const auto* pbatteryStringGroup = DanfossECSModelManager::Instance().SystemModel().FindBatteryStringGroup( _stringGroupIndex );
        if ( ( pbatteryStringGroup != nullptr ) &&
             ( pbatteryStringGroup->V2Warnings().Contains( DanfossECSTypes::BatteryStringGroupWarningFlagID::SOCLowLow )  ) &&
             !EnergyStorageSystemDirector::AnyBatteryStringInGroupIsDeadFlat( _stringGroupIndex ) )
        {
            // String group reports SOClowlow, but we don't think any of the strings in the group are dead flat
            // - just report the condition as true for all strings in the group
            return true;
        }
    }
    return false;
}
