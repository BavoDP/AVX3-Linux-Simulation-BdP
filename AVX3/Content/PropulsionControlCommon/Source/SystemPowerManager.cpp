/// Class for managing the system power.
/// Monitors the required inputs and publishes the system power state
///

// Includes
#include "SystemPowerManager.h"
#include "HJHAL/HAL.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

Discrete SystemPowerManager::_keySwitch( Discrete::Error );
Discrete SystemPowerManager::_localPowerOverride( Discrete::Error );
PowerStateChangeDetector SystemPowerManager::_systemPowerStateChangeDetector( _keySwitch, _localPowerOverride );

HWMap::InputPin SystemPowerManager::_keySwitchPin( ( HWMap::InputPin ) HWMap::ChannelNone );
HWMap::InputPin SystemPowerManager::_localPowerOverridePin( ( HWMap::InputPin ) HWMap::ChannelNone );
HWMap::OutputPin SystemPowerManager::_powerEnablePin( ( HWMap::OutputPin ) HWMap::ChannelNone );
HWMap::OutputPin SystemPowerManager::_sysPowerOnPin( ( HWMap::OutputPin ) HWMap::ChannelNone );

void SystemPowerManager::Init( HWMap::InputPin keySwitchPin,
                               HWMap::InputPin localPowerOverridePin,
                               HWMap::OutputPin powerEnablePin,
                               HWMap::OutputPin sysPowerOnPin )
{
    _keySwitchPin = keySwitchPin;
    _localPowerOverridePin = localPowerOverridePin;
    _powerEnablePin = powerEnablePin;
    _sysPowerOnPin= sysPowerOnPin;

    // Read the inputs now!
    ReadInputState( _keySwitchPin, _keySwitch );
    ReadInputState( _localPowerOverridePin, _localPowerOverride );
}

Discrete SystemPowerManager::KeySwitch()
{
    return _keySwitch;
}

Discrete SystemPowerManager::LocalPowerOverride()
{
    return _localPowerOverride;
}

void SystemPowerManager::MonitorSystemPowerState()
{
    // Read the inputs
    ReadInputState( _keySwitchPin, _keySwitch );
    ReadInputState( _localPowerOverridePin, _localPowerOverride );

    // Set the outputs
    bool enableOutput = ( _keySwitch == Discrete::On ) || ( _localPowerOverride == Discrete::On );
    if ( _powerEnablePin != HWMap::ChannelNone )
    {
        HAL::WritePin( _powerEnablePin, enableOutput, true );
    }
    if ( _sysPowerOnPin != HWMap::ChannelNone )
    {
        HAL::WritePin( _sysPowerOnPin, enableOutput, true );
    }

    // Notify when changed
    bool changed = false;
    _systemPowerStateChangeDetector.DetectChange( changed, _keySwitch, _localPowerOverride );
    if ( changed )
    {
        SystemPowerStateUpdated( true );
    }
}

void SystemPowerManager::ReadInputState( HWMap::InputPin inputPin, Discrete& state )
{
    bool active = false;
    if ( inputPin != HWMap::ChannelNone )
    {
        if ( HAL::ReadPin( inputPin, active, true ) )
        {
            state = active ? Discrete::On : Discrete::Off;
        }
        else
        {
            state = Discrete::Error;
        }
    }
    else
    {
        state = Discrete::NotFitted;
    }
}
