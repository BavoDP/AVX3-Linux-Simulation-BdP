/// In the Year of Darkness, 2029, the rulers of this planet devised the ultimate plan.
/// They would reshape the Future by changing the Past.
/// The plan required something that felt no pity. No pain. No fear. Something unstoppable.
///
/// They created the Terminator.
///

#include "CANTerminator.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using HamJet::Types::HJTypes::Discrete;
using HamJet::Drivers::HWMap::OutputPin;
using HamJet::Drivers::HAL;

OutputPin CANTerminator::_pin = ( HWMap::OutputPin ) HWMap::ChannelNone;
Discrete CANTerminator::_isSet = Discrete::NotFitted;

void CANTerminator::Init( OutputPin pin )
{
    _pin = pin;
    bool warmResetActive = false;
    if ( HAL::CheckWritePinOnWarmReset( _pin, warmResetActive, true ) )
    {
        _isSet = ( warmResetActive ) ? Discrete::On : Discrete::Off;

        // Overwrite what's initialised in HAL
        Set(_isSet);
    }
    else
    {
        // Not set by the boot-loader, must be Off.
        _isSet = Discrete::Off;
    }
}

void CANTerminator::Set( Discrete state )
{
    if ( _pin == ( HWMap::OutputPin ) HWMap::ChannelNone )
    {
        return;
    }
    if ( ( state == Discrete::On ) ||
        ( state == Discrete::Off ) )
    {
        bool terminate = ( state == Discrete::On );
        HAL::WritePin( _pin, terminate, true );
        // NOTE: Only AVX3 Bootloaders Versions >= 5.6 (changeset 10450) support Boot App Instructions.
        // If you are reading this because it's not working, check the Bootloader Version!
        HAL::WritePinOnWarmReset( _pin, terminate, true );
        // I'll be back
        _isSet = state;
    }
    else
    {
        // Leave the pin alone.
    }
}
