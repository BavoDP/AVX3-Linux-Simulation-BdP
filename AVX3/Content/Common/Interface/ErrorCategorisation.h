#pragma once

#include "AVX3Types/Types.h"

namespace AVX3::ErrorCategorisation
{
    static constexpr HamJet::Types::AVX3Types::PropulsionLineErrorID PropulsionLineFaultErrors[] =
    {
        // PENDING: TODO!!! (ALM) Discuss/Review with AdamL the Errors raised for PropulsionLineFault.
        HamJet::Types::AVX3Types::PropulsionLineErrorID::ExternalPower,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::RemoteSupplyPower,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::InternalPower,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::SourceRedundancy,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::JetSteeringFeedback,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::JetReverseDuctFeedback,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BackflushThrottleExceeded,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BackflushTimeExceeded,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LostBackupControlFunctionality,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::RemoteGearboxDemand,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::RemoteThrottleDemand,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::RemoteSteeringDemand,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::RemoteReverseDemand,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LostRemoteControl,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::ForeignNodes,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::NodeRecord,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LeaderRedundancy,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::MissingNodes,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::ThrottleControl,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::PowerRedundancy,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::ThrustVectorControl,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::ThrottleActuatorRedundancy,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::GearboxControl,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalOnOffInput,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalThrottleInput,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalGearboxInput,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalSteeringInput,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalReverseInput,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalNavigationInput,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalAlarmSilenceInput,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalDisplayControl,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LocalInputLost,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BackupPrecludedByLocal,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::SystemConstraintsExceeded
    };

    static constexpr HamJet::Types::AVX3Types::PropulsionLineErrorID JetFaultErrors[] =
    {
        // Defined by SJL, 11/9/2025. See http://hamctl-reviewboard/reviews/r/8708/#comment97120
        HamJet::Types::AVX3Types::PropulsionLineErrorID::HydraulicOilLevelLow,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::HydraulicOilTemperatureHigh,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::HydraulicOilLevelSensor,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::HydraulicOilTemperatureSensor,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::JetSteeringPosition,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::JetReverseDuctPosition,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::JetSteeringFeedback,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::JetReverseDuctFeedback,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LostJetFunctionality,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::LostShaftRPM,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::ShaftNotRotating,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::SolenoidControlRedundancy,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::HydraulicOilPressureLow,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::HydraulicOilPressureHigh,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::HydraulicOilPressureSensor,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BearingOilLevelLow,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BearingOilTemperatureHigh,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BearingOilPressureCritical,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BearingOilLevelSensor,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BearingOilTemperatureSensor,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::BearingOilPressureSensor,
        HamJet::Types::AVX3Types::PropulsionLineErrorID::JetShaftFreewheeling,
    };

    static constexpr HamJet::Types::AVX3Types::RemoteErrorID SystemFaultErrors[] =
    {
        // PENDING: TODO!!! (ALM) Discuss/Review with AdamL the Errors raised for PropulsionLineFault.
        HamJet::Types::AVX3Types::RemoteErrorID::SourceRedundancy,
        HamJet::Types::AVX3Types::RemoteErrorID::Power,
        HamJet::Types::AVX3Types::RemoteErrorID::DisplayNavigationInput,
        HamJet::Types::AVX3Types::RemoteErrorID::AlarmAcknowledgeInput,
        HamJet::Types::AVX3Types::RemoteErrorID::ForeignNodes,
        HamJet::Types::AVX3Types::RemoteErrorID::PropulsionLineLocation,
        HamJet::Types::AVX3Types::RemoteErrorID::LeaderRedundancy,
        HamJet::Types::AVX3Types::RemoteErrorID::MissingNodes,
        HamJet::Types::AVX3Types::RemoteErrorID::NoRemoteControlSetInControl,
        HamJet::Types::AVX3Types::RemoteErrorID::LostPropulsionSystemFunctionality,
        HamJet::Types::AVX3Types::RemoteErrorID::ThrustVectorControl,
        HamJet::Types::AVX3Types::RemoteErrorID::AdvancedControlsGPSLossOfComms,
        HamJet::Types::AVX3Types::RemoteErrorID::AdvancedControlsGPSPowerFault,
        HamJet::Types::AVX3Types::RemoteErrorID::AdvancedControlsGPSDegraded,
        HamJet::Types::AVX3Types::RemoteErrorID::AdvancedControlsDifferentialGPS,
        HamJet::Types::AVX3Types::RemoteErrorID::AdvancedControlsMaximumThrust,
        HamJet::Types::AVX3Types::RemoteErrorID::AdvancedControlsMotionSensorFault,
        HamJet::Types::AVX3Types::RemoteErrorID::DisallowedGPSSoftwareVersion,
        HamJet::Types::AVX3Types::RemoteErrorID::AdvancedControlsMeasurements,
        HamJet::Types::AVX3Types::RemoteErrorID::DisplayLost,
        HamJet::Types::AVX3Types::RemoteErrorID::TimeNotSet,
        HamJet::Types::AVX3Types::RemoteErrorID::RegistrationRequired,
        HamJet::Types::AVX3Types::RemoteErrorID::VoyageDataRecorderInterfacePower,
        HamJet::Types::AVX3Types::RemoteErrorID::VoyageDataRecorderInterfaceMissing,
        HamJet::Types::AVX3Types::RemoteErrorID::AdvancedControlsPrecluded,
        HamJet::Types::AVX3Types::RemoteErrorID::HandHeldRemoteDisconnected,
        HamJet::Types::AVX3Types::RemoteErrorID::SystemConstraintsExceeded,
        HamJet::Types::AVX3Types::RemoteErrorID::FailsafeDisconnected
    };
}
