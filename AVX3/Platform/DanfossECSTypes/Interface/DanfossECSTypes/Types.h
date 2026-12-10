/// Protocol level DanfossECSTypes data-types definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/DanfossECSTypes/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>
#include "HJTypes/Types.h"

// Defines

// Types

namespace HamJet::Types::DanfossECSTypes
{
    // Enums

    enum class V1ConverterStatusFlagID : uint16_t
    {
        // 0x0
        Running = 0,
        Tripped,
        LocalControl,
        CANFailure,
    };

    const char* ToString(V1ConverterStatusFlagID myV1ConverterStatusFlagID, bool abbreviated = false);
    V1ConverterStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V1ConverterStatusFlagID fallback);
    static constexpr uint8_t V1ConverterStatusFlagIDWidth = 16;

    enum class V1ModuleState : uint16_t
    {
        // 0x0
        Initializing = 0,
        Offline,
        PendingOnline,
        Online,
        PendingOffline,
        Tripped,
        AppError,
    };

    const char* ToString(V1ModuleState myV1ModuleState, bool abbreviated = false);
    V1ModuleState StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V1ModuleState fallback);
    static constexpr uint8_t V1ModuleStateWidth = 16;

    enum class InverterFault1FlagID : uint16_t
    {
        // 0x0
        InverterFault = 0,
        // 0x2
        SubSystemInitializationFault = 2,
        // 0x3
        SubSystemGoToOnlineTimeoutFault,
        // 0x4
        InverterStartTimeoutFault,
        // 0x6
        MotorDEndBearingOverTemperatureFault = 6,
        // 0x7
        MotorNEndBearingOverTemperatureFault,
    };

    const char* ToString(InverterFault1FlagID myInverterFault1FlagID, bool abbreviated = false);
    InverterFault1FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::InverterFault1FlagID fallback);
    static constexpr uint8_t InverterFault1FlagIDWidth = 16;

    enum class InverterFault2FlagID : uint16_t
    {
        // 0x0
        InverterOverCurrentFaultHW = 0,
        // 0x1
        InverterOverVoltageFaultHW,
        // 0x2
        InverterShortCircuitFault,
        // 0x3
        InverterIGBTFault,
        // 0x4
        InverterOverTemperatureFault,
        // 0x5
        InverterOverCurrentFaultSW,
        // 0x6
        InverterOverVoltageFaultSW,
        // 0x7
        InverterOverSpeedFault,
        // 0x8
        InverterOverFrequencyFault,
        // 0x9
        InverterEmergencyStop,
        // 0xa
        InverterSoftwareFault,
        // 0xb
        MotorWindingOverTemperatureFault,
        // 0xc
        InverterDCLinkUnderVoltageFault,
    };

    const char* ToString(InverterFault2FlagID myInverterFault2FlagID, bool abbreviated = false);
    InverterFault2FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::InverterFault2FlagID fallback);
    static constexpr uint8_t InverterFault2FlagIDWidth = 16;

    enum class V1InverterWarningFlagID : uint16_t
    {
        // 0x0
        MotorWindingOverTemperatureWarning = 0,
        // 0x1
        InverterOverTemperatureWarning,
        // 0x3
        MotorDEndBearingOverTemperatureWarning = 3,
        // 0x4
        MotorNEndBearingOverTemperatureWarning,
        // 0x7
        InverterCANCommunicationTimeoutWarning = 7,
        // 0x8
        InverterPowerLimitedWarning,
    };

    const char* ToString(V1InverterWarningFlagID myV1InverterWarningFlagID, bool abbreviated = false);
    V1InverterWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V1InverterWarningFlagID fallback);
    static constexpr uint8_t V1InverterWarningFlagIDWidth = 16;

    enum class EnergyStorageSystemFaultFlagID : uint16_t
    {
        // 0x0
        BatteryConverterFault = 0,
        // 0x1
        BatteryFault,
        // 0x3
        BatterySubsystemInitializationFault = 3,
        // 0x6
        BatteryGoToOnlineTimeoutFault = 6,
    };

    const char* ToString(EnergyStorageSystemFaultFlagID myEnergyStorageSystemFaultFlagID, bool abbreviated = false);
    EnergyStorageSystemFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::EnergyStorageSystemFaultFlagID fallback);
    static constexpr uint8_t EnergyStorageSystemFaultFlagIDWidth = 16;

    enum class EnergyStorageSystemWarningFlagID : uint16_t
    {
        // 0x0
        BatteryCommunicationTimeoutWarning = 0,
        // 0x1
        BatteryConverterCANCommunicationTimeoutWarning,
        // 0x3
        BatteryFilterCoilPackOverTemperatureWarning = 3,
        // 0x4
        BatteryConverterOverTemperatureWarning,
        // 0x7
        BatteryTemperatureWarning = 7,
        // 0x8
        BatteryOverCurrentWarning,
        // 0xa
        BatteryOverVoltageWarning = 10,
    };

    const char* ToString(EnergyStorageSystemWarningFlagID myEnergyStorageSystemWarningFlagID, bool abbreviated = false);
    EnergyStorageSystemWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::EnergyStorageSystemWarningFlagID fallback);
    static constexpr uint8_t EnergyStorageSystemWarningFlagIDWidth = 16;

    enum class DCLinkStatusFlagID : uint16_t
    {
        // 0x4
        DCLinkUp = 4,
    };

    const char* ToString(DCLinkStatusFlagID myDCLinkStatusFlagID, bool abbreviated = false);
    DCLinkStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::DCLinkStatusFlagID fallback);
    static constexpr uint8_t DCLinkStatusFlagIDWidth = 16;

    enum class DCLinkWarningFlagID : uint16_t
    {
        // 0x0
        Warning = 0,
        InsulationFault,
    };

    const char* ToString(DCLinkWarningFlagID myDCLinkWarningFlagID, bool abbreviated = false);
    DCLinkWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::DCLinkWarningFlagID fallback);
    static constexpr uint8_t DCLinkWarningFlagIDWidth = 16;

    enum class ModeStatusFlagID : uint16_t
    {
        // 0x0
        Off = 0,
        DieselElectric,
        Hybrid,
        Electric,
        ShoreCharging,
    };

    const char* ToString(ModeStatusFlagID myModeStatusFlagID, bool abbreviated = false);
    ModeStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ModeStatusFlagID fallback);
    static constexpr uint8_t ModeStatusFlagIDWidth = 16;

    enum class VesselStatus1FlagID : uint16_t
    {
        // 0x4
        ModeTimeout = 4,
    };

    const char* ToString(VesselStatus1FlagID myVesselStatus1FlagID, bool abbreviated = false);
    VesselStatus1FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::VesselStatus1FlagID fallback);
    static constexpr uint8_t VesselStatus1FlagIDWidth = 16;

    enum class V1ConverterFaultFlagID : uint16_t
    {
        // 0x0
        ConverterOverCurrentFaultHW = 0,
        // 0x1
        ConverterOverVoltageFaultHW,
        // 0x2
        ConverterShortCircuitFault,
        // 0x3
        ConverterIGBTFault,
        // 0x4
        ConverterOverTemperatureFault,
        // 0x5
        ConverterOverCurrentFaultSW,
        // 0x6
        ConverterOverVoltageFaultSW,
        // 0x9
        ConverterEmergencyStop = 9,
        // 0xa
        ConverterSoftwareFault,
        // 0xb
        FilterCoilPackOverTemperatureFault,
    };

    const char* ToString(V1ConverterFaultFlagID myV1ConverterFaultFlagID, bool abbreviated = false);
    V1ConverterFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V1ConverterFaultFlagID fallback);
    static constexpr uint8_t V1ConverterFaultFlagIDWidth = 16;

    enum class PropulsionMode : uint16_t
    {
        // 0x0
        Unknown = 0,
        PropOff,
        PropPTI,
        PropPTO,
        PropPTIBoost,
    };

    const char* ToString(PropulsionMode myPropulsionMode, bool abbreviated = false);
    PropulsionMode StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::PropulsionMode fallback);
    static constexpr uint8_t PropulsionModeWidth = 16;

    enum class AllowedPropulsionModesFlagID : uint16_t
    {
        // 0x0
        PropOff = 0,
        PropPTI,
        PropPTO,
        PropPTIBoost,
    };

    const char* ToString(AllowedPropulsionModesFlagID myAllowedPropulsionModesFlagID, bool abbreviated = false);
    AllowedPropulsionModesFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::AllowedPropulsionModesFlagID fallback);
    static constexpr uint8_t AllowedPropulsionModesFlagIDWidth = 16;

    enum class VesselRequirementsFlagID : uint16_t
    {
        // 0x0
        CoolingFlowNotOK = 0,
        ReferenceNotAtZero,
        ACIsolatorsOpen,
        FusesNotOK,
    };

    const char* ToString(VesselRequirementsFlagID myVesselRequirementsFlagID, bool abbreviated = false);
    VesselRequirementsFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::VesselRequirementsFlagID fallback);
    static constexpr uint8_t VesselRequirementsFlagIDWidth = 16;

    enum class PropulsionStateFlagID : uint16_t
    {
        // 0x0
        PropulsionOff = 0,
        PropulsionRunning,
        PropulsionTransitioning,
        PropulsionFailed,
    };

    const char* ToString(PropulsionStateFlagID myPropulsionStateFlagID, bool abbreviated = false);
    PropulsionStateFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::PropulsionStateFlagID fallback);
    static constexpr uint8_t PropulsionStateFlagIDWidth = 16;

    enum class BatteryConnectionMode : uint16_t
    {
        // 0x0
        Unknown = 0,
        Discharge,
        Charge,
    };

    const char* ToString(BatteryConnectionMode myBatteryConnectionMode, bool abbreviated = false);
    BatteryConnectionMode StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::BatteryConnectionMode fallback);
    static constexpr uint8_t BatteryConnectionModeWidth = 16;

    enum class PowerplantNotificationFlagID : uint16_t
    {
        // 0x0
        AutomaticGeneratorStartDeactivated = 0,
        AutomaticGeneratorStartBecauseBatteryIsNotAvailable,
        AutomaticGeneratorStartBecauseLowBatterySOC,
    };

    const char* ToString(PowerplantNotificationFlagID myPowerplantNotificationFlagID, bool abbreviated = false);
    PowerplantNotificationFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::PowerplantNotificationFlagID fallback);
    static constexpr uint8_t PowerplantNotificationFlagIDWidth = 16;

    enum class ManualEnableFlagID : uint16_t
    {
        // 0x0
        EnablePowerplant = 0,
    };

    const char* ToString(ManualEnableFlagID myManualEnableFlagID, bool abbreviated = false);
    ManualEnableFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ManualEnableFlagID fallback);
    static constexpr uint8_t ManualEnableFlagIDWidth = 16;

    enum class ManualDisableFlagID : uint16_t
    {
        // 0x0
        DisablePowerplant = 0,
    };

    const char* ToString(ManualDisableFlagID myManualDisableFlagID, bool abbreviated = false);
    ManualDisableFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ManualDisableFlagID fallback);
    static constexpr uint8_t ManualDisableFlagIDWidth = 16;

    enum class FuseStatusFlagID : uint16_t
    {
        // 0x0
        SBPropInverterFuseStatus = 0,
        PSPropInverterFuseStatus,
        CoolerFuseStatus,
        BatteryFuseStatus,
    };

    const char* ToString(FuseStatusFlagID myFuseStatusFlagID, bool abbreviated = false);
    FuseStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::FuseStatusFlagID fallback);
    static constexpr uint8_t FuseStatusFlagIDWidth = 16;

    enum class FuseWarningsFlagID : uint16_t
    {
        // 0x0
        SBOuterPropInverterFuseNotOK = 0,
        // 0x1
        PSOuterPropInverterFuseNotOK,
        // 0x2
        CoolerFuseNotOK,
        // 0x4
        BatteryFuseNotOK = 4,
    };

    const char* ToString(FuseWarningsFlagID myFuseWarningsFlagID, bool abbreviated = false);
    FuseWarningsFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::FuseWarningsFlagID fallback);
    static constexpr uint8_t FuseWarningsFlagIDWidth = 16;

    enum class AlarmStatusFlagID : uint16_t
    {
        // 0x0
        FaultActive = 0,
        NewFaultPulse,
        WarningActive,
        NewWarningPulse,
    };

    const char* ToString(AlarmStatusFlagID myAlarmStatusFlagID, bool abbreviated = false);
    AlarmStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::AlarmStatusFlagID fallback);
    static constexpr uint8_t AlarmStatusFlagIDWidth = 16;

    enum class IOWarningWord1FlagID : uint16_t
    {
        // 0x0
        IOTerminalError = 0,
        // 0x1
        BusBarVoltageSignalInvalid,
        // 0x2
        GeneratorEngineRPMFeedbackSignalInvalid,
        // 0x3
        EnergyStorage0VoltageSignalInvalid,
        // 0x4
        EnergyStorage1VoltageSignalInvalid,
        // 0x5
        EnergyStorage2VoltageSignalInvalid,
        // 0x6
        EnergyStorage3VoltageSignalInvalid,
        // 0x7
        EnergyStorage4VoltageSignalInvalid,
        // 0x8
        EnergyStorage5VoltageSignalInvalid,
        // 0x9
        EnergyStorage6VoltageSignalInvalid,
        // 0xa
        EnergyStorage7VoltageSignalInvalid,
        // 0xb
        EnergyStorage8VoltageSignalInvalid,
        // 0xc
        EnergyStorage9VoltageSignalInvalid,
        // 0xd
        EnergyStorage10VoltageSignalInvalid,
        // 0xe
        EnergyStorage11VoltageSignalInvalid,
        // 0xf: Further Diode Cooling Module flags are in Word 2
        Diode0CoolingModuleSignalInvalid,
    };

    const char* ToString(IOWarningWord1FlagID myIOWarningWord1FlagID, bool abbreviated = false);
    IOWarningWord1FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::IOWarningWord1FlagID fallback);
    static constexpr uint8_t IOWarningWord1FlagIDWidth = 16;

    enum class IOWarningWord2FlagID : uint16_t
    {
        // 0x0
        Diode1CoolingModuleSignalInvalid = 0,
        // 0x1
        Diode2CoolingModuleSignalInvalid,
        // 0x2
        Diode3CoolingModuleSignalInvalid,
        // 0x3
        GeneratorDCCurrentSignalInvalid,
    };

    const char* ToString(IOWarningWord2FlagID myIOWarningWord2FlagID, bool abbreviated = false);
    IOWarningWord2FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::IOWarningWord2FlagID fallback);
    static constexpr uint8_t IOWarningWord2FlagIDWidth = 16;

    enum class ConnectionLostWarningWordFlagID : uint16_t
    {
        // 0x0
        ConnectionToOtherECSLostWarning = 0,
    };

    const char* ToString(ConnectionLostWarningWordFlagID myConnectionLostWarningWordFlagID, bool abbreviated = false);
    ConnectionLostWarningWordFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ConnectionLostWarningWordFlagID fallback);
    static constexpr uint8_t ConnectionLostWarningWordFlagIDWidth = 16;

    enum class ECSStatusFlagID : uint16_t
    {
        // 0x0
        ECSRedundantPowerSupplyOK = 0,
        // 0x1
        EthernetRingOK,
        // 0x2
        HouseInverterBreakerClosed,
        // 0x3
        CorvusControlACPresent,
        // 0x4
        DCLinkBenderDeactivated,
        // 0x5
        PropulsionPowerLimitActive,
    };

    const char* ToString(ECSStatusFlagID myECSStatusFlagID, bool abbreviated = false);
    ECSStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ECSStatusFlagID fallback);
    static constexpr uint8_t ECSStatusFlagIDWidth = 16;

    enum class ECSWarningWord1FlagID : uint16_t
    {
        // 0x0
        ECSRedundantPowerSupplyFailure = 0,
        // 0x1
        ECSEthernetRingFailure,
        // 0x2
        ECSShoreChargingRedundantPowerSupplyFailure,
        // 0x3
        DCLinkRedundantPowerSupplyFailure,
        // 0x4
        GeneratorInverterRedundantPowerSupplyFailure,
        // 0x5
        BatteryConverterGroup0RedundantPowerSupplyFailure,
        // 0x6
        BatteryConverterGroup1RedundantPowerSupplyFailure,
        // 0x7
        HotelInverterRedundantPowerSupplyFailure,
        // 0x8: May be Port Outer or Port Inner based on which ECS
        Propulsion0InverterRedundantPowerSupplyFailure,
        // 0x9: May be Starboard Inner or Starboard Outer based on which ECS
        Propulsion1InverterRedundantPowerSupplyFailure,
        // 0xa
        DCLinkInsulationMonitorAlarm,
        // 0xb
        DCLinkCapacitorPressureAlarm,
        // 0xc
        DCLinkTemperatureHigh,
        // 0xd
        DCLinkTemperatureHighHigh,
        // 0xe
        ECS24VBreakerTripped,
        // 0xf
        DiodeOverTemperature,
    };

    const char* ToString(ECSWarningWord1FlagID myECSWarningWord1FlagID, bool abbreviated = false);
    ECSWarningWord1FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ECSWarningWord1FlagID fallback);
    static constexpr uint8_t ECSWarningWord1FlagIDWidth = 16;

    enum class ECSWarningWord2FlagID : uint16_t
    {
        // 0x0
        Propulsion0InverterLocalControlEmergencyStopLineFault = 0,
        // 0x1
        Propulsion1InverterLocalControlEmergencyStopLineFault,
        // 0x2
        AVXLiveCounter0Timeout,
        // 0x3
        AVXLiveCounter1Timeout,
    };

    const char* ToString(ECSWarningWord2FlagID myECSWarningWord2FlagID, bool abbreviated = false);
    ECSWarningWord2FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ECSWarningWord2FlagID fallback);
    static constexpr uint8_t ECSWarningWord2FlagIDWidth = 16;

    enum class ECSFaultFlagID : uint16_t
    {
        // 0x0
        BatterySpaceGasDetected = 0,
        // 0x1: diode cooling module temperature trip or forced stop - awaiting clarification on meaning of forced stop
        DiodeOverTemperature,
    };

    const char* ToString(ECSFaultFlagID myECSFaultFlagID, bool abbreviated = false);
    ECSFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ECSFaultFlagID fallback);
    static constexpr uint8_t ECSFaultFlagIDWidth = 16;

    enum class VesselWarningsFlagID : uint16_t
    {
        // 0x0
        ECSSBOuterMotorDBearingTempInvalid = 0,
        ECSSBOuterMotorNBearingTempInvalid,
        ECSPSOuterMotorDBearingTempInvalid,
        ECSPSOuterMotorNBearingTempInvalid,
        ECS24VSupplyRedundancyFailure,
        DCLink24VSupplyRedundancyFailure,
        SBOuterPropInverter24VSupplyRedundancyFailure,
        PSOuterPropInverter24VSupplyRedundancyFailure,
        BatteryConverter24VSupplyRedundancyFailure,
        DCLinkInsulationAlarm,
        DCLinkCapacitorOverPressureAlarm,
        ECSDCVoltageMeasurementInvalid,
        ECSBatteryVoltageMeasurementInvalid,
        ECSSBOuterPropulsionCoolingNotOK,
        ECSPSOuterPropulsionCoolingNotOK,
        ECSBatteryCoolingNotOK,
    };

    const char* ToString(VesselWarningsFlagID myVesselWarningsFlagID, bool abbreviated = false);
    VesselWarningsFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::VesselWarningsFlagID fallback);
    static constexpr uint8_t VesselWarningsFlagIDWidth = 16;

    enum class ACIsolatorStatusFlagID : uint16_t
    {
        // 0x0
        ECSSBOuterPropACIsolatorClosed = 0,
        ECSPSOuterPropACIsolatorClosed,
    };

    const char* ToString(ACIsolatorStatusFlagID myACIsolatorStatusFlagID, bool abbreviated = false);
    ACIsolatorStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ACIsolatorStatusFlagID fallback);
    static constexpr uint8_t ACIsolatorStatusFlagIDWidth = 16;

    enum class RemoteControlStatus : uint16_t
    {
        // 0x0
        RemoteControlActive = 0,
        LocalControlActive,
        WaitingForRemoteControl,
        // 0xffff: Not specified by Danfoss
        Invalid = 65535,
    };

    const char* ToString(RemoteControlStatus myRemoteControlStatus, bool abbreviated = false);
    RemoteControlStatus StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::RemoteControlStatus fallback);
    static constexpr uint8_t RemoteControlStatusWidth = 16;

    enum class RCSControlStationStatusFlagID : uint16_t
    {
        // 0x0
        ControlStationIsInControl = 0,
        ControlStationIsRequestingControl,
    };

    const char* ToString(RCSControlStationStatusFlagID myRCSControlStationStatusFlagID, bool abbreviated = false);
    RCSControlStationStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::RCSControlStationStatusFlagID fallback);
    static constexpr uint8_t RCSControlStationStatusFlagIDWidth = 16;

    enum class StartInterlockedNotificationFlagID : uint16_t
    {
        // 0x0
        RCSNotAtZero = 0,
        ManagerDoesNotAllowStart,
        SubsystemIsNotReady,
        SubsystemIsTripped,
        SubsystemIsInLocalControl,
    };

    const char* ToString(StartInterlockedNotificationFlagID myStartInterlockedNotificationFlagID, bool abbreviated = false);
    StartInterlockedNotificationFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::StartInterlockedNotificationFlagID fallback);
    static constexpr uint8_t StartInterlockedNotificationFlagIDWidth = 16;

    enum class RCSControlStationNotificationFlagID : uint16_t
    {
        // 0x0
        ControlStationRecoveringFromInvalidReference = 0,
        ControlStationControlChangeFailed,
    };

    const char* ToString(RCSControlStationNotificationFlagID myRCSControlStationNotificationFlagID, bool abbreviated = false);
    RCSControlStationNotificationFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::RCSControlStationNotificationFlagID fallback);
    static constexpr uint8_t RCSControlStationNotificationFlagIDWidth = 16;

    enum class SeriesMode : uint16_t
    {
        // 0x0
        Off = 0,
        DieselElectric,
        Hybrid,
        Electric,
        ShoreCharging,
    };

    const char* ToString(SeriesMode mySeriesMode, bool abbreviated = false);
    SeriesMode StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::SeriesMode fallback);
    static constexpr uint8_t SeriesModeWidth = 16;

    enum class ModuleManualStatusFlagID : uint16_t
    {
        // 0x0
        ManualControl = 0,
    };

    const char* ToString(ModuleManualStatusFlagID myModuleManualStatusFlagID, bool abbreviated = false);
    ModuleManualStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ModuleManualStatusFlagID fallback);
    static constexpr uint8_t ModuleManualStatusFlagIDWidth = 16;

    enum class GensetModuleState : uint16_t
    {
        // 0x0
        Offline = 0,
        // 0x1
        ReadyToStart,
        // 0x2
        StartingDiesel,
        // 0x3
        StartingInverter,
        // 0x4
        Online,
        // 0x5
        RampingDownDiesel,
        // 0x6
        StoppingInverter,
        // 0x7
        StoppingDiesel,
        // 0x8
        Tripped,
        // 0xffff
        Unknown = 65535,
    };

    const char* ToString(GensetModuleState myGensetModuleState, bool abbreviated = false);
    GensetModuleState StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::GensetModuleState fallback);
    static constexpr uint8_t GensetModuleStateWidth = 16;

    enum class PropulsionInverterStatusFlagID : uint16_t
    {
        // 0x0
        Running = 0,
        // 0x2
        Tripped = 2,
        // 0x5
        DCUnderVoltageLimitActive = 5,
        // 0x6
        CommunicationOK,
        // 0x7
        LocalControl,
        // 0x8
        FuseOK,
        // 0xb
        MotorStandbyHeaterOn = 11,
        // 0xc
        ThermalCurrentLimitActive,
        // 0xd
        RemoteControl,
    };

    const char* ToString(PropulsionInverterStatusFlagID myPropulsionInverterStatusFlagID, bool abbreviated = false);
    PropulsionInverterStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::PropulsionInverterStatusFlagID fallback);
    static constexpr uint8_t PropulsionInverterStatusFlagIDWidth = 16;

    enum class GensetInverterStatusFlagID : uint16_t
    {
        // 0x0
        Running = 0,
        // 0x2
        Tripped = 2,
        // 0x5
        CommunicationOK = 5,
        // 0x6
        LocalControl,
        // 0x7
        FuseOK,
        // 0xa
        GeneratorStandbyHeaterOn = 10,
        // 0xb
        ThermalCurrentLimitActive,
    };

    const char* ToString(GensetInverterStatusFlagID myGensetInverterStatusFlagID, bool abbreviated = false);
    GensetInverterStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::GensetInverterStatusFlagID fallback);
    static constexpr uint8_t GensetInverterStatusFlagIDWidth = 16;

    enum class HouseInverterStatusFlagID : uint16_t
    {
        // 0x0
        Running = 0,
        // 0x2
        Tripped = 2,
        // 0x3
        CommunicationOK,
        // 0x4
        LocalControl,
        // 0x5
        FuseOK,
        // 0x7
        TransformerStandbyHeaterOn = 7,
        // 0x8
        DCVoltageAtRef,
    };

    const char* ToString(HouseInverterStatusFlagID myHouseInverterStatusFlagID, bool abbreviated = false);
    HouseInverterStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::HouseInverterStatusFlagID fallback);
    static constexpr uint8_t HouseInverterStatusFlagIDWidth = 16;

    enum class V2InverterStatus1FlagID : uint16_t
    {
        // 0x0
        LocalPanelCommunicationOK = 0,
    };

    const char* ToString(V2InverterStatus1FlagID myV2InverterStatus1FlagID, bool abbreviated = false);
    V2InverterStatus1FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2InverterStatus1FlagID fallback);
    static constexpr uint8_t V2InverterStatus1FlagIDWidth = 16;

    enum class V2ElectricMachineInverterFaultFlagID : uint16_t
    {
        // 0x0
        ACOverCurrent = 0,
        // 0x1
        DCOverVoltage,
        // 0x2
        DCUnderVoltage,
        // 0x3
        OverTemperature,
        // 0x4
        EmergencyStop,
        // 0x5
        OverSpeed,
        // 0x6
        OverFrequency,
        // 0x7
        ShortCircuit,
        // 0x8
        HardwareFault,
        // 0x9
        FirmwareFault,
        // 0xa
        ResolverError,
        // 0xb
        EarthFault,
        // 0xc
        PhaseLoss,
        // 0xd
        StartTimeout,
        // 0xe
        FuseNotOK,
    };

    const char* ToString(V2ElectricMachineInverterFaultFlagID myV2ElectricMachineInverterFaultFlagID, bool abbreviated = false);
    V2ElectricMachineInverterFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2ElectricMachineInverterFaultFlagID fallback);
    static constexpr uint8_t V2ElectricMachineInverterFaultFlagIDWidth = 16;

    enum class V2HouseLoadInverterFault1FlagID : uint16_t
    {
        // 0x0
        ACOverCurrent = 0,
        // 0x1
        DCOverVoltage,
        // 0x2
        DCUnderVoltage,
        // 0x3
        OverTemperature,
        // 0x4
        EmergencyStop,
        // 0x5
        UnderFrequency,
        // 0x6
        OverFrequency,
        // 0x7
        ShortCircuit,
        // 0x8
        HardwareFault,
        // 0x9
        FirmwareFault,
        // 0xa
        IGBTFault,
        // 0xc
        StartTimeout = 12,
        // 0xd
        FuseNotOK,
    };

    const char* ToString(V2HouseLoadInverterFault1FlagID myV2HouseLoadInverterFault1FlagID, bool abbreviated = false);
    V2HouseLoadInverterFault1FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2HouseLoadInverterFault1FlagID fallback);
    static constexpr uint8_t V2HouseLoadInverterFault1FlagIDWidth = 16;

    enum class V2HouseLoadInverterFault2FlagID : uint16_t
    {
        // 0x0
        SwitchTouGridControlFailed = 0,
    };

    const char* ToString(V2HouseLoadInverterFault2FlagID myV2HouseLoadInverterFault2FlagID, bool abbreviated = false);
    V2HouseLoadInverterFault2FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2HouseLoadInverterFault2FlagID fallback);
    static constexpr uint8_t V2HouseLoadInverterFault2FlagIDWidth = 16;

    enum class V2InverterWarning1FlagID : uint16_t
    {
        // 0x0
        CommunicationTimeout = 0,
        // 0x1
        JunctionOverTemperature,
        // 0x2
        BasePlateOverTemperature,
        // 0x3
        Derating,
    };

    const char* ToString(V2InverterWarning1FlagID myV2InverterWarning1FlagID, bool abbreviated = false);
    V2InverterWarning1FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2InverterWarning1FlagID fallback);
    static constexpr uint8_t V2InverterWarning1FlagIDWidth = 16;

    enum class V2InverterWarning2FlagID : uint16_t
    {
        // 0x0
        LocalPanelCommunicationTimeout = 0,
    };

    const char* ToString(V2InverterWarning2FlagID myV2InverterWarning2FlagID, bool abbreviated = false);
    V2InverterWarning2FlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2InverterWarning2FlagID fallback);
    static constexpr uint8_t V2InverterWarning2FlagIDWidth = 16;

    enum class EngineStatusFlagID : uint16_t
    {
        // 0x0
        ReadyToLoad = 0,
        // 0x1
        RemoteControl,
        // 0x2
        EmergencyStop,
    };

    const char* ToString(EngineStatusFlagID myEngineStatusFlagID, bool abbreviated = false);
    EngineStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::EngineStatusFlagID fallback);
    static constexpr uint8_t EngineStatusFlagIDWidth = 16;

    enum class EngineFaultFlagID : uint16_t
    {
        // 0x0
        ECUTripped = 0,
        // 0x1
        ReadyToLoadLost,
        // 0x2
        StartTimeout,
        // 0x3
        EmergencyStop,
        // 0x4
        NotFollowingReference,
    };

    const char* ToString(EngineFaultFlagID myEngineFaultFlagID, bool abbreviated = false);
    EngineFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::EngineFaultFlagID fallback);
    static constexpr uint8_t EngineFaultFlagIDWidth = 16;

    enum class EngineWarningFlagID : uint16_t
    {
        // 0x0
        NotFollowingReference = 0,
        // 0x2
        ReadyToLoadDropped = 2,
    };

    const char* ToString(EngineWarningFlagID myEngineWarningFlagID, bool abbreviated = false);
    EngineWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::EngineWarningFlagID fallback);
    static constexpr uint8_t EngineWarningFlagIDWidth = 16;

    enum class GensetFaultFlagID : uint16_t
    {
        // 0x2
        UWindingOverTemperatureFault = 2,
        // 0x3
        VWindingOverTemperatureFault,
        // 0x4
        WWindingOverTemperatureFault,
    };

    const char* ToString(GensetFaultFlagID myGensetFaultFlagID, bool abbreviated = false);
    GensetFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::GensetFaultFlagID fallback);
    static constexpr uint8_t GensetFaultFlagIDWidth = 16;

    enum class MotorFaultFlagID : uint16_t
    {
        // 0x0
        DEndBearingOverTemperatureFault = 0,
        // 0x1
        NEndBearingOverTemperatureFault,
        // 0x2
        UWindingOverTemperatureFault,
        // 0x3
        VWindingOverTemperatureFault,
        // 0x4
        WWindingOverTemperatureFault,
    };

    const char* ToString(MotorFaultFlagID myMotorFaultFlagID, bool abbreviated = false);
    MotorFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::MotorFaultFlagID fallback);
    static constexpr uint8_t MotorFaultFlagIDWidth = 16;

    enum class TransformerFaultFlagID : uint16_t
    {
        // 0x0
        FilterOverTemperatureFault = 0,
        // 0x2
        UWindingOverTemperatureFault = 2,
        // 0x3
        VWindingOverTemperatureFault,
        // 0x4
        WWindingOverTemperatureFault,
    };

    const char* ToString(TransformerFaultFlagID myTransformerFaultFlagID, bool abbreviated = false);
    TransformerFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::TransformerFaultFlagID fallback);
    static constexpr uint8_t TransformerFaultFlagIDWidth = 16;

    enum class MotorWarningFlagID : uint16_t
    {
        // 0x0
        DEndBearingOverTemperatureWarning = 0,
        // 0x1
        NEndBearingOverTemperatureWarning,
        // 0x2
        UWindingOverTemperatureWarning,
        // 0x3
        VWindingOverTemperatureWarning,
        // 0x4
        WWindingOverTemperatureWarning,
        // 0x5
        DEndBearingPt100Invalid,
        // 0x6
        NEndBearingPt100Invalid,
        // 0x7
        UWindingPt100Invalid,
        // 0x8
        VWindingPt100Invalid,
        // 0x9
        WWindingPt100Invalid,
    };

    const char* ToString(MotorWarningFlagID myMotorWarningFlagID, bool abbreviated = false);
    MotorWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::MotorWarningFlagID fallback);
    static constexpr uint8_t MotorWarningFlagIDWidth = 16;

    enum class GensetWarningFlagID : uint16_t
    {
        // 0x2
        UWindingOverTemperatureWarning = 2,
        // 0x3
        VWindingOverTemperatureWarning,
        // 0x4
        WWindingOverTemperatureWarning,
        // 0x7
        UWindingPt100Invalid = 7,
        // 0x8
        VWindingPt100Invalid,
        // 0x9
        WWindingPt100Invalid,
    };

    const char* ToString(GensetWarningFlagID myGensetWarningFlagID, bool abbreviated = false);
    GensetWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::GensetWarningFlagID fallback);
    static constexpr uint8_t GensetWarningFlagIDWidth = 16;

    enum class TransformerWarningFlagID : uint16_t
    {
        // 0x0
        FilterOverTemperatureWarning = 0,
        // 0x2
        UWindingOverTemperatureWarning = 2,
        // 0x3
        VWindingOverTemperatureWarning,
        // 0x4
        WWindingOverTemperatureWarning,
        // 0x5
        FilterPt100Invalid,
        // 0x7
        UWindingPt100Invalid = 7,
        // 0x8
        VWindingPt100Invalid,
        // 0x9
        WWindingPt100Invalid,
    };

    const char* ToString(TransformerWarningFlagID myTransformerWarningFlagID, bool abbreviated = false);
    TransformerWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::TransformerWarningFlagID fallback);
    static constexpr uint8_t TransformerWarningFlagIDWidth = 16;

    enum class V2ConverterState : uint16_t
    {
        // 0x0
        NotRunning = 0,
        // 0x1
        Running,
        // 0x2
        Tripped,
        // 0x3
        CommunicationLoss,
        // 0x4
        CommunicationInitializing,
        // 0x5
        CommunicationError,
    };

    const char* ToString(V2ConverterState myV2ConverterState, bool abbreviated = false);
    V2ConverterState StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2ConverterState fallback);
    static constexpr uint8_t V2ConverterStateWidth = 16;

    enum class V2StoreModuleState : uint16_t
    {
        // 0x0
        ConverterStarting = 0,
        // 0x1
        ConverterStopping,
        // 0x2
        ESSStarting,
        // 0x3
        ESSStopping,
        // 0x4
        Offline,
        // 0x5
        ReadyToStart,
        // 0x6
        Online,
        // 0x7
        LimitRampDownWait,
        // 0x8
        Tripped,
        // 0x9
        Standby,
        // 0xa
        LimitRampDownWaitForStandby,
        // 0xb
        ConverterStoppingForStandby,
        // 0xc
        ConverterStartingFromStandby,
        // 0xffff
        Unknown = 65535,
    };

    const char* ToString(V2StoreModuleState myV2StoreModuleState, bool abbreviated = false);
    V2StoreModuleState StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2StoreModuleState fallback);
    static constexpr uint8_t V2StoreModuleStateWidth = 16;

    enum class V2DCDCConverterStatusFlagID : uint16_t
    {
        // 0x0
        Running = 0,
        // 0x1
        ReadyToRun,
        // 0x2
        Tripped,
        // 0x5
        CommunicationOK = 5,
        // 0x7
        FuseOK = 7,
    };

    const char* ToString(V2DCDCConverterStatusFlagID myV2DCDCConverterStatusFlagID, bool abbreviated = false);
    V2DCDCConverterStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2DCDCConverterStatusFlagID fallback);
    static constexpr uint8_t V2DCDCConverterStatusFlagIDWidth = 16;

    enum class V2DCDCConverterFaultFlagID : uint16_t
    {
        // 0x0
        ACOvercurrent = 0,
        // 0x1
        DCOvervoltage,
        // 0x2
        DCUndervoltage,
        // 0x3
        OverTemperature,
        // 0x4
        EmergencyStop,
        // 0x7
        ShortCircuit = 7,
        // 0x8
        HardwareFault,
        // 0x9
        FirmwareFault,
        // 0xa
        InductorUTemperatureFault,
        // 0xb
        InductorVTemperatureFault,
        // 0xc
        InductorWTemperatureFault,
        // 0xd
        ConverterUnexpectedStop,
        // 0xe
        FuseNotOK,
        // 0xf
        Tripped,
    };

    const char* ToString(V2DCDCConverterFaultFlagID myV2DCDCConverterFaultFlagID, bool abbreviated = false);
    V2DCDCConverterFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2DCDCConverterFaultFlagID fallback);
    static constexpr uint8_t V2DCDCConverterFaultFlagIDWidth = 16;

    enum class V2DCDCConverterWarningFlagID : uint16_t
    {
        // 0x0
        BaseplateTemperatureWarning = 0,
        // 0x1
        CommunicationTimeout,
        // 0x2
        InductorUOverTemperature,
        // 0x3
        InductorVOverTemperature,
        // 0x4
        InductorWOverTemperature,
        // 0x5
        InductorUPt100Invalid,
        // 0x6
        InductorVPt100Invalid,
        // 0x7
        InductorWPt100Invalid,
        // 0x8
        JunctionTemperatureWarning,
    };

    const char* ToString(V2DCDCConverterWarningFlagID myV2DCDCConverterWarningFlagID, bool abbreviated = false);
    V2DCDCConverterWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::V2DCDCConverterWarningFlagID fallback);
    static constexpr uint8_t V2DCDCConverterWarningFlagIDWidth = 16;

    enum class BatteryStringGroupStatusFlagID : uint16_t
    {
        // 0x0
        BatteryFuseOK = 0,
        // 0x1
        CircuitBreakerClosed,
    };

    const char* ToString(BatteryStringGroupStatusFlagID myBatteryStringGroupStatusFlagID, bool abbreviated = false);
    BatteryStringGroupStatusFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::BatteryStringGroupStatusFlagID fallback);
    static constexpr uint8_t BatteryStringGroupStatusFlagIDWidth = 16;

    enum class BatteryStringGroupWarningFlagID : uint16_t
    {
        // 0x2
        CommunicationTimeout = 2,
        // 0x3
        SOCLow,
        // 0x4
        SOCLowLow,
    };

    const char* ToString(BatteryStringGroupWarningFlagID myBatteryStringGroupWarningFlagID, bool abbreviated = false);
    BatteryStringGroupWarningFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::BatteryStringGroupWarningFlagID fallback);
    static constexpr uint8_t BatteryStringGroupWarningFlagIDWidth = 16;

    enum class BatteryStringGroupFaultFlagID : uint16_t
    {
        // 0x0
        BatteryFuseNotOK = 0,
        // 0x1
        Tripped,
        // 0x2
        UnexpectedStop,
        // 0x3
        EmergencyStop,
        // 0x4
        ConnectionBoxCircuitBreakerTripped,
        // 0x5
        CircuitBreakerUnexpectedlyOpenedWhileRunning,
    };

    const char* ToString(BatteryStringGroupFaultFlagID myBatteryStringGroupFaultFlagID, bool abbreviated = false);
    BatteryStringGroupFaultFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::BatteryStringGroupFaultFlagID fallback);
    static constexpr uint8_t BatteryStringGroupFaultFlagIDWidth = 16;

    enum class HotelModuleState : uint16_t
    {
        // 0x0
        Offline = 0,
        // 0x1
        ReadyToStart,
        // 0x2
        StartingInGridMode,
        // 0x3
        StartingInShoreMode,
        // 0x4
        OnlineInGridMode,
        // 0x5
        OnlineInShoreMode,
        // 0x6
        StoppingInShoreMode,
        // 0x7
        StoppingInGridMode,
        // 0x8
        Tripped,
        // 0xffff
        Unknown = 65535,
    };

    const char* ToString(HotelModuleState myHotelModuleState, bool abbreviated = false);
    HotelModuleState StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::HotelModuleState fallback);
    static constexpr uint8_t HotelModuleStateWidth = 16;

    enum class PropulsionModuleState : uint16_t
    {
        // 0x0
        Offline = 0,
        // 0x1
        ReadyToStart,
        // 0x2
        Running,
        // 0x3
        Tripped,
        // 0xffff
        Unknown = 65535,
    };

    const char* ToString(PropulsionModuleState myPropulsionModuleState, bool abbreviated = false);
    PropulsionModuleState StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::PropulsionModuleState fallback);
    static constexpr uint8_t PropulsionModuleStateWidth = 16;

    enum class ModuleResetCommandFlagID : uint16_t
    {
        // 0x0
        Reset = 0,
    };

    const char* ToString(ModuleResetCommandFlagID myModuleResetCommandFlagID, bool abbreviated = false);
    ModuleResetCommandFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ModuleResetCommandFlagID fallback);
    static constexpr uint8_t ModuleResetCommandFlagIDWidth = 16;

    enum class ModeResetCommand : uint16_t
    {
        // 0x0
        NoAction = 0,
        // 0x1
        ModeReset,
    };

    const char* ToString(ModeResetCommand myModeResetCommand, bool abbreviated = false);
    ModeResetCommand StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ModeResetCommand fallback);
    static constexpr uint8_t ModeResetCommandWidth = 16;

    enum class ModuleManualCommandFlagID : uint16_t
    {
        // 0x0
        ManualControl = 0,
        // 0x1
        Start,
        // 0x2
        Stop,
    };

    const char* ToString(ModuleManualCommandFlagID myModuleManualCommandFlagID, bool abbreviated = false);
    ModuleManualCommandFlagID StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::ModuleManualCommandFlagID fallback);
    static constexpr uint8_t ModuleManualCommandFlagIDWidth = 16;

    enum class GensetInverterSubSections : uint16_t
    {
        // 0x0
        Binding = 0,
        InverterLayout1,
        InverterLayout2,
    };

    const char* ToString(GensetInverterSubSections myGensetInverterSubSections, bool abbreviated = false);
    GensetInverterSubSections StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::GensetInverterSubSections fallback);
    static constexpr uint8_t GensetInverterSubSectionsWidth = 16;

    enum class PropulsionInverterSubSections : uint16_t
    {
        // 0x0
        Binding = 0,
        InverterLayout1,
        InverterLayout2,
    };

    const char* ToString(PropulsionInverterSubSections myPropulsionInverterSubSections, bool abbreviated = false);
    PropulsionInverterSubSections StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::PropulsionInverterSubSections fallback);
    static constexpr uint8_t PropulsionInverterSubSectionsWidth = 16;

    enum class HouseInverterSubSections : uint16_t
    {
        // 0x0
        Binding = 0,
        InverterLayout1,
        InverterLayout2,
    };

    const char* ToString(HouseInverterSubSections myHouseInverterSubSections, bool abbreviated = false);
    HouseInverterSubSections StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::HouseInverterSubSections fallback);
    static constexpr uint8_t HouseInverterSubSectionsWidth = 16;

    enum class FilterSubSections : uint16_t
    {
        // 0x0
        Binding = 0,
        Layout,
    };

    const char* ToString(FilterSubSections myFilterSubSections, bool abbreviated = false);
    FilterSubSections StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::FilterSubSections fallback);
    static constexpr uint8_t FilterSubSectionsWidth = 16;

    enum class DCDCConverterSubSections : uint16_t
    {
        // 0x0
        Binding = 0,
        Layout,
    };

    const char* ToString(DCDCConverterSubSections myDCDCConverterSubSections, bool abbreviated = false);
    DCDCConverterSubSections StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::DCDCConverterSubSections fallback);
    static constexpr uint8_t DCDCConverterSubSectionsWidth = 16;

    enum class BatteryStringGroupSubSections : uint16_t
    {
        // 0x0
        Binding = 0,
        Layout,
    };

    const char* ToString(BatteryStringGroupSubSections myBatteryStringGroupSubSections, bool abbreviated = false);
    BatteryStringGroupSubSections StringTo(const char* pinput, HamJet::Types::DanfossECSTypes::BatteryStringGroupSubSections fallback);
    static constexpr uint8_t BatteryStringGroupSubSectionsWidth = 16;


    // Types

    // ****************POWER******************

    class Power
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Invalid = 32767,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32766 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32766 };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1000;

        static const char* ToString(Power myPower);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Power FromConstant( T value )
        {
            return Power{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  W
        constexpr Power() : _value( FromConstant( 0 ) ) { }

        explicit Power( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Power( BaseT value ) : _value( value ) { }
        constexpr Power( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Power operator+( const Power& other ) const
        {
            return Power( _value + other._value );
        }

        Power operator-( const Power& other ) const
        {
            return Power( _value - other._value );
        }

        // Pre-increment
        Power& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Power operator++(int)
        {
            Power original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Power& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Power operator--(int)
        {
            Power original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TORQUE******************

    class Torque
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Nm";
        static constexpr auto& Units = u8" Nm";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Invalid = 32767,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32766 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32766 };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Torque myTorque);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Torque FromConstant( T value )
        {
            return Torque{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  Nm
        constexpr Torque() : _value( FromConstant( 0 ) ) { }

        explicit Torque( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Torque( BaseT value ) : _value( value ) { }
        constexpr Torque( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Torque operator+( const Torque& other ) const
        {
            return Torque( _value + other._value );
        }

        Torque operator-( const Torque& other ) const
        {
            return Torque( _value - other._value );
        }

        // Pre-increment
        Torque& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Torque operator++(int)
        {
            Torque original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Torque& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Torque operator--(int)
        {
            Torque original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************RPM******************

    class RPM
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Invalid = 32767,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32766 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32766 };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(RPM myRPM);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPM FromConstant( T value )
        {
            return RPM{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  RPM
        constexpr RPM() : _value( FromConstant( 0 ) ) { }

        explicit RPM( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit RPM( BaseT value ) : _value( value ) { }
        constexpr RPM( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        RPM operator+( const RPM& other ) const
        {
            return RPM( _value + other._value );
        }

        RPM operator-( const RPM& other ) const
        {
            return RPM( _value - other._value );
        }

        // Pre-increment
        RPM& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        RPM operator++(int)
        {
            RPM original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        RPM& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        RPM operator--(int)
        {
            RPM original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TEMPERATURE******************

    class Temperature
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " degC";
        static constexpr auto& Units = u8" degC";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Invalid = 32767,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32766 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32766 };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Temperature myTemperature);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Temperature FromConstant( T value )
        {
            return Temperature{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  degC
        constexpr Temperature() : _value( FromConstant( 0 ) ) { }

        explicit Temperature( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Temperature( BaseT value ) : _value( value ) { }
        constexpr Temperature( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Temperature operator+( const Temperature& other ) const
        {
            return Temperature( _value + other._value );
        }

        Temperature operator-( const Temperature& other ) const
        {
            return Temperature( _value - other._value );
        }

        // Pre-increment
        Temperature& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Temperature operator++(int)
        {
            Temperature original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Temperature& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Temperature operator--(int)
        {
            Temperature original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************PERCENTAGE******************

    class Percentage
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Invalid = 32767,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32766 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32766 };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Percentage myPercentage);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Percentage FromConstant( T value )
        {
            return Percentage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  %
        constexpr Percentage() : _value( FromConstant( 0 ) ) { }

        explicit Percentage( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Percentage( BaseT value ) : _value( value ) { }
        constexpr Percentage( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Percentage operator+( const Percentage& other ) const
        {
            return Percentage( _value + other._value );
        }

        Percentage operator-( const Percentage& other ) const
        {
            return Percentage( _value - other._value );
        }

        // Pre-increment
        Percentage& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Percentage operator++(int)
        {
            Percentage original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Percentage& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Percentage operator--(int)
        {
            Percentage original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************VOLTAGE******************

    class Voltage
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Invalid = 32767,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32766 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32766 };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Voltage myVoltage);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Voltage FromConstant( T value )
        {
            return Voltage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  V
        constexpr Voltage() : _value( FromConstant( 0 ) ) { }

        explicit Voltage( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Voltage( BaseT value ) : _value( value ) { }
        constexpr Voltage( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Voltage operator+( const Voltage& other ) const
        {
            return Voltage( _value + other._value );
        }

        Voltage operator-( const Voltage& other ) const
        {
            return Voltage( _value - other._value );
        }

        // Pre-increment
        Voltage& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Voltage operator++(int)
        {
            Voltage original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Voltage& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Voltage operator--(int)
        {
            Voltage original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************CURRENT******************

    class Current
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Invalid = 32767,
        };

        static constexpr Values Minimum{ -32768 };
        static constexpr Values Maximum{ 32766 };
        static constexpr Values NominalMinimum{ -32768 };
        static constexpr Values NominalMaximum{ 32766 };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Current myCurrent);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Current FromConstant( T value )
        {
            return Current{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  A
        constexpr Current() : _value( FromConstant( 0 ) ) { }

        explicit Current( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Current( BaseT value ) : _value( value ) { }
        constexpr Current( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Current operator+( const Current& other ) const
        {
            return Current( _value + other._value );
        }

        Current operator-( const Current& other ) const
        {
            return Current( _value - other._value );
        }

        // Pre-increment
        Current& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Current operator++(int)
        {
            Current original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Current& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Current operator--(int)
        {
            Current original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************TIME******************

    class Time
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Invalid = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65534u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65534u };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 60u;

        static const char* ToString(Time myTime);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Time FromConstant( T value )
        {
            return Time{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr Time() : _value( Time::Values::Invalid ) { }

        explicit Time( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Time( BaseT value ) : _value( value ) { }
        constexpr Time( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Time operator+( const Time& other ) const
        {
            return Time( _value + other._value );
        }

        Time operator-( const Time& other ) const
        {
            return Time( _value - other._value );
        }

        // Pre-increment
        Time& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        Time operator++(int)
        {
            Time original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        Time& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        Time operator--(int)
        {
            Time original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( _value <= Maximum );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

    // ****************FREQUENCY******************

    class Frequency
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " Hz";
        static constexpr auto& Units = u8" Hz";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            Invalid = 32767,
        };

        static constexpr Values Minimum{ -32750 };
        static constexpr Values Maximum{ 32750 };
        static constexpr Values NominalMinimum{ -32750 };
        static constexpr Values NominalMaximum{ 32750 };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10;
        static constexpr auto ScaleMul = 10;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(Frequency myFrequency);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Frequency FromConstant( T value )
        {
            return Frequency{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Invalid
        constexpr Frequency() : _value( Frequency::Values::Invalid ) { }

        explicit Frequency( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit Frequency( BaseT value ) : _value( value ) { }
        constexpr Frequency( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        Frequency operator+( const Frequency& other ) const
        {
            return Frequency( _value + other._value );
        }

        Frequency operator-( const Frequency& other ) const
        {
            return Frequency( _value - other._value );
        }

        // Note: no increment/decrement operator for Types where the Scale isn't 1 as it isn't
        // clear if the operators should increment/decrement the base value or the physical value.
        // If you really need this, start a discussion at HLDM, or consider adding +=/-= instead.
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            return IsInRange();
        }

        constexpr bool IsInRange() const
        {
            return ( ( Minimum <= _value ) && ( _value <= Maximum ) );
        }

        /// Convert the value to float.
        /// If the value is not In-Range, returns the fallback.
        ///
        constexpr float ToFloat( float fallback = NAN ) const
        {
            return IsInRange() ? ( ( static_cast<float>( _value ) + Offset ) * ScaleDiv / ScaleMul )
                               : fallback;
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto<BaseT, Width>( BaseValue(), packer );
        }

    protected:
        BaseT _value;
    };

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline DanfossECSTypes::V1ConverterStatusFlagID Default<DanfossECSTypes::V1ConverterStatusFlagID>()
    {
        return DanfossECSTypes::V1ConverterStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V1ConverterStatusFlagID>()
    {
        return DanfossECSTypes::V1ConverterStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V1ConverterStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V1ConverterStatusFlagID::Running:
        case DanfossECSTypes::V1ConverterStatusFlagID::Tripped:
        case DanfossECSTypes::V1ConverterStatusFlagID::LocalControl:
        case DanfossECSTypes::V1ConverterStatusFlagID::CANFailure:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V1ModuleState Default<DanfossECSTypes::V1ModuleState>()
    {
        return DanfossECSTypes::V1ModuleState::Initializing;
    }
    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V1ModuleState>()
    {
        return DanfossECSTypes::V1ModuleStateWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V1ModuleState value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V1ModuleState::Initializing:
        case DanfossECSTypes::V1ModuleState::Offline:
        case DanfossECSTypes::V1ModuleState::PendingOnline:
        case DanfossECSTypes::V1ModuleState::Online:
        case DanfossECSTypes::V1ModuleState::PendingOffline:
        case DanfossECSTypes::V1ModuleState::Tripped:
        case DanfossECSTypes::V1ModuleState::AppError:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::InverterFault1FlagID Default<DanfossECSTypes::InverterFault1FlagID>()
    {
        return DanfossECSTypes::InverterFault1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::InverterFault1FlagID>()
    {
        return DanfossECSTypes::InverterFault1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::InverterFault1FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::InverterFault1FlagID::InverterFault:
        case DanfossECSTypes::InverterFault1FlagID::SubSystemInitializationFault:
        case DanfossECSTypes::InverterFault1FlagID::SubSystemGoToOnlineTimeoutFault:
        case DanfossECSTypes::InverterFault1FlagID::InverterStartTimeoutFault:
        case DanfossECSTypes::InverterFault1FlagID::MotorDEndBearingOverTemperatureFault:
        case DanfossECSTypes::InverterFault1FlagID::MotorNEndBearingOverTemperatureFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::InverterFault2FlagID Default<DanfossECSTypes::InverterFault2FlagID>()
    {
        return DanfossECSTypes::InverterFault2FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::InverterFault2FlagID>()
    {
        return DanfossECSTypes::InverterFault2FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::InverterFault2FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::InverterFault2FlagID::InverterOverCurrentFaultHW:
        case DanfossECSTypes::InverterFault2FlagID::InverterOverVoltageFaultHW:
        case DanfossECSTypes::InverterFault2FlagID::InverterShortCircuitFault:
        case DanfossECSTypes::InverterFault2FlagID::InverterIGBTFault:
        case DanfossECSTypes::InverterFault2FlagID::InverterOverTemperatureFault:
        case DanfossECSTypes::InverterFault2FlagID::InverterOverCurrentFaultSW:
        case DanfossECSTypes::InverterFault2FlagID::InverterOverVoltageFaultSW:
        case DanfossECSTypes::InverterFault2FlagID::InverterOverSpeedFault:
        case DanfossECSTypes::InverterFault2FlagID::InverterOverFrequencyFault:
        case DanfossECSTypes::InverterFault2FlagID::InverterEmergencyStop:
        case DanfossECSTypes::InverterFault2FlagID::InverterSoftwareFault:
        case DanfossECSTypes::InverterFault2FlagID::MotorWindingOverTemperatureFault:
        case DanfossECSTypes::InverterFault2FlagID::InverterDCLinkUnderVoltageFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V1InverterWarningFlagID Default<DanfossECSTypes::V1InverterWarningFlagID>()
    {
        return DanfossECSTypes::V1InverterWarningFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V1InverterWarningFlagID>()
    {
        return DanfossECSTypes::V1InverterWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V1InverterWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V1InverterWarningFlagID::MotorWindingOverTemperatureWarning:
        case DanfossECSTypes::V1InverterWarningFlagID::InverterOverTemperatureWarning:
        case DanfossECSTypes::V1InverterWarningFlagID::MotorDEndBearingOverTemperatureWarning:
        case DanfossECSTypes::V1InverterWarningFlagID::MotorNEndBearingOverTemperatureWarning:
        case DanfossECSTypes::V1InverterWarningFlagID::InverterCANCommunicationTimeoutWarning:
        case DanfossECSTypes::V1InverterWarningFlagID::InverterPowerLimitedWarning:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::EnergyStorageSystemFaultFlagID Default<DanfossECSTypes::EnergyStorageSystemFaultFlagID>()
    {
        return DanfossECSTypes::EnergyStorageSystemFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::EnergyStorageSystemFaultFlagID>()
    {
        return DanfossECSTypes::EnergyStorageSystemFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::EnergyStorageSystemFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::EnergyStorageSystemFaultFlagID::BatteryConverterFault:
        case DanfossECSTypes::EnergyStorageSystemFaultFlagID::BatteryFault:
        case DanfossECSTypes::EnergyStorageSystemFaultFlagID::BatterySubsystemInitializationFault:
        case DanfossECSTypes::EnergyStorageSystemFaultFlagID::BatteryGoToOnlineTimeoutFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::EnergyStorageSystemWarningFlagID Default<DanfossECSTypes::EnergyStorageSystemWarningFlagID>()
    {
        return DanfossECSTypes::EnergyStorageSystemWarningFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::EnergyStorageSystemWarningFlagID>()
    {
        return DanfossECSTypes::EnergyStorageSystemWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::EnergyStorageSystemWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::EnergyStorageSystemWarningFlagID::BatteryCommunicationTimeoutWarning:
        case DanfossECSTypes::EnergyStorageSystemWarningFlagID::BatteryConverterCANCommunicationTimeoutWarning:
        case DanfossECSTypes::EnergyStorageSystemWarningFlagID::BatteryFilterCoilPackOverTemperatureWarning:
        case DanfossECSTypes::EnergyStorageSystemWarningFlagID::BatteryConverterOverTemperatureWarning:
        case DanfossECSTypes::EnergyStorageSystemWarningFlagID::BatteryTemperatureWarning:
        case DanfossECSTypes::EnergyStorageSystemWarningFlagID::BatteryOverCurrentWarning:
        case DanfossECSTypes::EnergyStorageSystemWarningFlagID::BatteryOverVoltageWarning:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::DCLinkStatusFlagID Default<DanfossECSTypes::DCLinkStatusFlagID>()
    {
        return DanfossECSTypes::DCLinkStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::DCLinkStatusFlagID>()
    {
        return DanfossECSTypes::DCLinkStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::DCLinkStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::DCLinkStatusFlagID::DCLinkUp:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::DCLinkWarningFlagID Default<DanfossECSTypes::DCLinkWarningFlagID>()
    {
        return DanfossECSTypes::DCLinkWarningFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::DCLinkWarningFlagID>()
    {
        return DanfossECSTypes::DCLinkWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::DCLinkWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::DCLinkWarningFlagID::Warning:
        case DanfossECSTypes::DCLinkWarningFlagID::InsulationFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ModeStatusFlagID Default<DanfossECSTypes::ModeStatusFlagID>()
    {
        return DanfossECSTypes::ModeStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ModeStatusFlagID>()
    {
        return DanfossECSTypes::ModeStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ModeStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ModeStatusFlagID::Off:
        case DanfossECSTypes::ModeStatusFlagID::DieselElectric:
        case DanfossECSTypes::ModeStatusFlagID::Hybrid:
        case DanfossECSTypes::ModeStatusFlagID::Electric:
        case DanfossECSTypes::ModeStatusFlagID::ShoreCharging:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::VesselStatus1FlagID Default<DanfossECSTypes::VesselStatus1FlagID>()
    {
        return DanfossECSTypes::VesselStatus1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::VesselStatus1FlagID>()
    {
        return DanfossECSTypes::VesselStatus1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::VesselStatus1FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::VesselStatus1FlagID::ModeTimeout:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V1ConverterFaultFlagID Default<DanfossECSTypes::V1ConverterFaultFlagID>()
    {
        return DanfossECSTypes::V1ConverterFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V1ConverterFaultFlagID>()
    {
        return DanfossECSTypes::V1ConverterFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V1ConverterFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterOverCurrentFaultHW:
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterOverVoltageFaultHW:
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterShortCircuitFault:
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterIGBTFault:
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterOverTemperatureFault:
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterOverCurrentFaultSW:
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterOverVoltageFaultSW:
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterEmergencyStop:
        case DanfossECSTypes::V1ConverterFaultFlagID::ConverterSoftwareFault:
        case DanfossECSTypes::V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::PropulsionMode Default<DanfossECSTypes::PropulsionMode>()
    {
        return DanfossECSTypes::PropulsionMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::PropulsionMode>()
    {
        return DanfossECSTypes::PropulsionModeWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::PropulsionMode value )
    {
        switch ( value )
        {
        case DanfossECSTypes::PropulsionMode::Unknown:
        case DanfossECSTypes::PropulsionMode::PropOff:
        case DanfossECSTypes::PropulsionMode::PropPTI:
        case DanfossECSTypes::PropulsionMode::PropPTO:
        case DanfossECSTypes::PropulsionMode::PropPTIBoost:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::AllowedPropulsionModesFlagID Default<DanfossECSTypes::AllowedPropulsionModesFlagID>()
    {
        return DanfossECSTypes::AllowedPropulsionModesFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::AllowedPropulsionModesFlagID>()
    {
        return DanfossECSTypes::AllowedPropulsionModesFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::AllowedPropulsionModesFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::AllowedPropulsionModesFlagID::PropOff:
        case DanfossECSTypes::AllowedPropulsionModesFlagID::PropPTI:
        case DanfossECSTypes::AllowedPropulsionModesFlagID::PropPTO:
        case DanfossECSTypes::AllowedPropulsionModesFlagID::PropPTIBoost:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::VesselRequirementsFlagID Default<DanfossECSTypes::VesselRequirementsFlagID>()
    {
        return DanfossECSTypes::VesselRequirementsFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::VesselRequirementsFlagID>()
    {
        return DanfossECSTypes::VesselRequirementsFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::VesselRequirementsFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::VesselRequirementsFlagID::CoolingFlowNotOK:
        case DanfossECSTypes::VesselRequirementsFlagID::ReferenceNotAtZero:
        case DanfossECSTypes::VesselRequirementsFlagID::ACIsolatorsOpen:
        case DanfossECSTypes::VesselRequirementsFlagID::FusesNotOK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::PropulsionStateFlagID Default<DanfossECSTypes::PropulsionStateFlagID>()
    {
        return DanfossECSTypes::PropulsionStateFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::PropulsionStateFlagID>()
    {
        return DanfossECSTypes::PropulsionStateFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::PropulsionStateFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::PropulsionStateFlagID::PropulsionOff:
        case DanfossECSTypes::PropulsionStateFlagID::PropulsionRunning:
        case DanfossECSTypes::PropulsionStateFlagID::PropulsionTransitioning:
        case DanfossECSTypes::PropulsionStateFlagID::PropulsionFailed:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::BatteryConnectionMode Default<DanfossECSTypes::BatteryConnectionMode>()
    {
        return DanfossECSTypes::BatteryConnectionMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::BatteryConnectionMode>()
    {
        return DanfossECSTypes::BatteryConnectionModeWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::BatteryConnectionMode value )
    {
        switch ( value )
        {
        case DanfossECSTypes::BatteryConnectionMode::Unknown:
        case DanfossECSTypes::BatteryConnectionMode::Discharge:
        case DanfossECSTypes::BatteryConnectionMode::Charge:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::PowerplantNotificationFlagID Default<DanfossECSTypes::PowerplantNotificationFlagID>()
    {
        return DanfossECSTypes::PowerplantNotificationFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::PowerplantNotificationFlagID>()
    {
        return DanfossECSTypes::PowerplantNotificationFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::PowerplantNotificationFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::PowerplantNotificationFlagID::AutomaticGeneratorStartDeactivated:
        case DanfossECSTypes::PowerplantNotificationFlagID::AutomaticGeneratorStartBecauseBatteryIsNotAvailable:
        case DanfossECSTypes::PowerplantNotificationFlagID::AutomaticGeneratorStartBecauseLowBatterySOC:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ManualEnableFlagID Default<DanfossECSTypes::ManualEnableFlagID>()
    {
        return DanfossECSTypes::ManualEnableFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ManualEnableFlagID>()
    {
        return DanfossECSTypes::ManualEnableFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ManualEnableFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ManualEnableFlagID::EnablePowerplant:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ManualDisableFlagID Default<DanfossECSTypes::ManualDisableFlagID>()
    {
        return DanfossECSTypes::ManualDisableFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ManualDisableFlagID>()
    {
        return DanfossECSTypes::ManualDisableFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ManualDisableFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ManualDisableFlagID::DisablePowerplant:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::FuseStatusFlagID Default<DanfossECSTypes::FuseStatusFlagID>()
    {
        return DanfossECSTypes::FuseStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::FuseStatusFlagID>()
    {
        return DanfossECSTypes::FuseStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::FuseStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::FuseStatusFlagID::SBPropInverterFuseStatus:
        case DanfossECSTypes::FuseStatusFlagID::PSPropInverterFuseStatus:
        case DanfossECSTypes::FuseStatusFlagID::CoolerFuseStatus:
        case DanfossECSTypes::FuseStatusFlagID::BatteryFuseStatus:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::FuseWarningsFlagID Default<DanfossECSTypes::FuseWarningsFlagID>()
    {
        return DanfossECSTypes::FuseWarningsFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::FuseWarningsFlagID>()
    {
        return DanfossECSTypes::FuseWarningsFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::FuseWarningsFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::FuseWarningsFlagID::SBOuterPropInverterFuseNotOK:
        case DanfossECSTypes::FuseWarningsFlagID::PSOuterPropInverterFuseNotOK:
        case DanfossECSTypes::FuseWarningsFlagID::CoolerFuseNotOK:
        case DanfossECSTypes::FuseWarningsFlagID::BatteryFuseNotOK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::AlarmStatusFlagID Default<DanfossECSTypes::AlarmStatusFlagID>()
    {
        return DanfossECSTypes::AlarmStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::AlarmStatusFlagID>()
    {
        return DanfossECSTypes::AlarmStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::AlarmStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::AlarmStatusFlagID::FaultActive:
        case DanfossECSTypes::AlarmStatusFlagID::NewFaultPulse:
        case DanfossECSTypes::AlarmStatusFlagID::WarningActive:
        case DanfossECSTypes::AlarmStatusFlagID::NewWarningPulse:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::IOWarningWord1FlagID Default<DanfossECSTypes::IOWarningWord1FlagID>()
    {
        return DanfossECSTypes::IOWarningWord1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::IOWarningWord1FlagID>()
    {
        return DanfossECSTypes::IOWarningWord1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::IOWarningWord1FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::IOWarningWord1FlagID::IOTerminalError:
        case DanfossECSTypes::IOWarningWord1FlagID::BusBarVoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::GeneratorEngineRPMFeedbackSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage0VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage1VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage2VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage3VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage4VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage5VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage6VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage7VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage8VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage9VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage10VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::EnergyStorage11VoltageSignalInvalid:
        case DanfossECSTypes::IOWarningWord1FlagID::Diode0CoolingModuleSignalInvalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::IOWarningWord2FlagID Default<DanfossECSTypes::IOWarningWord2FlagID>()
    {
        return DanfossECSTypes::IOWarningWord2FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::IOWarningWord2FlagID>()
    {
        return DanfossECSTypes::IOWarningWord2FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::IOWarningWord2FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::IOWarningWord2FlagID::Diode1CoolingModuleSignalInvalid:
        case DanfossECSTypes::IOWarningWord2FlagID::Diode2CoolingModuleSignalInvalid:
        case DanfossECSTypes::IOWarningWord2FlagID::Diode3CoolingModuleSignalInvalid:
        case DanfossECSTypes::IOWarningWord2FlagID::GeneratorDCCurrentSignalInvalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ConnectionLostWarningWordFlagID Default<DanfossECSTypes::ConnectionLostWarningWordFlagID>()
    {
        return DanfossECSTypes::ConnectionLostWarningWordFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ConnectionLostWarningWordFlagID>()
    {
        return DanfossECSTypes::ConnectionLostWarningWordFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ConnectionLostWarningWordFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ConnectionLostWarningWordFlagID::ConnectionToOtherECSLostWarning:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ECSStatusFlagID Default<DanfossECSTypes::ECSStatusFlagID>()
    {
        return DanfossECSTypes::ECSStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ECSStatusFlagID>()
    {
        return DanfossECSTypes::ECSStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ECSStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ECSStatusFlagID::ECSRedundantPowerSupplyOK:
        case DanfossECSTypes::ECSStatusFlagID::EthernetRingOK:
        case DanfossECSTypes::ECSStatusFlagID::HouseInverterBreakerClosed:
        case DanfossECSTypes::ECSStatusFlagID::CorvusControlACPresent:
        case DanfossECSTypes::ECSStatusFlagID::DCLinkBenderDeactivated:
        case DanfossECSTypes::ECSStatusFlagID::PropulsionPowerLimitActive:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ECSWarningWord1FlagID Default<DanfossECSTypes::ECSWarningWord1FlagID>()
    {
        return DanfossECSTypes::ECSWarningWord1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ECSWarningWord1FlagID>()
    {
        return DanfossECSTypes::ECSWarningWord1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ECSWarningWord1FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ECSWarningWord1FlagID::ECSRedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::ECSEthernetRingFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::ECSShoreChargingRedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::DCLinkRedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::GeneratorInverterRedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::BatteryConverterGroup0RedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::BatteryConverterGroup1RedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::HotelInverterRedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::Propulsion0InverterRedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::Propulsion1InverterRedundantPowerSupplyFailure:
        case DanfossECSTypes::ECSWarningWord1FlagID::DCLinkInsulationMonitorAlarm:
        case DanfossECSTypes::ECSWarningWord1FlagID::DCLinkCapacitorPressureAlarm:
        case DanfossECSTypes::ECSWarningWord1FlagID::DCLinkTemperatureHigh:
        case DanfossECSTypes::ECSWarningWord1FlagID::DCLinkTemperatureHighHigh:
        case DanfossECSTypes::ECSWarningWord1FlagID::ECS24VBreakerTripped:
        case DanfossECSTypes::ECSWarningWord1FlagID::DiodeOverTemperature:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ECSWarningWord2FlagID Default<DanfossECSTypes::ECSWarningWord2FlagID>()
    {
        return DanfossECSTypes::ECSWarningWord2FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ECSWarningWord2FlagID>()
    {
        return DanfossECSTypes::ECSWarningWord2FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ECSWarningWord2FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ECSWarningWord2FlagID::Propulsion0InverterLocalControlEmergencyStopLineFault:
        case DanfossECSTypes::ECSWarningWord2FlagID::Propulsion1InverterLocalControlEmergencyStopLineFault:
        case DanfossECSTypes::ECSWarningWord2FlagID::AVXLiveCounter0Timeout:
        case DanfossECSTypes::ECSWarningWord2FlagID::AVXLiveCounter1Timeout:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ECSFaultFlagID Default<DanfossECSTypes::ECSFaultFlagID>()
    {
        return DanfossECSTypes::ECSFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ECSFaultFlagID>()
    {
        return DanfossECSTypes::ECSFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ECSFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ECSFaultFlagID::BatterySpaceGasDetected:
        case DanfossECSTypes::ECSFaultFlagID::DiodeOverTemperature:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::VesselWarningsFlagID Default<DanfossECSTypes::VesselWarningsFlagID>()
    {
        return DanfossECSTypes::VesselWarningsFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::VesselWarningsFlagID>()
    {
        return DanfossECSTypes::VesselWarningsFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::VesselWarningsFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::VesselWarningsFlagID::ECSSBOuterMotorDBearingTempInvalid:
        case DanfossECSTypes::VesselWarningsFlagID::ECSSBOuterMotorNBearingTempInvalid:
        case DanfossECSTypes::VesselWarningsFlagID::ECSPSOuterMotorDBearingTempInvalid:
        case DanfossECSTypes::VesselWarningsFlagID::ECSPSOuterMotorNBearingTempInvalid:
        case DanfossECSTypes::VesselWarningsFlagID::ECS24VSupplyRedundancyFailure:
        case DanfossECSTypes::VesselWarningsFlagID::DCLink24VSupplyRedundancyFailure:
        case DanfossECSTypes::VesselWarningsFlagID::SBOuterPropInverter24VSupplyRedundancyFailure:
        case DanfossECSTypes::VesselWarningsFlagID::PSOuterPropInverter24VSupplyRedundancyFailure:
        case DanfossECSTypes::VesselWarningsFlagID::BatteryConverter24VSupplyRedundancyFailure:
        case DanfossECSTypes::VesselWarningsFlagID::DCLinkInsulationAlarm:
        case DanfossECSTypes::VesselWarningsFlagID::DCLinkCapacitorOverPressureAlarm:
        case DanfossECSTypes::VesselWarningsFlagID::ECSDCVoltageMeasurementInvalid:
        case DanfossECSTypes::VesselWarningsFlagID::ECSBatteryVoltageMeasurementInvalid:
        case DanfossECSTypes::VesselWarningsFlagID::ECSSBOuterPropulsionCoolingNotOK:
        case DanfossECSTypes::VesselWarningsFlagID::ECSPSOuterPropulsionCoolingNotOK:
        case DanfossECSTypes::VesselWarningsFlagID::ECSBatteryCoolingNotOK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ACIsolatorStatusFlagID Default<DanfossECSTypes::ACIsolatorStatusFlagID>()
    {
        return DanfossECSTypes::ACIsolatorStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ACIsolatorStatusFlagID>()
    {
        return DanfossECSTypes::ACIsolatorStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ACIsolatorStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ACIsolatorStatusFlagID::ECSSBOuterPropACIsolatorClosed:
        case DanfossECSTypes::ACIsolatorStatusFlagID::ECSPSOuterPropACIsolatorClosed:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::RemoteControlStatus Default<DanfossECSTypes::RemoteControlStatus>()
    {
        return DanfossECSTypes::RemoteControlStatus{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::RemoteControlStatus>()
    {
        return DanfossECSTypes::RemoteControlStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::RemoteControlStatus value )
    {
        switch ( value )
        {
        case DanfossECSTypes::RemoteControlStatus::RemoteControlActive:
        case DanfossECSTypes::RemoteControlStatus::LocalControlActive:
        case DanfossECSTypes::RemoteControlStatus::WaitingForRemoteControl:
        case DanfossECSTypes::RemoteControlStatus::Invalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::RCSControlStationStatusFlagID Default<DanfossECSTypes::RCSControlStationStatusFlagID>()
    {
        return DanfossECSTypes::RCSControlStationStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::RCSControlStationStatusFlagID>()
    {
        return DanfossECSTypes::RCSControlStationStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::RCSControlStationStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::RCSControlStationStatusFlagID::ControlStationIsInControl:
        case DanfossECSTypes::RCSControlStationStatusFlagID::ControlStationIsRequestingControl:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::StartInterlockedNotificationFlagID Default<DanfossECSTypes::StartInterlockedNotificationFlagID>()
    {
        return DanfossECSTypes::StartInterlockedNotificationFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::StartInterlockedNotificationFlagID>()
    {
        return DanfossECSTypes::StartInterlockedNotificationFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::StartInterlockedNotificationFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::StartInterlockedNotificationFlagID::RCSNotAtZero:
        case DanfossECSTypes::StartInterlockedNotificationFlagID::ManagerDoesNotAllowStart:
        case DanfossECSTypes::StartInterlockedNotificationFlagID::SubsystemIsNotReady:
        case DanfossECSTypes::StartInterlockedNotificationFlagID::SubsystemIsTripped:
        case DanfossECSTypes::StartInterlockedNotificationFlagID::SubsystemIsInLocalControl:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::RCSControlStationNotificationFlagID Default<DanfossECSTypes::RCSControlStationNotificationFlagID>()
    {
        return DanfossECSTypes::RCSControlStationNotificationFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::RCSControlStationNotificationFlagID>()
    {
        return DanfossECSTypes::RCSControlStationNotificationFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::RCSControlStationNotificationFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::RCSControlStationNotificationFlagID::ControlStationRecoveringFromInvalidReference:
        case DanfossECSTypes::RCSControlStationNotificationFlagID::ControlStationControlChangeFailed:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::SeriesMode Default<DanfossECSTypes::SeriesMode>()
    {
        return DanfossECSTypes::SeriesMode{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::SeriesMode>()
    {
        return DanfossECSTypes::SeriesModeWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::SeriesMode value )
    {
        switch ( value )
        {
        case DanfossECSTypes::SeriesMode::Off:
        case DanfossECSTypes::SeriesMode::DieselElectric:
        case DanfossECSTypes::SeriesMode::Hybrid:
        case DanfossECSTypes::SeriesMode::Electric:
        case DanfossECSTypes::SeriesMode::ShoreCharging:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ModuleManualStatusFlagID Default<DanfossECSTypes::ModuleManualStatusFlagID>()
    {
        return DanfossECSTypes::ModuleManualStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ModuleManualStatusFlagID>()
    {
        return DanfossECSTypes::ModuleManualStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ModuleManualStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ModuleManualStatusFlagID::ManualControl:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::GensetModuleState Default<DanfossECSTypes::GensetModuleState>()
    {
        return DanfossECSTypes::GensetModuleState{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::GensetModuleState>()
    {
        return DanfossECSTypes::GensetModuleStateWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::GensetModuleState value )
    {
        switch ( value )
        {
        case DanfossECSTypes::GensetModuleState::Offline:
        case DanfossECSTypes::GensetModuleState::ReadyToStart:
        case DanfossECSTypes::GensetModuleState::StartingDiesel:
        case DanfossECSTypes::GensetModuleState::StartingInverter:
        case DanfossECSTypes::GensetModuleState::Online:
        case DanfossECSTypes::GensetModuleState::RampingDownDiesel:
        case DanfossECSTypes::GensetModuleState::StoppingInverter:
        case DanfossECSTypes::GensetModuleState::StoppingDiesel:
        case DanfossECSTypes::GensetModuleState::Tripped:
        case DanfossECSTypes::GensetModuleState::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::PropulsionInverterStatusFlagID Default<DanfossECSTypes::PropulsionInverterStatusFlagID>()
    {
        return DanfossECSTypes::PropulsionInverterStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::PropulsionInverterStatusFlagID>()
    {
        return DanfossECSTypes::PropulsionInverterStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::PropulsionInverterStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::PropulsionInverterStatusFlagID::Running:
        case DanfossECSTypes::PropulsionInverterStatusFlagID::Tripped:
        case DanfossECSTypes::PropulsionInverterStatusFlagID::DCUnderVoltageLimitActive:
        case DanfossECSTypes::PropulsionInverterStatusFlagID::CommunicationOK:
        case DanfossECSTypes::PropulsionInverterStatusFlagID::LocalControl:
        case DanfossECSTypes::PropulsionInverterStatusFlagID::FuseOK:
        case DanfossECSTypes::PropulsionInverterStatusFlagID::MotorStandbyHeaterOn:
        case DanfossECSTypes::PropulsionInverterStatusFlagID::ThermalCurrentLimitActive:
        case DanfossECSTypes::PropulsionInverterStatusFlagID::RemoteControl:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::GensetInverterStatusFlagID Default<DanfossECSTypes::GensetInverterStatusFlagID>()
    {
        return DanfossECSTypes::GensetInverterStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::GensetInverterStatusFlagID>()
    {
        return DanfossECSTypes::GensetInverterStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::GensetInverterStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::GensetInverterStatusFlagID::Running:
        case DanfossECSTypes::GensetInverterStatusFlagID::Tripped:
        case DanfossECSTypes::GensetInverterStatusFlagID::CommunicationOK:
        case DanfossECSTypes::GensetInverterStatusFlagID::LocalControl:
        case DanfossECSTypes::GensetInverterStatusFlagID::FuseOK:
        case DanfossECSTypes::GensetInverterStatusFlagID::GeneratorStandbyHeaterOn:
        case DanfossECSTypes::GensetInverterStatusFlagID::ThermalCurrentLimitActive:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::HouseInverterStatusFlagID Default<DanfossECSTypes::HouseInverterStatusFlagID>()
    {
        return DanfossECSTypes::HouseInverterStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::HouseInverterStatusFlagID>()
    {
        return DanfossECSTypes::HouseInverterStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::HouseInverterStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::HouseInverterStatusFlagID::Running:
        case DanfossECSTypes::HouseInverterStatusFlagID::Tripped:
        case DanfossECSTypes::HouseInverterStatusFlagID::CommunicationOK:
        case DanfossECSTypes::HouseInverterStatusFlagID::LocalControl:
        case DanfossECSTypes::HouseInverterStatusFlagID::FuseOK:
        case DanfossECSTypes::HouseInverterStatusFlagID::TransformerStandbyHeaterOn:
        case DanfossECSTypes::HouseInverterStatusFlagID::DCVoltageAtRef:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2InverterStatus1FlagID Default<DanfossECSTypes::V2InverterStatus1FlagID>()
    {
        return DanfossECSTypes::V2InverterStatus1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2InverterStatus1FlagID>()
    {
        return DanfossECSTypes::V2InverterStatus1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2InverterStatus1FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2InverterStatus1FlagID::LocalPanelCommunicationOK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2ElectricMachineInverterFaultFlagID Default<DanfossECSTypes::V2ElectricMachineInverterFaultFlagID>()
    {
        return DanfossECSTypes::V2ElectricMachineInverterFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2ElectricMachineInverterFaultFlagID>()
    {
        return DanfossECSTypes::V2ElectricMachineInverterFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2ElectricMachineInverterFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::ACOverCurrent:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::DCOverVoltage:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::DCUnderVoltage:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::OverTemperature:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::EmergencyStop:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::OverSpeed:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::OverFrequency:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::ShortCircuit:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::HardwareFault:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::FirmwareFault:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::ResolverError:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::EarthFault:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::PhaseLoss:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::StartTimeout:
        case DanfossECSTypes::V2ElectricMachineInverterFaultFlagID::FuseNotOK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2HouseLoadInverterFault1FlagID Default<DanfossECSTypes::V2HouseLoadInverterFault1FlagID>()
    {
        return DanfossECSTypes::V2HouseLoadInverterFault1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2HouseLoadInverterFault1FlagID>()
    {
        return DanfossECSTypes::V2HouseLoadInverterFault1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2HouseLoadInverterFault1FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::ACOverCurrent:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::DCOverVoltage:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::DCUnderVoltage:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::OverTemperature:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::EmergencyStop:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::UnderFrequency:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::OverFrequency:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::ShortCircuit:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::HardwareFault:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::FirmwareFault:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::IGBTFault:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::StartTimeout:
        case DanfossECSTypes::V2HouseLoadInverterFault1FlagID::FuseNotOK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2HouseLoadInverterFault2FlagID Default<DanfossECSTypes::V2HouseLoadInverterFault2FlagID>()
    {
        return DanfossECSTypes::V2HouseLoadInverterFault2FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2HouseLoadInverterFault2FlagID>()
    {
        return DanfossECSTypes::V2HouseLoadInverterFault2FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2HouseLoadInverterFault2FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2HouseLoadInverterFault2FlagID::SwitchTouGridControlFailed:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2InverterWarning1FlagID Default<DanfossECSTypes::V2InverterWarning1FlagID>()
    {
        return DanfossECSTypes::V2InverterWarning1FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2InverterWarning1FlagID>()
    {
        return DanfossECSTypes::V2InverterWarning1FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2InverterWarning1FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2InverterWarning1FlagID::CommunicationTimeout:
        case DanfossECSTypes::V2InverterWarning1FlagID::JunctionOverTemperature:
        case DanfossECSTypes::V2InverterWarning1FlagID::BasePlateOverTemperature:
        case DanfossECSTypes::V2InverterWarning1FlagID::Derating:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2InverterWarning2FlagID Default<DanfossECSTypes::V2InverterWarning2FlagID>()
    {
        return DanfossECSTypes::V2InverterWarning2FlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2InverterWarning2FlagID>()
    {
        return DanfossECSTypes::V2InverterWarning2FlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2InverterWarning2FlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2InverterWarning2FlagID::LocalPanelCommunicationTimeout:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::EngineStatusFlagID Default<DanfossECSTypes::EngineStatusFlagID>()
    {
        return DanfossECSTypes::EngineStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::EngineStatusFlagID>()
    {
        return DanfossECSTypes::EngineStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::EngineStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::EngineStatusFlagID::ReadyToLoad:
        case DanfossECSTypes::EngineStatusFlagID::RemoteControl:
        case DanfossECSTypes::EngineStatusFlagID::EmergencyStop:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::EngineFaultFlagID Default<DanfossECSTypes::EngineFaultFlagID>()
    {
        return DanfossECSTypes::EngineFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::EngineFaultFlagID>()
    {
        return DanfossECSTypes::EngineFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::EngineFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::EngineFaultFlagID::ECUTripped:
        case DanfossECSTypes::EngineFaultFlagID::ReadyToLoadLost:
        case DanfossECSTypes::EngineFaultFlagID::StartTimeout:
        case DanfossECSTypes::EngineFaultFlagID::EmergencyStop:
        case DanfossECSTypes::EngineFaultFlagID::NotFollowingReference:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::EngineWarningFlagID Default<DanfossECSTypes::EngineWarningFlagID>()
    {
        return DanfossECSTypes::EngineWarningFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::EngineWarningFlagID>()
    {
        return DanfossECSTypes::EngineWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::EngineWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::EngineWarningFlagID::NotFollowingReference:
        case DanfossECSTypes::EngineWarningFlagID::ReadyToLoadDropped:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::GensetFaultFlagID Default<DanfossECSTypes::GensetFaultFlagID>()
    {
        return DanfossECSTypes::GensetFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::GensetFaultFlagID>()
    {
        return DanfossECSTypes::GensetFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::GensetFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::GensetFaultFlagID::UWindingOverTemperatureFault:
        case DanfossECSTypes::GensetFaultFlagID::VWindingOverTemperatureFault:
        case DanfossECSTypes::GensetFaultFlagID::WWindingOverTemperatureFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::MotorFaultFlagID Default<DanfossECSTypes::MotorFaultFlagID>()
    {
        return DanfossECSTypes::MotorFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::MotorFaultFlagID>()
    {
        return DanfossECSTypes::MotorFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::MotorFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::MotorFaultFlagID::DEndBearingOverTemperatureFault:
        case DanfossECSTypes::MotorFaultFlagID::NEndBearingOverTemperatureFault:
        case DanfossECSTypes::MotorFaultFlagID::UWindingOverTemperatureFault:
        case DanfossECSTypes::MotorFaultFlagID::VWindingOverTemperatureFault:
        case DanfossECSTypes::MotorFaultFlagID::WWindingOverTemperatureFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::TransformerFaultFlagID Default<DanfossECSTypes::TransformerFaultFlagID>()
    {
        return DanfossECSTypes::TransformerFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::TransformerFaultFlagID>()
    {
        return DanfossECSTypes::TransformerFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::TransformerFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::TransformerFaultFlagID::FilterOverTemperatureFault:
        case DanfossECSTypes::TransformerFaultFlagID::UWindingOverTemperatureFault:
        case DanfossECSTypes::TransformerFaultFlagID::VWindingOverTemperatureFault:
        case DanfossECSTypes::TransformerFaultFlagID::WWindingOverTemperatureFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::MotorWarningFlagID Default<DanfossECSTypes::MotorWarningFlagID>()
    {
        return DanfossECSTypes::MotorWarningFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::MotorWarningFlagID>()
    {
        return DanfossECSTypes::MotorWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::MotorWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::MotorWarningFlagID::DEndBearingOverTemperatureWarning:
        case DanfossECSTypes::MotorWarningFlagID::NEndBearingOverTemperatureWarning:
        case DanfossECSTypes::MotorWarningFlagID::UWindingOverTemperatureWarning:
        case DanfossECSTypes::MotorWarningFlagID::VWindingOverTemperatureWarning:
        case DanfossECSTypes::MotorWarningFlagID::WWindingOverTemperatureWarning:
        case DanfossECSTypes::MotorWarningFlagID::DEndBearingPt100Invalid:
        case DanfossECSTypes::MotorWarningFlagID::NEndBearingPt100Invalid:
        case DanfossECSTypes::MotorWarningFlagID::UWindingPt100Invalid:
        case DanfossECSTypes::MotorWarningFlagID::VWindingPt100Invalid:
        case DanfossECSTypes::MotorWarningFlagID::WWindingPt100Invalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::GensetWarningFlagID Default<DanfossECSTypes::GensetWarningFlagID>()
    {
        return DanfossECSTypes::GensetWarningFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::GensetWarningFlagID>()
    {
        return DanfossECSTypes::GensetWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::GensetWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::GensetWarningFlagID::UWindingOverTemperatureWarning:
        case DanfossECSTypes::GensetWarningFlagID::VWindingOverTemperatureWarning:
        case DanfossECSTypes::GensetWarningFlagID::WWindingOverTemperatureWarning:
        case DanfossECSTypes::GensetWarningFlagID::UWindingPt100Invalid:
        case DanfossECSTypes::GensetWarningFlagID::VWindingPt100Invalid:
        case DanfossECSTypes::GensetWarningFlagID::WWindingPt100Invalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::TransformerWarningFlagID Default<DanfossECSTypes::TransformerWarningFlagID>()
    {
        return DanfossECSTypes::TransformerWarningFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::TransformerWarningFlagID>()
    {
        return DanfossECSTypes::TransformerWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::TransformerWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::TransformerWarningFlagID::FilterOverTemperatureWarning:
        case DanfossECSTypes::TransformerWarningFlagID::UWindingOverTemperatureWarning:
        case DanfossECSTypes::TransformerWarningFlagID::VWindingOverTemperatureWarning:
        case DanfossECSTypes::TransformerWarningFlagID::WWindingOverTemperatureWarning:
        case DanfossECSTypes::TransformerWarningFlagID::FilterPt100Invalid:
        case DanfossECSTypes::TransformerWarningFlagID::UWindingPt100Invalid:
        case DanfossECSTypes::TransformerWarningFlagID::VWindingPt100Invalid:
        case DanfossECSTypes::TransformerWarningFlagID::WWindingPt100Invalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2ConverterState Default<DanfossECSTypes::V2ConverterState>()
    {
        return DanfossECSTypes::V2ConverterState{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2ConverterState>()
    {
        return DanfossECSTypes::V2ConverterStateWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2ConverterState value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2ConverterState::NotRunning:
        case DanfossECSTypes::V2ConverterState::Running:
        case DanfossECSTypes::V2ConverterState::Tripped:
        case DanfossECSTypes::V2ConverterState::CommunicationLoss:
        case DanfossECSTypes::V2ConverterState::CommunicationInitializing:
        case DanfossECSTypes::V2ConverterState::CommunicationError:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2StoreModuleState Default<DanfossECSTypes::V2StoreModuleState>()
    {
        return DanfossECSTypes::V2StoreModuleState{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2StoreModuleState>()
    {
        return DanfossECSTypes::V2StoreModuleStateWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2StoreModuleState value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2StoreModuleState::ConverterStarting:
        case DanfossECSTypes::V2StoreModuleState::ConverterStopping:
        case DanfossECSTypes::V2StoreModuleState::ESSStarting:
        case DanfossECSTypes::V2StoreModuleState::ESSStopping:
        case DanfossECSTypes::V2StoreModuleState::Offline:
        case DanfossECSTypes::V2StoreModuleState::ReadyToStart:
        case DanfossECSTypes::V2StoreModuleState::Online:
        case DanfossECSTypes::V2StoreModuleState::LimitRampDownWait:
        case DanfossECSTypes::V2StoreModuleState::Tripped:
        case DanfossECSTypes::V2StoreModuleState::Standby:
        case DanfossECSTypes::V2StoreModuleState::LimitRampDownWaitForStandby:
        case DanfossECSTypes::V2StoreModuleState::ConverterStoppingForStandby:
        case DanfossECSTypes::V2StoreModuleState::ConverterStartingFromStandby:
        case DanfossECSTypes::V2StoreModuleState::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2DCDCConverterStatusFlagID Default<DanfossECSTypes::V2DCDCConverterStatusFlagID>()
    {
        return DanfossECSTypes::V2DCDCConverterStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2DCDCConverterStatusFlagID>()
    {
        return DanfossECSTypes::V2DCDCConverterStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2DCDCConverterStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2DCDCConverterStatusFlagID::Running:
        case DanfossECSTypes::V2DCDCConverterStatusFlagID::ReadyToRun:
        case DanfossECSTypes::V2DCDCConverterStatusFlagID::Tripped:
        case DanfossECSTypes::V2DCDCConverterStatusFlagID::CommunicationOK:
        case DanfossECSTypes::V2DCDCConverterStatusFlagID::FuseOK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2DCDCConverterFaultFlagID Default<DanfossECSTypes::V2DCDCConverterFaultFlagID>()
    {
        return DanfossECSTypes::V2DCDCConverterFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2DCDCConverterFaultFlagID>()
    {
        return DanfossECSTypes::V2DCDCConverterFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2DCDCConverterFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::ACOvercurrent:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::DCOvervoltage:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::DCUndervoltage:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::OverTemperature:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::EmergencyStop:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::ShortCircuit:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::HardwareFault:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::FirmwareFault:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::InductorUTemperatureFault:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::InductorVTemperatureFault:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::InductorWTemperatureFault:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::ConverterUnexpectedStop:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::FuseNotOK:
        case DanfossECSTypes::V2DCDCConverterFaultFlagID::Tripped:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::V2DCDCConverterWarningFlagID Default<DanfossECSTypes::V2DCDCConverterWarningFlagID>()
    {
        return DanfossECSTypes::V2DCDCConverterWarningFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::V2DCDCConverterWarningFlagID>()
    {
        return DanfossECSTypes::V2DCDCConverterWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::V2DCDCConverterWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::BaseplateTemperatureWarning:
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::CommunicationTimeout:
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::InductorUOverTemperature:
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::InductorVOverTemperature:
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::InductorWOverTemperature:
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::InductorUPt100Invalid:
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::InductorVPt100Invalid:
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::InductorWPt100Invalid:
        case DanfossECSTypes::V2DCDCConverterWarningFlagID::JunctionTemperatureWarning:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::BatteryStringGroupStatusFlagID Default<DanfossECSTypes::BatteryStringGroupStatusFlagID>()
    {
        return DanfossECSTypes::BatteryStringGroupStatusFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::BatteryStringGroupStatusFlagID>()
    {
        return DanfossECSTypes::BatteryStringGroupStatusFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::BatteryStringGroupStatusFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::BatteryStringGroupStatusFlagID::BatteryFuseOK:
        case DanfossECSTypes::BatteryStringGroupStatusFlagID::CircuitBreakerClosed:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::BatteryStringGroupWarningFlagID Default<DanfossECSTypes::BatteryStringGroupWarningFlagID>()
    {
        return DanfossECSTypes::BatteryStringGroupWarningFlagID{ 2 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::BatteryStringGroupWarningFlagID>()
    {
        return DanfossECSTypes::BatteryStringGroupWarningFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::BatteryStringGroupWarningFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::BatteryStringGroupWarningFlagID::CommunicationTimeout:
        case DanfossECSTypes::BatteryStringGroupWarningFlagID::SOCLow:
        case DanfossECSTypes::BatteryStringGroupWarningFlagID::SOCLowLow:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::BatteryStringGroupFaultFlagID Default<DanfossECSTypes::BatteryStringGroupFaultFlagID>()
    {
        return DanfossECSTypes::BatteryStringGroupFaultFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::BatteryStringGroupFaultFlagID>()
    {
        return DanfossECSTypes::BatteryStringGroupFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::BatteryStringGroupFaultFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::BatteryStringGroupFaultFlagID::BatteryFuseNotOK:
        case DanfossECSTypes::BatteryStringGroupFaultFlagID::Tripped:
        case DanfossECSTypes::BatteryStringGroupFaultFlagID::UnexpectedStop:
        case DanfossECSTypes::BatteryStringGroupFaultFlagID::EmergencyStop:
        case DanfossECSTypes::BatteryStringGroupFaultFlagID::ConnectionBoxCircuitBreakerTripped:
        case DanfossECSTypes::BatteryStringGroupFaultFlagID::CircuitBreakerUnexpectedlyOpenedWhileRunning:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::HotelModuleState Default<DanfossECSTypes::HotelModuleState>()
    {
        return DanfossECSTypes::HotelModuleState{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::HotelModuleState>()
    {
        return DanfossECSTypes::HotelModuleStateWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::HotelModuleState value )
    {
        switch ( value )
        {
        case DanfossECSTypes::HotelModuleState::Offline:
        case DanfossECSTypes::HotelModuleState::ReadyToStart:
        case DanfossECSTypes::HotelModuleState::StartingInGridMode:
        case DanfossECSTypes::HotelModuleState::StartingInShoreMode:
        case DanfossECSTypes::HotelModuleState::OnlineInGridMode:
        case DanfossECSTypes::HotelModuleState::OnlineInShoreMode:
        case DanfossECSTypes::HotelModuleState::StoppingInShoreMode:
        case DanfossECSTypes::HotelModuleState::StoppingInGridMode:
        case DanfossECSTypes::HotelModuleState::Tripped:
        case DanfossECSTypes::HotelModuleState::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::PropulsionModuleState Default<DanfossECSTypes::PropulsionModuleState>()
    {
        return DanfossECSTypes::PropulsionModuleState{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::PropulsionModuleState>()
    {
        return DanfossECSTypes::PropulsionModuleStateWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::PropulsionModuleState value )
    {
        switch ( value )
        {
        case DanfossECSTypes::PropulsionModuleState::Offline:
        case DanfossECSTypes::PropulsionModuleState::ReadyToStart:
        case DanfossECSTypes::PropulsionModuleState::Running:
        case DanfossECSTypes::PropulsionModuleState::Tripped:
        case DanfossECSTypes::PropulsionModuleState::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ModuleResetCommandFlagID Default<DanfossECSTypes::ModuleResetCommandFlagID>()
    {
        return DanfossECSTypes::ModuleResetCommandFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ModuleResetCommandFlagID>()
    {
        return DanfossECSTypes::ModuleResetCommandFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ModuleResetCommandFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ModuleResetCommandFlagID::Reset:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ModeResetCommand Default<DanfossECSTypes::ModeResetCommand>()
    {
        return DanfossECSTypes::ModeResetCommand{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ModeResetCommand>()
    {
        return DanfossECSTypes::ModeResetCommandWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ModeResetCommand value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ModeResetCommand::NoAction:
        case DanfossECSTypes::ModeResetCommand::ModeReset:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::ModuleManualCommandFlagID Default<DanfossECSTypes::ModuleManualCommandFlagID>()
    {
        return DanfossECSTypes::ModuleManualCommandFlagID{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::ModuleManualCommandFlagID>()
    {
        return DanfossECSTypes::ModuleManualCommandFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::ModuleManualCommandFlagID value )
    {
        switch ( value )
        {
        case DanfossECSTypes::ModuleManualCommandFlagID::ManualControl:
        case DanfossECSTypes::ModuleManualCommandFlagID::Start:
        case DanfossECSTypes::ModuleManualCommandFlagID::Stop:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::GensetInverterSubSections Default<DanfossECSTypes::GensetInverterSubSections>()
    {
        return DanfossECSTypes::GensetInverterSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::GensetInverterSubSections>()
    {
        return DanfossECSTypes::GensetInverterSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::GensetInverterSubSections value )
    {
        switch ( value )
        {
        case DanfossECSTypes::GensetInverterSubSections::Binding:
        case DanfossECSTypes::GensetInverterSubSections::InverterLayout1:
        case DanfossECSTypes::GensetInverterSubSections::InverterLayout2:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::PropulsionInverterSubSections Default<DanfossECSTypes::PropulsionInverterSubSections>()
    {
        return DanfossECSTypes::PropulsionInverterSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::PropulsionInverterSubSections>()
    {
        return DanfossECSTypes::PropulsionInverterSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::PropulsionInverterSubSections value )
    {
        switch ( value )
        {
        case DanfossECSTypes::PropulsionInverterSubSections::Binding:
        case DanfossECSTypes::PropulsionInverterSubSections::InverterLayout1:
        case DanfossECSTypes::PropulsionInverterSubSections::InverterLayout2:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::HouseInverterSubSections Default<DanfossECSTypes::HouseInverterSubSections>()
    {
        return DanfossECSTypes::HouseInverterSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::HouseInverterSubSections>()
    {
        return DanfossECSTypes::HouseInverterSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::HouseInverterSubSections value )
    {
        switch ( value )
        {
        case DanfossECSTypes::HouseInverterSubSections::Binding:
        case DanfossECSTypes::HouseInverterSubSections::InverterLayout1:
        case DanfossECSTypes::HouseInverterSubSections::InverterLayout2:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::FilterSubSections Default<DanfossECSTypes::FilterSubSections>()
    {
        return DanfossECSTypes::FilterSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::FilterSubSections>()
    {
        return DanfossECSTypes::FilterSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::FilterSubSections value )
    {
        switch ( value )
        {
        case DanfossECSTypes::FilterSubSections::Binding:
        case DanfossECSTypes::FilterSubSections::Layout:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::DCDCConverterSubSections Default<DanfossECSTypes::DCDCConverterSubSections>()
    {
        return DanfossECSTypes::DCDCConverterSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::DCDCConverterSubSections>()
    {
        return DanfossECSTypes::DCDCConverterSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::DCDCConverterSubSections value )
    {
        switch ( value )
        {
        case DanfossECSTypes::DCDCConverterSubSections::Binding:
        case DanfossECSTypes::DCDCConverterSubSections::Layout:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline DanfossECSTypes::BatteryStringGroupSubSections Default<DanfossECSTypes::BatteryStringGroupSubSections>()
    {
        return DanfossECSTypes::BatteryStringGroupSubSections{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<DanfossECSTypes::BatteryStringGroupSubSections>()
    {
        return DanfossECSTypes::BatteryStringGroupSubSectionsWidth;
    }

    template<>
    constexpr inline bool IsValid( DanfossECSTypes::BatteryStringGroupSubSections value )
    {
        switch ( value )
        {
        case DanfossECSTypes::BatteryStringGroupSubSections::Binding:
        case DanfossECSTypes::BatteryStringGroupSubSections::Layout:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::DanfossECSTypes
{
    // Structures

    //*****************V1 INVERTER LAYOUT BINDING******************

    struct V1InverterLayoutBinding
    {
        enum class Fields : uint16_t
        {
            StatusOffset = 0,
            HighestTemperatureOffset,
            Faults1Offset,
            Faults2Offset,
            WarningOffset,
            Count,
        };

        V1InverterLayoutBinding() = default;


        constexpr V1InverterLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStatusOffset,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialHighestTemperatureOffset,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults1Offset,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults2Offset,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialWarningOffset ) :
            StatusOffset( initialStatusOffset ),
            HighestTemperatureOffset( initialHighestTemperatureOffset ),
            Faults1Offset( initialFaults1Offset ),
            Faults2Offset( initialFaults2Offset ),
            WarningOffset( initialWarningOffset )
        {}

        explicit V1InverterLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            HighestTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Faults1Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Faults2Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            WarningOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress HighestTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Faults1Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Faults2Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress WarningOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StatusOffset ) &&
                   HamJet::Types::IsValid( HighestTemperatureOffset ) &&
                   HamJet::Types::IsValid( Faults1Offset ) &&
                   HamJet::Types::IsValid( Faults2Offset ) &&
                   HamJet::Types::IsValid( WarningOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StatusOffset ) &&
                   HamJet::Types::IsInRange( HighestTemperatureOffset ) &&
                   HamJet::Types::IsInRange( Faults1Offset ) &&
                   HamJet::Types::IsInRange( Faults2Offset ) &&
                   HamJet::Types::IsInRange( WarningOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StatusOffset, packer );
            HamJet::Types::PackInto( HighestTemperatureOffset, packer );
            HamJet::Types::PackInto( Faults1Offset, packer );
            HamJet::Types::PackInto( Faults2Offset, packer );
            HamJet::Types::PackInto( WarningOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V1InverterLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const V1InverterLayoutBinding& a, const V1InverterLayoutBinding& b);
    bool operator!=(const V1InverterLayoutBinding& a, const V1InverterLayoutBinding& b);

    //*****************V2 INVERTER LAYOUT 1 BINDING******************

    struct V2InverterLayout1Binding
    {
        enum class Fields : uint16_t
        {
            StatusOffset = 0,
            FaultsOffset,
            Warning1Offset,
            JunctionTemperatureOffset,
            BasePlateTemperatureOffset,
            Count,
        };

        V2InverterLayout1Binding() = default;


        constexpr V2InverterLayout1Binding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStatusOffset,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialFaultsOffset,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialWarning1Offset,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialJunctionTemperatureOffset,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialBasePlateTemperatureOffset ) :
            StatusOffset( initialStatusOffset ),
            FaultsOffset( initialFaultsOffset ),
            Warning1Offset( initialWarning1Offset ),
            JunctionTemperatureOffset( initialJunctionTemperatureOffset ),
            BasePlateTemperatureOffset( initialBasePlateTemperatureOffset )
        {}

        explicit V2InverterLayout1Binding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FaultsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Warning1Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            JunctionTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BasePlateTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FaultsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Warning1Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress JunctionTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BasePlateTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StatusOffset ) &&
                   HamJet::Types::IsValid( FaultsOffset ) &&
                   HamJet::Types::IsValid( Warning1Offset ) &&
                   HamJet::Types::IsValid( JunctionTemperatureOffset ) &&
                   HamJet::Types::IsValid( BasePlateTemperatureOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StatusOffset ) &&
                   HamJet::Types::IsInRange( FaultsOffset ) &&
                   HamJet::Types::IsInRange( Warning1Offset ) &&
                   HamJet::Types::IsInRange( JunctionTemperatureOffset ) &&
                   HamJet::Types::IsInRange( BasePlateTemperatureOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StatusOffset, packer );
            HamJet::Types::PackInto( FaultsOffset, packer );
            HamJet::Types::PackInto( Warning1Offset, packer );
            HamJet::Types::PackInto( JunctionTemperatureOffset, packer );
            HamJet::Types::PackInto( BasePlateTemperatureOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V2InverterLayout1Binding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const V2InverterLayout1Binding& a, const V2InverterLayout1Binding& b);
    bool operator!=(const V2InverterLayout1Binding& a, const V2InverterLayout1Binding& b);

    //*****************V2 INVERTER LAYOUT 2 BINDING******************

    struct V2InverterLayout2Binding
    {
        enum class Fields : uint16_t
        {
            StateOffset = 0,
            Warning2Offset,
            Count,
        };

        V2InverterLayout2Binding() = default;


        constexpr V2InverterLayout2Binding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOffset,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialWarning2Offset ) :
            StateOffset( initialStateOffset ),
            Warning2Offset( initialWarning2Offset )
        {}

        explicit V2InverterLayout2Binding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StateOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Warning2Offset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StateOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Warning2Offset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StateOffset ) &&
                   HamJet::Types::IsValid( Warning2Offset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StateOffset ) &&
                   HamJet::Types::IsInRange( Warning2Offset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StateOffset, packer );
            HamJet::Types::PackInto( Warning2Offset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V2InverterLayout2Binding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const V2InverterLayout2Binding& a, const V2InverterLayout2Binding& b);
    bool operator!=(const V2InverterLayout2Binding& a, const V2InverterLayout2Binding& b);

    //*****************INVERTER BINDING******************

    struct InverterBinding
    {
        InverterBinding() = default;


        constexpr InverterBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialBaseAddress1,
                                   HamJet::Types::HJTypes::HoldingRegisterAddress initialBaseAddress2 ) :
            BaseAddress1( initialBaseAddress1 ),
            BaseAddress2( initialBaseAddress2 )
        {}

        explicit InverterBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            BaseAddress1( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BaseAddress2( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress BaseAddress1 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BaseAddress2 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( BaseAddress1 ) &&
                   HamJet::Types::IsValid( BaseAddress2 );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( BaseAddress1 ) &&
                   HamJet::Types::IsInRange( BaseAddress2 );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( BaseAddress1, packer );
            HamJet::Types::PackInto( BaseAddress2, packer );
        }

    };

    bool operator==(const InverterBinding& a, const InverterBinding& b);
    bool operator!=(const InverterBinding& a, const InverterBinding& b);

    //*****************PROPULSION INVERTER BINDING******************

    struct PropulsionInverterBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            Status,
            Faults,
            Count,
        };

        PropulsionInverterBinding() = default;


        constexpr PropulsionInverterBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                             HamJet::Types::HJTypes::HoldingRegisterAddress initialStatus,
                                             HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults ) :
            GlobalIndex( initialGlobalIndex ),
            Status( initialStatus ),
            Faults( initialFaults )
        {}

        explicit PropulsionInverterBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Faults( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Status = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Faults = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( Status ) &&
                   HamJet::Types::IsValid( Faults );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( Status ) &&
                   HamJet::Types::IsInRange( Faults );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( Status, packer );
            HamJet::Types::PackInto( Faults, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* PropulsionInverterBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* PropulsionInverterBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const PropulsionInverterBinding& a, const PropulsionInverterBinding& b);
    bool operator!=(const PropulsionInverterBinding& a, const PropulsionInverterBinding& b);

    //*****************GENSET INVERTER BINDING******************

    struct GensetInverterBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            Status,
            Faults,
            Count,
        };

        GensetInverterBinding() = default;


        constexpr GensetInverterBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                         HamJet::Types::HJTypes::HoldingRegisterAddress initialStatus,
                                         HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults ) :
            GlobalIndex( initialGlobalIndex ),
            Status( initialStatus ),
            Faults( initialFaults )
        {}

        explicit GensetInverterBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Faults( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Status = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Faults = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( Status ) &&
                   HamJet::Types::IsValid( Faults );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( Status ) &&
                   HamJet::Types::IsInRange( Faults );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( Status, packer );
            HamJet::Types::PackInto( Faults, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* GensetInverterBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* GensetInverterBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const GensetInverterBinding& a, const GensetInverterBinding& b);
    bool operator!=(const GensetInverterBinding& a, const GensetInverterBinding& b);

    //*****************HOUSE INVERTER BINDING******************

    struct HouseInverterBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            Status,
            Faults1,
            Faults2,
            Count,
        };

        HouseInverterBinding() = default;


        constexpr HouseInverterBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialStatus,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults1,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialFaults2 ) :
            GlobalIndex( initialGlobalIndex ),
            Status( initialStatus ),
            Faults1( initialFaults1 ),
            Faults2( initialFaults2 )
        {}

        explicit HouseInverterBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Faults1( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Faults2( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Status = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Faults1 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Faults2 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( Status ) &&
                   HamJet::Types::IsValid( Faults1 ) &&
                   HamJet::Types::IsValid( Faults2 );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( Status ) &&
                   HamJet::Types::IsInRange( Faults1 ) &&
                   HamJet::Types::IsInRange( Faults2 );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( Status, packer );
            HamJet::Types::PackInto( Faults1, packer );
            HamJet::Types::PackInto( Faults2, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* HouseInverterBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* HouseInverterBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const HouseInverterBinding& a, const HouseInverterBinding& b);
    bool operator!=(const HouseInverterBinding& a, const HouseInverterBinding& b);

    //*****************EDITRON CONTROL SYSTEM BINDING******************

    struct EditronControlSystemBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            LiveCounter,
            VersionMajor,
            VersionMinor,
            VersionInternal,
            IOWarningWord1,
            ConnectionToOtherECSOK,
            ConnectionLostWarningWord1,
            ConnectionLostWarningWord2,
            ECSStatusWord,
            ECSWarningWord,
            ECSFaultWord,
            Count,
        };

        EditronControlSystemBinding() = default;


        constexpr EditronControlSystemBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialLiveCounter,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialVersionMajor,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialVersionMinor,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialVersionInternal,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialIOWarningWord1,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialConnectionToOtherECSOK,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialConnectionLostWarningWord1,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialConnectionLostWarningWord2,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialECSStatusWord,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialECSWarningWord,
                                               HamJet::Types::HJTypes::HoldingRegisterAddress initialECSFaultWord ) :
            GlobalIndex( initialGlobalIndex ),
            LiveCounter( initialLiveCounter ),
            VersionMajor( initialVersionMajor ),
            VersionMinor( initialVersionMinor ),
            VersionInternal( initialVersionInternal ),
            IOWarningWord1( initialIOWarningWord1 ),
            ConnectionToOtherECSOK( initialConnectionToOtherECSOK ),
            ConnectionLostWarningWord1( initialConnectionLostWarningWord1 ),
            ConnectionLostWarningWord2( initialConnectionLostWarningWord2 ),
            ECSStatusWord( initialECSStatusWord ),
            ECSWarningWord( initialECSWarningWord ),
            ECSFaultWord( initialECSFaultWord )
        {}

        explicit EditronControlSystemBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            LiveCounter( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VersionMajor( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VersionMinor( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VersionInternal( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            IOWarningWord1( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ConnectionToOtherECSOK( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ConnectionLostWarningWord1( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ConnectionLostWarningWord2( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ECSStatusWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ECSWarningWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ECSFaultWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress LiveCounter = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VersionMajor = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VersionMinor = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VersionInternal = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress IOWarningWord1 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ConnectionToOtherECSOK = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ConnectionLostWarningWord1 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ConnectionLostWarningWord2 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ECSStatusWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ECSWarningWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ECSFaultWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( LiveCounter ) &&
                   HamJet::Types::IsValid( VersionMajor ) &&
                   HamJet::Types::IsValid( VersionMinor ) &&
                   HamJet::Types::IsValid( VersionInternal ) &&
                   HamJet::Types::IsValid( IOWarningWord1 ) &&
                   HamJet::Types::IsValid( ConnectionToOtherECSOK ) &&
                   HamJet::Types::IsValid( ConnectionLostWarningWord1 ) &&
                   HamJet::Types::IsValid( ConnectionLostWarningWord2 ) &&
                   HamJet::Types::IsValid( ECSStatusWord ) &&
                   HamJet::Types::IsValid( ECSWarningWord ) &&
                   HamJet::Types::IsValid( ECSFaultWord );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( LiveCounter ) &&
                   HamJet::Types::IsInRange( VersionMajor ) &&
                   HamJet::Types::IsInRange( VersionMinor ) &&
                   HamJet::Types::IsInRange( VersionInternal ) &&
                   HamJet::Types::IsInRange( IOWarningWord1 ) &&
                   HamJet::Types::IsInRange( ConnectionToOtherECSOK ) &&
                   HamJet::Types::IsInRange( ConnectionLostWarningWord1 ) &&
                   HamJet::Types::IsInRange( ConnectionLostWarningWord2 ) &&
                   HamJet::Types::IsInRange( ECSStatusWord ) &&
                   HamJet::Types::IsInRange( ECSWarningWord ) &&
                   HamJet::Types::IsInRange( ECSFaultWord );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( LiveCounter, packer );
            HamJet::Types::PackInto( VersionMajor, packer );
            HamJet::Types::PackInto( VersionMinor, packer );
            HamJet::Types::PackInto( VersionInternal, packer );
            HamJet::Types::PackInto( IOWarningWord1, packer );
            HamJet::Types::PackInto( ConnectionToOtherECSOK, packer );
            HamJet::Types::PackInto( ConnectionLostWarningWord1, packer );
            HamJet::Types::PackInto( ConnectionLostWarningWord2, packer );
            HamJet::Types::PackInto( ECSStatusWord, packer );
            HamJet::Types::PackInto( ECSWarningWord, packer );
            HamJet::Types::PackInto( ECSFaultWord, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* EditronControlSystemBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* EditronControlSystemBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const EditronControlSystemBinding& a, const EditronControlSystemBinding& b);
    bool operator!=(const EditronControlSystemBinding& a, const EditronControlSystemBinding& b);

    //*****************EDITRON CONTROL SYSTEM BINDING 2******************

    struct EditronControlSystemBinding2
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            LiveCounter,
            IOWarningWord1,
            IOWarningWord2,
            ECSStatusWord,
            ECSWarningWord1,
            ECSWarningWord2,
            ECSFaultWord,
            Count,
        };

        EditronControlSystemBinding2() = default;


        constexpr EditronControlSystemBinding2( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialLiveCounter,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialIOWarningWord1,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialIOWarningWord2,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialECSStatusWord,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialECSWarningWord1,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialECSWarningWord2,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialECSFaultWord ) :
            GlobalIndex( initialGlobalIndex ),
            LiveCounter( initialLiveCounter ),
            IOWarningWord1( initialIOWarningWord1 ),
            IOWarningWord2( initialIOWarningWord2 ),
            ECSStatusWord( initialECSStatusWord ),
            ECSWarningWord1( initialECSWarningWord1 ),
            ECSWarningWord2( initialECSWarningWord2 ),
            ECSFaultWord( initialECSFaultWord )
        {}

        explicit EditronControlSystemBinding2( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            LiveCounter( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            IOWarningWord1( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            IOWarningWord2( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ECSStatusWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ECSWarningWord1( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ECSWarningWord2( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ECSFaultWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress LiveCounter = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress IOWarningWord1 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress IOWarningWord2 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ECSStatusWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ECSWarningWord1 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ECSWarningWord2 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ECSFaultWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( LiveCounter ) &&
                   HamJet::Types::IsValid( IOWarningWord1 ) &&
                   HamJet::Types::IsValid( IOWarningWord2 ) &&
                   HamJet::Types::IsValid( ECSStatusWord ) &&
                   HamJet::Types::IsValid( ECSWarningWord1 ) &&
                   HamJet::Types::IsValid( ECSWarningWord2 ) &&
                   HamJet::Types::IsValid( ECSFaultWord );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( LiveCounter ) &&
                   HamJet::Types::IsInRange( IOWarningWord1 ) &&
                   HamJet::Types::IsInRange( IOWarningWord2 ) &&
                   HamJet::Types::IsInRange( ECSStatusWord ) &&
                   HamJet::Types::IsInRange( ECSWarningWord1 ) &&
                   HamJet::Types::IsInRange( ECSWarningWord2 ) &&
                   HamJet::Types::IsInRange( ECSFaultWord );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( LiveCounter, packer );
            HamJet::Types::PackInto( IOWarningWord1, packer );
            HamJet::Types::PackInto( IOWarningWord2, packer );
            HamJet::Types::PackInto( ECSStatusWord, packer );
            HamJet::Types::PackInto( ECSWarningWord1, packer );
            HamJet::Types::PackInto( ECSWarningWord2, packer );
            HamJet::Types::PackInto( ECSFaultWord, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* EditronControlSystemBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* EditronControlSystemBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const EditronControlSystemBinding2& a, const EditronControlSystemBinding2& b);
    bool operator!=(const EditronControlSystemBinding2& a, const EditronControlSystemBinding2& b);

    //*****************ELECTRIC PROPULSION LINE BINDING******************

    struct ElectricPropulsionLineBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            ModuleState,
            PropulsionMode,
            AllowedPropulsionModes,
            VesselRequirements,
            PropulsionState,
            RemoteControlStatus,
            RCSPropulsionReady,
            RCSPropulsionRunning,
            RCSIsInControl,
            RCSReferenceOut,
            RCSReferenceIn,
            RCSControlStationStatus,
            RCSControlStationNotification,
            PowerFeedback,
            TorqueFeedback,
            RPMFeedback,
            DriveReference,
            TorquePercent,
            MotorFault,
            MotorWarning,
            Notification,
            ModuleManualStatus,
            PropulsionModuleState,
            RemoteControlRequest,
            RCSRequestControl,
            PropulsionModeCommand,
            RCSStart,
            RCSStop,
            PowerReference,
            TorqueReference,
            RPMReference,
            LiveCounter,
            ResetCommand,
            Count,
        };

        ElectricPropulsionLineBinding() = default;


        constexpr ElectricPropulsionLineBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleState,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialPropulsionMode,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialAllowedPropulsionModes,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselRequirements,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialPropulsionState,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRemoteControlStatus,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSPropulsionReady,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSPropulsionRunning,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSIsInControl,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSReferenceOut,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSReferenceIn,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSControlStationStatus,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSControlStationNotification,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialPowerFeedback,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialTorqueFeedback,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRPMFeedback,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialDriveReference,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialTorquePercent,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialMotorFault,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialMotorWarning,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialNotification,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualStatus,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialPropulsionModuleState,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRemoteControlRequest,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSRequestControl,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialPropulsionModeCommand,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSStart,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSStop,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialPowerReference,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialTorqueReference,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialRPMReference,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialLiveCounter,
                                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialResetCommand ) :
            GlobalIndex( initialGlobalIndex ),
            ModuleState( initialModuleState ),
            PropulsionMode( initialPropulsionMode ),
            AllowedPropulsionModes( initialAllowedPropulsionModes ),
            VesselRequirements( initialVesselRequirements ),
            PropulsionState( initialPropulsionState ),
            RemoteControlStatus( initialRemoteControlStatus ),
            RCSPropulsionReady( initialRCSPropulsionReady ),
            RCSPropulsionRunning( initialRCSPropulsionRunning ),
            RCSIsInControl( initialRCSIsInControl ),
            RCSReferenceOut( initialRCSReferenceOut ),
            RCSReferenceIn( initialRCSReferenceIn ),
            RCSControlStationStatus( initialRCSControlStationStatus ),
            RCSControlStationNotification( initialRCSControlStationNotification ),
            PowerFeedback( initialPowerFeedback ),
            TorqueFeedback( initialTorqueFeedback ),
            RPMFeedback( initialRPMFeedback ),
            DriveReference( initialDriveReference ),
            TorquePercent( initialTorquePercent ),
            MotorFault( initialMotorFault ),
            MotorWarning( initialMotorWarning ),
            Notification( initialNotification ),
            ModuleManualStatus( initialModuleManualStatus ),
            PropulsionModuleState( initialPropulsionModuleState ),
            RemoteControlRequest( initialRemoteControlRequest ),
            RCSRequestControl( initialRCSRequestControl ),
            PropulsionModeCommand( initialPropulsionModeCommand ),
            RCSStart( initialRCSStart ),
            RCSStop( initialRCSStop ),
            PowerReference( initialPowerReference ),
            TorqueReference( initialTorqueReference ),
            RPMReference( initialRPMReference ),
            LiveCounter( initialLiveCounter ),
            ResetCommand( initialResetCommand )
        {}

        explicit ElectricPropulsionLineBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            ModuleState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PropulsionMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AllowedPropulsionModes( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselRequirements( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PropulsionState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RemoteControlStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSPropulsionReady( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSPropulsionRunning( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSIsInControl( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSReferenceOut( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSReferenceIn( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSControlStationStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSControlStationNotification( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PowerFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TorqueFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RPMFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            DriveReference( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TorquePercent( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MotorFault( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MotorWarning( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Notification( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PropulsionModuleState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RemoteControlRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSRequestControl( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PropulsionModeCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSStart( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSStop( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PowerReference( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TorqueReference( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RPMReference( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            LiveCounter( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ResetCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PropulsionMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AllowedPropulsionModes = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselRequirements = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PropulsionState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RemoteControlStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSPropulsionReady = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSPropulsionRunning = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSIsInControl = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSReferenceOut = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSReferenceIn = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSControlStationStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSControlStationNotification = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PowerFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TorqueFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RPMFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress DriveReference = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TorquePercent = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MotorFault = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MotorWarning = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Notification = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PropulsionModuleState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RemoteControlRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSRequestControl = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PropulsionModeCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSStart = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSStop = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PowerReference = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TorqueReference = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RPMReference = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress LiveCounter = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ResetCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( ModuleState ) &&
                   HamJet::Types::IsValid( PropulsionMode ) &&
                   HamJet::Types::IsValid( AllowedPropulsionModes ) &&
                   HamJet::Types::IsValid( VesselRequirements ) &&
                   HamJet::Types::IsValid( PropulsionState ) &&
                   HamJet::Types::IsValid( RemoteControlStatus ) &&
                   HamJet::Types::IsValid( RCSPropulsionReady ) &&
                   HamJet::Types::IsValid( RCSPropulsionRunning ) &&
                   HamJet::Types::IsValid( RCSIsInControl ) &&
                   HamJet::Types::IsValid( RCSReferenceOut ) &&
                   HamJet::Types::IsValid( RCSReferenceIn ) &&
                   HamJet::Types::IsValid( RCSControlStationStatus ) &&
                   HamJet::Types::IsValid( RCSControlStationNotification ) &&
                   HamJet::Types::IsValid( PowerFeedback ) &&
                   HamJet::Types::IsValid( TorqueFeedback ) &&
                   HamJet::Types::IsValid( RPMFeedback ) &&
                   HamJet::Types::IsValid( DriveReference ) &&
                   HamJet::Types::IsValid( TorquePercent ) &&
                   HamJet::Types::IsValid( MotorFault ) &&
                   HamJet::Types::IsValid( MotorWarning ) &&
                   HamJet::Types::IsValid( Notification ) &&
                   HamJet::Types::IsValid( ModuleManualStatus ) &&
                   HamJet::Types::IsValid( PropulsionModuleState ) &&
                   HamJet::Types::IsValid( RemoteControlRequest ) &&
                   HamJet::Types::IsValid( RCSRequestControl ) &&
                   HamJet::Types::IsValid( PropulsionModeCommand ) &&
                   HamJet::Types::IsValid( RCSStart ) &&
                   HamJet::Types::IsValid( RCSStop ) &&
                   HamJet::Types::IsValid( PowerReference ) &&
                   HamJet::Types::IsValid( TorqueReference ) &&
                   HamJet::Types::IsValid( RPMReference ) &&
                   HamJet::Types::IsValid( LiveCounter ) &&
                   HamJet::Types::IsValid( ResetCommand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( ModuleState ) &&
                   HamJet::Types::IsInRange( PropulsionMode ) &&
                   HamJet::Types::IsInRange( AllowedPropulsionModes ) &&
                   HamJet::Types::IsInRange( VesselRequirements ) &&
                   HamJet::Types::IsInRange( PropulsionState ) &&
                   HamJet::Types::IsInRange( RemoteControlStatus ) &&
                   HamJet::Types::IsInRange( RCSPropulsionReady ) &&
                   HamJet::Types::IsInRange( RCSPropulsionRunning ) &&
                   HamJet::Types::IsInRange( RCSIsInControl ) &&
                   HamJet::Types::IsInRange( RCSReferenceOut ) &&
                   HamJet::Types::IsInRange( RCSReferenceIn ) &&
                   HamJet::Types::IsInRange( RCSControlStationStatus ) &&
                   HamJet::Types::IsInRange( RCSControlStationNotification ) &&
                   HamJet::Types::IsInRange( PowerFeedback ) &&
                   HamJet::Types::IsInRange( TorqueFeedback ) &&
                   HamJet::Types::IsInRange( RPMFeedback ) &&
                   HamJet::Types::IsInRange( DriveReference ) &&
                   HamJet::Types::IsInRange( TorquePercent ) &&
                   HamJet::Types::IsInRange( MotorFault ) &&
                   HamJet::Types::IsInRange( MotorWarning ) &&
                   HamJet::Types::IsInRange( Notification ) &&
                   HamJet::Types::IsInRange( ModuleManualStatus ) &&
                   HamJet::Types::IsInRange( PropulsionModuleState ) &&
                   HamJet::Types::IsInRange( RemoteControlRequest ) &&
                   HamJet::Types::IsInRange( RCSRequestControl ) &&
                   HamJet::Types::IsInRange( PropulsionModeCommand ) &&
                   HamJet::Types::IsInRange( RCSStart ) &&
                   HamJet::Types::IsInRange( RCSStop ) &&
                   HamJet::Types::IsInRange( PowerReference ) &&
                   HamJet::Types::IsInRange( TorqueReference ) &&
                   HamJet::Types::IsInRange( RPMReference ) &&
                   HamJet::Types::IsInRange( LiveCounter ) &&
                   HamJet::Types::IsInRange( ResetCommand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( ModuleState, packer );
            HamJet::Types::PackInto( PropulsionMode, packer );
            HamJet::Types::PackInto( AllowedPropulsionModes, packer );
            HamJet::Types::PackInto( VesselRequirements, packer );
            HamJet::Types::PackInto( PropulsionState, packer );
            HamJet::Types::PackInto( RemoteControlStatus, packer );
            HamJet::Types::PackInto( RCSPropulsionReady, packer );
            HamJet::Types::PackInto( RCSPropulsionRunning, packer );
            HamJet::Types::PackInto( RCSIsInControl, packer );
            HamJet::Types::PackInto( RCSReferenceOut, packer );
            HamJet::Types::PackInto( RCSReferenceIn, packer );
            HamJet::Types::PackInto( RCSControlStationStatus, packer );
            HamJet::Types::PackInto( RCSControlStationNotification, packer );
            HamJet::Types::PackInto( PowerFeedback, packer );
            HamJet::Types::PackInto( TorqueFeedback, packer );
            HamJet::Types::PackInto( RPMFeedback, packer );
            HamJet::Types::PackInto( DriveReference, packer );
            HamJet::Types::PackInto( TorquePercent, packer );
            HamJet::Types::PackInto( MotorFault, packer );
            HamJet::Types::PackInto( MotorWarning, packer );
            HamJet::Types::PackInto( Notification, packer );
            HamJet::Types::PackInto( ModuleManualStatus, packer );
            HamJet::Types::PackInto( PropulsionModuleState, packer );
            HamJet::Types::PackInto( RemoteControlRequest, packer );
            HamJet::Types::PackInto( RCSRequestControl, packer );
            HamJet::Types::PackInto( PropulsionModeCommand, packer );
            HamJet::Types::PackInto( RCSStart, packer );
            HamJet::Types::PackInto( RCSStop, packer );
            HamJet::Types::PackInto( PowerReference, packer );
            HamJet::Types::PackInto( TorqueReference, packer );
            HamJet::Types::PackInto( RPMReference, packer );
            HamJet::Types::PackInto( LiveCounter, packer );
            HamJet::Types::PackInto( ResetCommand, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ElectricPropulsionLineBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ElectricPropulsionLineBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const ElectricPropulsionLineBinding& a, const ElectricPropulsionLineBinding& b);
    bool operator!=(const ElectricPropulsionLineBinding& a, const ElectricPropulsionLineBinding& b);

    //*****************ELECTRIC PROPULSION LINE BINDING 2******************

    struct ElectricPropulsionLineBinding2
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            ModuleState,
            PropulsionMode,
            AllowedPropulsionModes,
            VesselRequirements,
            PropulsionState,
            RemoteControlStatus,
            RCSPropulsionReady,
            RCSPropulsionRunning,
            RCSIsInControl,
            RCSReferenceOut,
            RCSReferenceIn,
            RCSControlStationStatus,
            RCSControlStationNotification,
            PowerFeedback,
            TorqueFeedback,
            RPMFeedback,
            DriveReference,
            TorquePercent,
            MotorFault,
            MotorWarning,
            Notification,
            ModuleManualStatus,
            PropulsionModuleState,
            RemoteControlRequest,
            RCSRequestControl,
            PropulsionModeCommand,
            RCSStart,
            RCSStop,
            PowerReference,
            TorqueReference,
            RPMReference,
            LiveCounter,
            ModuleResetCommand,
            ModuleManualCommand,
            Count,
        };

        ElectricPropulsionLineBinding2() = default;


        constexpr ElectricPropulsionLineBinding2( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleState,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialPropulsionMode,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialAllowedPropulsionModes,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselRequirements,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialPropulsionState,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRemoteControlStatus,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSPropulsionReady,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSPropulsionRunning,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSIsInControl,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSReferenceOut,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSReferenceIn,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSControlStationStatus,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSControlStationNotification,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialPowerFeedback,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialTorqueFeedback,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRPMFeedback,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialDriveReference,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialTorquePercent,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialMotorFault,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialMotorWarning,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialNotification,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualStatus,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialPropulsionModuleState,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRemoteControlRequest,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSRequestControl,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialPropulsionModeCommand,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSStart,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRCSStop,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialPowerReference,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialTorqueReference,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialRPMReference,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialLiveCounter,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleResetCommand,
                                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualCommand ) :
            GlobalIndex( initialGlobalIndex ),
            ModuleState( initialModuleState ),
            PropulsionMode( initialPropulsionMode ),
            AllowedPropulsionModes( initialAllowedPropulsionModes ),
            VesselRequirements( initialVesselRequirements ),
            PropulsionState( initialPropulsionState ),
            RemoteControlStatus( initialRemoteControlStatus ),
            RCSPropulsionReady( initialRCSPropulsionReady ),
            RCSPropulsionRunning( initialRCSPropulsionRunning ),
            RCSIsInControl( initialRCSIsInControl ),
            RCSReferenceOut( initialRCSReferenceOut ),
            RCSReferenceIn( initialRCSReferenceIn ),
            RCSControlStationStatus( initialRCSControlStationStatus ),
            RCSControlStationNotification( initialRCSControlStationNotification ),
            PowerFeedback( initialPowerFeedback ),
            TorqueFeedback( initialTorqueFeedback ),
            RPMFeedback( initialRPMFeedback ),
            DriveReference( initialDriveReference ),
            TorquePercent( initialTorquePercent ),
            MotorFault( initialMotorFault ),
            MotorWarning( initialMotorWarning ),
            Notification( initialNotification ),
            ModuleManualStatus( initialModuleManualStatus ),
            PropulsionModuleState( initialPropulsionModuleState ),
            RemoteControlRequest( initialRemoteControlRequest ),
            RCSRequestControl( initialRCSRequestControl ),
            PropulsionModeCommand( initialPropulsionModeCommand ),
            RCSStart( initialRCSStart ),
            RCSStop( initialRCSStop ),
            PowerReference( initialPowerReference ),
            TorqueReference( initialTorqueReference ),
            RPMReference( initialRPMReference ),
            LiveCounter( initialLiveCounter ),
            ModuleResetCommand( initialModuleResetCommand ),
            ModuleManualCommand( initialModuleManualCommand )
        {}

        explicit ElectricPropulsionLineBinding2( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            ModuleState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PropulsionMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AllowedPropulsionModes( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselRequirements( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PropulsionState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RemoteControlStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSPropulsionReady( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSPropulsionRunning( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSIsInControl( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSReferenceOut( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSReferenceIn( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSControlStationStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSControlStationNotification( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PowerFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TorqueFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RPMFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            DriveReference( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TorquePercent( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MotorFault( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MotorWarning( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Notification( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PropulsionModuleState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RemoteControlRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSRequestControl( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PropulsionModeCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSStart( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RCSStop( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PowerReference( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TorqueReference( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            RPMReference( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            LiveCounter( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleResetCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PropulsionMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AllowedPropulsionModes = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselRequirements = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PropulsionState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RemoteControlStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSPropulsionReady = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSPropulsionRunning = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSIsInControl = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSReferenceOut = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSReferenceIn = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSControlStationStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSControlStationNotification = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PowerFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TorqueFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RPMFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress DriveReference = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TorquePercent = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MotorFault = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MotorWarning = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Notification = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PropulsionModuleState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RemoteControlRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSRequestControl = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PropulsionModeCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSStart = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RCSStop = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PowerReference = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TorqueReference = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress RPMReference = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress LiveCounter = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleResetCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( ModuleState ) &&
                   HamJet::Types::IsValid( PropulsionMode ) &&
                   HamJet::Types::IsValid( AllowedPropulsionModes ) &&
                   HamJet::Types::IsValid( VesselRequirements ) &&
                   HamJet::Types::IsValid( PropulsionState ) &&
                   HamJet::Types::IsValid( RemoteControlStatus ) &&
                   HamJet::Types::IsValid( RCSPropulsionReady ) &&
                   HamJet::Types::IsValid( RCSPropulsionRunning ) &&
                   HamJet::Types::IsValid( RCSIsInControl ) &&
                   HamJet::Types::IsValid( RCSReferenceOut ) &&
                   HamJet::Types::IsValid( RCSReferenceIn ) &&
                   HamJet::Types::IsValid( RCSControlStationStatus ) &&
                   HamJet::Types::IsValid( RCSControlStationNotification ) &&
                   HamJet::Types::IsValid( PowerFeedback ) &&
                   HamJet::Types::IsValid( TorqueFeedback ) &&
                   HamJet::Types::IsValid( RPMFeedback ) &&
                   HamJet::Types::IsValid( DriveReference ) &&
                   HamJet::Types::IsValid( TorquePercent ) &&
                   HamJet::Types::IsValid( MotorFault ) &&
                   HamJet::Types::IsValid( MotorWarning ) &&
                   HamJet::Types::IsValid( Notification ) &&
                   HamJet::Types::IsValid( ModuleManualStatus ) &&
                   HamJet::Types::IsValid( PropulsionModuleState ) &&
                   HamJet::Types::IsValid( RemoteControlRequest ) &&
                   HamJet::Types::IsValid( RCSRequestControl ) &&
                   HamJet::Types::IsValid( PropulsionModeCommand ) &&
                   HamJet::Types::IsValid( RCSStart ) &&
                   HamJet::Types::IsValid( RCSStop ) &&
                   HamJet::Types::IsValid( PowerReference ) &&
                   HamJet::Types::IsValid( TorqueReference ) &&
                   HamJet::Types::IsValid( RPMReference ) &&
                   HamJet::Types::IsValid( LiveCounter ) &&
                   HamJet::Types::IsValid( ModuleResetCommand ) &&
                   HamJet::Types::IsValid( ModuleManualCommand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( ModuleState ) &&
                   HamJet::Types::IsInRange( PropulsionMode ) &&
                   HamJet::Types::IsInRange( AllowedPropulsionModes ) &&
                   HamJet::Types::IsInRange( VesselRequirements ) &&
                   HamJet::Types::IsInRange( PropulsionState ) &&
                   HamJet::Types::IsInRange( RemoteControlStatus ) &&
                   HamJet::Types::IsInRange( RCSPropulsionReady ) &&
                   HamJet::Types::IsInRange( RCSPropulsionRunning ) &&
                   HamJet::Types::IsInRange( RCSIsInControl ) &&
                   HamJet::Types::IsInRange( RCSReferenceOut ) &&
                   HamJet::Types::IsInRange( RCSReferenceIn ) &&
                   HamJet::Types::IsInRange( RCSControlStationStatus ) &&
                   HamJet::Types::IsInRange( RCSControlStationNotification ) &&
                   HamJet::Types::IsInRange( PowerFeedback ) &&
                   HamJet::Types::IsInRange( TorqueFeedback ) &&
                   HamJet::Types::IsInRange( RPMFeedback ) &&
                   HamJet::Types::IsInRange( DriveReference ) &&
                   HamJet::Types::IsInRange( TorquePercent ) &&
                   HamJet::Types::IsInRange( MotorFault ) &&
                   HamJet::Types::IsInRange( MotorWarning ) &&
                   HamJet::Types::IsInRange( Notification ) &&
                   HamJet::Types::IsInRange( ModuleManualStatus ) &&
                   HamJet::Types::IsInRange( PropulsionModuleState ) &&
                   HamJet::Types::IsInRange( RemoteControlRequest ) &&
                   HamJet::Types::IsInRange( RCSRequestControl ) &&
                   HamJet::Types::IsInRange( PropulsionModeCommand ) &&
                   HamJet::Types::IsInRange( RCSStart ) &&
                   HamJet::Types::IsInRange( RCSStop ) &&
                   HamJet::Types::IsInRange( PowerReference ) &&
                   HamJet::Types::IsInRange( TorqueReference ) &&
                   HamJet::Types::IsInRange( RPMReference ) &&
                   HamJet::Types::IsInRange( LiveCounter ) &&
                   HamJet::Types::IsInRange( ModuleResetCommand ) &&
                   HamJet::Types::IsInRange( ModuleManualCommand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( ModuleState, packer );
            HamJet::Types::PackInto( PropulsionMode, packer );
            HamJet::Types::PackInto( AllowedPropulsionModes, packer );
            HamJet::Types::PackInto( VesselRequirements, packer );
            HamJet::Types::PackInto( PropulsionState, packer );
            HamJet::Types::PackInto( RemoteControlStatus, packer );
            HamJet::Types::PackInto( RCSPropulsionReady, packer );
            HamJet::Types::PackInto( RCSPropulsionRunning, packer );
            HamJet::Types::PackInto( RCSIsInControl, packer );
            HamJet::Types::PackInto( RCSReferenceOut, packer );
            HamJet::Types::PackInto( RCSReferenceIn, packer );
            HamJet::Types::PackInto( RCSControlStationStatus, packer );
            HamJet::Types::PackInto( RCSControlStationNotification, packer );
            HamJet::Types::PackInto( PowerFeedback, packer );
            HamJet::Types::PackInto( TorqueFeedback, packer );
            HamJet::Types::PackInto( RPMFeedback, packer );
            HamJet::Types::PackInto( DriveReference, packer );
            HamJet::Types::PackInto( TorquePercent, packer );
            HamJet::Types::PackInto( MotorFault, packer );
            HamJet::Types::PackInto( MotorWarning, packer );
            HamJet::Types::PackInto( Notification, packer );
            HamJet::Types::PackInto( ModuleManualStatus, packer );
            HamJet::Types::PackInto( PropulsionModuleState, packer );
            HamJet::Types::PackInto( RemoteControlRequest, packer );
            HamJet::Types::PackInto( RCSRequestControl, packer );
            HamJet::Types::PackInto( PropulsionModeCommand, packer );
            HamJet::Types::PackInto( RCSStart, packer );
            HamJet::Types::PackInto( RCSStop, packer );
            HamJet::Types::PackInto( PowerReference, packer );
            HamJet::Types::PackInto( TorqueReference, packer );
            HamJet::Types::PackInto( RPMReference, packer );
            HamJet::Types::PackInto( LiveCounter, packer );
            HamJet::Types::PackInto( ModuleResetCommand, packer );
            HamJet::Types::PackInto( ModuleManualCommand, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ElectricPropulsionLineBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ElectricPropulsionLineBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const ElectricPropulsionLineBinding2& a, const ElectricPropulsionLineBinding2& b);
    bool operator!=(const ElectricPropulsionLineBinding2& a, const ElectricPropulsionLineBinding2& b);

    //*****************ELECTRIC MACHINE BINDING******************

    struct ElectricMachineBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            DEndBearingTemperature,
            NEndBearingTemperature,
            WindingTemperature,
            UWindingTemperature,
            VWindingTemperature,
            WWindingTemperature,
            Count,
        };

        ElectricMachineBinding() = default;


        constexpr ElectricMachineBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                          HamJet::Types::HJTypes::HoldingRegisterAddress initialDEndBearingTemperature,
                                          HamJet::Types::HJTypes::HoldingRegisterAddress initialNEndBearingTemperature,
                                          HamJet::Types::HJTypes::HoldingRegisterAddress initialWindingTemperature,
                                          HamJet::Types::HJTypes::HoldingRegisterAddress initialUWindingTemperature,
                                          HamJet::Types::HJTypes::HoldingRegisterAddress initialVWindingTemperature,
                                          HamJet::Types::HJTypes::HoldingRegisterAddress initialWWindingTemperature ) :
            GlobalIndex( initialGlobalIndex ),
            DEndBearingTemperature( initialDEndBearingTemperature ),
            NEndBearingTemperature( initialNEndBearingTemperature ),
            WindingTemperature( initialWindingTemperature ),
            UWindingTemperature( initialUWindingTemperature ),
            VWindingTemperature( initialVWindingTemperature ),
            WWindingTemperature( initialWWindingTemperature )
        {}

        explicit ElectricMachineBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            DEndBearingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            NEndBearingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            WindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            UWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            WWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress DEndBearingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress NEndBearingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress WindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress UWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress WWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( DEndBearingTemperature ) &&
                   HamJet::Types::IsValid( NEndBearingTemperature ) &&
                   HamJet::Types::IsValid( WindingTemperature ) &&
                   HamJet::Types::IsValid( UWindingTemperature ) &&
                   HamJet::Types::IsValid( VWindingTemperature ) &&
                   HamJet::Types::IsValid( WWindingTemperature );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( DEndBearingTemperature ) &&
                   HamJet::Types::IsInRange( NEndBearingTemperature ) &&
                   HamJet::Types::IsInRange( WindingTemperature ) &&
                   HamJet::Types::IsInRange( UWindingTemperature ) &&
                   HamJet::Types::IsInRange( VWindingTemperature ) &&
                   HamJet::Types::IsInRange( WWindingTemperature );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( DEndBearingTemperature, packer );
            HamJet::Types::PackInto( NEndBearingTemperature, packer );
            HamJet::Types::PackInto( WindingTemperature, packer );
            HamJet::Types::PackInto( UWindingTemperature, packer );
            HamJet::Types::PackInto( VWindingTemperature, packer );
            HamJet::Types::PackInto( WWindingTemperature, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ElectricMachineBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ElectricMachineBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const ElectricMachineBinding& a, const ElectricMachineBinding& b);
    bool operator!=(const ElectricMachineBinding& a, const ElectricMachineBinding& b);

    //*****************ENERGY STORAGE SYSTEM BINDING******************

    struct EnergyStorageSystemBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            Count,
        };

        EnergyStorageSystemBinding() = default;


        constexpr explicit EnergyStorageSystemBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex ) :
            GlobalIndex( initialGlobalIndex )
        {}

        explicit EnergyStorageSystemBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* EnergyStorageSystemBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    bool operator==(const EnergyStorageSystemBinding& a, const EnergyStorageSystemBinding& b);
    bool operator!=(const EnergyStorageSystemBinding& a, const EnergyStorageSystemBinding& b);

    //*****************V1 BATTERY STRING GROUP LAYOUT BINDING******************

    struct V1BatteryStringGroupLayoutBinding
    {
        enum class Fields : uint16_t
        {
            ModuleStateOffset = 0,
            WarningsOffset,
            FaultsOffset,
            PowerOffset,
            VoltageOffset,
            CoilPackTemperatureOffset,
            ConnectedStringCountOffset,
            StateOfChargeOffset,
            Count,
        };

        V1BatteryStringGroupLayoutBinding() = default;


        constexpr V1BatteryStringGroupLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleStateOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialWarningsOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialFaultsOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialPowerOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialVoltageOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialCoilPackTemperatureOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialConnectedStringCountOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOfChargeOffset ) :
            ModuleStateOffset( initialModuleStateOffset ),
            WarningsOffset( initialWarningsOffset ),
            FaultsOffset( initialFaultsOffset ),
            PowerOffset( initialPowerOffset ),
            VoltageOffset( initialVoltageOffset ),
            CoilPackTemperatureOffset( initialCoilPackTemperatureOffset ),
            ConnectedStringCountOffset( initialConnectedStringCountOffset ),
            StateOfChargeOffset( initialStateOfChargeOffset )
        {}

        explicit V1BatteryStringGroupLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            ModuleStateOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            WarningsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FaultsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PowerOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CoilPackTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ConnectedStringCountOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StateOfChargeOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleStateOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress WarningsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FaultsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PowerOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CoilPackTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ConnectedStringCountOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StateOfChargeOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( ModuleStateOffset ) &&
                   HamJet::Types::IsValid( WarningsOffset ) &&
                   HamJet::Types::IsValid( FaultsOffset ) &&
                   HamJet::Types::IsValid( PowerOffset ) &&
                   HamJet::Types::IsValid( VoltageOffset ) &&
                   HamJet::Types::IsValid( CoilPackTemperatureOffset ) &&
                   HamJet::Types::IsValid( ConnectedStringCountOffset ) &&
                   HamJet::Types::IsValid( StateOfChargeOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( ModuleStateOffset ) &&
                   HamJet::Types::IsInRange( WarningsOffset ) &&
                   HamJet::Types::IsInRange( FaultsOffset ) &&
                   HamJet::Types::IsInRange( PowerOffset ) &&
                   HamJet::Types::IsInRange( VoltageOffset ) &&
                   HamJet::Types::IsInRange( CoilPackTemperatureOffset ) &&
                   HamJet::Types::IsInRange( ConnectedStringCountOffset ) &&
                   HamJet::Types::IsInRange( StateOfChargeOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( ModuleStateOffset, packer );
            HamJet::Types::PackInto( WarningsOffset, packer );
            HamJet::Types::PackInto( FaultsOffset, packer );
            HamJet::Types::PackInto( PowerOffset, packer );
            HamJet::Types::PackInto( VoltageOffset, packer );
            HamJet::Types::PackInto( CoilPackTemperatureOffset, packer );
            HamJet::Types::PackInto( ConnectedStringCountOffset, packer );
            HamJet::Types::PackInto( StateOfChargeOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V1BatteryStringGroupLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const V1BatteryStringGroupLayoutBinding& a, const V1BatteryStringGroupLayoutBinding& b);
    bool operator!=(const V1BatteryStringGroupLayoutBinding& a, const V1BatteryStringGroupLayoutBinding& b);

    //*****************V2 BATTERY STRING GROUP LAYOUT BINDING******************

    struct V2BatteryStringGroupLayoutBinding
    {
        enum class Fields : uint16_t
        {
            StatusOffset = 0,
            ModuleStateOffset,
            ModuleManualStatusOffset,
            WarningsOffset,
            FaultsOffset,
            PowerOffset,
            VoltageOffset,
            BatteryBusVoltageOffset,
            InductorUTemperatureOffset,
            InductorVTemperatureOffset,
            InductorWTemperatureOffset,
            ConnectedStringCountOffset,
            StateOfChargeOffset,
            EstimatedRemainingBatteryTimeOffset,
            Count,
        };

        V2BatteryStringGroupLayoutBinding() = default;


        constexpr V2BatteryStringGroupLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStatusOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleStateOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualStatusOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialWarningsOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialFaultsOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialPowerOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialVoltageOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialBatteryBusVoltageOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialInductorUTemperatureOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialInductorVTemperatureOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialInductorWTemperatureOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialConnectedStringCountOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOfChargeOffset,
                                                     HamJet::Types::HJTypes::HoldingRegisterAddress initialEstimatedRemainingBatteryTimeOffset ) :
            StatusOffset( initialStatusOffset ),
            ModuleStateOffset( initialModuleStateOffset ),
            ModuleManualStatusOffset( initialModuleManualStatusOffset ),
            WarningsOffset( initialWarningsOffset ),
            FaultsOffset( initialFaultsOffset ),
            PowerOffset( initialPowerOffset ),
            VoltageOffset( initialVoltageOffset ),
            BatteryBusVoltageOffset( initialBatteryBusVoltageOffset ),
            InductorUTemperatureOffset( initialInductorUTemperatureOffset ),
            InductorVTemperatureOffset( initialInductorVTemperatureOffset ),
            InductorWTemperatureOffset( initialInductorWTemperatureOffset ),
            ConnectedStringCountOffset( initialConnectedStringCountOffset ),
            StateOfChargeOffset( initialStateOfChargeOffset ),
            EstimatedRemainingBatteryTimeOffset( initialEstimatedRemainingBatteryTimeOffset )
        {}

        explicit V2BatteryStringGroupLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleStateOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualStatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            WarningsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FaultsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            PowerOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BatteryBusVoltageOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            InductorUTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            InductorVTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            InductorWTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ConnectedStringCountOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StateOfChargeOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EstimatedRemainingBatteryTimeOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleStateOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualStatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress WarningsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FaultsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PowerOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BatteryBusVoltageOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress InductorUTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress InductorVTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress InductorWTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ConnectedStringCountOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StateOfChargeOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EstimatedRemainingBatteryTimeOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StatusOffset ) &&
                   HamJet::Types::IsValid( ModuleStateOffset ) &&
                   HamJet::Types::IsValid( ModuleManualStatusOffset ) &&
                   HamJet::Types::IsValid( WarningsOffset ) &&
                   HamJet::Types::IsValid( FaultsOffset ) &&
                   HamJet::Types::IsValid( PowerOffset ) &&
                   HamJet::Types::IsValid( VoltageOffset ) &&
                   HamJet::Types::IsValid( BatteryBusVoltageOffset ) &&
                   HamJet::Types::IsValid( InductorUTemperatureOffset ) &&
                   HamJet::Types::IsValid( InductorVTemperatureOffset ) &&
                   HamJet::Types::IsValid( InductorWTemperatureOffset ) &&
                   HamJet::Types::IsValid( ConnectedStringCountOffset ) &&
                   HamJet::Types::IsValid( StateOfChargeOffset ) &&
                   HamJet::Types::IsValid( EstimatedRemainingBatteryTimeOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StatusOffset ) &&
                   HamJet::Types::IsInRange( ModuleStateOffset ) &&
                   HamJet::Types::IsInRange( ModuleManualStatusOffset ) &&
                   HamJet::Types::IsInRange( WarningsOffset ) &&
                   HamJet::Types::IsInRange( FaultsOffset ) &&
                   HamJet::Types::IsInRange( PowerOffset ) &&
                   HamJet::Types::IsInRange( VoltageOffset ) &&
                   HamJet::Types::IsInRange( BatteryBusVoltageOffset ) &&
                   HamJet::Types::IsInRange( InductorUTemperatureOffset ) &&
                   HamJet::Types::IsInRange( InductorVTemperatureOffset ) &&
                   HamJet::Types::IsInRange( InductorWTemperatureOffset ) &&
                   HamJet::Types::IsInRange( ConnectedStringCountOffset ) &&
                   HamJet::Types::IsInRange( StateOfChargeOffset ) &&
                   HamJet::Types::IsInRange( EstimatedRemainingBatteryTimeOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StatusOffset, packer );
            HamJet::Types::PackInto( ModuleStateOffset, packer );
            HamJet::Types::PackInto( ModuleManualStatusOffset, packer );
            HamJet::Types::PackInto( WarningsOffset, packer );
            HamJet::Types::PackInto( FaultsOffset, packer );
            HamJet::Types::PackInto( PowerOffset, packer );
            HamJet::Types::PackInto( VoltageOffset, packer );
            HamJet::Types::PackInto( BatteryBusVoltageOffset, packer );
            HamJet::Types::PackInto( InductorUTemperatureOffset, packer );
            HamJet::Types::PackInto( InductorVTemperatureOffset, packer );
            HamJet::Types::PackInto( InductorWTemperatureOffset, packer );
            HamJet::Types::PackInto( ConnectedStringCountOffset, packer );
            HamJet::Types::PackInto( StateOfChargeOffset, packer );
            HamJet::Types::PackInto( EstimatedRemainingBatteryTimeOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V2BatteryStringGroupLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const V2BatteryStringGroupLayoutBinding& a, const V2BatteryStringGroupLayoutBinding& b);
    bool operator!=(const V2BatteryStringGroupLayoutBinding& a, const V2BatteryStringGroupLayoutBinding& b);

    //*****************BATTERY STRING GROUP BINDING******************

    struct BatteryStringGroupBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            BaseAddress,
            ResetCommand,
            Count,
        };

        BatteryStringGroupBinding() = default;


        constexpr BatteryStringGroupBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                             HamJet::Types::HJTypes::HoldingRegisterAddress initialBaseAddress,
                                             HamJet::Types::HJTypes::HoldingRegisterAddress initialResetCommand ) :
            GlobalIndex( initialGlobalIndex ),
            BaseAddress( initialBaseAddress ),
            ResetCommand( initialResetCommand )
        {}

        explicit BatteryStringGroupBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            BaseAddress( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ResetCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BaseAddress = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ResetCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( BaseAddress ) &&
                   HamJet::Types::IsValid( ResetCommand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( BaseAddress ) &&
                   HamJet::Types::IsInRange( ResetCommand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( BaseAddress, packer );
            HamJet::Types::PackInto( ResetCommand, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* BatteryStringGroupBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* BatteryStringGroupBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const BatteryStringGroupBinding& a, const BatteryStringGroupBinding& b);
    bool operator!=(const BatteryStringGroupBinding& a, const BatteryStringGroupBinding& b);

    //*****************BATTERY STRING GROUP BINDING 2******************

    struct BatteryStringGroupBinding2
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            BaseAddress,
            ModuleResetCommand,
            ModuleManualCommand,
            Count,
        };

        BatteryStringGroupBinding2() = default;


        constexpr BatteryStringGroupBinding2( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                              HamJet::Types::HJTypes::HoldingRegisterAddress initialBaseAddress,
                                              HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleResetCommand,
                                              HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualCommand ) :
            GlobalIndex( initialGlobalIndex ),
            BaseAddress( initialBaseAddress ),
            ModuleResetCommand( initialModuleResetCommand ),
            ModuleManualCommand( initialModuleManualCommand )
        {}

        explicit BatteryStringGroupBinding2( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            BaseAddress( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleResetCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BaseAddress = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleResetCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( BaseAddress ) &&
                   HamJet::Types::IsValid( ModuleResetCommand ) &&
                   HamJet::Types::IsValid( ModuleManualCommand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( BaseAddress ) &&
                   HamJet::Types::IsInRange( ModuleResetCommand ) &&
                   HamJet::Types::IsInRange( ModuleManualCommand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( BaseAddress, packer );
            HamJet::Types::PackInto( ModuleResetCommand, packer );
            HamJet::Types::PackInto( ModuleManualCommand, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* BatteryStringGroupBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* BatteryStringGroupBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const BatteryStringGroupBinding2& a, const BatteryStringGroupBinding2& b);
    bool operator!=(const BatteryStringGroupBinding2& a, const BatteryStringGroupBinding2& b);

    //*****************V1 DC-DC CONVERTER LAYOUT BINDING******************

    struct V1DCDCConverterLayoutBinding
    {
        enum class Fields : uint16_t
        {
            StatusOffset = 0,
            FaultsOffset,
            HighestTemperatureOffset,
            Count,
        };

        V1DCDCConverterLayoutBinding() = default;


        constexpr V1DCDCConverterLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStatusOffset,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialFaultsOffset,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialHighestTemperatureOffset ) :
            StatusOffset( initialStatusOffset ),
            FaultsOffset( initialFaultsOffset ),
            HighestTemperatureOffset( initialHighestTemperatureOffset )
        {}

        explicit V1DCDCConverterLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FaultsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            HighestTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FaultsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress HighestTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StatusOffset ) &&
                   HamJet::Types::IsValid( FaultsOffset ) &&
                   HamJet::Types::IsValid( HighestTemperatureOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StatusOffset ) &&
                   HamJet::Types::IsInRange( FaultsOffset ) &&
                   HamJet::Types::IsInRange( HighestTemperatureOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StatusOffset, packer );
            HamJet::Types::PackInto( FaultsOffset, packer );
            HamJet::Types::PackInto( HighestTemperatureOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V1DCDCConverterLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const V1DCDCConverterLayoutBinding& a, const V1DCDCConverterLayoutBinding& b);
    bool operator!=(const V1DCDCConverterLayoutBinding& a, const V1DCDCConverterLayoutBinding& b);

    //*****************V2 DC-DC CONVERTER LAYOUT BINDING******************

    struct V2DCDCConverterLayoutBinding
    {
        enum class Fields : uint16_t
        {
            StatusOffset = 0,
            StateOffset,
            WarningsOffset,
            FaultsOffset,
            JunctionTemperatureOffset,
            BasePlateTemperatureOffset,
            Count,
        };

        V2DCDCConverterLayoutBinding() = default;


        constexpr V2DCDCConverterLayoutBinding( HamJet::Types::HJTypes::HoldingRegisterAddress initialStatusOffset,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialStateOffset,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialWarningsOffset,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialFaultsOffset,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialJunctionTemperatureOffset,
                                                HamJet::Types::HJTypes::HoldingRegisterAddress initialBasePlateTemperatureOffset ) :
            StatusOffset( initialStatusOffset ),
            StateOffset( initialStateOffset ),
            WarningsOffset( initialWarningsOffset ),
            FaultsOffset( initialFaultsOffset ),
            JunctionTemperatureOffset( initialJunctionTemperatureOffset ),
            BasePlateTemperatureOffset( initialBasePlateTemperatureOffset )
        {}

        explicit V2DCDCConverterLayoutBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            StatusOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StateOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            WarningsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FaultsOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            JunctionTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BasePlateTemperatureOffset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::HoldingRegisterAddress StatusOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StateOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress WarningsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FaultsOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress JunctionTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BasePlateTemperatureOffset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( StatusOffset ) &&
                   HamJet::Types::IsValid( StateOffset ) &&
                   HamJet::Types::IsValid( WarningsOffset ) &&
                   HamJet::Types::IsValid( FaultsOffset ) &&
                   HamJet::Types::IsValid( JunctionTemperatureOffset ) &&
                   HamJet::Types::IsValid( BasePlateTemperatureOffset );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( StatusOffset ) &&
                   HamJet::Types::IsInRange( StateOffset ) &&
                   HamJet::Types::IsInRange( WarningsOffset ) &&
                   HamJet::Types::IsInRange( FaultsOffset ) &&
                   HamJet::Types::IsInRange( JunctionTemperatureOffset ) &&
                   HamJet::Types::IsInRange( BasePlateTemperatureOffset );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( StatusOffset, packer );
            HamJet::Types::PackInto( StateOffset, packer );
            HamJet::Types::PackInto( WarningsOffset, packer );
            HamJet::Types::PackInto( FaultsOffset, packer );
            HamJet::Types::PackInto( JunctionTemperatureOffset, packer );
            HamJet::Types::PackInto( BasePlateTemperatureOffset, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V2DCDCConverterLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const V2DCDCConverterLayoutBinding& a, const V2DCDCConverterLayoutBinding& b);
    bool operator!=(const V2DCDCConverterLayoutBinding& a, const V2DCDCConverterLayoutBinding& b);

    //*****************DC-DC CONVERTER BINDING******************

    struct DCDCConverterBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            BaseAddress,
            Count,
        };

        DCDCConverterBinding() = default;


        constexpr DCDCConverterBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialBaseAddress ) :
            GlobalIndex( initialGlobalIndex ),
            BaseAddress( initialBaseAddress )
        {}

        explicit DCDCConverterBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            BaseAddress( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BaseAddress = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( BaseAddress );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( BaseAddress );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( BaseAddress, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* DCDCConverterBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* DCDCConverterBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const DCDCConverterBinding& a, const DCDCConverterBinding& b);
    bool operator!=(const DCDCConverterBinding& a, const DCDCConverterBinding& b);

    //*****************GENSET BINDING******************

    struct GensetBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            PowerFeedback,
            ModuleManualStatus,
            ModuleState,
            Torque,
            TorquePercent,
            EngineStatus,
            EngineFaults,
            EngineWarnings,
            EngineSpeed,
            GeneratorFaults,
            GeneratorWarnings,
            ResetCommand,
            Count,
        };

        GensetBinding() = default;


        constexpr GensetBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialPowerFeedback,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualStatus,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleState,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialTorque,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialTorquePercent,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialEngineStatus,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialEngineFaults,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialEngineWarnings,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialEngineSpeed,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialGeneratorFaults,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialGeneratorWarnings,
                                 HamJet::Types::HJTypes::HoldingRegisterAddress initialResetCommand ) :
            GlobalIndex( initialGlobalIndex ),
            PowerFeedback( initialPowerFeedback ),
            ModuleManualStatus( initialModuleManualStatus ),
            ModuleState( initialModuleState ),
            Torque( initialTorque ),
            TorquePercent( initialTorquePercent ),
            EngineStatus( initialEngineStatus ),
            EngineFaults( initialEngineFaults ),
            EngineWarnings( initialEngineWarnings ),
            EngineSpeed( initialEngineSpeed ),
            GeneratorFaults( initialGeneratorFaults ),
            GeneratorWarnings( initialGeneratorWarnings ),
            ResetCommand( initialResetCommand )
        {}

        explicit GensetBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            PowerFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Torque( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TorquePercent( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EngineStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EngineFaults( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EngineWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EngineSpeed( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            GeneratorFaults( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            GeneratorWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ResetCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PowerFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Torque = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TorquePercent = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EngineStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EngineFaults = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EngineWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EngineSpeed = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress GeneratorFaults = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress GeneratorWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ResetCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( PowerFeedback ) &&
                   HamJet::Types::IsValid( ModuleManualStatus ) &&
                   HamJet::Types::IsValid( ModuleState ) &&
                   HamJet::Types::IsValid( Torque ) &&
                   HamJet::Types::IsValid( TorquePercent ) &&
                   HamJet::Types::IsValid( EngineStatus ) &&
                   HamJet::Types::IsValid( EngineFaults ) &&
                   HamJet::Types::IsValid( EngineWarnings ) &&
                   HamJet::Types::IsValid( EngineSpeed ) &&
                   HamJet::Types::IsValid( GeneratorFaults ) &&
                   HamJet::Types::IsValid( GeneratorWarnings ) &&
                   HamJet::Types::IsValid( ResetCommand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( PowerFeedback ) &&
                   HamJet::Types::IsInRange( ModuleManualStatus ) &&
                   HamJet::Types::IsInRange( ModuleState ) &&
                   HamJet::Types::IsInRange( Torque ) &&
                   HamJet::Types::IsInRange( TorquePercent ) &&
                   HamJet::Types::IsInRange( EngineStatus ) &&
                   HamJet::Types::IsInRange( EngineFaults ) &&
                   HamJet::Types::IsInRange( EngineWarnings ) &&
                   HamJet::Types::IsInRange( EngineSpeed ) &&
                   HamJet::Types::IsInRange( GeneratorFaults ) &&
                   HamJet::Types::IsInRange( GeneratorWarnings ) &&
                   HamJet::Types::IsInRange( ResetCommand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( PowerFeedback, packer );
            HamJet::Types::PackInto( ModuleManualStatus, packer );
            HamJet::Types::PackInto( ModuleState, packer );
            HamJet::Types::PackInto( Torque, packer );
            HamJet::Types::PackInto( TorquePercent, packer );
            HamJet::Types::PackInto( EngineStatus, packer );
            HamJet::Types::PackInto( EngineFaults, packer );
            HamJet::Types::PackInto( EngineWarnings, packer );
            HamJet::Types::PackInto( EngineSpeed, packer );
            HamJet::Types::PackInto( GeneratorFaults, packer );
            HamJet::Types::PackInto( GeneratorWarnings, packer );
            HamJet::Types::PackInto( ResetCommand, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* GensetBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* GensetBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const GensetBinding& a, const GensetBinding& b);
    bool operator!=(const GensetBinding& a, const GensetBinding& b);

    //*****************GENSET BINDING 2******************

    struct GensetBinding2
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            PowerFeedback,
            ModuleManualStatus,
            ModuleState,
            Torque,
            TorquePercent,
            EngineStatus,
            EngineFaults,
            EngineWarnings,
            EngineSpeed,
            GeneratorFaults,
            GeneratorWarnings,
            ModuleResetCommand,
            ModuleManualCommand,
            Count,
        };

        GensetBinding2() = default;


        constexpr GensetBinding2( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialPowerFeedback,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualStatus,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleState,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialTorque,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialTorquePercent,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialEngineStatus,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialEngineFaults,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialEngineWarnings,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialEngineSpeed,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialGeneratorFaults,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialGeneratorWarnings,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleResetCommand,
                                  HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualCommand ) :
            GlobalIndex( initialGlobalIndex ),
            PowerFeedback( initialPowerFeedback ),
            ModuleManualStatus( initialModuleManualStatus ),
            ModuleState( initialModuleState ),
            Torque( initialTorque ),
            TorquePercent( initialTorquePercent ),
            EngineStatus( initialEngineStatus ),
            EngineFaults( initialEngineFaults ),
            EngineWarnings( initialEngineWarnings ),
            EngineSpeed( initialEngineSpeed ),
            GeneratorFaults( initialGeneratorFaults ),
            GeneratorWarnings( initialGeneratorWarnings ),
            ModuleResetCommand( initialModuleResetCommand ),
            ModuleManualCommand( initialModuleManualCommand )
        {}

        explicit GensetBinding2( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            PowerFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Torque( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TorquePercent( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EngineStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EngineFaults( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EngineWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            EngineSpeed( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            GeneratorFaults( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            GeneratorWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleResetCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress PowerFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Torque = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TorquePercent = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EngineStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EngineFaults = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EngineWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress EngineSpeed = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress GeneratorFaults = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress GeneratorWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleResetCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( PowerFeedback ) &&
                   HamJet::Types::IsValid( ModuleManualStatus ) &&
                   HamJet::Types::IsValid( ModuleState ) &&
                   HamJet::Types::IsValid( Torque ) &&
                   HamJet::Types::IsValid( TorquePercent ) &&
                   HamJet::Types::IsValid( EngineStatus ) &&
                   HamJet::Types::IsValid( EngineFaults ) &&
                   HamJet::Types::IsValid( EngineWarnings ) &&
                   HamJet::Types::IsValid( EngineSpeed ) &&
                   HamJet::Types::IsValid( GeneratorFaults ) &&
                   HamJet::Types::IsValid( GeneratorWarnings ) &&
                   HamJet::Types::IsValid( ModuleResetCommand ) &&
                   HamJet::Types::IsValid( ModuleManualCommand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( PowerFeedback ) &&
                   HamJet::Types::IsInRange( ModuleManualStatus ) &&
                   HamJet::Types::IsInRange( ModuleState ) &&
                   HamJet::Types::IsInRange( Torque ) &&
                   HamJet::Types::IsInRange( TorquePercent ) &&
                   HamJet::Types::IsInRange( EngineStatus ) &&
                   HamJet::Types::IsInRange( EngineFaults ) &&
                   HamJet::Types::IsInRange( EngineWarnings ) &&
                   HamJet::Types::IsInRange( EngineSpeed ) &&
                   HamJet::Types::IsInRange( GeneratorFaults ) &&
                   HamJet::Types::IsInRange( GeneratorWarnings ) &&
                   HamJet::Types::IsInRange( ModuleResetCommand ) &&
                   HamJet::Types::IsInRange( ModuleManualCommand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( PowerFeedback, packer );
            HamJet::Types::PackInto( ModuleManualStatus, packer );
            HamJet::Types::PackInto( ModuleState, packer );
            HamJet::Types::PackInto( Torque, packer );
            HamJet::Types::PackInto( TorquePercent, packer );
            HamJet::Types::PackInto( EngineStatus, packer );
            HamJet::Types::PackInto( EngineFaults, packer );
            HamJet::Types::PackInto( EngineWarnings, packer );
            HamJet::Types::PackInto( EngineSpeed, packer );
            HamJet::Types::PackInto( GeneratorFaults, packer );
            HamJet::Types::PackInto( GeneratorWarnings, packer );
            HamJet::Types::PackInto( ModuleResetCommand, packer );
            HamJet::Types::PackInto( ModuleManualCommand, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* GensetBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* GensetBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const GensetBinding2& a, const GensetBinding2& b);
    bool operator!=(const GensetBinding2& a, const GensetBinding2& b);

    //*****************DC-LINK MONITOR BINDING******************

    struct DCLinkMonitorBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            Voltage,
            Status,
            Warnings,
            Count,
        };

        DCLinkMonitorBinding() = default;


        constexpr DCLinkMonitorBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialVoltage,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialStatus,
                                        HamJet::Types::HJTypes::HoldingRegisterAddress initialWarnings ) :
            GlobalIndex( initialGlobalIndex ),
            Voltage( initialVoltage ),
            Status( initialStatus ),
            Warnings( initialWarnings )
        {}

        explicit DCLinkMonitorBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            Voltage( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Warnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Voltage = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Status = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Warnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( Voltage ) &&
                   HamJet::Types::IsValid( Status ) &&
                   HamJet::Types::IsValid( Warnings );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( Voltage ) &&
                   HamJet::Types::IsInRange( Status ) &&
                   HamJet::Types::IsInRange( Warnings );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( Voltage, packer );
            HamJet::Types::PackInto( Status, packer );
            HamJet::Types::PackInto( Warnings, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* DCLinkMonitorBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* DCLinkMonitorBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const DCLinkMonitorBinding& a, const DCLinkMonitorBinding& b);
    bool operator!=(const DCLinkMonitorBinding& a, const DCLinkMonitorBinding& b);

    //*****************SYSTEM CONTROLLER BINDING******************

    struct SystemControllerBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            SOCHighLimit,
            SOCLowLimit,
            SOCLowLowLimit,
            BatteryConnectionMode,
            CurrentVesselMode,
            VesselModeChangeNotCompleted,
            ManualEnableStatus,
            ManualDisableStatus,
            ModuleManualEnableRequest,
            ModuleManualDisableRequest,
            AllowedVesselModes,
            FallbackMode,
            VesselStatusWord1,
            SOCHighLimitCommand,
            SOCLowLimitCommand,
            SOCLowLowLimitCommand,
            BatteryConnectionModeCommand,
            IASLiveCounter,
            SeriesModeCommand,
            GensetPowerLimitForConstantLoadMode,
            AlarmStatusWord,
            FuseStatus,
            ACIsolatorStatus,
            VesselWarnings,
            FuseWarnings,
            IASStatusWord,
            VesselResetFaultsRequest,
            ShoreModeRequest,
            ShoreModeStatus,
            StoreBMSCurrentLimitCharge,
            StoreDCCurrentLimitBuck,
            Count,
        };

        SystemControllerBinding() = default;


        constexpr SystemControllerBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCHighLimit,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCLowLimit,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCLowLowLimit,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialBatteryConnectionMode,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialCurrentVesselMode,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselModeChangeNotCompleted,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialManualEnableStatus,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialManualDisableStatus,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualEnableRequest,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualDisableRequest,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialAllowedVesselModes,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialFallbackMode,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselStatusWord1,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCHighLimitCommand,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCLowLimitCommand,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCLowLowLimitCommand,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialBatteryConnectionModeCommand,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialIASLiveCounter,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialSeriesModeCommand,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialGensetPowerLimitForConstantLoadMode,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialAlarmStatusWord,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialFuseStatus,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialACIsolatorStatus,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselWarnings,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialFuseWarnings,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialIASStatusWord,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselResetFaultsRequest,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialShoreModeRequest,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialShoreModeStatus,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialStoreBMSCurrentLimitCharge,
                                           HamJet::Types::HJTypes::HoldingRegisterAddress initialStoreDCCurrentLimitBuck ) :
            GlobalIndex( initialGlobalIndex ),
            SOCHighLimit( initialSOCHighLimit ),
            SOCLowLimit( initialSOCLowLimit ),
            SOCLowLowLimit( initialSOCLowLowLimit ),
            BatteryConnectionMode( initialBatteryConnectionMode ),
            CurrentVesselMode( initialCurrentVesselMode ),
            VesselModeChangeNotCompleted( initialVesselModeChangeNotCompleted ),
            ManualEnableStatus( initialManualEnableStatus ),
            ManualDisableStatus( initialManualDisableStatus ),
            ModuleManualEnableRequest( initialModuleManualEnableRequest ),
            ModuleManualDisableRequest( initialModuleManualDisableRequest ),
            AllowedVesselModes( initialAllowedVesselModes ),
            FallbackMode( initialFallbackMode ),
            VesselStatusWord1( initialVesselStatusWord1 ),
            SOCHighLimitCommand( initialSOCHighLimitCommand ),
            SOCLowLimitCommand( initialSOCLowLimitCommand ),
            SOCLowLowLimitCommand( initialSOCLowLowLimitCommand ),
            BatteryConnectionModeCommand( initialBatteryConnectionModeCommand ),
            IASLiveCounter( initialIASLiveCounter ),
            SeriesModeCommand( initialSeriesModeCommand ),
            GensetPowerLimitForConstantLoadMode( initialGensetPowerLimitForConstantLoadMode ),
            AlarmStatusWord( initialAlarmStatusWord ),
            FuseStatus( initialFuseStatus ),
            ACIsolatorStatus( initialACIsolatorStatus ),
            VesselWarnings( initialVesselWarnings ),
            FuseWarnings( initialFuseWarnings ),
            IASStatusWord( initialIASStatusWord ),
            VesselResetFaultsRequest( initialVesselResetFaultsRequest ),
            ShoreModeRequest( initialShoreModeRequest ),
            ShoreModeStatus( initialShoreModeStatus ),
            StoreBMSCurrentLimitCharge( initialStoreBMSCurrentLimitCharge ),
            StoreDCCurrentLimitBuck( initialStoreDCCurrentLimitBuck )
        {}

        explicit SystemControllerBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            SOCHighLimit( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCLowLimit( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCLowLowLimit( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BatteryConnectionMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CurrentVesselMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselModeChangeNotCompleted( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ManualEnableStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ManualDisableStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualEnableRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualDisableRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AllowedVesselModes( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FallbackMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselStatusWord1( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCHighLimitCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCLowLimitCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCLowLowLimitCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BatteryConnectionModeCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            IASLiveCounter( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SeriesModeCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            GensetPowerLimitForConstantLoadMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AlarmStatusWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FuseStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ACIsolatorStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FuseWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            IASStatusWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselResetFaultsRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ShoreModeRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ShoreModeStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StoreBMSCurrentLimitCharge( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StoreDCCurrentLimitBuck( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCHighLimit = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCLowLimit = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCLowLowLimit = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BatteryConnectionMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CurrentVesselMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselModeChangeNotCompleted = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ManualEnableStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ManualDisableStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualEnableRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualDisableRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AllowedVesselModes = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FallbackMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselStatusWord1 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCHighLimitCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCLowLimitCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCLowLowLimitCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BatteryConnectionModeCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress IASLiveCounter = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SeriesModeCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress GensetPowerLimitForConstantLoadMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AlarmStatusWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FuseStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ACIsolatorStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FuseWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress IASStatusWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselResetFaultsRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ShoreModeRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ShoreModeStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StoreBMSCurrentLimitCharge = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StoreDCCurrentLimitBuck = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( SOCHighLimit ) &&
                   HamJet::Types::IsValid( SOCLowLimit ) &&
                   HamJet::Types::IsValid( SOCLowLowLimit ) &&
                   HamJet::Types::IsValid( BatteryConnectionMode ) &&
                   HamJet::Types::IsValid( CurrentVesselMode ) &&
                   HamJet::Types::IsValid( VesselModeChangeNotCompleted ) &&
                   HamJet::Types::IsValid( ManualEnableStatus ) &&
                   HamJet::Types::IsValid( ManualDisableStatus ) &&
                   HamJet::Types::IsValid( ModuleManualEnableRequest ) &&
                   HamJet::Types::IsValid( ModuleManualDisableRequest ) &&
                   HamJet::Types::IsValid( AllowedVesselModes ) &&
                   HamJet::Types::IsValid( FallbackMode ) &&
                   HamJet::Types::IsValid( VesselStatusWord1 ) &&
                   HamJet::Types::IsValid( SOCHighLimitCommand ) &&
                   HamJet::Types::IsValid( SOCLowLimitCommand ) &&
                   HamJet::Types::IsValid( SOCLowLowLimitCommand ) &&
                   HamJet::Types::IsValid( BatteryConnectionModeCommand ) &&
                   HamJet::Types::IsValid( IASLiveCounter ) &&
                   HamJet::Types::IsValid( SeriesModeCommand ) &&
                   HamJet::Types::IsValid( GensetPowerLimitForConstantLoadMode ) &&
                   HamJet::Types::IsValid( AlarmStatusWord ) &&
                   HamJet::Types::IsValid( FuseStatus ) &&
                   HamJet::Types::IsValid( ACIsolatorStatus ) &&
                   HamJet::Types::IsValid( VesselWarnings ) &&
                   HamJet::Types::IsValid( FuseWarnings ) &&
                   HamJet::Types::IsValid( IASStatusWord ) &&
                   HamJet::Types::IsValid( VesselResetFaultsRequest ) &&
                   HamJet::Types::IsValid( ShoreModeRequest ) &&
                   HamJet::Types::IsValid( ShoreModeStatus ) &&
                   HamJet::Types::IsValid( StoreBMSCurrentLimitCharge ) &&
                   HamJet::Types::IsValid( StoreDCCurrentLimitBuck );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( SOCHighLimit ) &&
                   HamJet::Types::IsInRange( SOCLowLimit ) &&
                   HamJet::Types::IsInRange( SOCLowLowLimit ) &&
                   HamJet::Types::IsInRange( BatteryConnectionMode ) &&
                   HamJet::Types::IsInRange( CurrentVesselMode ) &&
                   HamJet::Types::IsInRange( VesselModeChangeNotCompleted ) &&
                   HamJet::Types::IsInRange( ManualEnableStatus ) &&
                   HamJet::Types::IsInRange( ManualDisableStatus ) &&
                   HamJet::Types::IsInRange( ModuleManualEnableRequest ) &&
                   HamJet::Types::IsInRange( ModuleManualDisableRequest ) &&
                   HamJet::Types::IsInRange( AllowedVesselModes ) &&
                   HamJet::Types::IsInRange( FallbackMode ) &&
                   HamJet::Types::IsInRange( VesselStatusWord1 ) &&
                   HamJet::Types::IsInRange( SOCHighLimitCommand ) &&
                   HamJet::Types::IsInRange( SOCLowLimitCommand ) &&
                   HamJet::Types::IsInRange( SOCLowLowLimitCommand ) &&
                   HamJet::Types::IsInRange( BatteryConnectionModeCommand ) &&
                   HamJet::Types::IsInRange( IASLiveCounter ) &&
                   HamJet::Types::IsInRange( SeriesModeCommand ) &&
                   HamJet::Types::IsInRange( GensetPowerLimitForConstantLoadMode ) &&
                   HamJet::Types::IsInRange( AlarmStatusWord ) &&
                   HamJet::Types::IsInRange( FuseStatus ) &&
                   HamJet::Types::IsInRange( ACIsolatorStatus ) &&
                   HamJet::Types::IsInRange( VesselWarnings ) &&
                   HamJet::Types::IsInRange( FuseWarnings ) &&
                   HamJet::Types::IsInRange( IASStatusWord ) &&
                   HamJet::Types::IsInRange( VesselResetFaultsRequest ) &&
                   HamJet::Types::IsInRange( ShoreModeRequest ) &&
                   HamJet::Types::IsInRange( ShoreModeStatus ) &&
                   HamJet::Types::IsInRange( StoreBMSCurrentLimitCharge ) &&
                   HamJet::Types::IsInRange( StoreDCCurrentLimitBuck );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( SOCHighLimit, packer );
            HamJet::Types::PackInto( SOCLowLimit, packer );
            HamJet::Types::PackInto( SOCLowLowLimit, packer );
            HamJet::Types::PackInto( BatteryConnectionMode, packer );
            HamJet::Types::PackInto( CurrentVesselMode, packer );
            HamJet::Types::PackInto( VesselModeChangeNotCompleted, packer );
            HamJet::Types::PackInto( ManualEnableStatus, packer );
            HamJet::Types::PackInto( ManualDisableStatus, packer );
            HamJet::Types::PackInto( ModuleManualEnableRequest, packer );
            HamJet::Types::PackInto( ModuleManualDisableRequest, packer );
            HamJet::Types::PackInto( AllowedVesselModes, packer );
            HamJet::Types::PackInto( FallbackMode, packer );
            HamJet::Types::PackInto( VesselStatusWord1, packer );
            HamJet::Types::PackInto( SOCHighLimitCommand, packer );
            HamJet::Types::PackInto( SOCLowLimitCommand, packer );
            HamJet::Types::PackInto( SOCLowLowLimitCommand, packer );
            HamJet::Types::PackInto( BatteryConnectionModeCommand, packer );
            HamJet::Types::PackInto( IASLiveCounter, packer );
            HamJet::Types::PackInto( SeriesModeCommand, packer );
            HamJet::Types::PackInto( GensetPowerLimitForConstantLoadMode, packer );
            HamJet::Types::PackInto( AlarmStatusWord, packer );
            HamJet::Types::PackInto( FuseStatus, packer );
            HamJet::Types::PackInto( ACIsolatorStatus, packer );
            HamJet::Types::PackInto( VesselWarnings, packer );
            HamJet::Types::PackInto( FuseWarnings, packer );
            HamJet::Types::PackInto( IASStatusWord, packer );
            HamJet::Types::PackInto( VesselResetFaultsRequest, packer );
            HamJet::Types::PackInto( ShoreModeRequest, packer );
            HamJet::Types::PackInto( ShoreModeStatus, packer );
            HamJet::Types::PackInto( StoreBMSCurrentLimitCharge, packer );
            HamJet::Types::PackInto( StoreDCCurrentLimitBuck, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* SystemControllerBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* SystemControllerBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const SystemControllerBinding& a, const SystemControllerBinding& b);
    bool operator!=(const SystemControllerBinding& a, const SystemControllerBinding& b);

    //*****************SYSTEM CONTROLLER BINDING 2******************

    struct SystemControllerBinding2
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            SOCHighLimit,
            SOCLowLimit,
            SOCLowLowLimit,
            BatteryConnectionMode,
            CurrentVesselMode,
            VesselModeChangeNotCompleted,
            ManualEnableStatus,
            ManualDisableStatus,
            ModuleManualEnableRequest,
            ModuleManualDisableRequest,
            AllowedVesselModes,
            FallbackMode,
            VesselStatusWord1,
            SOCHighLimitCommand,
            SOCLowLimitCommand,
            SOCLowLowLimitCommand,
            BatteryConnectionModeCommand,
            IASLiveCounter,
            SeriesModeCommand,
            GensetPowerLimitForConstantLoadMode,
            AlarmStatusWord,
            FuseStatus,
            ACIsolatorStatus,
            VesselWarnings,
            FuseWarnings,
            IASStatusWord,
            VesselResetFaultsRequest,
            ShoreModeRequest,
            ShoreModeStatus,
            StoreBMSCurrentLimitCharge,
            StoreDCCurrentLimitBuck,
            VesselModeFeedback,
            ModeReset,
            ModeResetFeedback,
            MinimumNumberOfGensetsCommand,
            TotalESSChargePowerLimit,
            Count,
        };

        SystemControllerBinding2() = default;


        constexpr SystemControllerBinding2( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCHighLimit,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCLowLimit,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCLowLowLimit,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialBatteryConnectionMode,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialCurrentVesselMode,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselModeChangeNotCompleted,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialManualEnableStatus,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialManualDisableStatus,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualEnableRequest,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualDisableRequest,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAllowedVesselModes,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialFallbackMode,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselStatusWord1,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCHighLimitCommand,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCLowLimitCommand,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialSOCLowLowLimitCommand,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialBatteryConnectionModeCommand,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialIASLiveCounter,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialSeriesModeCommand,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialGensetPowerLimitForConstantLoadMode,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialAlarmStatusWord,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialFuseStatus,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialACIsolatorStatus,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselWarnings,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialFuseWarnings,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialIASStatusWord,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselResetFaultsRequest,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialShoreModeRequest,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialShoreModeStatus,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialStoreBMSCurrentLimitCharge,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialStoreDCCurrentLimitBuck,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialVesselModeFeedback,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialModeReset,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialModeResetFeedback,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialMinimumNumberOfGensetsCommand,
                                            HamJet::Types::HJTypes::HoldingRegisterAddress initialTotalESSChargePowerLimit ) :
            GlobalIndex( initialGlobalIndex ),
            SOCHighLimit( initialSOCHighLimit ),
            SOCLowLimit( initialSOCLowLimit ),
            SOCLowLowLimit( initialSOCLowLowLimit ),
            BatteryConnectionMode( initialBatteryConnectionMode ),
            CurrentVesselMode( initialCurrentVesselMode ),
            VesselModeChangeNotCompleted( initialVesselModeChangeNotCompleted ),
            ManualEnableStatus( initialManualEnableStatus ),
            ManualDisableStatus( initialManualDisableStatus ),
            ModuleManualEnableRequest( initialModuleManualEnableRequest ),
            ModuleManualDisableRequest( initialModuleManualDisableRequest ),
            AllowedVesselModes( initialAllowedVesselModes ),
            FallbackMode( initialFallbackMode ),
            VesselStatusWord1( initialVesselStatusWord1 ),
            SOCHighLimitCommand( initialSOCHighLimitCommand ),
            SOCLowLimitCommand( initialSOCLowLimitCommand ),
            SOCLowLowLimitCommand( initialSOCLowLowLimitCommand ),
            BatteryConnectionModeCommand( initialBatteryConnectionModeCommand ),
            IASLiveCounter( initialIASLiveCounter ),
            SeriesModeCommand( initialSeriesModeCommand ),
            GensetPowerLimitForConstantLoadMode( initialGensetPowerLimitForConstantLoadMode ),
            AlarmStatusWord( initialAlarmStatusWord ),
            FuseStatus( initialFuseStatus ),
            ACIsolatorStatus( initialACIsolatorStatus ),
            VesselWarnings( initialVesselWarnings ),
            FuseWarnings( initialFuseWarnings ),
            IASStatusWord( initialIASStatusWord ),
            VesselResetFaultsRequest( initialVesselResetFaultsRequest ),
            ShoreModeRequest( initialShoreModeRequest ),
            ShoreModeStatus( initialShoreModeStatus ),
            StoreBMSCurrentLimitCharge( initialStoreBMSCurrentLimitCharge ),
            StoreDCCurrentLimitBuck( initialStoreDCCurrentLimitBuck ),
            VesselModeFeedback( initialVesselModeFeedback ),
            ModeReset( initialModeReset ),
            ModeResetFeedback( initialModeResetFeedback ),
            MinimumNumberOfGensetsCommand( initialMinimumNumberOfGensetsCommand ),
            TotalESSChargePowerLimit( initialTotalESSChargePowerLimit )
        {}

        explicit SystemControllerBinding2( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            SOCHighLimit( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCLowLimit( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCLowLowLimit( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BatteryConnectionMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            CurrentVesselMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselModeChangeNotCompleted( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ManualEnableStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ManualDisableStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualEnableRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualDisableRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AllowedVesselModes( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FallbackMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselStatusWord1( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCHighLimitCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCLowLimitCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SOCLowLowLimitCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            BatteryConnectionModeCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            IASLiveCounter( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            SeriesModeCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            GensetPowerLimitForConstantLoadMode( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            AlarmStatusWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FuseStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ACIsolatorStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FuseWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            IASStatusWord( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselResetFaultsRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ShoreModeRequest( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ShoreModeStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StoreBMSCurrentLimitCharge( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            StoreDCCurrentLimitBuck( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            VesselModeFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModeReset( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModeResetFeedback( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            MinimumNumberOfGensetsCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TotalESSChargePowerLimit( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCHighLimit = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCLowLimit = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCLowLowLimit = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BatteryConnectionMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress CurrentVesselMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselModeChangeNotCompleted = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ManualEnableStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ManualDisableStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualEnableRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualDisableRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AllowedVesselModes = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FallbackMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselStatusWord1 = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCHighLimitCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCLowLimitCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SOCLowLowLimitCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress BatteryConnectionModeCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress IASLiveCounter = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress SeriesModeCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress GensetPowerLimitForConstantLoadMode = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress AlarmStatusWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FuseStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ACIsolatorStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FuseWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress IASStatusWord = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselResetFaultsRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ShoreModeRequest = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ShoreModeStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StoreBMSCurrentLimitCharge = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress StoreDCCurrentLimitBuck = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress VesselModeFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModeReset = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModeResetFeedback = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress MinimumNumberOfGensetsCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TotalESSChargePowerLimit = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( SOCHighLimit ) &&
                   HamJet::Types::IsValid( SOCLowLimit ) &&
                   HamJet::Types::IsValid( SOCLowLowLimit ) &&
                   HamJet::Types::IsValid( BatteryConnectionMode ) &&
                   HamJet::Types::IsValid( CurrentVesselMode ) &&
                   HamJet::Types::IsValid( VesselModeChangeNotCompleted ) &&
                   HamJet::Types::IsValid( ManualEnableStatus ) &&
                   HamJet::Types::IsValid( ManualDisableStatus ) &&
                   HamJet::Types::IsValid( ModuleManualEnableRequest ) &&
                   HamJet::Types::IsValid( ModuleManualDisableRequest ) &&
                   HamJet::Types::IsValid( AllowedVesselModes ) &&
                   HamJet::Types::IsValid( FallbackMode ) &&
                   HamJet::Types::IsValid( VesselStatusWord1 ) &&
                   HamJet::Types::IsValid( SOCHighLimitCommand ) &&
                   HamJet::Types::IsValid( SOCLowLimitCommand ) &&
                   HamJet::Types::IsValid( SOCLowLowLimitCommand ) &&
                   HamJet::Types::IsValid( BatteryConnectionModeCommand ) &&
                   HamJet::Types::IsValid( IASLiveCounter ) &&
                   HamJet::Types::IsValid( SeriesModeCommand ) &&
                   HamJet::Types::IsValid( GensetPowerLimitForConstantLoadMode ) &&
                   HamJet::Types::IsValid( AlarmStatusWord ) &&
                   HamJet::Types::IsValid( FuseStatus ) &&
                   HamJet::Types::IsValid( ACIsolatorStatus ) &&
                   HamJet::Types::IsValid( VesselWarnings ) &&
                   HamJet::Types::IsValid( FuseWarnings ) &&
                   HamJet::Types::IsValid( IASStatusWord ) &&
                   HamJet::Types::IsValid( VesselResetFaultsRequest ) &&
                   HamJet::Types::IsValid( ShoreModeRequest ) &&
                   HamJet::Types::IsValid( ShoreModeStatus ) &&
                   HamJet::Types::IsValid( StoreBMSCurrentLimitCharge ) &&
                   HamJet::Types::IsValid( StoreDCCurrentLimitBuck ) &&
                   HamJet::Types::IsValid( VesselModeFeedback ) &&
                   HamJet::Types::IsValid( ModeReset ) &&
                   HamJet::Types::IsValid( ModeResetFeedback ) &&
                   HamJet::Types::IsValid( MinimumNumberOfGensetsCommand ) &&
                   HamJet::Types::IsValid( TotalESSChargePowerLimit );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( SOCHighLimit ) &&
                   HamJet::Types::IsInRange( SOCLowLimit ) &&
                   HamJet::Types::IsInRange( SOCLowLowLimit ) &&
                   HamJet::Types::IsInRange( BatteryConnectionMode ) &&
                   HamJet::Types::IsInRange( CurrentVesselMode ) &&
                   HamJet::Types::IsInRange( VesselModeChangeNotCompleted ) &&
                   HamJet::Types::IsInRange( ManualEnableStatus ) &&
                   HamJet::Types::IsInRange( ManualDisableStatus ) &&
                   HamJet::Types::IsInRange( ModuleManualEnableRequest ) &&
                   HamJet::Types::IsInRange( ModuleManualDisableRequest ) &&
                   HamJet::Types::IsInRange( AllowedVesselModes ) &&
                   HamJet::Types::IsInRange( FallbackMode ) &&
                   HamJet::Types::IsInRange( VesselStatusWord1 ) &&
                   HamJet::Types::IsInRange( SOCHighLimitCommand ) &&
                   HamJet::Types::IsInRange( SOCLowLimitCommand ) &&
                   HamJet::Types::IsInRange( SOCLowLowLimitCommand ) &&
                   HamJet::Types::IsInRange( BatteryConnectionModeCommand ) &&
                   HamJet::Types::IsInRange( IASLiveCounter ) &&
                   HamJet::Types::IsInRange( SeriesModeCommand ) &&
                   HamJet::Types::IsInRange( GensetPowerLimitForConstantLoadMode ) &&
                   HamJet::Types::IsInRange( AlarmStatusWord ) &&
                   HamJet::Types::IsInRange( FuseStatus ) &&
                   HamJet::Types::IsInRange( ACIsolatorStatus ) &&
                   HamJet::Types::IsInRange( VesselWarnings ) &&
                   HamJet::Types::IsInRange( FuseWarnings ) &&
                   HamJet::Types::IsInRange( IASStatusWord ) &&
                   HamJet::Types::IsInRange( VesselResetFaultsRequest ) &&
                   HamJet::Types::IsInRange( ShoreModeRequest ) &&
                   HamJet::Types::IsInRange( ShoreModeStatus ) &&
                   HamJet::Types::IsInRange( StoreBMSCurrentLimitCharge ) &&
                   HamJet::Types::IsInRange( StoreDCCurrentLimitBuck ) &&
                   HamJet::Types::IsInRange( VesselModeFeedback ) &&
                   HamJet::Types::IsInRange( ModeReset ) &&
                   HamJet::Types::IsInRange( ModeResetFeedback ) &&
                   HamJet::Types::IsInRange( MinimumNumberOfGensetsCommand ) &&
                   HamJet::Types::IsInRange( TotalESSChargePowerLimit );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( SOCHighLimit, packer );
            HamJet::Types::PackInto( SOCLowLimit, packer );
            HamJet::Types::PackInto( SOCLowLowLimit, packer );
            HamJet::Types::PackInto( BatteryConnectionMode, packer );
            HamJet::Types::PackInto( CurrentVesselMode, packer );
            HamJet::Types::PackInto( VesselModeChangeNotCompleted, packer );
            HamJet::Types::PackInto( ManualEnableStatus, packer );
            HamJet::Types::PackInto( ManualDisableStatus, packer );
            HamJet::Types::PackInto( ModuleManualEnableRequest, packer );
            HamJet::Types::PackInto( ModuleManualDisableRequest, packer );
            HamJet::Types::PackInto( AllowedVesselModes, packer );
            HamJet::Types::PackInto( FallbackMode, packer );
            HamJet::Types::PackInto( VesselStatusWord1, packer );
            HamJet::Types::PackInto( SOCHighLimitCommand, packer );
            HamJet::Types::PackInto( SOCLowLimitCommand, packer );
            HamJet::Types::PackInto( SOCLowLowLimitCommand, packer );
            HamJet::Types::PackInto( BatteryConnectionModeCommand, packer );
            HamJet::Types::PackInto( IASLiveCounter, packer );
            HamJet::Types::PackInto( SeriesModeCommand, packer );
            HamJet::Types::PackInto( GensetPowerLimitForConstantLoadMode, packer );
            HamJet::Types::PackInto( AlarmStatusWord, packer );
            HamJet::Types::PackInto( FuseStatus, packer );
            HamJet::Types::PackInto( ACIsolatorStatus, packer );
            HamJet::Types::PackInto( VesselWarnings, packer );
            HamJet::Types::PackInto( FuseWarnings, packer );
            HamJet::Types::PackInto( IASStatusWord, packer );
            HamJet::Types::PackInto( VesselResetFaultsRequest, packer );
            HamJet::Types::PackInto( ShoreModeRequest, packer );
            HamJet::Types::PackInto( ShoreModeStatus, packer );
            HamJet::Types::PackInto( StoreBMSCurrentLimitCharge, packer );
            HamJet::Types::PackInto( StoreDCCurrentLimitBuck, packer );
            HamJet::Types::PackInto( VesselModeFeedback, packer );
            HamJet::Types::PackInto( ModeReset, packer );
            HamJet::Types::PackInto( ModeResetFeedback, packer );
            HamJet::Types::PackInto( MinimumNumberOfGensetsCommand, packer );
            HamJet::Types::PackInto( TotalESSChargePowerLimit, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* SystemControllerBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* SystemControllerBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const SystemControllerBinding2& a, const SystemControllerBinding2& b);
    bool operator!=(const SystemControllerBinding2& a, const SystemControllerBinding2& b);

    //*****************AC HOUSE LOAD BINDING******************

    struct ACHouseLoadBinding
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            ModuleState,
            ModuleManualStatus,
            TransformerWarnings,
            TransformerFaults,
            Frequency,
            ACVoltage,
            DCVoltage,
            Current,
            Power,
            TransformerUWindingTemperature,
            TransformerVWindingTemperature,
            TransformerWWindingTemperature,
            FilterTemperature,
            ResetCommand,
            Count,
        };

        ACHouseLoadBinding() = default;


        constexpr ACHouseLoadBinding( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleState,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualStatus,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerWarnings,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerFaults,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialFrequency,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialACVoltage,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialDCVoltage,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialCurrent,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialPower,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerUWindingTemperature,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerVWindingTemperature,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerWWindingTemperature,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialFilterTemperature,
                                      HamJet::Types::HJTypes::HoldingRegisterAddress initialResetCommand ) :
            GlobalIndex( initialGlobalIndex ),
            ModuleState( initialModuleState ),
            ModuleManualStatus( initialModuleManualStatus ),
            TransformerWarnings( initialTransformerWarnings ),
            TransformerFaults( initialTransformerFaults ),
            Frequency( initialFrequency ),
            ACVoltage( initialACVoltage ),
            DCVoltage( initialDCVoltage ),
            Current( initialCurrent ),
            Power( initialPower ),
            TransformerUWindingTemperature( initialTransformerUWindingTemperature ),
            TransformerVWindingTemperature( initialTransformerVWindingTemperature ),
            TransformerWWindingTemperature( initialTransformerWWindingTemperature ),
            FilterTemperature( initialFilterTemperature ),
            ResetCommand( initialResetCommand )
        {}

        explicit ACHouseLoadBinding( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            ModuleState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerFaults( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Frequency( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ACVoltage( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            DCVoltage( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Current( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Power( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerUWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerVWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerWWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FilterTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ResetCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerFaults = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Frequency = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ACVoltage = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress DCVoltage = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Current = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Power = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerUWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerVWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerWWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FilterTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ResetCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( ModuleState ) &&
                   HamJet::Types::IsValid( ModuleManualStatus ) &&
                   HamJet::Types::IsValid( TransformerWarnings ) &&
                   HamJet::Types::IsValid( TransformerFaults ) &&
                   HamJet::Types::IsValid( Frequency ) &&
                   HamJet::Types::IsValid( ACVoltage ) &&
                   HamJet::Types::IsValid( DCVoltage ) &&
                   HamJet::Types::IsValid( Current ) &&
                   HamJet::Types::IsValid( Power ) &&
                   HamJet::Types::IsValid( TransformerUWindingTemperature ) &&
                   HamJet::Types::IsValid( TransformerVWindingTemperature ) &&
                   HamJet::Types::IsValid( TransformerWWindingTemperature ) &&
                   HamJet::Types::IsValid( FilterTemperature ) &&
                   HamJet::Types::IsValid( ResetCommand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( ModuleState ) &&
                   HamJet::Types::IsInRange( ModuleManualStatus ) &&
                   HamJet::Types::IsInRange( TransformerWarnings ) &&
                   HamJet::Types::IsInRange( TransformerFaults ) &&
                   HamJet::Types::IsInRange( Frequency ) &&
                   HamJet::Types::IsInRange( ACVoltage ) &&
                   HamJet::Types::IsInRange( DCVoltage ) &&
                   HamJet::Types::IsInRange( Current ) &&
                   HamJet::Types::IsInRange( Power ) &&
                   HamJet::Types::IsInRange( TransformerUWindingTemperature ) &&
                   HamJet::Types::IsInRange( TransformerVWindingTemperature ) &&
                   HamJet::Types::IsInRange( TransformerWWindingTemperature ) &&
                   HamJet::Types::IsInRange( FilterTemperature ) &&
                   HamJet::Types::IsInRange( ResetCommand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( ModuleState, packer );
            HamJet::Types::PackInto( ModuleManualStatus, packer );
            HamJet::Types::PackInto( TransformerWarnings, packer );
            HamJet::Types::PackInto( TransformerFaults, packer );
            HamJet::Types::PackInto( Frequency, packer );
            HamJet::Types::PackInto( ACVoltage, packer );
            HamJet::Types::PackInto( DCVoltage, packer );
            HamJet::Types::PackInto( Current, packer );
            HamJet::Types::PackInto( Power, packer );
            HamJet::Types::PackInto( TransformerUWindingTemperature, packer );
            HamJet::Types::PackInto( TransformerVWindingTemperature, packer );
            HamJet::Types::PackInto( TransformerWWindingTemperature, packer );
            HamJet::Types::PackInto( FilterTemperature, packer );
            HamJet::Types::PackInto( ResetCommand, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ACHouseLoadBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ACHouseLoadBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const ACHouseLoadBinding& a, const ACHouseLoadBinding& b);
    bool operator!=(const ACHouseLoadBinding& a, const ACHouseLoadBinding& b);

    //*****************AC HOUSE LOAD BINDING 2******************

    struct ACHouseLoadBinding2
    {
        enum class Fields : uint16_t
        {
            GlobalIndex = 0,
            ModuleState,
            ModuleManualStatus,
            TransformerWarnings,
            TransformerFaults,
            Frequency,
            ACVoltage,
            DCVoltage,
            Current,
            Power,
            TransformerUWindingTemperature,
            TransformerVWindingTemperature,
            TransformerWWindingTemperature,
            FilterTemperature,
            ModuleResetCommand,
            ModuleManualCommand,
            Count,
        };

        ACHouseLoadBinding2() = default;


        constexpr ACHouseLoadBinding2( HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex initialGlobalIndex,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleState,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualStatus,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerWarnings,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerFaults,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialFrequency,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialACVoltage,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialDCVoltage,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialCurrent,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialPower,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerUWindingTemperature,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerVWindingTemperature,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialTransformerWWindingTemperature,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialFilterTemperature,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleResetCommand,
                                       HamJet::Types::HJTypes::HoldingRegisterAddress initialModuleManualCommand ) :
            GlobalIndex( initialGlobalIndex ),
            ModuleState( initialModuleState ),
            ModuleManualStatus( initialModuleManualStatus ),
            TransformerWarnings( initialTransformerWarnings ),
            TransformerFaults( initialTransformerFaults ),
            Frequency( initialFrequency ),
            ACVoltage( initialACVoltage ),
            DCVoltage( initialDCVoltage ),
            Current( initialCurrent ),
            Power( initialPower ),
            TransformerUWindingTemperature( initialTransformerUWindingTemperature ),
            TransformerVWindingTemperature( initialTransformerVWindingTemperature ),
            TransformerWWindingTemperature( initialTransformerWWindingTemperature ),
            FilterTemperature( initialFilterTemperature ),
            ModuleResetCommand( initialModuleResetCommand ),
            ModuleManualCommand( initialModuleManualCommand )
        {}

        explicit ACHouseLoadBinding2( HamJet::Data::Utilities::Unpacker& unpacker ) :
            GlobalIndex( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( unpacker ) ),
            ModuleState( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualStatus( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerWarnings( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerFaults( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Frequency( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ACVoltage( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            DCVoltage( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Current( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            Power( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerUWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerVWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            TransformerWWindingTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            FilterTemperature( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleResetCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) ),
            ModuleManualCommand( HamJet::Types::UnpackFrom<HamJet::Types::HJTypes::HoldingRegisterAddress>( unpacker ) )
        {}

        HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex GlobalIndex = HamJet::Types::Default<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleState = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualStatus = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerWarnings = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerFaults = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Frequency = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ACVoltage = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress DCVoltage = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Current = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress Power = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerUWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerVWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress TransformerWWindingTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress FilterTemperature = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleResetCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();
        HamJet::Types::HJTypes::HoldingRegisterAddress ModuleManualCommand = HamJet::Types::Default<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>() +
                                          HamJet::Types::Width<HamJet::Types::HJTypes::HoldingRegisterAddress>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( GlobalIndex ) &&
                   HamJet::Types::IsValid( ModuleState ) &&
                   HamJet::Types::IsValid( ModuleManualStatus ) &&
                   HamJet::Types::IsValid( TransformerWarnings ) &&
                   HamJet::Types::IsValid( TransformerFaults ) &&
                   HamJet::Types::IsValid( Frequency ) &&
                   HamJet::Types::IsValid( ACVoltage ) &&
                   HamJet::Types::IsValid( DCVoltage ) &&
                   HamJet::Types::IsValid( Current ) &&
                   HamJet::Types::IsValid( Power ) &&
                   HamJet::Types::IsValid( TransformerUWindingTemperature ) &&
                   HamJet::Types::IsValid( TransformerVWindingTemperature ) &&
                   HamJet::Types::IsValid( TransformerWWindingTemperature ) &&
                   HamJet::Types::IsValid( FilterTemperature ) &&
                   HamJet::Types::IsValid( ModuleResetCommand ) &&
                   HamJet::Types::IsValid( ModuleManualCommand );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( GlobalIndex ) &&
                   HamJet::Types::IsInRange( ModuleState ) &&
                   HamJet::Types::IsInRange( ModuleManualStatus ) &&
                   HamJet::Types::IsInRange( TransformerWarnings ) &&
                   HamJet::Types::IsInRange( TransformerFaults ) &&
                   HamJet::Types::IsInRange( Frequency ) &&
                   HamJet::Types::IsInRange( ACVoltage ) &&
                   HamJet::Types::IsInRange( DCVoltage ) &&
                   HamJet::Types::IsInRange( Current ) &&
                   HamJet::Types::IsInRange( Power ) &&
                   HamJet::Types::IsInRange( TransformerUWindingTemperature ) &&
                   HamJet::Types::IsInRange( TransformerVWindingTemperature ) &&
                   HamJet::Types::IsInRange( TransformerWWindingTemperature ) &&
                   HamJet::Types::IsInRange( FilterTemperature ) &&
                   HamJet::Types::IsInRange( ModuleResetCommand ) &&
                   HamJet::Types::IsInRange( ModuleManualCommand );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( GlobalIndex, packer );
            HamJet::Types::PackInto( ModuleState, packer );
            HamJet::Types::PackInto( ModuleManualStatus, packer );
            HamJet::Types::PackInto( TransformerWarnings, packer );
            HamJet::Types::PackInto( TransformerFaults, packer );
            HamJet::Types::PackInto( Frequency, packer );
            HamJet::Types::PackInto( ACVoltage, packer );
            HamJet::Types::PackInto( DCVoltage, packer );
            HamJet::Types::PackInto( Current, packer );
            HamJet::Types::PackInto( Power, packer );
            HamJet::Types::PackInto( TransformerUWindingTemperature, packer );
            HamJet::Types::PackInto( TransformerVWindingTemperature, packer );
            HamJet::Types::PackInto( TransformerWWindingTemperature, packer );
            HamJet::Types::PackInto( FilterTemperature, packer );
            HamJet::Types::PackInto( ModuleResetCommand, packer );
            HamJet::Types::PackInto( ModuleManualCommand, packer );
        }

        template<typename T>
        const T* GetField( Fields field ) const
        {
            return nullptr;
        }

    };

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ACHouseLoadBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const;

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ACHouseLoadBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const;

    bool operator==(const ACHouseLoadBinding2& a, const ACHouseLoadBinding2& b);
    bool operator!=(const ACHouseLoadBinding2& a, const ACHouseLoadBinding2& b);


}
