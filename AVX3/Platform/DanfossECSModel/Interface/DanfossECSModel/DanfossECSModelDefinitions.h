/// Type definitions for the Danfoss ECS System Model
/// These make the model code a lot more concise and easier to see the intent.
///

#pragma once

#include "HamRTime/Collections/Vector.h"
#include "HamRTime/Collections/Flags.h"

#include "SystemModelBase/PropulsionLineMap.h"
#include "SystemModelBase/ModbusSource.h"

#include "DanfossECSModel/SystemConstraints.h"
#include "DanfossECSTypes/Types.h"
#include "HJTypes/Types.h"


namespace HamJet::Models::System::DanfossECS
{

    // Forward defines
    class ACHouseLoad;
    class DCHouseLoad;
    class BatteryManagementSystem;
    class EditronControlSystem;
    class EnergyStorageSystem;
    class ElectricPropulsionLine;
    class HouseInverter;
    class PropulsionInverter;
    class GensetInverter;
    class BatteryStringGroup;


    // How long we need to hold a pulsed signal inactive for in order for Danfoss to see the toggle.
    // Danfoss have confirmed 1s is sufficient.
    static constexpr uint32_t PulseInactiveTimeMs = 1000;

    // Typedefs to make the code in this namespace less verbose

    template<typename T, uint32_t Capacity>
    using ReferenceVector = HamJet::RTE::Collections::ReferenceVector<T, Capacity>;

    using ElectricPropulsionLineMap = HamJet::Models::System::PropulsionLineSpecific<ElectricPropulsionLine*>;
    using ElectricPropulsionLineVector = ReferenceVector<ElectricPropulsionLine, SystemConstraints::MaximumElectricPropulsionLines>;

    using HouseInverterVector = ReferenceVector<HouseInverter, SystemConstraints::MaximumHouseInvertersPerOwner>;
    using GensetInverterVector = ReferenceVector<GensetInverter, SystemConstraints::MaximumGensetInvertersPerOwner>;
    using PropulsionInverterVector = ReferenceVector<PropulsionInverter, SystemConstraints::MaximumPropulsionInvertersPerOwner>;

    using ACHouseLoadVector = ReferenceVector<ACHouseLoad, SystemConstraints::MaximumHouseLoads>;
    using EnergyStorageSystemVector = ReferenceVector<EnergyStorageSystem, SystemConstraints::MaximumEnergyStorageSystems>;
    using EditronControlSystemVector = ReferenceVector<EditronControlSystem, SystemConstraints::MaximumEditronControlSystems>;
    using BatteryManagementSystemVector = ReferenceVector<BatteryManagementSystem, SystemConstraints::MaximumBMSPerEnergyStorageSystem>;
    using BatteryStringGroupVector = ReferenceVector<BatteryStringGroup, SystemConstraints::MaximumBatteryStringGroupsPerEnergyStorageSystem>;

    // Flag Type definitions:
    using VesselRequirementsFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::VesselRequirementsFlagID>;
    using VesselWarningsFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::VesselWarningsFlagID>;
    using PowerplantNotificationFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::PowerplantNotificationFlagID>;
    using FuseWarningsFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::FuseWarningsFlagID>;
    using AlarmStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::AlarmStatusFlagID>;
    using IOWarningWord1Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::IOWarningWord1FlagID>;
    using IOWarningWord2Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::IOWarningWord2FlagID>;
    using ConnectionLostWarningWordFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ConnectionLostWarningWordFlagID>;
    using ECSStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ECSStatusFlagID>;
    using ECSWarningWord1Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ECSWarningWord1FlagID>;
    using ECSWarningWord2Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ECSWarningWord2FlagID>;
    using ECSFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ECSFaultFlagID>;
    using InverterFault1Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::InverterFault1FlagID>;
    using InverterFault2Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::InverterFault2FlagID>;
    using V1InverterWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V1InverterWarningFlagID>;
    using V1ConverterFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V1ConverterFaultFlagID>;
    using V2DCDCConverterStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2DCDCConverterStatusFlagID>;
    using V2DCDCConverterFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2DCDCConverterFaultFlagID>;
    using V2DCDCConverterWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2DCDCConverterWarningFlagID>;
    using TransformerFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::TransformerFaultFlagID>;
    using TransformerWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::TransformerWarningFlagID>;
    using BatteryStringGroupStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::BatteryStringGroupStatusFlagID>;
    using BatteryStringGroupWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::BatteryStringGroupWarningFlagID>;
    using BatteryStringGroupFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::BatteryStringGroupFaultFlagID>;
    using EnergyStorageSystemFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::EnergyStorageSystemFaultFlagID>;
    using EnergyStorageSystemWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::EnergyStorageSystemWarningFlagID>;
    using V1ConverterStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V1ConverterStatusFlagID>;
    using FuseStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::FuseStatusFlagID>;
    using AllowedPropulsionLineModeFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::AllowedPropulsionModesFlagID>;
    using PropulsionStateFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::PropulsionStateFlagID>;
    using MotorFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::MotorFaultFlagID>;
    using MotorWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::MotorWarningFlagID>;
    using StartInterlockedNotificationFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::StartInterlockedNotificationFlagID>;
    using RCSControlStationNotificationFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::RCSControlStationNotificationFlagID>;
    using RCSControlStationStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::RCSControlStationStatusFlagID>;
    using ACIsolatorStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ACIsolatorStatusFlagID>;
    using ManualEnableStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ManualEnableFlagID>;
    using ManualDisableStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ManualDisableFlagID>;
    using DCLinkStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::DCLinkStatusFlagID>;
    using DCLinkWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::DCLinkWarningFlagID>;
    using ModeStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ModeStatusFlagID>;
    using VesselStatus1Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::VesselStatus1FlagID>;
    using ModuleManualStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::ModuleManualStatusFlagID>;
    using PropulsionInverterStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::PropulsionInverterStatusFlagID>;
    using GensetInverterStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::GensetInverterStatusFlagID>;
    using HouseInverterStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::HouseInverterStatusFlagID>;
    using V2HouseLoadInverterFault1Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2HouseLoadInverterFault1FlagID>;
    using V2HouseLoadInverterFault2Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2HouseLoadInverterFault2FlagID>;
    using V2ElectricMachineInverterFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2ElectricMachineInverterFaultFlagID>;
    using V2InverterWarning1Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2InverterWarning1FlagID>;
    using EngineStatusFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::EngineStatusFlagID>;
    using EngineFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::EngineFaultFlagID>;
    using EngineWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::EngineWarningFlagID>;
    using GensetFaultFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::GensetFaultFlagID>;
    using GensetWarningFlags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::GensetWarningFlagID>;
    using V2InverterStatus1Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2InverterStatus1FlagID>;
    using V2InverterWarning2Flags = HamJet::RTE::Collections::Flags16<HamJet::Types::DanfossECSTypes::V2InverterWarning2FlagID>;
}
