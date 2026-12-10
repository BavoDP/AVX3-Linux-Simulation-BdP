/// HJ ECS electrical system manager.
///

#pragma once

#include "ElectricalSystemManager.h"
#include "HJECSModelManager.h"

namespace AVX3
{
class HJECSElectricalSystemManager : public ElectricalSystemManager
{
public:
    HJECSElectricalSystemManager() = default;
    ~HJECSElectricalSystemManager() override = default;

    void Tick() override {}

    bool ECSTimeout() const override
    {
        return HJECSModelManager::Exists() && HJECSModelManager::Instance().HasTimeoutFault();
    }

    ExternalSystemInterface ExternalCommunicationInterface() const override
    {
        return ExternalSystemInterface::Ethernet;
    }

    HamJet::Types::HJTypes::OperationalStatus DCLinkStatus() const override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    bool ExpectNominalDCLinkVoltage() const override { return false; }

    HamJet::Types::HJTypes::OperationalStatus HouseLoadStatus() const override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    HamJet::Types::HJTypes::OperationalStatus GensetEngineStatus() const override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    HamJet::Types::HJTypes::OperationalStatus GensetInverterStatus() const override
    {
        return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
    }

    HamJet::Types::HJTypes::Discrete SwitchboardAvailability() const override
    {
        return HamJet::Types::HJTypes::Discrete::NotFitted;
    }

    HamJet::Types::HJTypes::Discrete GensetAvailability() const override
    {
        return HamJet::Types::HJTypes::Discrete::NotFitted;
    }

    HamJet::Types::HJTypes::Discrete EnergyStorageSystemStatus() const override
    {
        return HamJet::Types::HJTypes::Discrete::NotFitted;
    }

    HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus StartStopStatus() const override
    {
        return HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus::NotFitted;
    }

    HamJet::Types::HJTypes::Discrete GensetWarmUpStatus() const override
    {
        return HamJet::Types::HJTypes::Discrete::NotFitted;
    }

    HamJet::Types::HJTypes::ElectricalSystemScope Scope() const override
    {
        return HJECSModelManager::Exists() ? HJECSModelManager::Instance().Scope() : HamJet::Types::HJTypes::ElectricalSystemScope::Unknown;
    }

    void HandleOperatingConditionSTMStateChanged( const OperatingConditionSTM* psignallingSTM,
                                                  OperatingConditionSTM::State previous,
                                                  OperatingConditionSTM::State current ) override {}

    void HandleElectricMachineModeOutputUpdated( HamJet::Types::HJTypes::PropulsionLineLocation location,
                                                 HamJet::Types::HJTypes::ElectricMachineMode currentMode ) override {}

    HamJet::Types::HJTypes::ElectricMachineModeFlags AvailableElectricMachineModes( HamJet::Types::HJTypes::PropulsionLineLocation location ) override
    {
        return { HamJet::Types::HJTypes::ElectricMachineMode::Off };
    }

    HamJet::Types::HJTypes::VoltageVeryHigh DCLinkVoltage() const override
    {
        return HamJet::Types::HJTypes::VoltageVeryHigh::NotFitted;
    }

    bool IsReadyForShoreCharging() const override { return false; }

    HamJet::Types::HJTypes::CurrentBipolarUltraHigh ShoreChargingCurrentLimit() const override
    {
        return HamJet::Types::HJTypes::CurrentBipolarUltraHigh::NotFitted;
    }

    HamJet::Types::AVX3Types::ElectricalSystemPowerMode ElectricalSystemPowerModeFeedback() const override
    {
        return HamJet::Types::AVX3Types::ElectricalSystemPowerMode::NotFitted;
    }
};
}
