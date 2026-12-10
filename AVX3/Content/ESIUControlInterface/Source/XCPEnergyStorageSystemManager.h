/// Manages the state of the energy storage system
///

#pragma once

// Includes

#include "HJTypes/Types.h"
#include "EnergyStorageSystemManager.h"
#include "CorvusESSModelManager.h"

// Types
namespace AVX3
{

class XCPEnergyStorageSystemManager : public EnergyStorageSystemManager
{
public:

    XCPEnergyStorageSystemManager() = default;

    ExternalSystemInterface ExternalCommunicationInterface() const override
    {
        return ExternalSystemInterface::CAN_NMEA_A;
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
    HamJet::Types::HJTypes::TimeIntervalSuperHighShortish TimeRemainingAtCurrentDischargePower() const override
    {
        // Range information is currently unsupported for XCP. We do not have Available Charge Energy available in XC Protocol.
        // We *could* accept this information (or Time Remaining directly) from a third party, if we needed to.
        return HamJet::Types::HJTypes::TimeIntervalSuperHighShortish::NotFitted;
    }

    /// The Corvus system only reports data for each BatteryStringGroup. This implementation returns the maximum time
    /// remaining amongst all BatteryStringGroups.
    ///
    HamJet::Types::HJTypes::TimeIntervalSuperHighShortish TimeToFullCharge() const override
    {
        // Not currently available in XC Protocol.
        // We *could* accept this information (or Time Remaining directly) from a third party, if we needed to.
        return HamJet::Types::HJTypes::TimeIntervalSuperHighShortish::NotFitted;
    }

    HamJet::Types::HJTypes::Energy AvailableEnergy() const override
    {
        // Not currently available in XC Protocol.
        return HamJet::Types::HJTypes::Energy::NotFitted;
    }

    bool EnergyStorageSystemHasFault() const override
    {
        // PENDING - Hook up to relevant XC Electrical System Faults
        return false;
    }

    bool StatusIsDysfunctional() const override;

    bool HasCommsToAnyBatterySystemController() const override;
};

}

