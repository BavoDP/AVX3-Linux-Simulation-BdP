#include "RemoteElectricalSystemController.h"

#include "OperatingConditionManager.h"
#include "LeadershipManager.h"
#include "Utilities.h"
#include "Transfer.h"
#include "VesselControlParameters.h"
#include "VesselPowerDirector.h"
#include "NotificationDatabase.h"
#include "Generated/ElectricalSystemNotificationDatabase.h"

#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HJTypes/Convert.h"
#include "SystemModelBase/SourceHelpers.h"
#include "RateLimitedSender.h"
#include "SystemModelManager.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HJDataUtilities/BaseTypes.h"
#include "HamRTime/Math/Arithmetic.h"

using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::RTE;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;
using HamJet::Data::Utilities::IndexInArray;

namespace
{
    using ElectricalSystemMapItem = ElectricalSystemLookup::ElectricalSystemMap::value_type;
    const auto& InletStatusFlagsSource( const ElectricalSystemMapItem& item ) { return item.Item2->ShoreChargingInletStatusFlags(); }
    const auto& ShoreChargingChargePowerSource( const ElectricalSystemMapItem& item ) { return item.Item2->ShoreChargingChargePower(); }
    const auto& DCLinkStatusSource( const ElectricalSystemMapItem& item ) { return item.Item2->DCLinkStatus(); }
    const auto& GensetAvailabilitySource( const ElectricalSystemMapItem& item ) { return item.Item2->GensetAvailability(); }
    const auto& SwitchboardAvailabilitySource( const ElectricalSystemMapItem& item ) { return item.Item2->SwitchboardAvailability(); }
    const auto& GensetWarmUpStatusSource( const ElectricalSystemMapItem& item ) { return item.Item2->GensetWarmUpStatus(); }
    const auto& ShoreChargingStateSource( const ElectricalSystemMapItem& item ) { return item.Item2->ShoreChargingState(); }
    const auto& PowerModeSource( const ElectricalSystemMapItem& item ) { return item.Item2->PowerMode(); }

    using AVX3Types::ElectricalSystemStartStopStatus;

    bool ElectricalSystemStopIsInProgress( const ElectricalSystemMapItem& item )
    {
        const auto& status = item.Item2->StartStopStatus();
        return status.Equals( ElectricalSystemStartStopStatus::StopInProgress );
    }

    bool ElectricalSystemSwitchboardStartIsInProgress( const ElectricalSystemMapItem& item )
    {
        const auto& status = item.Item2->StartStopStatus();
        return status.Equals( ElectricalSystemStartStopStatus::SwitchboardStartInitiated ) ||
            status.Equals( ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline ) ||
            status.Equals( ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting ) ||
            status.Equals( ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline );
    }

    bool ElectricalSystemGensetStartIsInProgress( const ElectricalSystemMapItem& item )
    {
        const auto& status = item.Item2->StartStopStatus();
        return status.Equals( ElectricalSystemStartStopStatus::GensetStartInitiated ) ||
            status.Equals( ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp ) ||
            status.Equals( ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad ) ||
            status.Equals( ElectricalSystemStartStopStatus::GensetStartGensetOnline ) ||
            status.Equals( ElectricalSystemStartStopStatus::GensetStartHotelStarting ) ||
            status.Equals( ElectricalSystemStartStopStatus::GensetStartHotelOnline );
    }

    bool ShoreChargingPlugIsConnected( ElectricalSystemScope scope )
    {
        // Check the electrical systems matching the given scope:
        const auto electricalSystems = ElectricalSystemLookup::ElectricalSystems( scope );
        return std::any_of( electricalSystems.begin(), electricalSystems.end(),
                            []( const ElectricalSystemMapItem& item )
                            {
                                RemoteElectricalSystemController::InletStatusFlags statusFlags{ InletStatusFlagsSource( item ).Value( {} ) };
                                return statusFlags.Contains( ShoreChargingInletStatusFlagID::PlugConnected );
                            } );
    }

    bool PropulsionLineIsInDriveOrBackflush( const ConstVectorIterator<PropulsionLine>& iterator )
    {
        const auto& shaftEngagement = iterator.Item().ControlShaftEngagementFeedback();
        return ( shaftEngagement.Equals( GearboxState::Drive ) ||
                 shaftEngagement.Equals( GearboxState::Backflush ) );
    }

    bool StopIsAllowed( ElectricalSystemScope scope )
    {
        // This interlock is per Scope because we have individual control over each System, even though most of the time
        // we expect the user will use the simplified Vessel-wide controls.

        // #1: We cannot Stop an Electrical System while any Shore Charging plugs are connected to that system.
        // #2: We cannot Stop an Electrical System while any Propulsion-Line supplied by that system is in Drive or Backflush.
        // PENDING: For Parallel Hybrid, we may wish to relax #2 to allow Stopping the Electrical System if all Propulsion-Lines are in Diesel.
        const auto scopes = ElectricalSystemLookup::ElectricalSystemScopes();
        const auto& propulsionLines = SystemModelManager::Instance().SystemModel().PropulsionLines();

        return ( !ShoreChargingPlugIsConnected( scope ) &&
                 std::none_of( propulsionLines.begin(), propulsionLines.end(),
                               [scope]( const ConstVectorIterator<PropulsionLine>& iterator )
                               {
                                   const auto propulsionLineScope = ElectricalSystemLookup::ElectricalSystemScopeFor( iterator.Item().BoundLocation() );
                                   return ( ( propulsionLineScope == scope ) &&
                                            PropulsionLineIsInDriveOrBackflush( iterator ) );
                               } ) );
    }

    bool GensetWarmUpIsAllowed( bool inDieselElectric )
    {
        // If our Vessel Genset Contribution Demand is InRange (we are in a mode where the Genset
        // may be used normally), we assume that Genset Warm-Up is not required and therefore not allowed.
        // We also don't allow it if the system is in Diesel-Electric mode - this mode is set whenever the
        // Genset is running (above a threshold) but the commanded power mode does not require the Genset to be running.
        // This is usually a fault response, either triggered by AVX at the ESIU level, or the ECS.
        return !IsInRange( VesselPowerDirector::GensetContributionDemand() ) && !inDieselElectric;
    }

    // Must be kept aligned with the implementation in the EHDU (currently, Vessel.cs)
    constexpr ShoreChargingChargeState ChargeStatePriority[]
    {
        ShoreChargingChargeState::ChargingFault,
        ShoreChargingChargeState::LockedAndCharging,
        ShoreChargingChargeState::LockedAndStartCharging,
        ShoreChargingChargeState::ConnectedWithPermissionToCharge,
        ShoreChargingChargeState::LockedAndStopCharging,
        ShoreChargingChargeState::LockedAndChargingComplete,
        ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge,
        ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped,
        ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete,
        ShoreChargingChargeState::SignalToConnectPlug,
        ShoreChargingChargeState::IdlePreCharge,
        ShoreChargingChargeState::IdlePostCharge,
        ShoreChargingChargeState::NotFitted,
        ShoreChargingChargeState::Error,
    };
}

using HamJet::Protocols::AVX3Protocol::RemoteElectricalSystemDemand;
using HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation;
using HamJet::Protocols::AVX3Protocol::ElectricalSystemStatus;
using HamJet::Types::AVX3Types::GensetContributionStrategy;

BurstOnChangeSender RemoteElectricalSystemController::_demandSender{ _BurstSendRate, _NormalSendRate, _OnChangeSends };

BurstEventSender<ElectricalSystemOperation> RemoteElectricalSystemController::_operationSender{
    {}, _BurstSendRate, _NormalSendRate, _OnChangeSends };
ElectricalSystemOperationControllerMap RemoteElectricalSystemController::_operationControllers;

bool RemoteElectricalSystemController::StopIsInProgress()
{
    return std::any_of( _operationControllers.begin(), _operationControllers.end(),
                        []( const auto& pair ) { return pair.Item2.StopIsInProgress(); } );
}

void RemoteElectricalSystemController::HandleSystemModelUpdated()
{
    static_assert( ElectricalSystemLookup::MaximumElectricalSystemCount == MaximumElectricalSystemCount );
    // Pre-populate the per-Scope Map:
    _operationControllers.Clear();
    for ( const auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        // Guaranteed to succeed by static assert above
        (void)_operationControllers.Insert( { scope, {} } );
    }
}

void RemoteElectricalSystemController::Tick()
{
    if ( !Utilities::ElectricalSystemControlIsFitted( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        // Ensure we don't send Electrical System Operations on vessels with no Electrical System Control.
        return;
    }

    UpdateElectricalSystemOperationControllers();
    SendDemand();
    UpdateAndSendAggregatedElectricalSystemStatus();
    // We want the Reset and Start/Stop functionality to still work when Stopped,
    // so omit the usual check for IsOperational here
    if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
    {
        // If a new ElectricalSystemOperation is started, we don't need to Tick the sender until the next time around
        if ( !TryStartNextElectricalSystemOperation() )
        {
            _operationSender.Tick();
        }
    }
}

void RemoteElectricalSystemController::HandleElectricalSystemControlInputUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags )
{
    // Always handle expiries, no matter what the Operating Condition
    // Updates will only come to us if we're Operational (see RemoteSourceManager::HandleElectricAndHybridButtonInputMessage())
    if ( !Utilities::ElectricalSystemControlIsFitted( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        // We don't expect this to be called when ElectricalSystemControl is not fitted.
        // This would mean that an OperatorHMI has been configured with an input that isn't supported by the vessel.
        // We do want to ensure that we don't send unnecessary Electrical System Operations on vessels with no Electrical System Control.
        _DEBUG_ASSERT_( false );
        return;
    }

    auto inputSource = DetermineControlInputSource( operatorHMI );

    bool sendDemand = false;

    const auto buttonSetID = operatorHMI.GlobalIndex();

    auto& receiver = _buttonReceivers[inputSource.Source];

    // Handle Clear Electrical System Faults and Start/Stop button events
    // Clear Electrical System Faults can be performed by any Input at the In Control Station
    if ( inputSource.IsAtInControlStation )
    {
        static_assert( MaximumElectricalSystemCount == 2,
                       "Logic for handling per-Electrical System inputs only supports up to two Electrical Systems" );
        static_assert( ElectricalSystemControlInputSources::ElectricalSystemCount == MaximumElectricalSystemCount );

        // Always update all the Receivers, even if we're not leading or if a scope isn't fitted.
        const bool clearElectricalSystemFaults[]
        {
            receiver[ButtonFunction::ClearElectricalSystemFaults1]
                .Update( operatorHMI.ClearElectricalSystemFaultsInput( 0 ).Value( Discrete::Error ), buttonSetID ),
            receiver[ButtonFunction::ClearElectricalSystemFaults2]
                .Update( operatorHMI.ClearElectricalSystemFaultsInput( 1 ).Value( Discrete::Error ), buttonSetID ),
        };
        // Don't send anything if we're not Leading, and only send events for fitted scopes.
        if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            uint32_t scopeIndex = 0;
            for ( auto& [scope, controller] : _operationControllers )
            {
                // See if any available Operations have been triggered for this scope:
                if ( clearElectricalSystemFaults[scopeIndex] )
                {
                    controller.EnqueuePendingReset( ElectricalSystemOperationController::Reset{ HJTypes::ElectricalSystemComponent::ElectricalSystem, scope } );
                }
                scopeIndex++;
            }
        }
    }

    // Electrical System Start/Stop can only be performed at the In Control Operating Position
    if ( inputSource.IsAtInControlOperatingPosition )
    {
        const bool stopElectricalSystem[]
        {
            receiver[ButtonFunction::ElectricalSystemStop1]
                .Update( operatorHMI.ElectricalSystemStopInput( 0 ).Value( Discrete::Error ), buttonSetID ),
            receiver[ButtonFunction::ElectricalSystemStop2]
                .Update( operatorHMI.ElectricalSystemStopInput( 1 ).Value( Discrete::Error ), buttonSetID ),
        };
        const bool switchboardStartElectricalSystem[]
        {
            receiver[ButtonFunction::ElectricalSystemSwitchboardStart1]
                .Update( operatorHMI.ElectricalSystemSwitchboardStartInput( 0 ).Value( Discrete::Error ), buttonSetID ),
            receiver[ButtonFunction::ElectricalSystemSwitchboardStart2]
                .Update( operatorHMI.ElectricalSystemSwitchboardStartInput( 1 ).Value( Discrete::Error ), buttonSetID ),
        };
        const bool gensetStartElectricalSystem[]
        {
            receiver[ButtonFunction::ElectricalSystemGensetStart1]
                .Update( operatorHMI.ElectricalSystemGensetStartInput( 0 ).Value( Discrete::Error ), buttonSetID ),
            receiver[ButtonFunction::ElectricalSystemGensetStart2]
                .Update( operatorHMI.ElectricalSystemGensetStartInput( 1 ).Value( Discrete::Error ), buttonSetID ),
        };
        const bool gensetWarmUpBegin[]
        {
            receiver[ButtonFunction::BeginGensetWarmUp1]
                .Update( operatorHMI.BeginGensetWarmUpInput( 0 ).Value( Discrete::Error ), buttonSetID ),
            receiver[ButtonFunction::BeginGensetWarmUp2]
                .Update( operatorHMI.BeginGensetWarmUpInput( 1 ).Value( Discrete::Error ), buttonSetID ),
        };
        const bool gensetWarmUpCancel[]
        {
            receiver[ButtonFunction::CancelGensetWarmUp1]
                .Update( operatorHMI.CancelGensetWarmUpInput( 0 ).Value( Discrete::Error ), buttonSetID ),
            receiver[ButtonFunction::CancelGensetWarmUp2]
                .Update( operatorHMI.CancelGensetWarmUpInput( 1 ).Value( Discrete::Error ), buttonSetID ),
        };

        // Don't send anything if we're not Leading, and only send events for fitted scopes.
        if ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) )
        {
            uint32_t scopeIndex = 0;
            for ( auto& [scope, controller] : _operationControllers )
            {
                // See if any available Operations have been triggered for this scope:
                // Only the latest StartStop will be actually left as the pending Start/Stop, so try to enqueue them in reverse order of priority.
                // Unavailable Operations will not be queued, so don't use an if..else if chain here, just try and queue everything.
                // Prioritise Stops over Starts if both are pressed simultaneously (shouldn't be possible).
                // Prioritise Switchboard over Genset Start if both are pressed simultaneously.
                if ( gensetStartElectricalSystem[scopeIndex] )
                {
                    controller.EnqueuePendingStartStop( ElectricalSystemOperationController::StartStop::GensetStart );
                }
                if ( switchboardStartElectricalSystem[scopeIndex] )
                {
                    controller.EnqueuePendingStartStop( ElectricalSystemOperationController::StartStop::SwitchboardStart );
                }
                if ( stopElectricalSystem[scopeIndex] )
                {
                    controller.EnqueuePendingStartStop( ElectricalSystemOperationController::StartStop::Stop );
                }
                // Genset Warm-Up works in the same way, but separately to Start/Stop.
                // Prioritise cancelling a Genset Warm-Up to Beginning one.
                if ( gensetWarmUpBegin[scopeIndex] )
                {
                    controller.EnqueuePendingGensetWarmUp( true );
                }
                if ( gensetWarmUpCancel[scopeIndex] )
                {
                    controller.EnqueuePendingGensetWarmUp( false );
                }

                scopeIndex++;
            }

            TryStartNextElectricalSystemOperation();
        }
    }

    // Handle Shore Charging Start button events if at the In Control Operating Position
    if ( inputSource.IsAtInControlOperatingPosition )
    {
        if ( receiver[ButtonFunction::ShoreChargingStart]
             .Update( operatorHMI.ShoreChargingStartInput().Value( Discrete::Error ), buttonSetID ) )
        {
            if ( !_lockAndChargePermissionGranted )
            {
                _lockAndChargePermissionGranted = true;
                sendDemand = true;
            }
        }
    }
    // Handle Shore Charging Stop button events from any operating position
    if ( receiver[ButtonFunction::ShoreChargingStop]
         .Update( operatorHMI.ShoreChargingStopInput().Value( Discrete::Error ), buttonSetID ) )
    {
        if ( _lockAndChargePermissionGranted )
        {
            sendDemand = true;
            _lockAndChargePermissionGranted = false;
        }
    }
    if ( sendDemand )
    {
        SendDemand();
    }
}

void RemoteElectricalSystemController::HandleAlarmResetUpdated( OperatorHMI& operatorHMI, const SourceEvents& eventFlags )
{
    if ( !Utilities::ElectricalSystemControlIsFitted( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        // We don't expect this to be called when ElectricalSystemControl is not fitted.
        // This would mean that an OperatorHMI has been configured with an input that isn't supported by the vessel.
        // We do want to ensure that we don't send unnecessary Electrical System Operations on vessels with no Electrical System Control.
        return;
    }

    auto inputSource = DetermineControlInputSource( operatorHMI );

    // Alarm Resets can be performed by any Input at the In Control Station
    if ( inputSource.IsAtInControlStation )
    {
        const auto id = operatorHMI.AlarmResetID().Value( AVX3Types::NotificationID::None );

        if ( id == AVX3Types::NotificationID::None )
        {
            return;
        }

        // PENDING - We used to check that the notification supported resetting according to the database (using the
        //           NotificationDatabase::ResetIsSupported NotificationToBoolMap), but have decided to be permissive
        //           so that we can tweak this with just a runtime data change to the EHDU (i.e. the NotificationDatabase xml file).
        //           The consequence of sending a reset for a Notification where the ESIU doesn't know how to reset the
        //           associated component is that it will ignore it.

        const auto subCode = NotificationSubCode::FromKey(
            operatorHMI.AlarmResetSubCode().Value( AVX3Types::NotificationSubCodeKey::None ) );

        // Translate from Alarm Code to Electrical System function
        auto* pcomponent = ElectricalSystemComponentMap::Find( ElectricalSystemNotificationDatabase::ComponentMap,
                                                               ElectricalSystemNotificationDatabase::Count,
                                                               id );
        _DEBUG_ASSERT_( pcomponent != nullptr );
        if ( ( pcomponent != nullptr ) &&
             ( LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) ) )
        {
            const ElectricalSystemSubCode electricalSystemSubCode{ subCode.ElectricalSystemSubCode,
                                                                   ElectricalSystemSubCode::VariantFromComponent( *pcomponent ) };

            bool scopeIsLocation = ( *pcomponent == HJTypes::ElectricalSystemComponent::ElectricPropulsionLine ) ||
                                   ( *pcomponent == HJTypes::ElectricalSystemComponent::PropulsionInverter ||
                                     *pcomponent ==  HJTypes::ElectricalSystemComponent::ElectricMachine );

            auto controllerScope = scopeIsLocation ? ElectricalSystemLookup::ElectricalSystemScopeFor( Convert::ToPropulsionLineLocation( electricalSystemSubCode.Scope() ) ) :
                                   electricalSystemSubCode.Scope();

            if ( auto* pcontroller = _operationControllers.At( controllerScope );
                 pcontroller != nullptr )
            {
                pcontroller->EnqueuePendingReset( { *pcomponent, electricalSystemSubCode } );
                TryStartNextElectricalSystemOperation();
            }
        }
    }
}

void RemoteElectricalSystemController::UpdateAndSendAggregatedElectricalSystemStatus()
{
    // Determine Vessel-wide Electrical System Status based on the status of all
    // Electrical Systems on the vessel. Where there is more than one Electrical System Model Item
    // for the same Scope, this represents multiple-redundant Sources of the same information, *not* multiple
    // different Electrical Systems. In the outer loop we collate (via sum, minimum, or union) the values
    // for each Scope into a vessel-wide aggregate. In the inner loops we fuse (via FirstFunctionalValue, Any, or BitwiseUnion)
    // the data from multiple Sources for the same Scope.

    // We republish this using the same ElectricalSystemStatus message.
    AggregatedElectricalSystem aggregatedSystem{};
    for ( auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        const auto electricalSystems = ElectricalSystemLookup::ElectricalSystems( scope );
        const auto* pcontroller = _operationControllers.At( scope );
        // Operation Controllers are constructed to match the Scopes in the ElectricalSystemLookup,
        // so should always be present.
        _DEBUG_ASSERT_( pcontroller != nullptr );
        aggregatedSystem.AddElectricalSystem( electricalSystems,
                                              ( pcontroller != nullptr ) && pcontroller->ChargePermissionHasExpired() );
    }

    ElectricalSystemStatus electricalSystemStatus
    {
        ElectricalSystemScope::Vessel,
        aggregatedSystem.StatusFlags.Value(),
        aggregatedSystem.ChargeState(),
        aggregatedSystem.TotalChargePower,
        // The aggregated Electrical System doesn't forward on an aggregate of these fields: it doesn't need to
        Discrete::NotFitted,
        Discrete::NotFitted,
        Discrete::NotFitted,
        AVX3Types::ElectricalSystemStartStopStatus::NotFitted,
        AVX3Types::ElectricalSystemPowerMode::NotFitted,
        Discrete::NotFitted,
    };

    UpdateShoreChargingControl( aggregatedSystem );

    if ( OperatingConditionManager::IsOperational() &&
         LeadershipManager::IsLeading( HamJet::Types::AVX3Types::Group::Vessel ) &&
         Utilities::ElectricalSystemControlIsFitted( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        static RateLimitedSender sender;
        static ChangeDetector<ElectricalSystemStatus> detector;
        bool changed = false;
        detector.DetectChange( changed, electricalSystemStatus );
        sender.Send( &electricalSystemStatus, changed );
    }
}


void RemoteElectricalSystemController::UpdateShoreChargingControl( const AggregatedElectricalSystem& aggregatedSystem )
{
    // Allow the operator use give shore charging lock permission whenever they like.
    // We clear permission once it's done it's job: At least one inlet has completed a charging cycle,
    // and none still require permission.
    // We also clear permission if all Charge Permission timers expire without a single plug being inserted,
    // or when we lose the Charge State Sources from all systems.
    //
    // We could take faults into consideration here (e.g. PlugFault, LockFault, CommsFault)
    // but all this is controlling is whether the buttons are available to the operator to give lock permission -
    // we assume the CCL will take care of not doing anything dangerous in fault conditions.
    //
    // This handles permission expiry in two ways:
    // 1) A system where permission has expired will no longer count as AnyWaitingToBePluggedIn
    //    This handles the case where only some Electrical Systems are charged, and the others are left alone.
    // 2) If all inlets see charge permission expire, (none have had a plug inserted), then AnyNotExpired will be false
    //    This handles the case where permission has been granted, but was never used at all.
    if ( ( aggregatedSystem.ChargePermissionHasBeenUsed() && !aggregatedSystem.ChargePermissionIsStillRequired() ) ||
         aggregatedSystem.AllChargePermissionHasExpired() ||
         aggregatedSystem.AllSourcesAreDysfunctional() )
    {
        // Revoke the permission
        // Note that if the user pressed Stop we will already have revoked permission in response to a button press
        _lockAndChargePermissionGranted = false;
    }
}

void RemoteElectricalSystemController::SendDemand()
{
    if ( OperatingConditionManager::IsOperational()  &&
         LeadershipManager::IsLeading( AVX3Types::Group::Vessel ) &&
         Utilities::ElectricalSystemControlIsFitted( DEPRECATEDVesselControlParameters::PropulsionType() ) )
    {
        RemoteElectricalSystemDemand message
        {
            0,
            _lockAndChargePermissionGranted,
            VesselPowerDirector::BatteryDischargeIsAllowed(),
            VesselPowerDirector::GensetContributionDemand()
        };

        bool changed = false;
        static HamJet::RTE::Utilities::ChangeDetector<RemoteElectricalSystemDemand> electricalSystemDemand;
        electricalSystemDemand.DetectChange( changed, message );

        _demandSender.SendAsRequired( &message, changed );
    }
}

RemoteElectricalSystemController::ControlInputSource RemoteElectricalSystemController::DetermineControlInputSource( OperatorHMI& operatorHMI )
{
    // Always handle expiries, no matter what the Operating Condition
    // Updates will only come to us if we're Operational (see RemoteSourceManager::HandleAlarmResetMessage())

    RemoteControlSet* pinControlSet = Transfer::ControlSetInControl();

    auto inputSource = ( operatorHMI.Role == AVX3Types::OperatorHMIRole::ExternalAssociated ) ?
        InputSource::Associated :
        InputSource::OperatingPosition;
    bool isAtInControlOperatingPosition = false;
    bool isAtInControlStation = false;
    if ( ( pinControlSet != nullptr ) && ( operatorHMI.ParentOperatingPosition() != nullptr ) )
    {
        const auto* pinControlOperatingPosition = pinControlSet->ParentOperatingPosition();
        isAtInControlOperatingPosition = ( operatorHMI.ParentOperatingPosition() == pinControlOperatingPosition );
        if ( pinControlOperatingPosition != nullptr )
        {
            isAtInControlStation = ( operatorHMI.ParentControlStation() == pinControlOperatingPosition->ParentControlStation() );
        }
    }

    return { inputSource, isAtInControlOperatingPosition, isAtInControlStation };
}

void RemoteElectricalSystemController::UpdateElectricalSystemOperationControllers()
{
    for ( auto& [scope, controller] : _operationControllers )
    {
        const auto electricalSystems = ElectricalSystemLookup::ElectricalSystems( scope );

        std::optional<ElectricalSystemOperationController::StartStop> inProgressStartStop{};
        if ( std::any_of( electricalSystems.begin(), electricalSystems.end(), ElectricalSystemStopIsInProgress ) )
        {
            inProgressStartStop = ElectricalSystemOperationController::StartStop::Stop;
        }
        else if ( std::any_of( electricalSystems.begin(), electricalSystems.end(), ElectricalSystemSwitchboardStartIsInProgress ) )
        {
            inProgressStartStop = ElectricalSystemOperationController::StartStop::SwitchboardStart;
        }
        else if ( std::any_of( electricalSystems.begin(), electricalSystems.end(), ElectricalSystemGensetStartIsInProgress ) )
        {
            inProgressStartStop = ElectricalSystemOperationController::StartStop::GensetStart;
        }
        else
        {
            // Leave as nullopt
        }

        auto startStopStatus = ElectricalSystemOperationController::StartStopStatus::Unknown;
        {
            const bool started = AnyValueEquals( electricalSystems, DCLinkStatusSource, HJTypes::Discrete::On );
            const bool stopped = AnyValueEquals( electricalSystems, DCLinkStatusSource, HJTypes::Discrete::Off );

            if ( started && stopped )
            {
                startStopStatus = ElectricalSystemOperationController::StartStopStatus::Conflicted;
            }
            else if ( started )
            {
                startStopStatus = ElectricalSystemOperationController::StartStopStatus::Started;
            }
            else if ( stopped )
            {
                startStopStatus = ElectricalSystemOperationController::StartStopStatus::Stopped;
            }
            else
            {
                // !started && !stopped:
                // Leave as Unknown
            }
        }

        auto startAvailability = ElectricalSystemOperationController::StartAvailability::None;
        {
            const bool switchboard = AnyValueEquals( electricalSystems, SwitchboardAvailabilitySource, HJTypes::Discrete::On );
            const auto genset = AnyValueEquals( electricalSystems, GensetAvailabilitySource, HJTypes::Discrete::On );

            if ( switchboard && genset )
            {
                startAvailability = ElectricalSystemOperationController::StartAvailability::Both;
            }
            else if ( switchboard )
            {
                startAvailability = ElectricalSystemOperationController::StartAvailability::Switchboard;
            }
            else if ( genset )
            {
                startAvailability = ElectricalSystemOperationController::StartAvailability::Genset;
            }
            else
            {
                // !switchboard && !genset:
                // Leave as None
            }
        }

        bool inDieselElectric = AnyValueEquals( electricalSystems, PowerModeSource, AVX3Types::ElectricalSystemPowerMode::DieselElectric );

        controller.Update( inProgressStartStop, startStopStatus, startAvailability, StopIsAllowed( scope ),
                           GensetWarmUpIsAllowed( inDieselElectric ),
                           FirstFunctionalValue( electricalSystems, GensetWarmUpStatusSource, Discrete::Error ) );

        const InletStatusFlags statusFlags{ BitwiseUnionOfFlags<uint16_t>( electricalSystems, InletStatusFlagsSource ) };
        controller.UpdateChargePermission( _lockAndChargePermissionGranted,
                                           statusFlags.Contains( ShoreChargingInletStatusFlagID::PlugConnected ),
                                           DEPRECATEDVesselControlParameters::ShoreChargingChargePermissionExpiryTime() );
    }
}

bool RemoteElectricalSystemController::TryStartNextElectricalSystemOperation()
{
    if ( _operationSender.SendIsInProgress() )
    {
        // Wait until it's done
        return false;
    }

    if ( const auto next = NextElectricalSystemOperation( _operationControllers );
         next.has_value() )
    {
        _operationSender.SendEvent( next.value() );
        return true;
    }

    return false;
}

RemoteElectricalSystemController::AggregatedElectricalSystem::AggregatedElectricalSystem() :
    // Pre-populate with the last index, because we are only taking Min this means we are guaranteed in range
    _currentChargeStateIndex( std::size( ChargeStatePriority ) - 1 )
{
}

void RemoteElectricalSystemController::AggregatedElectricalSystem::AddElectricalSystem( ElectricalSystemSpan electricalSystems,
                                                                                        bool chargePermissionHasExpired )
{
    // Take the union (bitwise OR) of the inlet flags, twice over:
    // Even if multiple ESIUs are associated with the same Energy Storage System, they may each be associated with their
    // own unique Inlet (if they are providing a Shore Charging Interface), or this information may be redundant (if there
    // is a third party shore charging integration and the ESIU is simply echoing the ESS). A Dysfunctional InletStatusFlags
    // results in 0 (no flags set) so this automatically handles loss of redundancy, as well as a potential mismatch.
    // If there are multiple Inlets, the aggregate status is again the union. If one Inlet is Plugged In, then there is an
    // Inlet Plugged In. If one Inlet has a Fault, then there is an Inlet with a Fault, etc.
    const auto inletStatusFlags = InletStatusFlags{ BitwiseUnionOfFlags<uint16_t>( electricalSystems, InletStatusFlagsSource ) };
    StatusFlags.Add( inletStatusFlags );

    // Sum the powers
    const auto chargePower = FirstFunctionalValue<PowerUltraHighBipolar>( electricalSystems, ShoreChargingChargePowerSource, PowerUltraHighBipolar::Error );
    if ( IsInRange( chargePower ) )
    {
        if ( IsInRange( TotalChargePower ) )
        {
            TotalChargePower = HamJet::Data::Utilities::AddWithClamp( TotalChargePower, chargePower );
        }
        else
        {
            TotalChargePower = chargePower;
        }
    }
    else if ( HamJet::Data::Utilities::IsNotFitted( chargePower ) &&
              TotalChargePower == HJTypes::PowerUltraHighBipolar::Error )
    {
        // If all electrical systems report charge power NotFitted then the aggregated status should report NotFitted also.
        TotalChargePower = PowerUltraHighBipolar::NotFitted;
    }
    // else - Error or out of range, leave it where it is.

    if ( !chargePermissionHasExpired )
    {
        _anyNotExpired = true;
    }

    // For each Electrical System Model of that scope: Max 2
    // Note these are expected to usually agree, except in the case where one has a fault or is dysfunctional.
    // Where they disagree, we will choose the highest priority for the aggregate.
    // We aggregate the Shore Charging State in 2 ways:
    // 1) Set _anySourceFunctional, _anyWaitingToBePluggedIn, and _anyChargingComplete, if the conditions are met,
    // 2) Select the single highest priority Shore Charging State to represent the overall Shore Charging State
    for ( const auto& model : electricalSystems )
    {
        const auto& inlet = model.Item2->ShoreChargingState();
        // Ignore dysfunctional values
        if ( const auto shoreChargingState = inlet.Latched();
             shoreChargingState.has_value() )
        {
            _anySourceFunctional = true;
            // Choose the highest priority (lowest value)
            const uint32_t index = IndexInArray( ChargeStatePriority, shoreChargingState.value() );
            _currentChargeStateIndex = Math::Min( _currentChargeStateIndex, index );

            if ( !chargePermissionHasExpired &&
                 ( shoreChargingState == ShoreChargingChargeState::SignalToConnectPlug ) )
            {
                _anyWaitingToBePluggedIn = true;
            }
            if ( shoreChargingState == ShoreChargingChargeState::IdlePostCharge )
            {
                _anyChargingComplete = true;
            }
        }
    }
}

ShoreChargingChargeState RemoteElectricalSystemController::AggregatedElectricalSystem::ChargeState() const
{
    // _currentChargeStateIndex is guaranteed to be in-range: it starts at the last value, and only ever decreases to 0
    return ChargeStatePriority[_currentChargeStateIndex];
}
