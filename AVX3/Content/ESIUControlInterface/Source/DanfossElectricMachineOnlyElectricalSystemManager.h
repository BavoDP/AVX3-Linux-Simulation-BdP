/// Manages the state of a Danfoss electrical system, where only an Electric Machine interface is actually needed.
/// At present, just a very thin layer over the default base Danfoss Electrical System Manager.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "DanfossElectricalSystemManager.h"

// Types
namespace AVX3
{
    class DanfossElectricMachineOnlyElectricalSystemManager : public DanfossElectricalSystemManager
    {
    public:

        DanfossElectricMachineOnlyElectricalSystemManager() = default;
        ~DanfossElectricMachineOnlyElectricalSystemManager() = default;

        /// @see ElectricalSystemManager::DCLinkStatus
        /// Electric Machine Only: Not Fitted
        ///
        HamJet::Types::HJTypes::OperationalStatus DCLinkStatus() const override { return HamJet::Types::HJTypes::OperationalStatus::NotFitted; }

        /// @see ElectricalSystemManager::HouseLoadStatus
        /// Electric Machine Only: Not Fitted
        ///
        HamJet::Types::HJTypes::OperationalStatus HouseLoadStatus() const override
        {
            return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
        }

        /// @see ElectricalSystemManager::GensetEngineStatus
        /// Electric Machine Only: Not Fitted
        ///
        HamJet::Types::HJTypes::OperationalStatus GensetEngineStatus() const override
        {
            return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
        }

        /// @see ElectricalSystemManager::GensetInverterStatus
        /// Electric Machine Only: Not Fitted
        ///
        HamJet::Types::HJTypes::OperationalStatus GensetInverterStatus() const override
        {
            return HamJet::Types::HJTypes::OperationalStatus::NotFitted;
        }

        /// @see ElectricalSystemManager::SwitchboardAvailability
        /// Electric Machine Only: Not Fitted
        ///
        HamJet::Types::HJTypes::Discrete SwitchboardAvailability() const override { return HamJet::Types::HJTypes::Discrete::NotFitted; }

        /// @see ElectricalSystemManager::GensetAvailability
        /// Electric Machine Only: Not Fitted
        ///
        HamJet::Types::HJTypes::Discrete GensetAvailability() const override { return HamJet::Types::HJTypes::Discrete::NotFitted; }

        /// @see ElectricalSystemManager::StartStopStatus
        /// Electric Machine Only: Not Fitted
        ///
        HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus StartStopStatus() const override
        {
            return HamJet::Types::AVX3Types::ElectricalSystemStartStopStatus::NotFitted;
        }

        /// @see ElectricalSystemManager::IsReadyForShoreCharging
        /// Electric Machine Only: Not supported
        ///
        bool IsReadyForShoreCharging() const override { return false; }

        /// @see ElectricalSystemManager::GensetWarmUpStatus
        /// Electric Machine Only: Not Fitted
        ///
        HamJet::Types::HJTypes::Discrete GensetWarmUpStatus() const override
        {
            return HamJet::Types::HJTypes::Discrete::NotFitted;
        }
    };

}

