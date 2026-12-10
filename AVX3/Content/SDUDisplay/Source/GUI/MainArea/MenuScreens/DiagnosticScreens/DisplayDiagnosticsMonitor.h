/// Manages tracking relevant 'diagnostics' and their string-field values for displaying in the various 'diagnostic' screens on the SDU
///

#pragma once

// Includes
#include "DiagnosticItem.h"
#include "DiagnosticsMonitor.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/PropulsionLineMap.h"

namespace AVX3
{
    enum SDUDiagnosticScreenCategory
    {
        None = DiagnosticsMonitor::DiagnosticScreenCategoryNone,
        // Vessel Summary
        SteeringNozzlePositions,
        ReverseDuctPositions,
        ImpellerSpeeds,
        HydraulicOilTemperature,
        BearingOilTemperature,
        JetOperatingHours,

        // Propulsion line
        PropulsionSteeringAndReverse,
        PropulsionEngineAndGearbox,
        PropulsionElectricMachine,
        PropulsionJetSensors,

        // BowThruster
        BowThrusterControlInterface,
        BowThrusterHydraulicPowerUnit,

        // Shore Charging
        ShoreChargingPlugLockCount,
    };

    class DisplayDiagnosticsMonitor
    {

    public:

        /// @attribute Handler(IndicationFeedbackUpdated, Function)
        ///
        static void HandleIndicationFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a Jet Bearing Oil Sensor change
        ///
        /// @attribute Handler(JetBearingOilSensorsUpdated, Function)
        ///
        static void HandleJetBearingOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a Jet Hydraulic Oil Sensor change
        ///
        /// @attribute Handler(JetHydraulicOilSensorsUpdated, Function)
        ///
        static void HandleJetHydraulicOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle RemotePropulsionDemand source updates. If we are in remote it will map demands
        /// from Remote to the outputs.
        ///
        /// @attribute Handler(RemotePropulsionDemandUpdated, Function)
        ///
        static void HandleRemotePropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a Propulsion Control Response change
        ///
        /// @attribute Handler(PropulsionControlResponseUpdated, Function)
        ///
        static void HandlePropulsionControlResponseUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                            const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle RemoteGearboxDemandUpdated function.
        ///
        /// @attribute Handler(RemoteGearboxDemandUpdated, Function)
        ///
        static void HandleRemoteGearboxDemandUpdated( HamJet::Models::SystemModels::AVX3::RemoteDemandController& remoteDemandController,
                                                      const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a Throttle Output change
        ///
        /// @attribute Handler(PropulsionOutputUpdated, Function)
        ///
        static void HandlePropulsionOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// Handle a Electric Machine Output change
        ///
        /// @attribute Handler(ElectricMachineOutputUpdated, Function)
        ///
        static void HandleElectricMachineOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                        const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ElectricMachineFeedbackUpdated, Function)
        ///
        static void HandleElectricMachineFeedbackUpdated( HamJet::Models::SystemModels::AVX3::ElectricMachineInterface& owner,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(JetOperatingTimeUpdated, Function)
        ///
        static void HandleJetOperatingTimeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                    const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ShoreChargingLockCountUpdated, Function)
        static void HandleShoreChargingLockCountUpdated( HamJet::Models::SystemModels::AVX3::ElectricalSystem& electricalSystem,
                                                           const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );
    private:

        /// This is a static class
        DisplayDiagnosticsMonitor() = delete;
    };
}
