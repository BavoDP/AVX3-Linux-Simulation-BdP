/// Manages the state of the energy storage system
///

#pragma once

// Includes

#include <optional>

#include "HJTypes/Types.h"
#include "EnergyStorageSystemManager.h"
#include "HamRTime/Utilities/ExponentialMovingAverageFilter.h"

// Forward Declarations
namespace HamJet::Models::System::CorvusESS {
    class BatterySystemController;
}


// Types
namespace AVX3
{

class CorvusEnergyStorageSystemManager : public EnergyStorageSystemManager
{
public:

    CorvusEnergyStorageSystemManager();

    ExternalSystemInterface ExternalCommunicationInterface() const override
    {
        return ExternalSystemInterface::Ethernet;
    }

    /// The Scope of the EnergyStorage System managed by this manager
    ///
    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const override;

    HamJet::Types::HJTypes::Discrete ConnectionState() const override;

    HamJet::Types::HJTypes::Signal StateOfCharge() const override;

    HamJet::Types::HJTypes::PowerUltraHighBipolar Power() const override;

    HamJet::Types::HJTypes::EnergyStorageSystemStatus Status() const override;

    /// The Corvus system only reports data for each BatteryStringGroup. This implementation returns the minimum time
    /// remaining amongst all BatteryStringGroups.
    ///
    HamJet::Types::HJTypes::TimeIntervalSuperHighShortish TimeRemainingAtCurrentDischargePower() const override;

    /// The Corvus system only reports data for each BatteryStringGroup. This implementation returns the maximum time
    /// remaining amongst all BatteryStringGroups.
    ///
    HamJet::Types::HJTypes::TimeIntervalSuperHighShortish TimeToFullCharge() const override;

    HamJet::Types::HJTypes::Energy AvailableEnergy() const override;

    bool EnergyStorageSystemHasFault() const override;

    /// Handle an Electrical System Reset
    /// Returns true if the request was handled
    ///
    bool HandleResetRequest( const ResetRequest& request ) override;

    void Tick() override;

    bool HasCommsToAnyBatterySystemController() const override;

    bool BatteryStringIsFlat( uint32_t batteryStringIndex ) const override;

    bool BatteryStringIsDeadFlat( uint32_t batteryStringIndex ) const override;

    bool AnyConnectedBatteryStringIsFlat() const override;

    bool AnyConnectedBatteryStringIsDeadFlat() const override;

    bool AllConnectedBatteryStringsAreFull() const override;

    bool AnyBatteryStringInGroupIsDeadFlat( uint32_t batteryStringGroupIndex ) const override;

protected:
    /// Returns the power, in Watts, into the DC-Link from the specified BatteryStringGroup. Or returns nullopt if the power is unavailable.
    ///
    virtual std::optional<float> BatteryStringGroupPower( const HamJet::Models::System::CorvusESS::BatterySystemController& bsc ) const = 0;

private:
    /// Returns the total averaged power out of the battery system.
    /// The returned value is also gated on the most recently reported value being InRange, returns Error otherwise.
    ///
    HamJet::Types::HJTypes::PowerUltraHighBipolar AveragePower() const;

    HamJet::Types::HJTypes::PowerUltraHighBipolar _currentPower;
    HamJet::RTE::Utilities::I16ExponentialMovingAverageFilter _averagedPower;
};

}

