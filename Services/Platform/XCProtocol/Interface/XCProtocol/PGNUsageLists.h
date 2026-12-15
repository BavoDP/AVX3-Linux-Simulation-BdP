/// PGN List definition for XCProtocol.
/// Protocol Version = 1.5
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/BaseProtocol/Templates/PGNUsageLists.h.tmpl -o ./Interface/XCProtocol/PGNUsageLists.h -d ../../Platform/XCTypes/Definitions/Types.xml Definitions/Protocol.xml
///
/// $generated
///

#pragma once

// Includes
#include "XCProtocol/PGN.h"
#include "NMEA2000Types/Types.h"


// Types

namespace HamJet {
namespace Protocols {
namespace XCProtocol
{
    //===== XCI =====
    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT XCIRxPGNs[] =
    {
        PGNumber::PGNVesselThrustDemand,
        PGNumber::PGNTransferDemand,
        PGNumber::PGNAlarmAcknowledge,
        PGNumber::PGNControlSetFeedback,
        PGNumber::PGNAdvancedControlDemand,
        PGNumber::PGNVesselHeadingAndVelocityDemand,
        PGNumber::PGNVesselHeadingAndSurgeThrustDemand,
        PGNumber::PGNVesselYawThrustAndVelocityDemand,
        PGNumber::PGNElectricAndHybridButtonInput,
        PGNumber::PGNOperatorPositionButtonInput,
        PGNumber::PGNSubSystemReset,
    };
    static constexpr uint32_t nXCIRxPGNs = 11;

    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT XCITxPGNs[] =
    {
        PGNumber::PGNSystemStatus,
        PGNumber::PGNExternalControlInterface,
        PGNumber::PGNAutopilotStatus,
        PGNumber::PGNAlarm,
        PGNumber::PGNAlarmText,
        PGNumber::PGNControlSetFeedback,
        PGNumber::PGNAdvancedControlStatus,
        PGNumber::PGNAdvancedControlErrors,
        PGNumber::PGNAdvancedControlGPSDynamics,
        PGNumber::PGNAdvancedControlGPSPositionAndAccuracy,
        PGNumber::PGNVesselHeadingAndVelocityStatus,
        PGNumber::PGNElectricRangeFeedback,
        PGNumber::PGNElectricAndHybridVesselStatus,
        PGNumber::PGNOperatorPositionStatus,
        PGNumber::PGNErrorPage,
    };
    static constexpr uint32_t nXCITxPGNs = 15;

    //===== Waterjet =====
    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT WaterjetRxPGNs[] =
    {
        PGNumber::PGNWaterjetSteeringDemand,
        PGNumber::PGNWaterjetReverseDemand,
        PGNumber::PGNAlarmAcknowledge,
        PGNumber::PGNControlSetFeedback,
    };
    static constexpr uint32_t nWaterjetRxPGNs = 4;

    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT WaterjetTxPGNs[] =
    {
        PGNumber::PGNWaterjetSteeringStatus,
        PGNumber::PGNWaterjetReverseStatus,
        PGNumber::PGNThrustBearing,
        PGNumber::PGNHydraulicPowerUnit,
        PGNumber::PGNWaterjetControllerStatus,
        PGNumber::PGNShaftStatus,
        PGNumber::PGNAlarm,
        PGNumber::PGNAlarmText,
        PGNumber::PGNErrorPage,
    };
    static constexpr uint32_t nWaterjetTxPGNs = 9;

    //===== Engine =====
    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT EngineRxPGNs[] =
    {
        PGNumber::PGNEngineDemand,
        PGNumber::PGNIdleRPMDemand,
        PGNumber::PGNTransmissionDemand,
        PGNumber::PGNAlarmAcknowledge,
        PGNumber::PGNControlSetFeedback,
    };
    static constexpr uint32_t nEngineRxPGNs = 5;

    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT EngineTxPGNs[] =
    {
        PGNumber::PGNTransmissionStatus,
        PGNumber::PGNEngineStatus,
        PGNumber::PGNEngineControllerStatus,
        PGNumber::PGNSupplyStatus,
        PGNumber::PGNAlarm,
        PGNumber::PGNAlarmText,
        PGNumber::PGNErrorPage,
    };
    static constexpr uint32_t nEngineTxPGNs = 7;

    //===== ESI =====
    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT ESIRxPGNs[] =
    {
        PGNumber::PGNAlarmAcknowledge,
        PGNumber::PGNControlSetFeedback,
        PGNumber::PGNElectricMachineFeedback,
        PGNumber::PGNElectricalSystemFaults,
        PGNumber::PGNElectricPropulsionFaults,
        PGNumber::PGNEnergyStorageSystemStatus,
        PGNumber::PGNElectricMachineFeedbackFlagBased,
    };
    static constexpr uint32_t nESIRxPGNs = 7;

    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT ESITxPGNs[] =
    {
        PGNumber::PGNAlarm,
        PGNumber::PGNAlarmText,
        PGNumber::PGNElectricMachineDemand,
        PGNumber::PGNElectricMachineDemandFlagBased,
        PGNumber::PGNErrorPage,
    };
    static constexpr uint32_t nESITxPGNs = 5;

    //===== HighVoltagePowerSystem =====
    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT HighVoltagePowerSystemRxPGNs[] =
    {
        PGNumber::PGNAlarmAcknowledge,
        PGNumber::PGNControlSetFeedback,
    };
    static constexpr uint32_t nHighVoltagePowerSystemRxPGNs = 2;

    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT HighVoltagePowerSystemTxPGNs[] =
    {
        PGNumber::PGNAlarm,
        PGNumber::PGNAlarmText,
        PGNumber::PGNDCLinkStatus,
        PGNumber::PGNGensetStatus,
        PGNumber::PGNGensetEngineStatus,
        PGNumber::PGNGensetElectricMachineStatus,
        PGNumber::PGNBatterySystemStatus,
        PGNumber::PGNBatterySystemPowerStatus,
        PGNumber::PGNBatterySystemEnvironmentStatus,
        PGNumber::PGNBatteryStringGroupStatus,
        PGNumber::PGNBatteryStringGroupFilterStatus,
        PGNumber::PGNBatteryStringStatus,
        PGNumber::PGNBatteryStringElectricalStatus,
        PGNumber::PGNBatteryCellVoltages,
        PGNumber::PGNBatteryCellStatus,
        PGNumber::PGNHouseLoadStatus,
        PGNumber::PGNHouseLoadFeedback,
        PGNumber::PGNHouseLoadTransformerStatus,
        PGNumber::PGNShoreChargingSystemStatus,
        PGNumber::PGNShoreChargingInletStatus,
        PGNumber::PGNShoreChargingInletElectricalStatus,
        PGNumber::PGNShoreChargingInletTemperatureStatus,
        PGNumber::PGNElectricConverterStatus,
        PGNumber::PGNHighVoltagePowerSystemStatus,
        PGNumber::PGNBatteryStackStatus,
        PGNumber::PGNBatteryCellTemperatures,
        PGNumber::PGNErrorPage,
    };
    static constexpr uint32_t nHighVoltagePowerSystemTxPGNs = 27;

    //===== ElectricPowertrain =====
    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT ElectricPowertrainRxPGNs[] =
    {
        PGNumber::PGNAlarmAcknowledge,
        PGNumber::PGNControlSetFeedback,
    };
    static constexpr uint32_t nElectricPowertrainRxPGNs = 2;

    static constexpr HamJet::Types::NMEA2000Types::PGN::BaseT ElectricPowertrainTxPGNs[] =
    {
        PGNumber::PGNAlarm,
        PGNumber::PGNAlarmText,
        PGNumber::PGNElectricConverterStatus,
        PGNumber::PGNHybridPowertrainDemand,
        PGNumber::PGNHybridPowertrainStatus,
        PGNumber::PGNHybridPowertrainModeLimits,
        PGNumber::PGNHybridPowertrainLimits,
        PGNumber::PGNElectricMachineStatus,
        PGNumber::PGNElectricMachineTemperatures,
        PGNumber::PGNErrorPage,
    };
    static constexpr uint32_t nElectricPowertrainTxPGNs = 10;

}
}
}
// namespace HamJet::Protocols::XCProtocol
