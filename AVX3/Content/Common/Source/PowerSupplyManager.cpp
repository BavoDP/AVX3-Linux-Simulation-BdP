/// A singleton class with a static interface to manage the power supplies of a unit.
/// Not all units will initialise this. But it's common so it can be handled in a common way.
/// This interface is designed for use by the CommonCommandHandler, so needs to be able to be used
/// to shut down entire subsystems with a "shotgun" style HWV Command block.
///

#include "PowerSupplyManager.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::RTE::Diagnostics;

PowerSupplyManager::PowerSupplyManager( const HamJet::RTE::Collections::Array<PowerSupply>& powerSupplies ) :
    _controllerCount(0)
{
    _TRACE_ASSERT_( powerSupplies.Capacity() <= _MaximumControllerCount );
    for ( const auto& supply : powerSupplies )
    {
        _controllers[_controllerCount++] = PowerSupplyController( supply );
    }
}

void PowerSupplyManager::Tick()
{
    if ( Exists() )
    {
        auto& instance = Instance();
        for ( uint_fast8_t i=0; i < instance._controllerCount; i++ )
        {
            instance._controllers[i].Tick();
        }
    }
}

void PowerSupplyManager::StartPowerCycle( PowerSupplyRole role )
{
    if ( Exists() )
    {
        auto& instance = Instance();
        for ( uint_fast8_t i = 0; i < instance._controllerCount; i++ )
        {
            if ( ( role == PowerSupplyRole::All ) ||
                 ( instance._controllers[i].Role == role ) )
            {
                instance._controllers[i].StartPowerCycle();
                // Do not break here, we need to power cycle ALL switches for the given role.
            }
        }
    }
}

void PowerSupplyManager::PowerSupplyController::Tick()
{
    switch ( _pendingAction )
    {
    case Action::PowerDown:
        // Shutdown active sense sets the pin to 'Active' (true) to power down. Enable active sense sets it to 'InActive' (false)
        Trace::WriteLineIf( _Trace, "%s: Power Down Role #%d Power Supply", __FUNCTION__, Role );
        HamJet::Drivers::HAL::WritePin( _pin, _activeSense == ActiveSense::Shutdown, true );
        _pendingAction = Action::PowerUp;
        break;
    case Action::PowerUp:
        Trace::WriteLineIf( _Trace, "%s: Power Up Role #%d Power Supply", __FUNCTION__, Role );
        HamJet::Drivers::HAL::WritePin( _pin, _activeSense != ActiveSense::Shutdown, true );
        _pendingAction = Action::None;
        break;
    case Action::None:
    default:
        // Do nothing.
        break;
    }
}

void PowerSupplyManager::PowerSupplyController::StartPowerCycle()
{
    // Queue up a Power Down for the next tick
    _pendingAction = Action::PowerDown;
}
