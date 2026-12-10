/// Class for managing the system power.
/// Monitors the required inputs and publishes the system power state
///
/// @file SystemPowerManager.h
/// @date 25/01/2019
///

#ifndef __SYSTEMPOWERMANAGER__
#define __SYSTEMPOWERMANAGER__

#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "HamRTime/Utilities/ChangeDetection.h"

namespace AVX3
{
    using PowerStateChangeDetector = HamJet::RTE::Utilities::ChangeDetector2<HamJet::Types::HJTypes::Discrete,
                                                                             HamJet::Types::HJTypes::Discrete>;

    class SystemPowerManager
    {
    public:

        static void Init( HamJet::Drivers::HWMap::InputPin keySwitchPin,
                          HamJet::Drivers::HWMap::InputPin localPowerOverridePin, 
                          HamJet::Drivers::HWMap::OutputPin powerEnablePin,
                          HamJet::Drivers::HWMap::OutputPin sysPowerOnPin );

        /// Checks the input(s) determining system power state
        ///
        /// @attribute Handler(CommandTick, 100)
        ///
        static void MonitorSystemPowerState();

        // Key Switch State
        static HamJet::Types::HJTypes::Discrete KeySwitch();

        // Local Override State
        static HamJet::Types::HJTypes::Discrete LocalPowerOverride();

    private:

        /// Private constructor as this is a static class
        SystemPowerManager() = delete;

        /// Indicate, to any handlers, that the system power state have been updated
        ///
        /// @attribute Trigger(SystemPowerStateUpdated, Function)
        ///
        static void SystemPowerStateUpdated( bool updateNow );

        // Reads the input pin and updates the input state
        static void ReadInputState( HamJet::Drivers::HWMap::InputPin inputPin,
                                    HamJet::Types::HJTypes::Discrete& inputState );

        static PowerStateChangeDetector _systemPowerStateChangeDetector;

        static HamJet::Drivers::HWMap::InputPin _keySwitchPin;
        static HamJet::Drivers::HWMap::InputPin _localPowerOverridePin;
        static HamJet::Drivers::HWMap::OutputPin _powerEnablePin;
        static HamJet::Drivers::HWMap::OutputPin _sysPowerOnPin;

        static HamJet::Types::HJTypes::Discrete _keySwitch;
        static HamJet::Types::HJTypes::Discrete _localPowerOverride;
    };

} // namespace AVX3

#endif //__SYSTEMPOWERMANAGER__
