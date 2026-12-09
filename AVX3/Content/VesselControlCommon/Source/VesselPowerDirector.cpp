/// The Vessel Power Director is the static owner of a Vessel Power Manager implementation, based on the Vessel Propulsion Type.
/// Is also responsible for aggregating status information from the vessel's
/// Energy Storage System(s) and broadcasting it for the rest of the Remote System to consume.
///

#include "VesselPowerDirector.h"
#include "SystemModelManager.h"
#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "RateLimitedSender.h"
#include "VesselControlParameters.h"
#include "Transfer.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "SystemModelBase/SourceHelpers.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "Synchronisation.h"

using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Math;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;

namespace
{
    using EnergyStorageSystemMapItem = Pair<const HJTypes::ElectricalSystemScope, const EnergyStorageSystem*>;
    const auto& DischargePowerSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->DischargePower(); }
    const auto& StateOfChargeSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->StateOfCharge(); }
    const auto& BatteryStatusSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->BatteryStatus(); }
    const auto& ChargeLevelSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->ChargeLevel(); }
    const auto& TimeRemainingAtCurrentDischargePowerSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->TimeRemainingAtCurrentDischargePower(); }
    const auto& TimeToFullChargeSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->TimeToFullCharge(); }
    const auto& EnergyStorageSystemHasFaultSource( const EnergyStorageSystemMapItem& item ) { return item.Item2->HasFault(); }
}

void VesselPowerDirector::HandleNewParametersLoaded()
{
    const auto propulsionType = DEPRECATEDVesselControlParameters::PropulsionType();
    switch ( propulsionType )
    {
        case VesselPropulsionType::InternalCombustion:
            _powerManager.Emplace<NonHybridVesselPowerManager>( AVX3Types::VesselPowerMode::Diesel );
            break;
        case VesselPropulsionType::ParallelHybrid:
        case VesselPropulsionType::ExternalHybrid:
            _powerManager.Make<ParallelHybridVesselPowerManager>();
            break;
        case VesselPropulsionType::Electric:
            _powerManager.Emplace<NonHybridVesselPowerManager>( AVX3Types::VesselPowerMode::Electric );
            break;
        case VesselPropulsionType::SeriesHybrid:
            _powerManager.Make<SeriesHybridVesselPowerManager>();
            break;
        default:
            _powerManager.Destroy();
            break;
    }
}

bool VesselPowerDirector::IsSynchronised()
{
    bool isSynchronised = true;
    if ( SystemModelManager::Exists() )
    {
        SystemModelManager* pmodelManager = SystemModelManager::GetInstance();
        RemoteController* ppeer = pmodelManager->PeerRemoteController();
        if ( ( ppeer != nullptr ) &&
             ( ppeer->RemoteDemandController() != nullptr ) )
        {
            // Vessel Power Mode
            // Compare peer with the equivalent class local.
            // See http://hamctl-reviewboard.hamjet.local/reviews/r/4168 or http://hamctl/trac/ticket/7635 for more details.
            isSynchronised &= Synchronisation::ValueIsAligned( VesselPowerDirector::PowerMode(),
                                                               ppeer->VesselPowerMode().Latched() );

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

void AVX3::VesselPowerDirector::HandleHybridConsoleInputUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags )
{
    HandleHybridInputUpdated( operatorHMI, eventFlags, true );
}

void AVX3::VesselPowerDirector::HandleHybridInputUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags )
{
    HandleHybridInputUpdated( operatorHMI, eventFlags, false );
}

void VesselPowerDirector::HandleHybridInputUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags, bool isConsoleInput )
{
    // Always handle expiries, no matter what the Operating Condition
    // Updates will only come to us if we're Operational (see RemoteSourceManager::HandleRemoteButtonInputMessage())
    if ( !_powerManager.Exists() )
    {
        return;
    }

    RemoteControlSet* pinControlSet = Transfer::ControlSetInControl();

    auto inputSource = VesselPowerManager::InputSource::Invalid;

    if ( ( pinControlSet != nullptr ) && ( operatorHMI.ParentOperatingPosition() != nullptr ) &&
         ( operatorHMI.ParentOperatingPosition() == pinControlSet->ParentOperatingPosition() ) )
    {
        inputSource = isConsoleInput ? VesselPowerManager::InputSource::OperatorPositionConsole :
                                       VesselPowerManager::InputSource::OperatorPositionDisplay;
    }
    else if ( ( pinControlSet != nullptr ) && ( operatorHMI.ParentControlStation() != nullptr ) &&
              ( operatorHMI.ParentOperatingPosition() == nullptr ) &&
              ( operatorHMI.ParentControlStation() == pinControlSet->ParentOperatingPosition()->ParentControlStation() ) )
    {
        // Input from an OperatorHMI associated with the same Control Station as the in-control Control set
        // We've determined that this is an OperatorHMI by virtue of it having no parent Operating Position
        inputSource = VesselPowerManager::InputSource::Associated;
    }
    else
    {
        // Not from something in-control
    }

    if ( inputSource != VesselPowerManager::InputSource::Invalid )
    {
        _powerManager.Get().HandleButtonInputs( operatorHMI, inputSource );
    }
}

void VesselPowerDirector::HandleVesselPowerModeUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags )
{
    // Only interested in Updates (ignore Expiries)
    if ( !eventFlags.LatchedSourceUpdated )
    {
        return;
    }

    if ( !_powerManager.Exists() )
    {
        return;
    }

    if ( ( LeadershipManager::State() == AVX3Types::LeadershipState::Standby ) &&
         ( remoteController.BoundUnit() == SystemModelManager::Instance().PeerRemoteController()->BoundUnit() ) )
    {
        _powerManager.Get().SynchroniseToPeer( remoteController );
    }
}

void VesselPowerDirector::Tick()
{
    if ( ElectricalSystemLookup::EnergyStorageSystemIsFitted() )
    {
        UpdateAndSendAggregateESSStatus();
    }

    if ( _powerManager.Exists() )
    {
        _powerManager.Get().Tick();
    }
}

void VesselPowerDirector::UpdateAndSendAggregateESSStatus()
{
    // Determine Vessel-wide Energy Storage System Status based on the status of all
    // Energy Storage Systems on the vessel. Where there is more than one Energy Storage System Model Item
    // for the same Scope, this represents multiple-redundant Sources of the same information, *not* multiple
    // different Energy Storage Systems. In the outer loop we collate (via sum, minimum, or union) the values
    // for each Scope into a vessel-wide aggregate. In the inner loops we fuse (via FirstFunctionalValue, Any, or BitwiseUnion)
    // the data from multiple Sources for the same Scope.

    // We republish this using the same EnergyStorageSystemStatus message. In the future we may
    // want to use a different message type if we need to add additional information
    // (e.g. shore charging thrust limit active), but for now it's exactly what we need.

    AVX3Protocol::EnergyStorageSystemStatus vesselESSStatus{
        PercentageShorter::Error, PowerUltraHighBipolar::Error,
        ElectricalSystemScope::Vessel, EnergyStorageSystemStatus::Unknown,
        TimeIntervalSuperHighShortish::OutOfRangeHigh,
        TimeIntervalSuperHighShortisher::OutOfRangeHigh,
        BatteryChargeLevel::Unknown,
        false
    };
    bool anyESSShoreCharging = false;
    bool anyESSStatusUnknown = false;
    bool anyESSConnected = false;
    for ( auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        const auto energyStorageSystems = ElectricalSystemLookup::EnergyStorageSystems( scope );
        if ( !energyStorageSystems.IsEmpty() )
        {
            // Sum the powers
            const auto dischargePower = FirstFunctionalValue<PowerUltraHighBipolar>( energyStorageSystems, DischargePowerSource, PowerUltraHighBipolar::Error );
            if ( IsInRange( dischargePower ) )
            {
                if ( IsInRange( vesselESSStatus.DischargePower ) )
                {
                    vesselESSStatus.DischargePower = AddWithClamp( vesselESSStatus.DischargePower, dischargePower );
                }
                else
                {
                    vesselESSStatus.DischargePower = dischargePower;
                }
            }

            // Take the lowest SOC - if at least one is in-range
            const auto stateOfCharge = FirstFunctionalValue<PercentageShorter>( energyStorageSystems, StateOfChargeSource, PercentageShorter::Error );
            if ( IsInRange( stateOfCharge ) )
            {
                if ( IsInRange( vesselESSStatus.StateOfCharge ) )
                {
                    vesselESSStatus.StateOfCharge = Min( vesselESSStatus.StateOfCharge, stateOfCharge );
                }
                else
                {
                    vesselESSStatus.StateOfCharge = stateOfCharge;
                }
            }

            const auto batteryStatus = FirstFunctionalValue( energyStorageSystems, BatteryStatusSource, EnergyStorageSystemStatus::Unknown );
            if ( AnyValueEquals( energyStorageSystems, BatteryStatusSource, EnergyStorageSystemStatus::ShoreCharging ) )
            {
                anyESSShoreCharging = true;
                anyESSConnected = true;
            }
            if ( AnyValueEquals( energyStorageSystems, BatteryStatusSource, EnergyStorageSystemStatus::Discharging ) ||
                 AnyValueEquals( energyStorageSystems, BatteryStatusSource, EnergyStorageSystemStatus::VesselCharging ) )
            {
                anyESSConnected = true;
            }
            // Note that calling AnyValueEquals( energyStorageSystems, BatteryStatusSource, EnergyStorageSystemStatus::Unknown )
            // will *always* return false, because Unknown is not a valid value, so Source::Equals( Unknown ) will return false
            if ( AnySourceDysfunctional( energyStorageSystems, BatteryStatusSource ) ||
                 AnyValueEquals( energyStorageSystems, BatteryStatusSource, EnergyStorageSystemStatus::NotFitted ) )
            {
                anyESSStatusUnknown = true;
            }

            // Take the Minimum, InRange, Time Remaining of any Scope.
            // This means that the aggregated countdown is not until there is no available discharge power left,
            // but rather until the current discharge power can no longer be maintained, due to depletion of the ESS with
            // the lowest remaining SOC.
            // At the point where that ESS is disconnected or starts charging, due to low SOC, the time remaining will
            // increase due to the lower total discharge power, and/or the removal of that ESS from this calculation.
            // To achieve this, an ESS Interface must report an OOR value for an ESS that is not currently discharging power.
            {
                const auto timeRemaining = FirstFunctionalValue<TimeIntervalSuperHighShortish>( energyStorageSystems,
                                                                                                TimeRemainingAtCurrentDischargePowerSource,
                                                                                                TimeIntervalSuperHighShortish::Error );
                if ( IsInRange( timeRemaining ) )
                {
                    if ( IsInRange( vesselESSStatus.TimeRemainingAtCurrentDischargePower ) )
                    {
                        vesselESSStatus.TimeRemainingAtCurrentDischargePower = Min( vesselESSStatus.TimeRemainingAtCurrentDischargePower,
                                                                                    timeRemaining );
                    }
                    else
                    {
                        vesselESSStatus.TimeRemainingAtCurrentDischargePower = timeRemaining;
                    }
                }
                // else: ignore

            }

            // Take the Maximum, InRange, Time To Full Charge of any Scope.
            // This means that the aggregated countdown is until all batteries are fully charged.
            // To achieve this, an ESS Interface must report an OOR value for an ESS that is not currently charging
            {
                const auto timeToFull = FirstFunctionalValue<TimeIntervalSuperHighShortisher>( energyStorageSystems,
                                                                                               TimeToFullChargeSource,
                                                                                               TimeIntervalSuperHighShortisher::Error );
                if ( IsInRange( timeToFull ) )
                {
                    if ( IsInRange( vesselESSStatus.TimeToFullCharge ) )
                    {
                        vesselESSStatus.TimeToFullCharge = Max( vesselESSStatus.TimeToFullCharge, timeToFull );
                    }
                    else
                    {
                        vesselESSStatus.TimeToFullCharge = timeToFull;
                    }
                }
                // else: ignore

            }

            {
                // Again, we take the lowest ChargeLevel to report as the vessel's overall level.
                const auto chargeLevel = FirstFunctionalValue<BatteryChargeLevel>( energyStorageSystems, ChargeLevelSource, BatteryChargeLevel::Unknown );
                if ( IsInRange( chargeLevel ) )
                {
                    // The maximum enum value corresponds to the the minimum charge level.
                    vesselESSStatus.ChargeLevel = IsInRange( vesselESSStatus.ChargeLevel ) ?
                        Max( vesselESSStatus.ChargeLevel, chargeLevel ) :
                        chargeLevel;

                    _chargeLevel = vesselESSStatus.ChargeLevel;
                }
            }

            if ( AnyValueEquals( energyStorageSystems, EnergyStorageSystemHasFaultSource, true ) )
            {
                vesselESSStatus.HasFault = true;
            }
        }
        else
        {
            anyESSStatusUnknown = true;
        }
    }

    // Aggregate the statuses as follows:
    //   * If any battery is connected, and the total discharge power is negative, report ShoreCharging (if any ESS is shore charging) or VesselCharging
    //   * If any battery is connected the discharge power is positive or zero is, report Discharging
    //   * Report Disconnected if we're sure all the batteries are disconnected
    //   * Otherwise report Unknown
    if ( anyESSConnected )
     {
        if ( IsInRange( vesselESSStatus.DischargePower ) && ( vesselESSStatus.DischargePower < Zero<PowerUltraHighBipolar> ) )
        {
            vesselESSStatus.Status = ( anyESSShoreCharging ) ? EnergyStorageSystemStatus::ShoreCharging : EnergyStorageSystemStatus::VesselCharging;
        }
        else
        {
            vesselESSStatus.Status = EnergyStorageSystemStatus::Discharging;
        }
    }
    else if ( anyESSStatusUnknown )
    {
        vesselESSStatus.Status = EnergyStorageSystemStatus::Unknown;
    }
    else
    {
        // Only report Disconnected if we _know_ all the batteries are Disconnected - otherwise Unknown
        vesselESSStatus.Status = EnergyStorageSystemStatus::Disconnected;
    }

    if ( _powerManager.Exists() )
    {
        _powerManager.Get().UpdateESS( vesselESSStatus.Status, vesselESSStatus.ChargeLevel );
    }

    if ( OperatingConditionManager::IsOperational() &&
         LeadershipManager::IsLeading( HamJet::Types::AVX3Types::Group::Vessel ) )
    {
        {
            static RateLimitedSender sender;
            static ChangeDetector<AVX3Protocol::EnergyStorageSystemStatus> detector;
            bool changed = false;
            detector.DetectChange( changed, vesselESSStatus );
            sender.Send( &vesselESSStatus, changed );
        }
    }
}
