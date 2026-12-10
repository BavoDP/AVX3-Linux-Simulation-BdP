/// Manages the state of an electrical system interfaced over SCP
///

#pragma once

// Includes
#include <stdint.h>

#include "AVX3Protocol/Protocol.h"
#include "AVX3SystemModel/Layout/RemoteController.h"

#include "SystemModelBase/IModelItem.h"

#include "NMEA2000Protocol/Protocol.h"

#include "OperatingConditionSTM.h"
#include "ElectricalSystemManager.h"

// Types
namespace AVX3
{
class XCPElectricalSystemManager : public ElectricalSystemManager
{
public:

    XCPElectricalSystemManager() = default;
    ~XCPElectricalSystemManager() override = default;

    ///
    void Tick() override;

    /// Has the ECS live counter expired (i.e. not been updated for longer than the timeout)
    ///
    /// @return bool  True on expiry
    ///
    bool ECSTimeout() const override;

    ExternalSystemInterface ExternalCommunicationInterface() const override
    {
        return ExternalSystemInterface::CAN_NMEA_A;
    }

    HamJet::Types::HJTypes::ElectricMachineModeFlags AvailableElectricMachineModes( HamJet::Types::HJTypes::PropulsionLineLocation location ) override;

    /// Is the battery connected and the DC-DC Converter running?
    ///
    HamJet::Types::HJTypes::OperationalStatus DCLinkStatus() const override;

    bool ExpectNominalDCLinkVoltage() const override { return false; }

    /// @see ElectricalSystemManager::HouseLoadStatus
    /// XCP: Not Fitted
    ///
    HamJet::Types::HJTypes::OperationalStatus HouseLoadStatus() const override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    /// @see ElectricalSystemManager::GensetEngineStatus
    /// XCP: Not Fitted
    ///
    HamJet::Types::HJTypes::OperationalStatus GensetEngineStatus() const  override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    /// @see ElectricalSystemManager::GensetInverterStatus
    /// XCP: Not Fitted
    ///
    HamJet::Types::HJTypes::OperationalStatus GensetInverterStatus() const  override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    /// @see ElectricalSystemManager::SwitchboardAvailability
    /// XCP: Not Fitted
    ///
    HamJet::Types::HJTypes::Discrete SwitchboardAvailability() const override { return HamJet::Types::HJTypes::Discrete::NotFitted; }

    /// @see ElectricalSystemManager::GensetAvailability
    /// XCP: Not Fitted
    ///
    HamJet::Types::HJTypes::Discrete GensetAvailability() const override { return HamJet::Types::HJTypes::Discrete::NotFitted; }

    /// @see ElectricalSystemManager::EnergyStorageSystemStatus
    /// XCP: Not supported
    ///
    HamJet::Types::HJTypes::Discrete EnergyStorageSystemStatus()  const override { return HamJet::Types::HJTypes::Discrete::NotFitted; }

    /// @see ElectricalSystemManager::StartStopStatus
    /// XCP: Not Fitted
    ///
    HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus StartStopStatus() const override
    {
        return HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus::NotFitted;
    }

    /// @see ElectricalSystemManager::GensetWarmUpStatus
    /// XCP: Not Fitted
    ///
    HamJet::Types::HJTypes::Discrete GensetWarmUpStatus() const override
    {
        return HamJet::Types::HJTypes::Discrete::NotFitted;
    }

    /// The Scope of the Electrical System managed by this manager
    ///
    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const override;

    /// Not currently supported in this implementation (note: this only applies to our own ChargeControllerDirector integration,
    /// third party integrators can add their own Shore Charging that is not accounted for here)
    ///
    HamJet::Types::HJTypes::Discrete InsulationMonitorState() const override;

    /// @see ElectricalSystemManager::IsReadyForShoreCharging
    /// XCP: Not yet supported
    ///
    bool IsReadyForShoreCharging() const override { return false; }

    /// Handler for changes to the Operating Condition to clear any commands on existing Stopped
    ///
    /// @param psignallingSTM    Pointer to the OperatingConditionSTM
    /// @param previous          Previous state of the state machine
    /// @param current           Current (new) state of the state machine
    ///
    ///
    void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                  OperatingConditionSTM::State previous,
                                                  OperatingConditionSTM::State current ) override;

    void HandleElectricMachineModeOutputUpdated( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                 HamJet::Types::HJTypes::ElectricMachineMode currentMode ) override;

    // Not used with the XCP interface - XCPElectricMachineInterface handles the trigger itself
    void HandleElectricalSystemDemandUpdated( HamJet::Models::SystemModels::AVX3::ElectricalSystemController& electricalSystemController,
                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags ) override {};

    HamJet::Types::HJTypes::VoltageVeryHigh DCLinkVoltage() const override
    {
        return HamJet::Types::HJTypes::VoltageVeryHigh::NotFitted;
    }

    HamJet::Types::HJTypes::CurrentBipolarUltraHigh ShoreChargingCurrentLimit() const override
    {
        return HamJet::Types::HJTypes::CurrentBipolarUltraHigh::NotFitted;
    }

    HamJet::Types::AVX3Types::ElectricalSystemPowerMode ElectricalSystemPowerModeFeedback() const override
    {
        return HamJet::Types::AVX3Types::ElectricalSystemPowerMode::NotFitted;
    }

private:

    const bool _Debug = false;

};

}

