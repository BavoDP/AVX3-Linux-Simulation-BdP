/// Manages the state of the energy storage system
///

#pragma once

// Includes
#include <stdint.h>

#include "ResetRequest.h"
#include "ExternalSystemInterface.h"
#include "HJTypes/Types.h"

// Types
namespace AVX3
{
    class EnergyStorageSystemManagerDiagnostics
    {
    public:
        virtual ~EnergyStorageSystemManagerDiagnostics() = default;

        /// Returns the time remaining to charge the battery to the User Full SOC at the current charge power. Returns OutOfRangeHigh
        /// if the battery is charging.
        ///
        virtual HamJet::Types::HJTypes::TimeIntervalSuperHighShortish TimeToFullCharge() const { return HamJet::Types::HJTypes::TimeIntervalSuperHighShortish::NotFitted; }

        /// The state of charge as reported by the ESS
        ///
        virtual HamJet::Types::HJTypes::Signal StateOfCharge() const { return HamJet::Types::HJTypes::Signal::NotFitted; }
    };

    static EnergyStorageSystemManagerDiagnostics DefaultEnergyStorageSystemManagerDiagnostics;

    class BatteryStringCycler;

class EnergyStorageSystemManager : public EnergyStorageSystemManagerDiagnostics
{
public:
    static constexpr uint32_t ExpectedTickRate = 100;

    /// The interface used for communicating with the External System
    ///
    virtual ExternalSystemInterface ExternalCommunicationInterface() const = 0;

    /// The Scope of the EnergyStorage System managed by this manager
    ///
    virtual HamJet::Types::HJTypes::ElectricalSystemScope Scope() const = 0;

    /// The current state of the ESS. Returns Discrete::On if any strings are connected.
    ///
    virtual HamJet::Types::HJTypes::Discrete ConnectionState() const = 0;

    /// The estimated state of charge as reported by the ESS. Reported as a *User Facing SoC*, i.e., scaled so that the
    /// battery strings are limited to operate within the range defined by the battery limit parameters.
    ///
    virtual HamJet::Types::HJTypes::Signal StateOfCharge() const = 0;

    /// Returns the instantaneous power being discharged from the battery. Positive indicates power into the DC-Link,
    /// negative indicates power into the battery.
    ///
    virtual HamJet::Types::HJTypes::PowerUltraHighBipolar Power() const = 0;

    /// The high-level status of the Energy Storage System
    ///
    virtual HamJet::Types::HJTypes::EnergyStorageSystemStatus Status() const = 0;

    /// Returns the time remaining on the battery system at the current discharge power.
    /// Returns OutOfRangeHigh if the battery is charging.
    ///
    virtual HamJet::Types::HJTypes::TimeIntervalSuperHighShortish TimeRemainingAtCurrentDischargePower() const = 0;

    /// Returns the estimated available energy for discharge by the ESS. The returned energy value is a *User Facing*
    /// unit, as we assume each battery string is only discharged down to the lower battery limit.
    ///
    virtual HamJet::Types::HJTypes::Energy AvailableEnergy() const = 0;

    /// Returns true if any element within the ESS is in a fault state
    /// This may include sub-systems such as the battery strings, controllers and battery stacks.
    /// The presence of a fault does not necessarily indicate that the ability of the ESS to provide energy is compromised.
    ///
    virtual bool EnergyStorageSystemHasFault() const = 0;

    /// Returns true if any of (DischargePower, StateOfCharge, Status) are Dysfunctional or !InRange.
    /// This is used to trigger AlarmBatteryStatusLost. Currently it is only implemented for vessels with an XCP ESS.
    ///
    virtual bool StatusIsDysfunctional() const { return false; }

    /// Handle a reset request
    /// Returns true if the request was handled
    ///
    virtual bool HandleResetRequest( const ResetRequest& request ) { return false; }

    /// Tick the EnergyStorageSystemManager at 100ms.
    /// Used to calculate values that are updated periodically, e.g., filtered quantities for display.
    ///
    virtual void Tick() { }

    /// Returns true if there is communication to at least one Battery System Controller.
    /// Will return true even if redundancy has been lost, and even if the BSC has timed out (in terms of updating
    /// heartbeat registers or similar), as long as we detect working communications to at least one controller
    ///
    virtual bool HasCommsToAnyBatterySystemController() const = 0;


    /// Return true if the Battery String referred to by the cycler has SOC below the "flat" limit
    ///
    virtual bool BatteryStringIsFlat( uint32_t batteryStringIndex ) const { return false; }

    /// Return true if the Battery String referred to by the cycler has SOC below the "dead flat" limit
    ///
    virtual bool BatteryStringIsDeadFlat( uint32_t batteryStringIndex ) const { return false; }

    /// Return true if any of the any connected Battery String has SOC at or below the "flat" limit
    ///
    virtual bool AnyConnectedBatteryStringIsFlat() const { return false; }

    /// Return true if any of the any connected Battery String has SOC at or below the "dead flat" limit
    ///
    virtual bool AnyConnectedBatteryStringIsDeadFlat() const { return false; }

    /// Return true if any of the any connected Battery String has SOC at or above the "full" limit
    /// Returns true if no strings are connected!
    ///
    virtual bool AllConnectedBatteryStringsAreFull() const { return false; }

    /// Return true if any of the Battery String in the specified Battery String Group has
    /// SOC at or below the "dead flat" limit
    ///
    virtual bool AnyBatteryStringInGroupIsDeadFlat( uint32_t batteryStringGroupIndex ) const { return false; }
};

}

