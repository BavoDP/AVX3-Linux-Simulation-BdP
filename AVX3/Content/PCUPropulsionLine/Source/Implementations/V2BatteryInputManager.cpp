/// Class for managing the input power supply.
/// Makes the initial battery input selection, then periodically checks battery voltages
/// and decides when to switch in the case of low voltage.
///
/// Based on PCU common Battery Input Manager.
///
///

// Includes
#include "V2BatteryInputManager.h"

#include "PCUmainPowerMonitor.h"
#include "SystemPowerManager.h"
#include "MuxManager.h"

#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "Generated/HWMap.h"


using namespace AVX3;
using namespace HamJet::Drivers;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;

bool V2BatteryInputManager::_hardwareAutoSelect = false;
// Class Implementation

void BatteryInputManager::Init()
{
    V2BatteryInputManager::Init();
}

void BatteryInputManager::HandleSystemModelUpdated()
{
    // Nothing to do!
}

void BatteryInputManager::MonitorBatteryInput( bool updateNow )
{
    V2BatteryInputManager::MonitorBatteryInput( updateNow );
}


void V2BatteryInputManager::Init()
{
    // First, ensure the automagic Hardware selection is ENABLED...
    _hardwareAutoSelect = WritePinPertinacious( HWMap::OutputPWR_SW_OVRD, false, true );

    ReadSelectedBatteryInput();
}


void V2BatteryInputManager::MonitorBatteryInput( bool updateNow )
{
    if ( !MuxManager::HaveMux() )
    {
        // We don't have the Mux - can't monitor.
        return;
    }

    // Send the SupplyStatus whenever we have the Mux
    Discrete batteryAOK = PCUmainPowerMonitor::PowerInA24VOK();
    Discrete batteryBOK = PCUmainPowerMonitor::PowerInB24VOK();

    Voltage measuredVoltageA = PCUmainPowerMonitor::PowerInA24V();
    Voltage measuredVoltageB = PCUmainPowerMonitor::PowerInB24V();

    Trace::WriteLineIf( _Trace, "Voltages %u %u Has Fault %d %d",
            measuredVoltageA.BaseValue(), measuredVoltageB.BaseValue(),
            batteryAOK != Discrete::On, batteryBOK != Discrete::On );

    // This version does not count the number of faults so they are set to 0
    SupplyStatus msg( measuredVoltageA, measuredVoltageB, batteryAOK, batteryBOK,
                      SystemPowerManager::KeySwitch(), SystemPowerManager::LocalPowerOverride(),
                      0, 0 );

    // PENDING - For now, just send every second and on system power state change. In the future we may want to
    // send at a higher rate if the voltage changed above some threshold.
    // NOTE that this message rate depends on how often this handler is called.
    // For now this is called every 250ms.
    _supplyStateSender.Send( &msg, updateNow );
}

void V2BatteryInputManager::CheckBatterySwitchingCondition( bool updateFromA )
{
    ReadSelectedBatteryInput();

    static bool switchControlAIsFaulty = false;
    static bool switchControlBIsFaulty = false;
    if ( updateFromA )
    {
        // NOTE: Error and NotFitted are considered as OK.
        switchControlAIsFaulty = ( PCUmainPowerMonitor::Power5VIAOK() == Discrete::Off );
    }
    else
    {
        switchControlBIsFaulty = ( PCUmainPowerMonitor::Power5VIBOK() == Discrete::Off );
    }

    // At least one hardware control failed. Software to rescue NOW!
    if ( switchControlAIsFaulty || switchControlBIsFaulty )
    {
        bool needToSwitch = ( ( switchControlAIsFaulty && ( _selectedBattery == BatteryID::BatteryA ) ) ||
                              ( switchControlBIsFaulty && ( _selectedBattery == BatteryID::BatteryB ) ) );
        if ( needToSwitch )
        {
            // Switch to the other side.
            _selectedBattery = ( _selectedBattery == BatteryID::BatteryA ) ?
                BatteryID::BatteryB :
                BatteryID::BatteryA;
            // PENDING - Do we need to tell anyone that we switched?
            SwitchToSelectedBattery();
        }
    }
    // Hardware controls are all good. Release control if not already.
    else if ( !_hardwareAutoSelect )
    {
        _hardwareAutoSelect = WritePinPertinacious( HWMap::OutputPWR_SW_OVRD, false, true );
    }
    else
    {
        // All is well.
    }
}

void V2BatteryInputManager::ReadSelectedBatteryInput()
{
    bool isOnB = false;
    if ( HAL::ReadPin( HWMap::InputPWR_SW_MON, isOnB, true ) )
    {
        _selectedBattery = isOnB ? BatteryID::BatteryB : BatteryID::BatteryA;
    }
}

void V2BatteryInputManager::SwitchToSelectedBattery()
{
    Trace::WriteLineIf( _Trace, "Switching to battery %d", _selectedBattery );

    // Note that the switching will only happen if the node has control of the Mux

    // First, override the automagic Hardware selection...
    _hardwareAutoSelect = !WritePinPertinacious( HWMap::OutputPWR_SW_OVRD, true, true );
    // Now select the battery...
    if (_selectedBattery == BatteryID::BatteryA)
    {
        WritePinPertinacious( HWMap::OutputPWR_SW_TO_B, false, true );
    }
    else if (_selectedBattery == BatteryID::BatteryB)
    {
        WritePinPertinacious( HWMap::OutputPWR_SW_TO_B, true, true );
    }
    else
    {
         // Can never happen, except it does in Simulation in a race with the HWEmulator
    }
}
