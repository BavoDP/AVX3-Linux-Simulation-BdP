/// Class for managing the input power supply for the AVX Distributor system.
/// Currently does nothing except produce the periodic 'SupplyStatus' message.
/// Leaves all power supply control up to the Hardware. This may change later...

// Includes
#include "CCUBatteryInputManager.h"

#include "CCUmainPowerMonitor.h"
#include "SystemPowerManager.h"
#include "MuxManager.h"

#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Diagnostics/Debug.h"


using namespace AVX3;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::RTE::Diagnostics;

// Class Implementation

void BatteryInputManager::Init()
{
    // Nothing to do!
}

void BatteryInputManager::HandleSystemModelUpdated()
{
    // Nothing to do!
}

void BatteryInputManager::MonitorBatteryInput( bool updateNow )
{
    CCUBatteryInputManager::MonitorBatteryInput( updateNow );
}

void CCUBatteryInputManager::MonitorBatteryInput( bool updateNow )
{
    if ( !MuxManager::HaveMux() )
    {
        // We don't have the Mux - can't monitor.
        return;
    }

    // Send the SupplyStatus whenever we have the Mux
    Discrete batteryAOK = CCUmainPowerMonitor::PowerInAVOK();
    Discrete batteryBOK = CCUmainPowerMonitor::PowerInBVOK();

    Voltage measuredVoltageA = CCUmainPowerMonitor::PowerInAV();
    Voltage measuredVoltageB = CCUmainPowerMonitor::PowerInBV();

    Trace::WriteLineIf( _Trace, "Voltages %u %u Has Fault %d %d",
            measuredVoltageA.BaseValue(), measuredVoltageB.BaseValue(),
            batteryAOK != Discrete::On, batteryBOK != Discrete::On );

    // This version does not count the number of faults so they are set to 0
    SupplyStatus msg( measuredVoltageA, measuredVoltageB, batteryAOK, batteryBOK,
                      SystemPowerManager::KeySwitch(), Discrete::NotFitted, 0, 0 );

    // NOTE that this message rate depends on how often this handler is called and when system power state change.
    // For now this is called every 500ms.
    _supplyStateSender.Send( &msg, updateNow );
}
