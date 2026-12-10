/// The RemoteElectricalSystemController needs to be able to control Electrical System Operations on a per-Electrical System basis,
/// as well as maintaining certain sequencing requirements. It can only trigger a single Operation, on a single Electrical System at a time,
/// but the operator (either manually or via some automated "short-cut" style functionality) is able to request multiple operations at once.
///
/// An ElectricalSystemOperationController maintains a queue of Resets and Start/Stop Operations, as well as Availability and the Status of each Electrical System.
/// Functionality is provided to take a collection of these Controllers and dequeue the single pending Operation (if any) that is appropriate to trigger.
/// This could be kept as private implementation for the RemoteElectricalSystemController, however pulling it out allows for detailed Unit Testing.
///

#include "ElectricalSystemOperationController.h"
#include "HJDataUtilities/BaseTypes.h"
#include "HJTypes/Utilities.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Models::SystemModels::AVX3;

namespace
{
    AVX3Types::ElectricalSystemOperation ToOperation( ElectricalSystemOperationController::StartStop startStop )
    {
        switch ( startStop )
        {
            case ElectricalSystemOperationController::StartStop::Stop:
                return AVX3Types::ElectricalSystemOperation::Stop;
            case ElectricalSystemOperationController::StartStop::SwitchboardStart:
                return AVX3Types::ElectricalSystemOperation::SwitchboardStart;
            case ElectricalSystemOperationController::StartStop::GensetStart:
                return AVX3Types::ElectricalSystemOperation::GensetStart;
                // No default: We want unimplemented StartStop types to fail to compile
        }

        return AVX3Types::ElectricalSystemOperation::None;
    }

    AVX3Types::ElectricalSystemOperation WarmUpToOperation( bool warmUp )
    {
        return warmUp ? AVX3Types::ElectricalSystemOperation::BeginGensetWarmUp :
                        AVX3Types::ElectricalSystemOperation::CancelGensetWarmUp;
    }

    bool AnyOfExceptScope( const ElectricalSystemOperationControllerMap& controllers, ElectricalSystemScope scope, bool(*pcheck)( const ElectricalSystemOperationController& ) )
    {
        return ( pcheck != nullptr ) &&
            std::any_of( controllers.begin(), controllers.end(), [=]( const ElectricalSystemOperationControllerMap::value_type& iter )
            {
                return ( iter.Item1 != scope ) &&
                       ( *pcheck )( iter.Item2 );
            } );
    }
}

void ElectricalSystemOperationController::EnqueuePendingReset( const Reset& reset )
{
    // If this Reset fails to add, just drop it.
    (void)_pendingResets.Add( reset );
}

std::optional<ElectricalSystemOperationController::Reset> ElectricalSystemOperationController::DequeuePendingReset()
{
    if ( const auto* preset = _pendingResets.Item( 0 );
         preset != nullptr )
    {
        auto reset = *preset;
        _pendingResets.RemoveAt( 0 );
        return reset;
    }
    return std::nullopt;

}

void ElectricalSystemOperationController::EnqueuePendingStartStop( StartStop startStop )
{
    if ( ( startStop == StartStop::Stop && _startStopAvailability.Stop ) ||
         ( startStop == StartStop::SwitchboardStart && _startStopAvailability.SwitchboardStart ) ||
         ( startStop == StartStop::GensetStart && _startStopAvailability.GensetStart ) )
    {
        // If there is already a pending start, overwrite it.
        _pendingStartStop = startStop;
    }
}

void ElectricalSystemOperationController::EnqueuePendingGensetWarmUp( bool warmUp )
{
    if ( ( warmUp && _gensetWarmUpAvailability.Begin ) ||
         ( !warmUp && _gensetWarmUpAvailability.Cancel ) )
    {
        _pendingGensetWarmUp = warmUp;
    }
}

std::optional<ElectricalSystemOperationController::StartStop> ElectricalSystemOperationController::DequeuePendingStartStop( bool stopIsAlreadyInProgress, bool switchboardStartIsAlreadyInProgress, bool gensetStartIsAlreadyInProgress )
{
    if ( _pendingStartStop.has_value() )
    {
        StartStop pendingStartStop = _pendingStartStop.value();
        // Starts are always performed sequentially. If any Start is in Progress (of any type), do not begin any other Starts.
        if ( ( pendingStartStop == StartStop::SwitchboardStart ||
               pendingStartStop == StartStop::GensetStart ) &&
             ( switchboardStartIsAlreadyInProgress ||
               gensetStartIsAlreadyInProgress ) )
        {
            // Leave queued.
            return std::nullopt;
        }
        // We also cannot have simultaneous SwitchboardStarts and Stops: That could cause a race where one System pulls the Switchboard out from another.
        // So we prevent SwitchboardStarts when a Stop is in Progress, and Stops when a SwitchboardStart is in progress.
        // To avoid simultaneous Starts and Stops, we also prevent SwitchboardStarts (but not Stops) when any Stop is already in progress.
        if ( ( pendingStartStop == StartStop::SwitchboardStart && stopIsAlreadyInProgress ) ||
             ( pendingStartStop == StartStop::Stop && switchboardStartIsAlreadyInProgress ) )
        {
            // Leave queued.
            return std::nullopt;
        }

        // No blockers, dequeue and return:
        _pendingStartStop.reset();
        _requestedStartStop = pendingStartStop;
        _startStopRequestGiveUpTimer.Start( _StartStopRequestGiveUpTime );
        return pendingStartStop;
    }
    return std::nullopt;
}

std::optional<bool> ElectricalSystemOperationController::DequeuePendingGensetWarmUp()
{
    // Copy, clear, and return the copy:
    // Will be a no-op if nothing was pending.
    auto result = _pendingGensetWarmUp;
    _pendingGensetWarmUp.reset();
    return result;
}

bool ElectricalSystemOperationController::StartIsPending() const
{
    return ( _pendingStartStop == StartStop::SwitchboardStart ) ||
        ( _pendingStartStop == StartStop::GensetStart );
}

bool ElectricalSystemOperationController::StopIsPending() const
{
    return ( _pendingStartStop == StartStop::Stop );
}

bool ElectricalSystemOperationController::StopIsInProgress() const
{
    return ( _inProgressStartStop == StartStop::Stop ) ||
        ( _requestedStartStop == StartStop::Stop );
}

bool ElectricalSystemOperationController::SwitchboardStartIsInProgress() const
{
    return ( _inProgressStartStop == StartStop::SwitchboardStart ) ||
        ( _requestedStartStop == StartStop::SwitchboardStart );
}

bool ElectricalSystemOperationController::GensetStartIsInProgress() const
{
    return ( _inProgressStartStop == StartStop::GensetStart ) ||
        ( _requestedStartStop == StartStop::GensetStart );
}

bool ElectricalSystemOperationController::ChargePermissionHasExpired() const
{
    return _chargePermission == ChargePermission::Expired;
}

void ElectricalSystemOperationController::Update( std::optional<StartStop> inProgressStartStop,
                                                  StartStopStatus startStopStatus,
                                                  StartAvailability startAvailability,
                                                  bool stopIsAllowed,
                                                  bool gensetWarmUpIsAllowed,
                                                  Discrete gensetWarmUpStatus )
{
    _inProgressStartStop = inProgressStartStop;

    if ( ( _requestedStartStop == _inProgressStartStop ) ||
         _startStopRequestGiveUpTimer.IsExpired() )
    {
        _startStopRequestGiveUpTimer.Stop();
        _requestedStartStop.reset();
    }

    const bool startIsInProgressOrPending = SwitchboardStartIsInProgress() || GensetStartIsInProgress() || StartIsPending();
    const bool stopIsInProgressOrPending = StopIsInProgress() || StopIsPending();

    // It is possible with this logic for both Stop and Start to be available, if one Interface for a Scope is reporting the DC-Link as On,
    // and the other is reporting it as Off. This would be an exceptional case, but leaves the user some input to attempt to resolve this.
    // If all sources for DCLinkStatusSource are dysfunctional, neither Start nor Stop will be available.
    // As soon as a Start has been actioned by the ESIU, the availability of further Starts is removed for the duration of that attempt.
    const bool isStarted = ( startStopStatus == StartStopStatus::Started || startStopStatus == StartStopStatus::Conflicted );
    const bool isStopped = ( startStopStatus == StartStopStatus::Stopped || startStopStatus == StartStopStatus::Conflicted );
    const bool startIsNeeded = !startIsInProgressOrPending && !stopIsInProgressOrPending && isStopped;
    // We can use Stop as a way for the operator to cancel a Start, before it finishes (or even before it's even sent).
    // Once actually Started, we need to obey the `StopIsAllowed` interlocks.
    _startStopAvailability.Stop = startIsInProgressOrPending || ( stopIsAllowed && !stopIsInProgressOrPending && isStarted );
    // We expect that Switchboard and Genset availability will remain even after the DC-Link is started, so we need to condition
    // the availability here on whether we actually need to Start.
    _startStopAvailability.SwitchboardStart = startIsNeeded && ( startAvailability == StartAvailability::Switchboard || startAvailability == StartAvailability::Both );
    _startStopAvailability.GensetStart = startIsNeeded && ( startAvailability == StartAvailability::Genset || startAvailability == StartAvailability::Both );

    // If the Status is NotFitted, it means the ESIU is telling us it's not configured or temporarily unavailable, and therefore neither operation should be made available.
    _gensetWarmUpAvailability.Begin = gensetWarmUpIsAllowed && ( gensetWarmUpStatus == Discrete::Off ) &&
                                      !startIsInProgressOrPending && isStarted && !stopIsInProgressOrPending;
    // If a Warmup is in progress but then is made not allowed, it should cancel automatically by itself.
    // However, there's no harm in leaving the cancel button available until it does so.
    _gensetWarmUpAvailability.Cancel = ( gensetWarmUpStatus == Discrete::On );
}

void ElectricalSystemOperationController::UpdateChargePermission( bool chargePermissionIsGranted,
                                                                  bool chargePlugIsInserted,
                                                                  TimeIntervalVeryHigh expiryTime )
{
    if ( chargePermissionIsGranted )
    {
        if ( _chargePermission == ChargePermission::None )
        {
            _chargePermission = ChargePermission::Granted;
            if ( IsInRange( expiryTime ) )
            {
                _chargePermissionExpiryTimer.Start( HamJet::Data::Utilities::Convert::ToInteger<uint32_t>( expiryTime, 1000 ) );
            }
        }
        // else: if Granted, nothing to do
        // else: if Expired, latch until chargePermission goes false
    }
    else
    {
        _chargePermission = ChargePermission::None;
        _chargePermissionExpiryTimer.Stop();
    }

    if ( chargePlugIsInserted )
    {
        // Stopping a timer that isn't running has no effect
        _chargePermissionExpiryTimer.Stop();
    }
    else if ( _chargePermissionExpiryTimer.IsExpired() )
    {
        _chargePermission = ChargePermission::Expired;
        _chargePermissionExpiryTimer.Stop();
    }
    else
    {
        // No plug connected: either the timer is running and we need to let it,
        // or it's not running and permission hasn't been granted yet.
        // Nothing to do here.
    }
}

std::optional<ElectricalSystemOperation> AVX3::NextElectricalSystemOperation( ElectricalSystemOperationControllerMap& controllers )
{
    // We have separate loops for Resets and Start/Stop, so that Resets have top priority: These may be required for a Start/Stop to work properly.
    // Each loop will return if a Pending Operation is required, so if control flow gets to the end there is nothing to do.
    for ( auto& [scope, controller] : controllers )
    {
        if ( const auto pendingReset = controller.DequeuePendingReset();
             pendingReset.has_value() )
        {
            const auto& reset = pendingReset.value();
            _DEBUG_ASSERT_( HJTypes::Utilities::ScopesAreCompatible( reset.Scope, scope ) );
            return ElectricalSystemOperation
            {
                AVX3Types::ElectricalSystemOperation::Reset,
                reset.Component,
                reset.Scope,
                reset.Instance,
                reset.SystemInstance,
                reset.SubSystemInstance
            };
        }
    }

    for ( auto& [scope, controller] : controllers )
    {
        const bool stopIsAlreadyInProgress = AnyOfExceptScope( controllers, scope,
                                                               []( const ElectricalSystemOperationController& esoc )
                                                               {
                                                                   return esoc.StopIsInProgress();
                                                               } );

        const bool switchboardStartIsAlreadyInProgress = AnyOfExceptScope( controllers, scope,
                                                                           []( const ElectricalSystemOperationController& esoc )
                                                                           {
                                                                               return esoc.SwitchboardStartIsInProgress();
                                                                           } );

        const bool gensetStartIsAlreadyInProgress = AnyOfExceptScope( controllers, scope,
                                                                      []( const ElectricalSystemOperationController& esoc )
                                                                      {
                                                                          return esoc.GensetStartIsInProgress();
                                                                      } );

        if ( const auto startStop = controller.DequeuePendingStartStop( stopIsAlreadyInProgress,
                                                                        switchboardStartIsAlreadyInProgress,
                                                                        gensetStartIsAlreadyInProgress );
             startStop.has_value() )
        {
            return ElectricalSystemOperation
            {
                ToOperation( startStop.value() ),
                HJTypes::ElectricalSystemComponent::ElectricalSystem,
                scope,
                HJTypes::InstanceLonger::None,
                HJTypes::SystemInstance::None,
                HJTypes::SubSystemInstance::None
            };
        }
    }

    // Genset Warmup has a lower priority than Resets and Start/Stop:
    for ( auto& [scope, controller] : controllers )
    {
        if ( const auto pendingWarmup = controller.DequeuePendingGensetWarmUp();
             pendingWarmup.has_value() )
        {
            return ElectricalSystemOperation
            {
                WarmUpToOperation( pendingWarmup.value() ),
                HJTypes::ElectricalSystemComponent::ElectricalSystem,
                scope,
                HJTypes::InstanceLonger::None,
                HJTypes::SystemInstance::None,
                HJTypes::SubSystemInstance::None
            };
        }
    }

    // Nothing to do for any scope, for now
    return std::nullopt;
}
