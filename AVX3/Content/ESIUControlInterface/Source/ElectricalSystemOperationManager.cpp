#include "ElectricalSystemOperationManager.h"
#include "ElectricalSystemDirector.h"
#include "ResetRequest.h"
#include "StartStopRequest.h"
#include "GensetWarmUpRequest.h"
#include "ChargeControllerDirector.h"

using namespace AVX3;

using HamJet::Models::SystemModels::AVX3::ElectricalSystemController;
using HamJet::Models::SystemModels::AVX3::SourceEvents;

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

namespace
{
    std::optional<ResetRequest> _lastResetRequest{};
    std::optional<StartStopRequest> _lastStartStopRequest{};
    std::optional<GensetWarmUpRequest> _lastGensetWarmUpRequest{};
}

void ElectricalSystemOperationManager::HandleElectricalSystemOperationUpdated( ElectricalSystemController& electricalSystemController,
                                                                               const SourceEvents& eventFlags )
{
    if ( !eventFlags.LatchedSourceUpdated )
    {
        // Only interested in updates
        return;
    }
    HandleResetOperation( electricalSystemController );
    HandleStartStopOperation( electricalSystemController );
    HandleGensetWarmUpOperation( electricalSystemController );
}


void ElectricalSystemOperationManager::HandleStartStopOperationConcluded( bool operationSucceeded )
{
    // We don't actually care whether it succeeded or failed, we just need to clear the last request.
    _lastStartStopRequest = {};
}

void ElectricalSystemOperationManager::HandleResetOperation( ElectricalSystemController& electricalSystemController )
{
    if ( !electricalSystemController.Operation().Equals( AVX3Types::ElectricalSystemOperation::Reset ) )
    {
        // Not a Reset Operation - clear _lastResetRequest so its primed for next time
        // Other Operations can be dealt with by other functions.
        _lastResetRequest.reset();
        return;
    }

    // Don't check Operating Condition - we handle resets in any condition, and handle them as best we can

    ResetRequest request{
        electricalSystemController.OperationComponent().Value( ElectricalSystemComponent::None ),
        electricalSystemController.OperationScope().Value( ElectricalSystemScope::Unknown ),
        electricalSystemController.OperationInstance().Value( InstanceLonger::None ),
        electricalSystemController.OperationSystemInstance().Value( SystemInstance::None ),
        electricalSystemController.OperationSubSystemInstance().Value( SubSystemInstance::None ),
    };

    if ( !_lastResetRequest.has_value() ||
         ( request != _lastResetRequest.value() ) )
    {
        // In addition to targeted resets of the ShoreChargingSystem and Inlets,
        // we also want whole-system Electrical System resets to reset Charge Controllers.
        // It seems cleaner to do this up here than to add duplicate cases and long
        // fallthroughs to the Electrical System Director switch below.
        if ( ChargeControllerDirector::Exists() &&
             ( ( request.Component == ElectricalSystemComponent::ElectricalSystem ) ||
               ( request.Component == ElectricalSystemComponent::ShoreChargingSystem ) ||
               ( request.Component == ElectricalSystemComponent::ShoreChargingInlet ) ) )
        {
            // Resetting Shore Charging does not affect Electrical System mode control,
            // so we do not need to call AnyResetRequestHandled() on the ElectricalSystemManager.
            (void)ChargeControllerDirector::Instance().HandleResetRequest( request );
        }

        bool handled = false;
        switch ( request.Component )
        {
        // For Fullers F2569 and Aria, all resets (except shore charging) are handled via the Danfoss system,
        // so need to be routed to the ElectricalSystemManager. Danfoss then takes care of resetting
        // the ESS, applying any necessary delay, then resetting the Danfoss components.
        // This code was originally designed to handle resetting the ESS directly for certain components,
        // but this isn't the case. We may need to support that in the future, so this structure has been left in place
        // to act as a customisation point in the future.
        // Note that the DanfossECSResetManager doesn't actually handle all of these components:
        // static asserts have been added to the code-generated "ElectricalSystemNotificationDatabase" to ensure
        // that notifications that support resets all relate to components that the DanfossECSResetManager supports resetting
        case ElectricalSystemComponent::ElectricalSystem:
        case ElectricalSystemComponent::ElectricalControlSystem:
        case ElectricalSystemComponent::ElectricalSystemInterface:
        case ElectricalSystemComponent::ElectricPropulsionLine:
        case ElectricalSystemComponent::PropulsionInverter:
        case ElectricalSystemComponent::BatteryConverter:
        case ElectricalSystemComponent::ACHouseLoad:
        case ElectricalSystemComponent::ACHouseLoadInverter:
        case ElectricalSystemComponent::DCHouseLoad:
        case ElectricalSystemComponent::DCHouseLoadConverter:
        case ElectricalSystemComponent::Genset:
        case ElectricalSystemComponent::GensetInverter:
        case ElectricalSystemComponent::BatteryStringGroup:
        case ElectricalSystemComponent::EnergyStorageSystem:
        case ElectricalSystemComponent::BatteryStack:
        case ElectricalSystemComponent::BatteryString:
        case ElectricalSystemComponent::BatteryStringArray:
        case ElectricalSystemComponent::ElectricMachine:
            if ( ElectricalSystemDirector::Exists() )
            {
                handled = ElectricalSystemDirector::Instance().HandleResetRequest( request );
            }
            break;
        // Handled above
        case ElectricalSystemComponent::ShoreChargingSystem:
        case ElectricalSystemComponent::ShoreChargingInlet:
            break;
        // Not supported
        case ElectricalSystemComponent::Invalid:
        case ElectricalSystemComponent::None:
        default:
            break;
        }

        if ( handled )
        {
            ElectricalSystemDirector::Instance().AnyResetRequestHandled();
        }

        _lastResetRequest = request;
    }
}

void ElectricalSystemOperationManager::HandleStartStopOperation( ElectricalSystemController& electricalSystemController )
{
    const auto operation = electricalSystemController.Operation().Value( AVX3Types::ElectricalSystemOperation::None );

    if ( operation == AVX3Types::ElectricalSystemOperation::None )
    {
        // Only clear the last request if the Operation was actually None, not if it was an unsupported operation.
        // NOTE - This needs to be before the check on OperationComponent == ElectricalSystem, because we NEVER
        // expect to see a None Operation with a Component other than None.
        _lastStartStopRequest = {};
    }

    if ( !electricalSystemController.OperationComponent().Equals( HJTypes::ElectricalSystemComponent::ElectricalSystem ) ||
         !electricalSystemController.OperationInstance().Equals( HJTypes::InstanceLonger::None ) ||
         !electricalSystemController.OperationSystemInstance().Equals( HJTypes::SystemInstance::None ) ||
         !electricalSystemController.OperationSubSystemInstance().Equals( HJTypes::SubSystemInstance::None ) )
    {
        // Currently, only per-Scope Start/Stop is supported, for the entire Electrical System.
        // All other Operation context is currently required to be set to None.
        // This is just a bit of defence in the unlikely case of a mismatched SW version: We don't want an
        // Electrical System Controller thinking it is resetting one thing, and instead we reset the whole Electrical System.
        return;
    }

    if ( !ElectricalSystemDirector::Exists() )
    {
        // Can't do anything without an Electrical System Director (for now)
        return;
    }

    // Don't check Operating Condition - we handle Start/Stop requests in any condition, and handle them as best we can
    const auto scope = electricalSystemController.OperationScope().Value( ElectricalSystemScope::Unknown );
    const auto request = StartStopRequest::FromOperation( operation, scope );

    // The Electrical System Director only needs to be told what to do once. It does not need to be informed when the request ends.
    // It will keep trying until it is told to do something else (i.e. a Start can only be aborted by requesting a Stop).
    if ( request.has_value() )
    {
        if ( request != _lastStartStopRequest )
        {
            // A new Operation:
            ElectricalSystemDirector::Instance().HandleStartStopRequest( request.value() );
            _lastStartStopRequest = request;
        }
        // else: the same Operation we have already triggered. We expect this due to the sender bursting the event to
        // make sure we don't miss it, but we don't want to trigger multiple handling.
    }
    else
    {
        // Unsupported Operation. Totally ignore it. Do not clear the last request.
        // We do not want HandleStartStopRequest to depend on whether any unsupported Operations happened in between.
    }
}

void ElectricalSystemOperationManager::HandleGensetWarmUpOperation( ElectricalSystemController& electricalSystemController )
{
    const auto operation = electricalSystemController.Operation().Value( AVX3Types::ElectricalSystemOperation::None );

    if ( operation == AVX3Types::ElectricalSystemOperation::None )
    {
        // Only clear the last request if the Operation was actually None, not if it was an unsupported operation.
        // NOTE - This needs to be before the check on OperationComponent == ElectricalSystem, because we NEVER
        // expect to see a None Operation with a Component other than None.
        _lastGensetWarmUpRequest = {};
    }

    if ( !electricalSystemController.OperationComponent().Equals( HJTypes::ElectricalSystemComponent::ElectricalSystem ) ||
         !electricalSystemController.OperationInstance().Equals( HJTypes::InstanceLonger::None ) ||
         !electricalSystemController.OperationSystemInstance().Equals( HJTypes::SystemInstance::None ) ||
         !electricalSystemController.OperationSubSystemInstance().Equals( HJTypes::SubSystemInstance::None ) )
    {
        // Currently, only per-Scope Genset Warm-Up is supported.
        // All other Operation context is currently required to be set to None.
        // This is just a bit of defence in the unlikely case of a mismatched SW version.
        return;
    }

    if ( !ElectricalSystemDirector::Exists() )
    {
        // Can't do anything without an Electrical System Director (for now)
        return;
    }

    // Don't check Operating Condition - we handle Genset Warm-Up requests in any condition, and handle them as best we can
    const auto scope = electricalSystemController.OperationScope().Value( ElectricalSystemScope::Unknown );
    const auto request = GensetWarmUpRequest::FromOperation( operation, scope );

    // The Electrical System Director only needs to be told what to do once. It does not need to be informed when the request ends..
    if ( request.has_value() )
    {
        if ( request != _lastGensetWarmUpRequest )
        {
            // A new Operation:
            ElectricalSystemDirector::Instance().HandleGensetWarmUpRequest( request.value() );
            _lastGensetWarmUpRequest = request;
        }
        // else: the same Operation we have already triggered. We expect this due to the sender bursting the event to
        // make sure we don't miss it, but we don't want to trigger multiple handling.
    }
    else
    {
        // Unsupported Operation. Totally ignore it. Do not clear the last request.
        // We do not want HandleStartStopRequest to depend on whether any unsupported Operations happened in between.
    }
}
