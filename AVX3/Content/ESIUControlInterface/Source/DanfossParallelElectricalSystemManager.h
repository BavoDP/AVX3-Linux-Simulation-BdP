/// Manages the state of a Danfoss electrical system
///

#pragma once

// Includes
#include <stdint.h>

#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Utilities/FallingEdgeDelayFilter.h"

#include "DanfossElectricalSystemManager.h"
#include "PulsedOutput.h"

// Types
namespace AVX3
{
class DanfossParallelElectricalSystemManager : public DanfossElectricalSystemManager
{
public:

    DanfossParallelElectricalSystemManager();
    ~DanfossParallelElectricalSystemManager() = default;

    /// @see ElectricalSystemManager::DCLinkStatus
    ///
    HamJet::Types::HJTypes::OperationalStatus DCLinkStatus() const override;

    /// @see ElectricalSystemManager::HouseLoadStatus
    /// Parallel Hybrids (Aria-like): Not Fitted
    ///
    HamJet::Types::HJTypes::OperationalStatus HouseLoadStatus() const override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    /// @see ElectricalSystemManager::GensetEngineStatus
    /// Parallel Hybrids (Aria-like): Not Fitted
    ///
    HamJet::Types::HJTypes::OperationalStatus GensetEngineStatus() const override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    /// @see ElectricalSystemManager::GensetInverterStatus
    /// Parallel Hybrids (Aria-like): Not Fitted
    ///
    HamJet::Types::HJTypes::OperationalStatus GensetInverterStatus() const override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    /// @see ElectricalSystemManager::SwitchboardAvailability
    ///
    HamJet::Types::HJTypes::Discrete SwitchboardAvailability() const override;

    /// @see ElectricalSystemManager::GensetAvailability
    /// Parallel Hybrids (Aria-like): Not Fitted
    ///
    HamJet::Types::HJTypes::Discrete GensetAvailability() const override { return HamJet::Types::HJTypes::Discrete::NotFitted; }

    /// @see ElectricalSystemManager::GensetWarmUpStatus
    /// Parallel Hybrids (Aria-like): Not Fitted
    ///
    HamJet::Types::HJTypes::Discrete GensetWarmUpStatus() const override
    {
        return HamJet::Types::HJTypes::Discrete::NotFitted;
    }

    /// @see ElectricalSystemManager::AvailableElectricMachineModes
    ///
    HamJet::Types::HJTypes::ElectricMachineModeFlags AvailableElectricMachineModes( HamJet::Types::HJTypes::PropulsionLineLocation location ) override;

    /// @see ElectricalSystemManager::PowerplantIsRequired
    ///
    bool PowerplantIsRequired() const override;

    /// @see ElectricalSystemManager::HandleElectricMachineModeOutputUpdated
    ///
    void HandleElectricMachineModeOutputUpdated( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                 HamJet::Types::HJTypes::ElectricMachineMode currentMode ) override;

    /// ElectricalSystemManagerDiagnostics implementations
    ///
    uint16_t ModuleManualEnableRequestCount() const override { return _moduleManualEnableRequestCount; }
    uint16_t ModuleManualDisableRequestCount() const override { return _moduleManualDisableRequestCount; }

    /// Did a Command or Reset fail because the Energy Storage System failed to connect any Battery String Groups?
    ///
    bool EnergyStorageSystemFailedToConnect() const override { return _powerplantFollowUpTimer.IsExpired(); }

    /// @see ElectricalSystemManager::IsReadyForShoreCharging
    ///
    bool IsReadyForShoreCharging() const override;

protected:
    void TickInstance() override;

    void HandleExitedOperational() override;
    void HandleExitedStopped() override;

    void SetEnableDisableOverride( uint16_t enableRequest, uint16_t disableRequest ) override;
    void ClearEnableDisableOverride() override;

private:

    void SetEnableDisableRequest( uint16_t enableFlag, uint16_t disableFlag );

    HamJet::Types::HJTypes::Discrete PowerPlantIsEnabled();
    void SetRequiredPowerplantState( bool enablePowerplant );

    bool PropulsionPreventingErrorIsPresent( HamJet::Types::HJTypes::PropulsionLineLocation location );

    HamJet::RTE::Utilities::FallingEdgeDelayFilter _enablePowerplant;

    // Counters for the number of times we're written
    // the enable / disable registers with one
    uint16_t _moduleManualEnableRequestCount;
    uint16_t _moduleManualDisableRequestCount;

    bool _enableDisableOverrideActive;

    HamJet::Models::System::PropulsionLineSpecific<bool> _requiresPowerplant;

    using PulseTimeTickCount = uint32_t;
    RepeatingPulsedOutput<PulseTimeTickCount> _enableDisablePulse;
    bool _lastRequiredPowerplantState = false;

    HamJet::RTE::Timing::ExpiryTimer _powerplantFollowUpTimer;

};

}

