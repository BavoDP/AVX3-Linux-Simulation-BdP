/// Hydraulic Power Manager is a static class for monitoring the presence/absence of Hydraulic Power.
///

#pragma once

// Includes
#include "AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "AVX3SystemModel/Layout/PropulsionLine/JetReverse.h"
#include "AVX3SystemModel/Layout/PropulsionLine/Gearbox.h"

#include "HJDataUtilities/Convert.h"

#include "EngineStateManager.h"
#include "JetMechanics.h"


// Defines & Macros

// Types

namespace AVX3
{
struct HydraulicPowerManagerConfiguration
{
    HamJet::Types::HJTypes::VesselPropulsionType PropulsionType;
    bool GearboxIsFitted;
    HamJet::Types::HJTypes::HydraulicPowerDetectionMethod Method;
};

class HydraulicPowerManager
{
public:

    static const char* ParametersAreSupported( const HydraulicPowerManagerConfiguration& config );

    /// Initialise this static class
    ///
    static void Init();

    /// Raison d'etre
    ///
    static bool HydraulicPowerIsPresent() { return _hydraulicPowerIsPresent; }

    /// Poll Time (in seconds) for presence/absence of Hydraulic Power.
    static constexpr auto HydraulicPowerPollTime =
                                    HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::TimeInterval>( 0.1 );
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

    /// @attribute Handler(NewParametersLoaded, Function)
    ///
    static void HandleNewParametersLoaded();

    /// Actually, we're only interested in the RPM...
    /// @attribute Handler(JetControlSteeringFeedbackUpdated, Function)
    ///
    static void HandleJetControlSteeringFeedbackUpdated( HamJet::Models::SystemModels::AVX3::JetSteering& owner,
                                                         const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Actually, we're only interested in the JHPU Pressure...
    /// @attribute Handler(JetHydraulicOilSensorsUpdated, Function)
    ///
    static void HandleJetHydraulicOilSensorsUpdated( HamJet::Models::SystemModels::AVX3::JetReverse& owner,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// @attribute Handler(ControlGearboxFeedbackUpdated, Function)
    ///
    static void HandleControlGearboxFeedbackUpdated( HamJet::Models::SystemModels::AVX3::Gearbox& gearbox,
                                                     const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

private:
    /// How many seconds the Detection Method readings must be BELOW the threshold/ for Hydraulic Power to be considered 'ABSENT.
    /// Due to the polling, a time of 200 ms will actually give a 200-300 ms threshold.
    static constexpr auto _HydraulicPowerAbsentTimeThreshold =
                                    HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::TimeInterval>( 0.2 );
    /// How many seconds the Shaft Speed readings must be Invalid before we
    /// default to Hydraulic Power 'PRESENT.
    static constexpr auto _HydraulicPowerInvalidTimeThreshold =
                                    HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::TimeInterval>( 1 );

    // Private constructor as this is a static class
    HydraulicPowerManager() = delete;

    // Determine the current Hydraulic Power State.
    // Note that in the case of an error, this is ON by default, as it's regarded as better to raise a false
    // 'Stuck' alarm than to mask a real one...
    static void DetermineHydraulicPowerPresence( bool inputIsInRange, bool inputIsAboveThreshold );

    // Raison d'etre
    static bool _hydraulicPowerIsPresent;

    static JetShaftRPM _shaftSpeed;
    static HamJet::Types::HJTypes::PressureShort _jhpuPressure;
    static HamJet::Types::HJTypes::GearboxState _gearboxFeedback;

};

}
// namespace AVX3
