#include "DanfossModuleManager.h"
#include "EthernetMuxManager.h"
#include "DanfossECSModelManager.h"
#include "HJTypes/Convert.h"
#include "DanfossECSTypes/Types.h"
#include "HJDataUtilities/BitArithmetic.h"

using namespace AVX3;

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types;

using HamJet::Models::System::GenericSink;
using HamJet::Models::System::DanfossECS::ControlModule;

using HamJet::RTE::Diagnostics::Trace;

DanfossControlModuleManager::DanfossControlModuleManager() :
    _electricalSystemScope( HJTypes::ElectricalSystemScope::Unknown )
{
    _DEBUG_ASSERT_( DanfossECSModelManager::Exists() );


    if ( DanfossECSModelManager::Exists() )
    {
        // Create Reset Requesters based on what registers are fitted
        auto& model = DanfossECSModelManager::Instance().SystemModel();
        _electricalSystemScope = model.Scope();

        if ( model.SystemControl() != nullptr &&
             model.SystemControl()->VesselResetFaultsRequest().IsFitted() )
        {
            // The Vessel wide "System Reset" command is only fitted on v1 systems, i.e. Aria
            _systemReset.Emplace<V1DanfossModuleController>( model.SystemControl()->VesselResetFaultsRequest() );
        }
        for ( auto& iter : model.ElectricPropulsionLines() )
        {
            auto& pline = iter.Item();
            if ( pline.ControlModule().ResetCommand().IsFitted() )
            {
                _propulsionLineReset[pline.Location()].Emplace<V2DanfossModuleController>( pline.ControlModule() );
            }
        }
        if ( model.EnergyStorageSystem() != nullptr )
        {
            auto& stringGroups = model.EnergyStorageSystem()->BatteryStringGroups();
            for ( uint32_t i = 0; i < stringGroups.Count(); ++i )
            {
                if ( stringGroups.Item( i ).ControlModule().AnyCommandIsFitted() )
                {
                    _batteryStringGroupReset[i].Emplace<V2DanfossModuleController>( stringGroups.Item( i ).ControlModule() );
                }
            }
        }
        if ( model.Genset() != nullptr &&
             model.Genset()->ControlModule().AnyCommandIsFitted() )
        {
            _gensetReset.Emplace<V2DanfossModuleController>( model.Genset()->ControlModule() );
        }
        auto& houseLoads = model.ACHouseLoads();
        for ( uint32_t i = 0; i < houseLoads.Count(); ++i )
        {
            if ( houseLoads.Item( i ).ControlModule().AnyCommandIsFitted() )
            {
                _houseLoadReset[i].Emplace<V2DanfossModuleController>( houseLoads.Item( i ).ControlModule() );
            }
        }
    }

}

void DanfossControlModuleManager::Tick( bool commandingIsAllowed )
{
    bool haveMux = EthernetMuxManager::HasMux();

    TickIfExists( _systemReset, haveMux, commandingIsAllowed );
    TickIfExists( _gensetReset, haveMux, commandingIsAllowed );

    // PENDING - We assume here that we can ALWAYS write to propulsion-line registers
    for ( auto& item : _propulsionLineReset )
    {
        TickIfExists( item, true, commandingIsAllowed );
    }

    for ( auto& item : _batteryStringGroupReset )
    {
        TickIfExists( item, haveMux, commandingIsAllowed );
    }
    for ( auto& item : _houseLoadReset )
    {
        TickIfExists( item, haveMux, commandingIsAllowed );
    }
}

bool DanfossControlModuleManager::HandleResetRequest( const ResetRequest& request )
{
    if ( !DanfossECSModelManager::Exists() )
    {
        return false;
    }

    bool haveMux = EthernetMuxManager::HasMux();

    const auto& model = DanfossECSModelManager::Instance().SystemModel();

    bool handled = false;

    switch ( request.Component )
    {
    case ElectricalSystemComponent::EnergyStorageSystem:
    case ElectricalSystemComponent::ElectricalControlSystem:
    case ElectricalSystemComponent::ElectricalSystemInterface:
    case ElectricalSystemComponent::DCHouseLoad:
    case ElectricalSystemComponent::DCHouseLoadConverter:
    case ElectricalSystemComponent::BatteryString:
    case ElectricalSystemComponent::BatteryStringArray:
    case ElectricalSystemComponent::ShoreChargingSystem:
    case ElectricalSystemComponent::ShoreChargingInlet:
    case ElectricalSystemComponent::ElectricMachine:
    case ElectricalSystemComponent::Invalid:
    case ElectricalSystemComponent::None:
        // Not supported
        _DEBUG_ASSERT_INFO_( false, "Attempted to Reset an unsupported component" );
        break;
    case ElectricalSystemComponent::ElectricalSystem:
        if ( request.Scope == model.Scope() )
        {
            // This one works slightly differently to everything else.
            // If there is a reset for the whole system, we use that
            // Otherwise we reset all fitted sub-components
            if ( ResetIfExists( _systemReset, haveMux ) )
            {
                Trace::WriteLineIf( _Trace, "%s: Reset ElectricalSystem", __FUNCTION__ );
                handled = true;
            }
            else
            {
                Trace::WriteLineIf( _Trace, "%s: Reset ALL ElectricalSystem Control Modules ", __FUNCTION__ );

                handled = ResetIfExists( _gensetReset, haveMux );

                // PENDING - We assume here that we can ALWAYS write to propulsion-line registers
                for( auto& plineReset : _propulsionLineReset )
                {
                    handled = ResetIfExists( plineReset, true ) || handled;
                }
                for ( auto& item : _batteryStringGroupReset )
                {
                    handled = ResetIfExists( item, haveMux ) || handled;
                }
                for ( auto& item : _houseLoadReset )
                {
                    handled = ResetIfExists( item, haveMux ) || handled;
                }
            }
        }
        break;
    case ElectricalSystemComponent::PropulsionInverter:
    case ElectricalSystemComponent::ElectricPropulsionLine:
        if ( const auto& location = Convert::ToPropulsionLineLocation( request.Scope );
             HamJet::Types::IsValid( location ) )
        {
            // PENDING - We assume here that we can write to propulsion-line registers whatever the Mux state
            if ( ResetIfExists( _propulsionLineReset[location], true ) )
            {
                Trace::WriteLineIf( _Trace, "%s: Reset ElectricPropulsionLine %s", __FUNCTION__, HJTypes::ToString( location ) );
                handled = true;
            }
            else
            {
                Trace::WriteLineIf( _Trace, "%s: Reset Electrical System", __FUNCTION__ );
                handled = ResetIfExists( _systemReset, haveMux );
            }
        }
        break;

    case ElectricalSystemComponent::BatteryStack:
        // request.Instance is actually a Battery Stack index, but currently it's safe to treat this,
        // as a string group index:
        static_assert( HamJet::Models::System::CorvusESS::SystemConstraints::MaximumBatteryStringGroupsPerStack == 1,
                       "Invalid assumption that stack indices can be treated as string group indices" );
        // Intentional fall-through to BatteryStringGroup:
    case ElectricalSystemComponent::BatteryStringGroup:
    case ElectricalSystemComponent::BatteryConverter:
        if ( ( request.Scope == model.Scope() ) && HamJet::Types::IsInRange( request.Instance ) )
        {
            if ( request.Instance < _MaxBatteryStringGroups )
            {
                if ( ResetIfExists( _batteryStringGroupReset[(uint32_t) request.Instance], haveMux ) )
                {
                    Trace::WriteLineIf( _Trace, "%s: Reset Battery String Group %u", __FUNCTION__, (uint32_t)request.Instance );
                    handled = true;
                }
                else
                {
                    Trace::WriteLineIf( _Trace, "%s: Reset ElectricalSystem", __FUNCTION__ );
                    handled = ResetIfExists( _systemReset, haveMux );
                }
            }
        }
        break;
    case ElectricalSystemComponent::ACHouseLoad:
    case ElectricalSystemComponent::ACHouseLoadInverter:
        if ( request.Scope == model.Scope() )
        {
            if ( request.Instance < _MaxHouseLoads )
            {
                if ( ResetIfExists( _houseLoadReset[(uint32_t) request.Instance], haveMux ) )
                {
                    Trace::WriteLineIf( _Trace, "%s: Reset AC House Load %s", __FUNCTION__, (uint32_t) request.Instance );
                    handled = true;
                }
                else
                {
                    Trace::WriteLineIf( _Trace, "%s: Reset ElectricalSystem", __FUNCTION__ );
                    handled = ResetIfExists( _systemReset, haveMux );
                }

            }
        }
        break;
    case ElectricalSystemComponent::Genset:
    case ElectricalSystemComponent::GensetInverter:
        if ( request.Scope == model.Scope() )
        {
            if ( ResetIfExists( _gensetReset, haveMux ) )
            {
                Trace::WriteLineIf( _Trace, "%s: Reset Genset", __FUNCTION__ );
                handled = true;
            }
            else
            {
                Trace::WriteLineIf( _Trace, "%s: Reset ElectricalSystem", __FUNCTION__ );
                handled = ResetIfExists( _systemReset, haveMux );
            }
        }
        break;
    }
    return handled;
}


NMEA2000Types::ErrorCodesAcknowledgement DanfossControlModuleManager::HandleOverrideCommand( HJTypes::ElectricalSystemFunction function,
                                                                                             HJTypes::ElectricalSystemScope scope,
                                                                                             HJTypes::InstanceLonger instance,
                                                                                             uint16_t resetCommand, uint16_t manualCommand )
{
    auto result = NMEA2000Types::ErrorCodesAcknowledgement::RequestOrCommandNotSupported;
    switch ( function )
    {
    case ElectricalSystemFunction::ACHouseLoad:
        if (  instance < _MaxHouseLoads )
        {
            result = HandleOverrideCommand( _houseLoadReset[(uint32_t)instance], resetCommand, manualCommand, true );
        }
        break;
    case ElectricalSystemFunction::ElectricPropulsionLine:
        if ( const auto& location = Convert::ToPropulsionLineLocation( scope );
             HamJet::Types::IsValid( location ) )
        {
            // Mux not required for propulsion-line module commands
            result = HandleOverrideCommand( _propulsionLineReset[location], resetCommand, manualCommand, false );
        }
        break;
    case ElectricalSystemFunction::Genset:
        result = HandleOverrideCommand( _gensetReset, resetCommand, manualCommand, true );
        break;
    case ElectricalSystemFunction::BatteryStringGroup:
        if ( instance < _MaxBatteryStringGroups )
        {
            result = HandleOverrideCommand( _batteryStringGroupReset[(uint32_t)instance], resetCommand, manualCommand , true );
        }
        break;
    case ElectricalSystemFunction::DCHouseLoad:
    case ElectricalSystemFunction::None:
    case ElectricalSystemFunction::Invalid:
        // Not supported
        break;

    }

    return result;
}

NMEA2000Types::ErrorCodesAcknowledgement DanfossControlModuleManager::HandleOverrideCommand( ModuleControllerBuilder& controller,
                                                                                             uint16_t resetCommand, uint16_t manualCommand,
                                                                                             bool requireMux )
{
    if ( requireMux && !EthernetMuxManager::HasMux() )
    {
        return NMEA2000Types::ErrorCodesAcknowledgement::CurrentlyUnavailable;
    }
    if ( controller.Exists() &&
         controller.Get().HandleOverrideCommand( resetCommand, manualCommand ) )
    {
        return NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;
    }
    return NMEA2000Types::ErrorCodesAcknowledgement::RequestOrCommandNotSupported;
}

void DanfossControlModuleManager::TickIfExists( ModuleControllerBuilder& requester, bool canWrite, bool commandingIsAllowed )
{
    if ( requester.Exists() && canWrite )
    {
        requester.Get().Tick( canWrite, commandingIsAllowed );
    }
}

bool DanfossControlModuleManager::ResetIfExists( ModuleControllerBuilder& requester, bool canWrite )
{
    if ( requester.Exists() )
    {
        if ( canWrite )
        {
            requester.Get().RequestReset();
        }
        return true;
    }
    return false;
}

bool DanfossControlModuleManager::ResetIfExistsWithWrite( ModuleControllerBuilder& requester )
{
    return ResetIfExists( requester, true );
}

DanfossControlModuleManager::V1DanfossModuleController::V1DanfossModuleController( GenericSink<uint16_t>& resetRequestSink ) :
    _resetRequestSink{ resetRequestSink }
{
}

void DanfossControlModuleManager::V1DanfossModuleController::Tick( bool canWrite, bool )
{
    if ( canWrite )
    {
        _resetRequestSink.WriteIfNeeded( _requester.CommandReset() ? _resetCommand : 0 );
        if ( _resetRequestSink.WriteHasBeenApplied() )
        {
            _requester.NotifyResetCommandWritten();
        }
    }
    _requester.Tick();
}

DanfossControlModuleManager::V2DanfossModuleController::V2DanfossModuleController( ControlModule& module ) :
    _module{ module }
{
}

void DanfossControlModuleManager::V2DanfossModuleController::Tick( bool canWrite, bool commandingIsAllowed )
{
    if ( canWrite )
    {
        if ( !commandingIsAllowed || !_commandExpiryTimer.IsActive() )
        {
            _commandExpiryTimer.Stop();
            _module.ManualCommand().WriteIfNeeded( 0 );
            _module.ResetCommand().WriteIfNeeded(_requester.CommandReset() ? _resetCommand : 0);
            if ( _module.ResetCommand().WriteHasBeenApplied() )
            {
                _requester.NotifyResetCommandWritten();
            }
        }
        // else an override command is active and allowed, so don't touch anything
    }
    _requester.Tick();
}

bool DanfossControlModuleManager::V2DanfossModuleController::HandleOverrideCommand( uint16_t resetCommand, uint16_t manualCommand )
{
    _module.ManualCommand().WriteIfNeeded( manualCommand );
    _module.ResetCommand().WriteIfNeeded( resetCommand );

    _commandExpiryTimer.Start( _CommandExpiryTime );

    return true;
}


