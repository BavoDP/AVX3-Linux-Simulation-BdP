/// Manages tracking relevant diagnostics and their string-ified values for displaying in the various diagnostic screens on the LCU
/// Provides separate Updates as they relate to separate screens so they can be updated sparsely
///

#pragma once

#include "DiagnosticsMonitor.h"
#include "AVX3SystemModel/SystemModel.h"

namespace AVX3
{

    enum class DiagnosticScreenCategory
    {
        None = DiagnosticsMonitor::DiagnosticScreenCategoryNone,
        PCUPower,
        PCUEngineINCDEC,
        PCUEngineThrottle,
        PCUGearbox,
        PCUJetShaft,
        PCURelays,
        JCUJetPower,
        JCUJetHydraulicOil,
        JCUJetBearingOil,
        JCUJetShaftSpeed,
        JCUJetSteering,
        JCUJetReverse,
        PCUUnitHealth,
        JCUUnitHealth,
        LCUUnitHealth,
        ESIUUnitHealth
    };

    class LocalDiagnosticsMonitor
    {
    public:
        /// @attribute Handler(SupplyABStatusUpdated, Function)
        ///
        static void HandleSupplyABStatusUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(JetHydraulicOilSensorsUpdated, Function)
        ///
        static void HandleJetHydraulicOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(JetBearingOilSensorsUpdated, Function)
        ///
        static void HandleJetBearingOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                       const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(IndicationFeedbackUpdated, Function)
        ///
        static void HandleIndicationFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PropulsionOutputUpdated, Function)
        ///
        static void HandlePropulsionOutputUpdated( HamJet::Models::SystemModels::AVX3::PropulsionOutputController& propulsionOutputController,
                                                   const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(BackupPropulsionDemandUpdated, Function)
        ///
        static void HandleBackupPropulsionDemandUpdated( HamJet::Models::SystemModels::AVX3::BackupDemandController& backupDemandController,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(ControlThrottleFeedbackUpdated, Function)
        ///
        static void HandleControlThrottleFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                          const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

        /// @attribute Handler(PropulsionLineModeUpdated, Function)
        ///
        static void HandlePropulsionLineModeUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine& propulsionLine,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    private:

        /// This is a static class
        LocalDiagnosticsMonitor() = delete;

    };
}
