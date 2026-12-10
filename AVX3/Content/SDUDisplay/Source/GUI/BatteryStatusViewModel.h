/// Class that models battery state of charge and charging state for display on the GUI
///

#pragma once

// Includes
#include "GUI/ViewModel.h"
#include "GUI/GUIAttribute.h"
#include "HJTypes/Types.h"

#include "AVX3SystemModel/SystemConstraints.h"
#include "HJDataUtilities/String.h"

// Defines

// Types

namespace AVX3 {

// PENDING - Needs to be kept aligned with
// BatteryStatus in SDUQTGUI Types.h
enum class BatteryStatus : uint8_t
{
    Unknown = 0,
    Disconnected,
    Discharging,
    Charging,
    NotFitted,
    Count
};

    // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
// PENDING - Needs to be kept aligned with
// PowerSupplyStatus in SDUQTGUI Types.h
enum class PowerSupplyStatus : uint8_t
{
    None = 0,
    GensetCharging,
    EngineCharging,
    ShoreCharging,
    Count
};

    // PENDING: If you are touching this file, might as well move this enum class to SDUDisplay/Source/GUI/Types.h
// PENDING - Needs to be kept aligned with
// ShoreChargingState in SDUQTGUI Types.h
enum class ShoreChargingState : uint8_t
{
    NotFitted = 0,
    PlugNotConnected,
    SignalToConnectPlug,
    ConnectedWithPermissionToCharge,
    StartCharging,
    Charging,
    StopCharging,
    SignalToRemovePlug,
    ChargingWarning,
    ChargingFault,
    Count
};

class BatteryStatusViewModel : public ViewModel
{
public:

    // PENDING - Needs to be kept aligned with
    // BatteryCharge in SDUQTGUI Types.h
    enum class BatteryCharge : uint8_t
    {
        Unknown = 0,
        High,
        Medium,
        Low,
        Count
    };

    /// Constructor
    ///
    BatteryStatusViewModel();
    explicit BatteryStatusViewModel( uint32_t index );

    /// @see ViewModel::Refresh
    ///
    void Refresh() override;

    /// Set the state of the BatteryIsFitted attribute
    ///
    bool SetBatteryIsFitted( bool isFitted );

    /// Set the state of the ChargeLevel attribute
    ///
    bool SetChargeLevel( HamJet::Types::HJTypes::BatteryChargeLevel value );

    /// Set the state of the ChargePercentage attribute - the aggregated vessel-wide
    /// battery charge percentage
    ///
    bool SetChargePercentage( HamJet::Types::HJTypes::PercentageShorter value );

    /// Set the state of the DischargePower attribute
    /// Positive discharge power means power out of battery
    ///
    bool SetDischargePower( HamJet::Types::HJTypes::PowerUltraHighBipolar value );

    /// Set the state of the TimeToFullCharge attribute
    ///
    bool SetTimeToFullCharge( HamJet::Types::HJTypes::TimeIntervalSuperHighShortisher value );

    /// This sets status of the battery whether it is online/offline/charging,
    /// charging including shore charging, engine and genset charging
    ///
    bool SetBatteryStatus( BatteryStatus batteryStatus );

    /// Set the state of the PowerSupplyStatus attribute
    /// Sets whether power is supplied from Genset/Engine/ShoreCharging
    ///
    bool SetPowerSupplyStatus( PowerSupplyStatus powerSupply );

    /// Set the state of the ShoreChargingState attribute
    ///
    bool SetShoreChargingState( HamJet::Types::HJTypes::ShoreChargingChargeState chargeState );

    bool SetHasFault( bool value );

private:
    // Name is populated on construction
    static constexpr char _Name[] = "batterystatus";
    static constexpr uint32_t _MaximumEnergyStorageSystems  = 2;
    BatteryStatusViewModel( const char* pname );

    // The attributes of this ViewModel
    GUIAttribute<bool> _isFitted;
    GUIAttribute<uint8_t> _chargeLevel;
    GUIAttribute<uint8_t> _chargePercentage;
    GUIAttribute<int32_t> _dischargePower;
    GUIAttribute<BatteryStatus> _batteryStatus;
    GUIAttribute<PowerSupplyStatus> _powerSupplyStatus;
    GUIAttribute<ShoreChargingState> _shoreChargingState;
    GUIAttribute<bool> _hasFault;

    // String is of the form "HH hr MM min"
    static constexpr uint32_t _MaxTimeStringLength = HamJet::Data::Utilities::String::MaximumLength(
        // OOR:
        "-",
        // %2d min:
        "59 min",
        // %d hr %2d min (TimeIntervalSuperHighCoarse Maximum = 240,000 seconds, 66 Hours):
        "66 hr 59 min"
    );
    char _timeToFullChargeString[_MaxTimeStringLength];
    GUIAttribute<const char*> _timeToFullCharge;
};
}
