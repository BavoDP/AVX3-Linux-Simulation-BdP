/// Class for managing the input power supply for the AVX Distributor system.
/// Currently does nothing except produce the periodic 'SupplyStatus' message.
/// Leaves all power supply control up to the Hardware. This may change later...
///

#pragma once

#include "BatteryInputManager.h"


namespace AVX3
{
    class CCUBatteryInputManager : public BatteryInputManager
    {
    public:
        /// Monitors the status of the batteries and sends the 'SupplyStatus' message.
        ///
        static void MonitorBatteryInput( bool updateNow );

    private:

        /// Private constructor as this is a static class
        CCUBatteryInputManager() = delete;
    };

}
