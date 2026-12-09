/// The Vessel Power Director is the static owner of a Vessel Power Manager implementation, based on the Vessel Propulsion Type.
/// Is also responsible for aggregating status information from the vessel's
/// Energy Storage System(s) and broadcasting it for the rest of the Remote System to consume.
///

#pragma once

#include "VesselPowerManager.h"
#include "NonHybridVesselPowerManager.h"
#include "ParallelHybridVesselPowerManager.h"
#include "SeriesHybridVesselPowerManager.h"

#include "HJDataUtilities/Builder.h"

namespace AVX3
{
    class VesselPowerDirector
    {
    public:
        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Check if the Peer PowerModeManager is Synchronised with us when it comes to Vessel Power Mode.
        ///
        static bool IsSynchronised();

        /// @attribute Handler(HybridConsoleInputUpdated, Function)
        ///
        /// Handle Hybrid Mode button update.
        /// Used to update the state machine after button press(es) on an SDU Console.
        ///
        static void HandleHybridConsoleInputUpdated( HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(HybridInputUpdated, Function)
        ///
        /// Handle Hybrid Mode button update.
        /// Used to update the state machine after button press(es) on an SDU Display or Associated HMI.
        ///
        static void HandleHybridInputUpdated( HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle Vessel Power Mode Updated (to Synchronise if Standby)
        ///
        /// @attribute Handler(VesselPowerModeUpdated, Function)
        ///
        static void HandleVesselPowerModeUpdated( HamJet::Models::SystemModels::AVX3::RemoteController& remoteController,
                                                  const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(CommandTick, 100)
        ///
        static void Tick();

        static void UpdateAndSendAggregateESSStatus();
        static HamJet::Types::HJTypes::BatteryChargeLevel BatteryStateOfCharge() { return _chargeLevel; }

        // Proxy functions for the Vessel Power Manager accessor interface:
        static bool InAutomatic()
        {
            return _powerManager.Exists() && _powerManager.Get().InAutomatic();
        }

        static HamJet::Types::AVX3Types::VesselPowerMode PowerMode()
        {
            return _powerManager.Exists() ? _powerManager.Get().PowerMode() : HamJet::Types::AVX3Types::VesselPowerMode::Invalid;
        }

        static uint8_t PowerModeSequence()
        {
            return _powerManager.Exists() ? _powerManager.Get().PowerModeSequence() : 0;
        }

        static VesselPowerManager::PowerModeInputAvailability InputsAvailableToOperator()
        {
            return _powerManager.Exists() ? _powerManager.Get().InputsAvailableToOperator() : VesselPowerManager::PowerModeInputAvailability{};
        }

        static bool ConserveEnergyInThreeAxisControl()
        {
            return _powerManager.Exists() ? _powerManager.Get().ConserveEnergyInThreeAxisControl() : false;
        }

        static HamJet::Types::HJTypes::Discrete BatteryDischargeIsAllowed()
        {
            return _powerManager.Exists() ? _powerManager.Get().BatteryDischargeIsAllowed()
                                          : HamJet::Types::HJTypes::Discrete::NotFitted;
        }

        static HamJet::Types::AVX3Types::GensetContributionStrategy GensetContributionDemand()
        {
            return _powerManager.Exists() ? _powerManager.Get().GensetContributionDemand()
                                          : HamJet::Types::AVX3Types::GensetContributionStrategy::NotFitted;
        }

    private:
        static void HandleHybridInputUpdated( HamJet::Models::SystemModels::AVX3::OperatorHMI& operatorHMI,
                                              const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags,
                                              bool isConsoleInput );

        static inline HamJet::Data::Utilities::Builder<VesselPowerManager,
            NonHybridVesselPowerManager,
            ParallelHybridVesselPowerManager,
            SeriesHybridVesselPowerManager> _powerManager;

        static inline HamJet::Types::HJTypes::BatteryChargeLevel _chargeLevel = HamJet::Types::HJTypes::BatteryChargeLevel::Unknown;
    };
}
