/// Class for managing the input power supply for the PCU Propulsion-Line v2.
/// Currently does nothing except produce the periodic 'SupplyStatus' message.
/// Leaves all power supply control up to the Hardware. This may change later...
///
///

#pragma once

#include "BatteryInputManager.h"


namespace AVX3
{
    class V2BatteryInputManager : public BatteryInputManager
    {
    public:

        /// Initialise the V2 BatteryInputManager.
        ///
        /// Will do nothing except read which battery the Hardware has chosen.
        ///
        static void Init();

        /// Monitors the status of the batteries and sends the 'SupplyStatus' message.
        ///
        static void MonitorBatteryInput( bool updateNow );

        /// Check the battery switching condition. Switch battery when necessary.
        ///
        static void CheckBatterySwitchingCondition( bool updateFromA );

    private:

        /// Private constructor as this is a static class
        V2BatteryInputManager() = delete;

        /// Simply reads the automagic Hardware selection
        static void ReadSelectedBatteryInput();

        // PENDING:(WLF:) Not currently used - but Should-Just-Work(TM) when required...
        static void SwitchToSelectedBattery();

        static bool _hardwareAutoSelect;
    };

}
