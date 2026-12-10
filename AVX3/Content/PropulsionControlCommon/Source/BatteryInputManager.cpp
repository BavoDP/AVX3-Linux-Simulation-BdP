/// Class for managing the input power supply.
/// Makes the initial battery input selection, then periodically checks battery voltages
/// and decides when to switch in the case of low voltage.
///
/// Actual implementation is Hardware-version dependent (V1 and V2 have different Hardware).
///

// Includes
#include "BatteryInputManager.h"

using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr Voltage BatteryInputManager::BatterySwitchThreshold;

BatteryInputManager::BatteryID BatteryInputManager::_selectedBattery = BatteryID::Invalid;
BatteryInputManager::BatteryID BatteryInputManager::_preferredBattery = BatteryID::Invalid;

RateLimitedSender BatteryInputManager::_supplyStateSender;

BatteryInputManager::BatteryStatus BatteryInputManager::_batteryStatus[2] = {
    {false, 0, 0, Voltage::NotFitted},
    {false, 0, 0, Voltage::NotFitted}
};


/// Write an OutputPin, retrying 5 times with 500 us delays if the write fails.
/// Dictionary definition of pertinacious: "Holding tenaciously to a purpose, course of
/// action, or opinion; resolute. Extremely or objectionably persistent"
/// NOTE - This method *could* live in HAL, but since it involves blocking we don't want
/// to encourage its use as normal behaviour, so it is defined here where it is really needed.
/// Return true if write is successfull.
bool BatteryInputManager::WritePinPertinacious( HWMap::OutputPin pin, bool active, bool senseAware )
{
    uint32_t retries = 5;
    while ( !HAL::WritePin( pin, active, senseAware ) && ( retries-- > 0 ) )
    {
        // Write failed - probably the I2C was busy
        uPDriver::GetInstance()->Delay( 500 );
    }

    return ( retries > 0 );
}

// Diagnostic Functions

bool BatteryInputManager::BatteryAHasFault()
{
    return _batteryStatus[BatteryID::BatteryA].HasFault;
}

bool BatteryInputManager::BatteryBHasFault()
{
    return _batteryStatus[BatteryID::BatteryB].HasFault;
}

bool BatteryInputManager::BatteryAIsSelected()
{
    return _selectedBattery == BatteryID::BatteryA;
}

bool BatteryInputManager::BatteryAIsPreferred()
{
    return _preferredBattery == BatteryID::BatteryA;
}

uint32_t BatteryInputManager::BatteryAFaultCount()
{
    return _batteryStatus[BatteryID::BatteryA].FaultCount;
}

uint32_t BatteryInputManager::BatteryBFaultCount()
{
    return _batteryStatus[BatteryID::BatteryB].FaultCount;
}
