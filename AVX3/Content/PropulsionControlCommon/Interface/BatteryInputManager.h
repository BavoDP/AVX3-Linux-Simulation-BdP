/// Class for managing the input power supply.
/// Makes the initial battery input selection, then periodically checks battery voltages
/// and decides when to switch in the case of low voltage.
///
/// Actual implementation is Hardware-version dependent (V1 and V2 have different Hardware).
///
///

#pragma once

#include "HJTypes/Types.h"
#include "HJDataUtilities/Convert.h"
#include "HJHAL/HAL.h"
#include "RateLimitedSender.h"


namespace AVX3
{
    class BatteryInputManager
    {
    public:

        /// Initialise the BatteryInputManager.
        ///
        /// Actual implementation is Hardware-version dependent (V1 and V2 have different Hardware).
        ///
        static void Init();

        /// Re-select the initial battery input when the SystemModel is updated (as this may
        /// mean that the local Propulsion-Line location has changed).
        ///
        /// Actual implementation is Hardware-version dependent (V1 and V2 have different Hardware).
        ///
        /// @attribute Handler(SystemModelUpdated, Function)
        ///
        static void HandleSystemModelUpdated();

        /// Checks whether or not the battery needs to be switched, and sends the
        /// 'SupplyStatus' message.
        ///
        /// Actual implementation is Hardware-version dependent (V1 and V2 have different Hardware).
        ///
        /// @attribute Handler(PowerInValuesUpdated, Function)
        /// @attribute Handler(SystemPowerStateUpdated, Function)
        ///
        static void MonitorBatteryInput( bool updateNow );

        /// Low voltage threshold at which the battery switch occurs
        /// This needs to be initialized in the header because we use it in the static initialization
        /// of VoltageReadings so must be initialized by then
        ///
        static constexpr auto BatterySwitchThreshold = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 18 );

        /// Diagnostic Functions
        ///
        static bool BatteryAHasFault();
        static bool BatteryBHasFault();
        static bool BatteryAIsSelected();
        static bool BatteryAIsPreferred();
        static uint32_t BatteryAFaultCount();
        static uint32_t BatteryBFaultCount();

    protected:

        static const bool _Trace = false;

        enum BatteryID
        {
            BatteryA,
            BatteryB,
            Invalid
        };

        struct BatteryStatus
        {
            bool HasFault;
            uint8_t FaultCount;
            uint32_t RecoveryCount;
            HamJet::Types::HJTypes::Voltage MeasuredVoltage;
        };

        static BatteryStatus _batteryStatus[2];

        /// Private constructor as this is a static class
        BatteryInputManager() = delete;

        /// Write an OutputPin, retrying 5 times with 500 us delays if the write fails.
        /// Dictionary definition of pertinacious: "Holding tenaciously to a purpose, course of
        /// action, or opinion; resolute. Extremely or objectionably persistent"
        /// NOTE - This method *could* live in HAL, but since it involves blocking we don't want
        /// to encourage its use as normal behaviour, so it is defined here where it is really needed.
        /// Return true if write is successfull.
        static bool WritePinPertinacious( HamJet::Drivers::HWMap::OutputPin pin, bool active, bool senseAware );

        static BatteryID _selectedBattery;

        static RateLimitedSender _supplyStateSender;

        static BatteryID _preferredBattery;

    };

}
