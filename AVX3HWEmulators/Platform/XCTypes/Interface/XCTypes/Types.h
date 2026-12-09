/// Protocol level XCTypes data-types definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.h.tmpl -o ./Interface/XCTypes/Types.h -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

#pragma once

// Includes
#include "HJDataUtilities/BaseTypes.h"
#include <cmath>

// Defines

// Types

namespace HamJet::Types::XCTypes
{
    // Enums

    // A discrete value. Discrete values are used to represent parameters that may
    // be in error or may not be installed, and to represent commands that may be omitted.
    enum class Discrete : uint8_t
    {
        // Disabled/Off/Passive
        Off = 0,
        // Enabled/On/Active
        On,
        // Error indicator
        Error,
        // Not available or not installed
        NotFitted,
    };

    const char* ToString(Discrete myDiscrete, bool abbreviated = false);
    Discrete StringTo(const char* pinput, HamJet::Types::XCTypes::Discrete fallback);
    static constexpr uint8_t DiscreteWidth = 2;

    enum class MonitoredStatus : uint8_t
    {
        // 0x1
        Warning = 1,
        // 0x2
        Alarm,
        // 0x3: May also represent Not Fitted
        OK,
    };

    const char* ToString(MonitoredStatus myMonitoredStatus, bool abbreviated = false);
    MonitoredStatus StringTo(const char* pinput, HamJet::Types::XCTypes::MonitoredStatus fallback);
    static constexpr uint8_t MonitoredStatusWidth = 2;

    enum class OperationalStatus : uint8_t
    {
        // 0x0
        Offline = 0,
        PendingOnline,
        Online,
        PendingOffline,
        // 0xf
        NotFitted = 15,
        // 0xe
        Invalid = 14,
    };

    const char* ToString(OperationalStatus myOperationalStatus, bool abbreviated = false);
    OperationalStatus StringTo(const char* pinput, HamJet::Types::XCTypes::OperationalStatus fallback);
    static constexpr uint8_t OperationalStatusWidth = 4;

    enum class GensetStatus : uint8_t
    {
        // 0x0
        Offline = 0,
        StartingDiesel,
        Online,
        StoppingDiesel,
        ReadyToStart,
        Tripped,
        RampingDownDiesel,
        StartingInverter,
        StoppingInverter,
        // 0xf
        NotFitted = 15,
        // 0xe
        Invalid = 14,
    };

    const char* ToString(GensetStatus myGensetStatus, bool abbreviated = false);
    GensetStatus StringTo(const char* pinput, HamJet::Types::XCTypes::GensetStatus fallback);
    static constexpr uint8_t GensetStatusWidth = 4;

    enum class ElectricPropulsionStatus : uint8_t
    {
        // 0x0
        Offline = 0,
        PendingOnline,
        Running,
        PendingOffline,
        ReadyToStart,
        Tripped,
        // 0xf
        NotFitted = 15,
        // 0xe
        Invalid = 14,
    };

    const char* ToString(ElectricPropulsionStatus myElectricPropulsionStatus, bool abbreviated = false);
    ElectricPropulsionStatus StringTo(const char* pinput, HamJet::Types::XCTypes::ElectricPropulsionStatus fallback);
    static constexpr uint8_t ElectricPropulsionStatusWidth = 4;

    enum class HouseLoadStatus : uint8_t
    {
        // 0x0
        Offline = 0,
        StartingInGridMode,
        OnlineInGridMode,
        StoppingInGridMode,
        ReadyToStart,
        Tripped,
        StartingInShoreMode,
        OnlineInShoreMode,
        StoppingInShoreMode,
        // 0xf
        NotFitted = 15,
        // 0xe
        Invalid = 14,
    };

    const char* ToString(HouseLoadStatus myHouseLoadStatus, bool abbreviated = false);
    HouseLoadStatus StringTo(const char* pinput, HamJet::Types::XCTypes::HouseLoadStatus fallback);
    static constexpr uint8_t HouseLoadStatusWidth = 4;

    enum class BatteryStringGroupStatus : uint8_t
    {
        // 0x0
        Offline = 0,
        ConverterStarting,
        Online,
        ConverterStopping,
        ReadyToStart,
        Tripped,
        ESSStarting,
        ESSStopping,
        RampingDownCurrent,
        Standby,
        // 0xf
        NotFitted = 15,
        // 0xe
        Invalid = 14,
    };

    const char* ToString(BatteryStringGroupStatus myBatteryStringGroupStatus, bool abbreviated = false);
    BatteryStringGroupStatus StringTo(const char* pinput, HamJet::Types::XCTypes::BatteryStringGroupStatus fallback);
    static constexpr uint8_t BatteryStringGroupStatusWidth = 4;

    // Function used in ISO11783 Names
    enum class Function : uint8_t
    {
        // 0xc8: Non-XCI station
        Station = 200,
        // Module controlling a waterjet
        WaterjetController,
        // Module controlling an engine
        EngineController,
        // External control interface
        ExternalControlInterface,
        // JETanchor control module
        JETanchor,
        // MECS ACI module
        AdvancedControlInterface,
        // Electrical system interface
        ElectricalSystemInterface,
        // System controlling Electric Machines, Inverters, AC-Isolators and other Electric Propulsion functions
        ElectricPowertrain,
        // System containing DC-Link and attached modules, such as Batteries, Shore Charging, etc
        HighVoltagePowerSystem,
        // Reports and controls alarms relating to the Electrical System 
        ElectricalSystemAlarmController,
        // 0xff: Invalid value used internally by software
        Invalid = 255,
    };

    const char* ToString(Function myFunction, bool abbreviated = false);
    Function StringTo(const char* pinput, HamJet::Types::XCTypes::Function fallback);
    static constexpr uint8_t FunctionWidth = 8;

    // Represents the demanded gear and the current gear the transmission is
    // in.
    enum class TransmissionGear : uint8_t
    {
        // The gear is temporarily unknown.
        Unknown = 0,
        // The first or main reverse gear.
        Reverse,
        // The second reverse gear, if any.
        Reverse2,
        // Transmission disengaged.
        Neutral,
        // The first or main drive gear.
        Drive,
        // The second drive gear, if any.
        Drive2,
        // The transmission gear is invalid or inconsistent.
        Error,
        // No transmission gearbox is fitted.
        NotFitted,
    };

    const char* ToString(TransmissionGear myTransmissionGear, bool abbreviated = false);
    TransmissionGear StringTo(const char* pinput, HamJet::Types::XCTypes::TransmissionGear fallback);
    static constexpr uint8_t TransmissionGearWidth = 4;

    // Provides detail about the transmission interlocks currently present.
    enum class ShiftDetail : uint8_t
    {
        // 0x0: The transmission is in the currently demanded position.
        Shifted = 0,
        // 0x1: The requested shift is OK. The transmission is currently shifting.
        OK,
        // 0x20: The system has no transmission.
        NoGearbox = 32,
        // The current transmission position is unknown.
        UnknownPosition,
        // The transmission has denied the change.
        Inhibited,
        // The engine is currently under local control and does not allow transmission changes.
        LocalControl,
        // The current throttle demands are unknown and cannot be checked.
        InvalidDemands,
        // An invalid transition such as from drive to reverse has been requested.
        InvalidTransition,
        // The throttle demand is too high.
        ThrottleHigh,
        // The requested gear is invalid.
        InvalidGear,
        // The external controller is not in control and cannot change the gearbox.
        NotInControl,
        // The current reverse demand is not zero - not implemented in AVX.
        NotZero,
        // The XCI is in local control and does not allow transmission changes - not implemented in AVX.
        Local,
        // The XCI is in local control and does not allow transmission changes - not implemented in AVX.
        ForcedLocal,
        // The XCI is in test mode and does not allow transmission changes - not implemented in AVX.
        Test,
        // The waterjet is under DPI control and does not allow transmission changes.
        OnDPI,
        // The waterjet is under ACP override control and does not allow transmission changes - not implemented in AVX.
        OnACP,
        // The waterjet is in backup mode and does not accept transmission changes from the remote system.
        InBackup,
        // 0x3f: Shifting is not allowed for some other reason.
        Denied = 63,
        // 0x40: The current reason is unknown.
        Unknown,
    };

    const char* ToString(ShiftDetail myShiftDetail, bool abbreviated = false);
    ShiftDetail StringTo(const char* pinput, HamJet::Types::XCTypes::ShiftDetail fallback);
    static constexpr uint8_t ShiftDetailWidth = 8;

    // Represents the direction of a shaft referenced to the waterjet. Coupled
    // with a shaft speed.
    enum class ShaftDirection : uint8_t
    {
        // The sensor is not designed to detect shaft direction.
        Unknown = 0,
        // The shaft is spinning in reverse. The waterjet is not developing thrust.
        Reverse,
        // The shaft is currently stopped. The corresponding shaft speed will be zero.
        Stopped,
        // The shaft is spinning in the forward direction. The waterjet may be developing thrust.
        Forward,
        // Reserved
        Error,
        // No sensor is fitted to this shaft.
        NotFitted,
    };

    const char* ToString(ShaftDirection myShaftDirection, bool abbreviated = false);
    ShaftDirection StringTo(const char* pinput, HamJet::Types::XCTypes::ShaftDirection fallback);
    static constexpr uint8_t ShaftDirectionWidth = 4;

    // Represents the source of a power supply.
    enum class SupplySource : uint8_t
    {
        // The power source is unknown.
        Unknown = 0,
        // The source is the A or primary input to this module.
        A,
        // The source is the B or secondary input to this module.
        B,
        // The source is from an internal feed derived from A and/or B.
        Feed,
        // Reserved for future use.
        Reserved1,
        // Reserved for future use.
        Reserved2,
    };

    const char* ToString(SupplySource mySupplySource, bool abbreviated = false);
    SupplySource StringTo(const char* pinput, HamJet::Types::XCTypes::SupplySource fallback);
    static constexpr uint8_t SupplySourceWidth = 4;

    // Provides further detail about the transfer state over and above
    // the `Transfer OK` field.
    enum class TransferDetail : uint8_t
    {
        // The gateway is currently in control
        InControl = 0,
        // 0x10: The external controller demands match those of the currently in control module. The external controller may take control.
        Matched = 16,
        // The external controller demands are for zero speed. The external controller may take control.
        AtZeroSpeed,
        // The external controller demands for heading and velocity match those of the vessel. The external controller may take control.
        MatchedHeadingAndVelocity,
        // 0x20: The external controller is not allowed to take control under any circumstances. External control may be configured off.
        Prohibited = 32,
        // Control is currently changing from one module to another. Try again in 1 s.
        CurrentlyChanging,
        // More than one module claims to be in control. Wait 1 s for the problem to correct.
        CurrentlyInConflict,
        // Transfer cannot occur because one or more of the external demands is missing, in error, or otherwise invalid
        InvalidDemands,
        // The system is in backup. Exit backup before taking control
        InBackup,
        // The in control module is currently locked. Unlock it before transferring
        OtherIsLocked,
        // The current demands are not at zero speed, do not match the in control station, or are in some other way inappropriate for transfer.
        IncorrectDemands,
        // The reverse demand is not at zero speed.
        ReverseNonZero,
        // The throttle demand is too high for transfer.
        ThrottleHigh,
        // There is an alarm present blocking transfer.
        AlarmPresent,
        // 0x3f: Transfer is not allowed for some other reason
        Denied = 63,
        // 0x40: The current transfer state is unknown. Wait 1 s.
        Unknown,
    };

    const char* ToString(TransferDetail myTransferDetail, bool abbreviated = false);
    TransferDetail StringTo(const char* pinput, HamJet::Types::XCTypes::TransferDetail fallback);
    static constexpr uint8_t TransferDetailWidth = 8;

    // The severity of an alarm.
    enum class AlarmSeverity : uint8_t
    {
        // 0x2: Internal alarm. Represents an early warning of a condition that may later be promoted to a audible alarm.
        Excursion = 2,
        // 0x5: Shown but not sounded
        Caution = 5,
        // 0x8: Shown and sounds for a short time
        Warning = 8,
        // 0xb: Shows and keeps sounding
        Alarm = 11,
    };

    const char* ToString(AlarmSeverity myAlarmSeverity, bool abbreviated = false);
    AlarmSeverity StringTo(const char* pinput, HamJet::Types::XCTypes::AlarmSeverity fallback);
    static constexpr uint8_t AlarmSeverityWidth = 4;

    // Provides detail on the Advanced Control mode.
    enum class AdvancedControlMode : uint8_t
    {
        // 0x1: The Advanced Controls are not in control.
        NotInControl = 1,
        // 0x2: The Advanced Controls are controlling in velocity mode.
        VelocityMode,
        // 0x4: The Advanced Controls are controlling in station keeping mode.
        StationKeeping = 4,
        // 0x5: The Advanced Controls are controlling in virtual anchor mode.
        VirtualAnchor,
        // 0xe: The Advanced Controls are controlling in vessel heading and velocity mode.
        VesselHeadingAndVelocity = 14,
        // 0x11: The Advanced Controls are controlling in a zero thrust mode due to a limbo state on controller.
        VesselThrustLimbo = 17,
        // 0xff: The Advanced Controls mode is unknown.
        Unknown = 255,
    };

    const char* ToString(AdvancedControlMode myAdvancedControlMode, bool abbreviated = false);
    AdvancedControlMode StringTo(const char* pinput, HamJet::Types::XCTypes::AdvancedControlMode fallback);
    static constexpr uint8_t AdvancedControlModeWidth = 8;

    // Provides detail on the Advanced Control sensors. This is a binary word which can contain any of the following bits.
    enum class SensorStatus : uint8_t
    {
        // 0x0: No flags set.
        None = 0,
        // 0x1: The Advanced Control has a sensor fault. It is not possible to control the vessel with JETanchor if a sensor fault has occurred. See the User Guide for the Control System for a full list of possible causes for the sensor fault.
        SensorFault,
        // 0x2: The Advanced Control sensor(s) have been degraded. JETanchor is available, but the system's performance is degraded due to low quality or erratic GPS or IMU data. See the User Guide for the Control System for a full list of causes for the sensor degraded.
        SensorDegraded,
        // 0x4: The Advanced Control sensor(s) are still trying to acquire lock.
        SensorAcquiringLock = 4,
    };

    const char* ToString(SensorStatus mySensorStatus, bool abbreviated = false);
    SensorStatus StringTo(const char* pinput, HamJet::Types::XCTypes::SensorStatus fallback);
    static constexpr uint8_t SensorStatusWidth = 8;

    // Provides detail on the Advanced Control. This is a binary word which can contain any of the following bits.
    enum class ControlStatus : uint8_t
    {
        // 0x0: No flags set.
        None = 0,
        // 0x1: JETanchor is having difficulty holding the vessel within the alarm radius (heading, position or too much effort). See the User Guide for the Control System for a full explanation.
        CantHoldWarning,
        // 0x2: JETanchor cannot hold the vessel within the alarm radius (heading, position or too much effort). See the User Guide for the Control System for a full explanation. Interrogate the alarm system for more information on the axis that cannot hold.
        CantHoldAlarm,
        // 0x8: The Advanced Control has a control fault. The possible causes are: Missing module; System in backup; OR System in shutdown.
        ControlFault = 8,
    };

    const char* ToString(ControlStatus myControlStatus, bool abbreviated = false);
    ControlStatus StringTo(const char* pinput, HamJet::Types::XCTypes::ControlStatus fallback);
    static constexpr uint8_t ControlStatusWidth = 8;

    // Provides further detail about the Advanced Control availability
    // over above the `Advanced Control OK` field.
    enum class AdvancedControlDetail : uint8_t
    {
        // 0x0: The system is available for Advanced Control.
        AdvancedControlOK = 0,
        // 0x1: A minimum of two operational Propulsion-Lines are required for Advanced Control.
        InsufficientPropulsionLinesAvailable,
        // 0x2: The system is in a state that prevents Advanced Control.
        ControlFault,
        // 0x3: The sensor data is incomplete or faulted.
        SensorFault,
        // 0x4: The system is already under DPI control.
        DPIActive,
        // 0x5: The system is already under autopilot control.
        APIActive,
        // 0xfe: Advanced Control is not allowed for some other reason
        Denied = 254,
        // 0xff: The Advanced Control Detail is unknown.
        Unknown,
    };

    const char* ToString(AdvancedControlDetail myAdvancedControlDetail, bool abbreviated = false);
    AdvancedControlDetail StringTo(const char* pinput, HamJet::Types::XCTypes::AdvancedControlDetail fallback);
    static constexpr uint8_t AdvancedControlDetailWidth = 8;

    // Electric Machine operating mode.
    enum class ElectricMachineMode : uint8_t
    {
        // The electric machine operating mode is unknown
        Unknown = 0,
        // The electric machine is off
        Off,
        // The electric machine is in RPM (PTI) mode
        RPM,
        // The electric machine is in Power (PTO) mode
        Power,
        // 0x7: An electric machine is not installed
        NotFitted = 7,
    };

    const char* ToString(ElectricMachineMode myElectricMachineMode, bool abbreviated = false);
    ElectricMachineMode StringTo(const char* pinput, HamJet::Types::XCTypes::ElectricMachineMode fallback);
    static constexpr uint8_t ElectricMachineModeWidth = 3;

    // Indicates what faults are currently present in the electrical system.
    enum class ElectricalSystemFaultFlagID : uint8_t
    {
        ElectricControlSystemFault = 0,
        BatteryConverterFault,
        BatteryConverterCommunications,
        BatteryConverterEmergencyStop,
        BatteryConverterLocalControl,
        BatteryConverterHighCurrent,
        BatteryConverterHighVoltage,
        BatteryConverterHighTemperatureWarning,
        BatteryConverterHighTemperature,
        BatteryConverterCooling,
        BatteryFault,
        BatteryControlSystemFault,
        BatteryCommunication,
        BatteryLocalControl,
        BatteryEmergencyStop,
        BatteryInterlocked,
        BatteryHighCurrentWarning,
        BatteryHighCurrent,
        BatteryLowVoltage,
        BatteryHighVoltage,
        BatteryHighTemperatureWarning,
        BatteryHighTemperature,
        BatteryLowTemperature,
        BatteryCooling,
        BatteryFireDetectionFault,
        BatteryFireDetected,
        BatteryGasDetectionFault,
        BatteryGasDetected,
        BatteryRoomDoorOpen,
        BatteryLowStateOfCharge,
        BusFault,
        BusHighVoltage,
        BusLowVoltage,
        Count,
    };

    const char* ToString(ElectricalSystemFaultFlagID myElectricalSystemFaultFlagID, bool abbreviated = false);
    ElectricalSystemFaultFlagID StringTo(const char* pinput, HamJet::Types::XCTypes::ElectricalSystemFaultFlagID fallback);
    static constexpr uint8_t ElectricalSystemFaultFlagIDWidth = 6;

    // Indicates what faults are currently present in an electric propulsion-line (electric machine and propulsion inverter).
    enum class ElectricPropulsionFaultFlagID : uint8_t
    {
        ElectricPropulsionCooling = 0,
        PropulsionInverterFault,
        PropulsionInverterCommunications,
        PropulsionInverterEmergencyStop,
        PropulsionInverterLocalControl,
        PropulsionInverterHighCurrent,
        PropulsionInverterHighVoltage,
        PropulsionInverterLowInputVoltage,
        PropulsionInverterPowerLimit,
        PropulsionInverterHighTemperatureWarning,
        PropulsionInverterHighTemperature,
        ElectricMachineFault,
        ElectricMachineTemperatureWarning,
        ElectricMachineTemperature,
        ElectricMachineACIsolatorOpen,
        Count,
    };

    const char* ToString(ElectricPropulsionFaultFlagID myElectricPropulsionFaultFlagID, bool abbreviated = false);
    ElectricPropulsionFaultFlagID StringTo(const char* pinput, HamJet::Types::XCTypes::ElectricPropulsionFaultFlagID fallback);
    static constexpr uint8_t ElectricPropulsionFaultFlagIDWidth = 6;

    // Charge / discharge status for an energy storage or battery system.
    enum class EnergyStorageSystemStatus : uint8_t
    {
        // The energy storage system status is unknown
        Unknown = 0,
        // The energy storage system is not connected to the system
        Disconnected,
        // The energy storage system is discharging
        Discharging,
        // The energy storage system is charging from a vessel based power supply
        VesselCharging,
        // The energy storage system is charging from a shore based power supply
        ShoreCharging,
        // 0xf: An energy storage system is not installed
        NotFitted = 15,
    };

    const char* ToString(EnergyStorageSystemStatus myEnergyStorageSystemStatus, bool abbreviated = false);
    EnergyStorageSystemStatus StringTo(const char* pinput, HamJet::Types::XCTypes::EnergyStorageSystemStatus fallback);
    static constexpr uint8_t EnergyStorageSystemStatusWidth = 4;

    // The vessel's overall power mode. This is intended to cover modes for all vessel types: Parallel, Series,
    // Electric-only, and ICE-only.
    enum class VesselPowerMode : uint8_t
    {
        Diesel = 0,
        Electric,
        Generation,
        Boost,
        Automatic,
        HybridGensetNominal,
        HybridGensetMaximum,
        // 0xe
        Failsafe = 14,
        // 0xf
        Invalid,
    };

    const char* ToString(VesselPowerMode myVesselPowerMode, bool abbreviated = false);
    VesselPowerMode StringTo(const char* pinput, HamJet::Types::XCTypes::VesselPowerMode fallback);
    static constexpr uint8_t VesselPowerModeWidth = 4;

    // The power mode of an individual propulsion line. Engaging modes indicate a transition is in progress.
    enum class PropulsionLinePowerMode : uint8_t
    {
        Diesel = 0,
        Electric,
        Generation,
        Boost,
        EngagingDiesel,
        EngagingElectric,
        EngagingGeneration,
        EngagingBoost,
        // 0xd
        EngagingFailsafe = 13,
        // 0xe
        Failsafe,
        // 0xf
        Error,
    };

    const char* ToString(PropulsionLinePowerMode myPropulsionLinePowerMode, bool abbreviated = false);
    PropulsionLinePowerMode StringTo(const char* pinput, HamJet::Types::XCTypes::PropulsionLinePowerMode fallback);
    static constexpr uint8_t PropulsionLinePowerModeWidth = 4;

    // The plug state of a shore charging inlet, also includes the plug's lock state.
    enum class ShoreChargingPlugState : uint8_t
    {
        PlugNotConnected = 0,
        PlugConnected,
        PlugConnectedAndLockInProgress,
        PlugConnectedAndLocked,
        // 0x7
        Invalid = 7,
    };

    const char* ToString(ShoreChargingPlugState myShoreChargingPlugState, bool abbreviated = false);
    ShoreChargingPlugState StringTo(const char* pinput, HamJet::Types::XCTypes::ShoreChargingPlugState fallback);
    static constexpr uint8_t ShoreChargingPlugStateWidth = 3;

    // Indicates the fault state of a shore charging inlet.
    enum class ShoreChargingFaultsFlagID : uint8_t
    {
        PlugFault = 0,
        LockFault,
        EVSEFault,
        Count,
    };

    const char* ToString(ShoreChargingFaultsFlagID myShoreChargingFaultsFlagID, bool abbreviated = false);
    ShoreChargingFaultsFlagID StringTo(const char* pinput, HamJet::Types::XCTypes::ShoreChargingFaultsFlagID fallback);
    static constexpr uint8_t ShoreChargingFaultsFlagIDWidth = 4;

    // The charging state of a shore charging inlet.
    enum class ShoreChargingChargeState : uint8_t
    {
        Idle = 0,
        SignalToConnectPlug,
        ConnectedWithPermissionToCharge,
        ConnectedAwaitingPermissionToCharge,
        LockedAndStartCharging,
        LockedAndCharging,
        LockedAndChargingComplete,
        LockedAndStopCharging,
        SignalToRemovePlugAndChargingComplete,
        SignalToRemovePlugAndChargingStopped,
        ChargingFault,
        // 0xf
        Invalid = 15,
    };

    const char* ToString(ShoreChargingChargeState myShoreChargingChargeState, bool abbreviated = false);
    ShoreChargingChargeState StringTo(const char* pinput, HamJet::Types::XCTypes::ShoreChargingChargeState fallback);
    static constexpr uint8_t ShoreChargingChargeStateWidth = 4;

    // Indicates the subsystem that the battery converter is attached to. As multiple subsystems can be
    // attached to each high voltage power system, the Subsystem field on the Electric Converter Parameter Group
    // should be used to identify the subsystem instance.
    enum class ElectricConverterFunction : uint8_t
    {
        Propulsion = 0,
        Battery,
        Genset,
        House,
        // 0xf
        Error = 15,
    };

    const char* ToString(ElectricConverterFunction myElectricConverterFunction, bool abbreviated = false);
    ElectricConverterFunction StringTo(const char* pinput, HamJet::Types::XCTypes::ElectricConverterFunction fallback);
    static constexpr uint8_t ElectricConverterFunctionWidth = 4;

    // Discrete battery charge levels, each correspond to a battery State of Charge range.
    enum class BatteryChargeLevel : uint8_t
    {
        High = 0,
        Medium,
        Low,
        // 0xf
        Invalid = 15,
    };

    const char* ToString(BatteryChargeLevel myBatteryChargeLevel, bool abbreviated = false);
    BatteryChargeLevel StringTo(const char* pinput, HamJet::Types::XCTypes::BatteryChargeLevel fallback);
    static constexpr uint8_t BatteryChargeLevelWidth = 4;

    // Indicates the status of a propulsion-line's shaft brake.
    enum class ShaftBrakeStatus : uint8_t
    {
        Active = 0,
        Inhibited,
        Failed,
        Inactive,
        // 0x6
        Error = 6,
        // 0x7
        NotFitted,
    };

    const char* ToString(ShaftBrakeStatus myShaftBrakeStatus, bool abbreviated = false);
    ShaftBrakeStatus StringTo(const char* pinput, HamJet::Types::XCTypes::ShaftBrakeStatus fallback);
    static constexpr uint8_t ShaftBrakeStatusWidth = 3;

    enum class ElectricalSystemStartStopStatus : uint8_t
    {
        // 0x0
        None = 0,
        SwitchboardStartInitiated,
        GensetStartInitiated,
        GensetStartGensetWarmingUp,
        GensetStartGensetReadyToLoad,
        GensetStartGensetOnline,
        GensetStartHotelStarting,
        GensetStartHotelOnline,
        StopInProgress,
        SwitchboardStartBatteriesOnline,
        SwitchboardStartHotelStarting,
        SwitchboardStartHotelOnline,
        // 0xe
        Error = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(ElectricalSystemStartStopStatus myElectricalSystemStartStopStatus, bool abbreviated = false);
    ElectricalSystemStartStopStatus StringTo(const char* pinput, HamJet::Types::XCTypes::ElectricalSystemStartStopStatus fallback);
    static constexpr uint8_t ElectricalSystemStartStopStatusWidth = 4;

    // Indicates the power source currently providing energy to an electrical system. Also indicates the mode that
    // the source is operating in, e.g, an electrical system sourced by gensets can be in "Nominal" or "Maximum"
    // mode, which determines the amount of power provided by the gensets.
    enum class ElectricalSystemPowerMode : uint8_t
    {
        Off = 0,
        Electric,
        GensetNominal,
        GensetMaximum,
        DieselElectric,
        EngagingOff,
        EngagingElectric,
        EngagingGensetNominal,
        EngagingGensetMaximum,
        EngagingDieselElectric,
        // 0xe
        Invalid = 14,
        // 0xf
        NotFitted,
    };

    const char* ToString(ElectricalSystemPowerMode myElectricalSystemPowerMode, bool abbreviated = false);
    ElectricalSystemPowerMode StringTo(const char* pinput, HamJet::Types::XCTypes::ElectricalSystemPowerMode fallback);
    static constexpr uint8_t ElectricalSystemPowerModeWidth = 4;

    // Indicates the state of circuit breaker.
    enum class BreakerState : uint8_t
    {
        // 0x0
        Open = 0,
        Closed,
        Tripped,
        // 0x6
        Error = 6,
        // 0x7
        NotFitted,
    };

    const char* ToString(BreakerState myBreakerState, bool abbreviated = false);
    BreakerState StringTo(const char* pinput, HamJet::Types::XCTypes::BreakerState fallback);
    static constexpr uint8_t BreakerStateWidth = 3;


    // Types

    // ****************ADDRESS******************

    class Address
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            First = 0,
            // 0xd0
            XCI1 = 208,
            // 0xd1
            XCI2,
            // 0xd2
            Station1,
            // 0xd3
            Station2,
            // 0xd4
            Waterjet1,
            // 0xd5
            Waterjet2,
            // 0xd6
            Engine1,
            // 0xd7
            Engine2,
            // 0xd9
            AdvancedController1 = 217,
            // 0xdc
            Station3 = 220,
            // 0xdd
            Station4,
            // 0xde
            Station5,
            // 0xdf
            Station6,
            // 0xe0
            Waterjet3,
            // 0xe1
            Waterjet4,
            // 0xe2
            Waterjet5,
            // 0xe3
            Waterjet6,
            // 0xe4
            Engine3,
            // 0xe5
            Engine4,
            // 0xe6
            Engine5,
            // 0xe7
            Engine6,
            // 0xe8
            ElectricalSystemInterface1,
            // 0xe9
            ElectricalSystemInterface2,
            // 0xea
            ElectricPowertrain1,
            // 0xeb
            ElectricPowertrain2,
            // 0xec
            HighVoltagePowerSystem1,
            // 0xee
            ElectricalSystemAlarmController = 238,
            // 0xf2
            ElectricPowertrain3 = 242,
            // 0xf3
            ElectricPowertrain4,
            // 0xf4
            ElectricPowertrain5,
            // 0xf5
            ElectricPowertrain6,
            // 0xf6
            HighVoltagePowerSystem2,
            // 0xf7
            LastAssigned,
            // 0xf8
            Reserved,
            // 0xf9
            OffBoardDiagnosticTool1,
            // 0xfa
            OffBoardDiagnosticTool2,
            // 0xfb
            OffBoardDataLogger,
            // 0xfc
            Experimental,
            // 0xfd
            OEM,
            // 0xfe: May be used by modules that have not yet acquired an address.
            Null,
            // 0xff: The global broadcast address.
            Global,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 247u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 247u };

        static constexpr auto Span = 247u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Address myAddress);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Address FromConstant( T value )
        {
            return Address{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Null
        constexpr Address() : _value( Address::Values::Null ) { }

        explicit Address( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Address(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Address::First:
                case Address::XCI1:
                case Address::XCI2:
                case Address::Station1:
                case Address::Station2:
                case Address::Waterjet1:
                case Address::Waterjet2:
                case Address::Engine1:
                case Address::Engine2:
                case Address::AdvancedController1:
                case Address::Station3:
                case Address::Station4:
                case Address::Station5:
                case Address::Station6:
                case Address::Waterjet3:
                case Address::Waterjet4:
                case Address::Waterjet5:
                case Address::Waterjet6:
                case Address::Engine3:
                case Address::Engine4:
                case Address::Engine5:
                case Address::Engine6:
                case Address::ElectricalSystemInterface1:
                case Address::ElectricalSystemInterface2:
                case Address::ElectricPowertrain1:
                case Address::ElectricPowertrain2:
                case Address::HighVoltagePowerSystem1:
                case Address::ElectricalSystemAlarmController:
                case Address::ElectricPowertrain3:
                case Address::ElectricPowertrain4:
                case Address::ElectricPowertrain5:
                case Address::ElectricPowertrain6:
                case Address::HighVoltagePowerSystem2:
                case Address::LastAssigned:
                case Address::Reserved:
                case Address::OffBoardDiagnosticTool1:
                case Address::OffBoardDiagnosticTool2:
                case Address::OffBoardDataLogger:
                case Address::Experimental:
                case Address::OEM:
                case Address::Null:
                case Address::Global:
                    return true;
                default:
                    break;
            }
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

    // ****************PERCENTAGE******************

    // Represents the percentage of an attribute.
    class Percentage
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 50000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 50000u };

        static constexpr auto Span = 50000u;
        static constexpr auto Offset = -25000;
        static constexpr auto Scale = 250u;
        static constexpr auto ScaleMul = 250u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Percentage myPercentage);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Percentage FromConstant( T value )
        {
            constexpr auto offsetAbs = 25000u;
            return Percentage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr Percentage() : _value( Percentage::Values::Error ) { }

        explicit Percentage( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Percentage(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Percentage::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************PERCENTAGE, SHORTISH******************

    // Represents the percentage (10 bit) of an attribute.
    class PercentageShortish
    {
    public:
        static constexpr uint8_t Width = 10;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x3ff
            NotFitted = 1023,
            // 0x3fe
            Error = 1022,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 1000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 1000u };

        static constexpr auto Span = 1000u;
        static constexpr auto Offset = -500;
        static constexpr auto Scale = 5u;
        static constexpr auto ScaleMul = 5u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageShortish myPercentageShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShortish FromConstant( T value )
        {
            constexpr auto offsetAbs = 500u;
            return PercentageShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr PercentageShortish() : _value( PercentageShortish::Values::Error ) { }

        explicit PercentageShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShortish::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************PERCENTAGE, SINGLE SIDED******************

    // Represents the percentage (single sided) of an attribute.
    class PercentageSingleSided
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            NotFitted = 65535,
            // 0xfffe
            Error = 65534,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 50000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 50000u };

        static constexpr auto Span = 50000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 500u;
        static constexpr auto ScaleMul = 500u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageSingleSided myPercentageSingleSided);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageSingleSided FromConstant( T value )
        {
            return PercentageSingleSided{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageSingleSided() : _value( PercentageSingleSided::Values::Error ) { }

        explicit PercentageSingleSided( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageSingleSided(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageSingleSided::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************PERCENTAGE, SHORT******************

    class PercentageShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " %";
        static constexpr auto& Units = u8" %";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            NotFitted = 255,
            // 0xfe
            Error = 254,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PercentageShort myPercentageShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PercentageShort FromConstant( T value )
        {
            return PercentageShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PercentageShort() : _value( PercentageShort::Values::Error ) { }

        explicit PercentageShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PercentageShort(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PercentageShort::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************TEMPERATURE******************

    // Temperature with range -40 to 210
    class Temperature
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " C";
        static constexpr auto& Units = u8" C";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = -40;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Temperature myTemperature);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Temperature FromConstant( T value )
        {
            constexpr auto offsetAbs = 40u;
            return Temperature{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr Temperature() : _value( Temperature::Values::Error ) { }

        explicit Temperature( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Temperature(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Temperature::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************TEMPERATURE, FINE******************

    // High resolution temperature with range -40.00 to 210.00°C
    class TemperatureFine
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " C";
        static constexpr auto& Units = u8" C";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 25000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 25000u };

        static constexpr auto Span = 25000u;
        static constexpr auto Offset = -4000;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TemperatureFine myTemperatureFine);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TemperatureFine FromConstant( T value )
        {
            constexpr auto offsetAbs = 4000u;
            return TemperatureFine{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr TemperatureFine() : _value( TemperatureFine::Values::Error ) { }

        explicit TemperatureFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TemperatureFine(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TemperatureFine::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************PRESSURE******************

    // An absolute pressure.
    class Pressure
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " kPa";
        static constexpr auto& Units = u8" kPa";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 100u;

        static const char* ToString(Pressure myPressure);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Pressure FromConstant( T value )
        {
            return Pressure{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Pressure() : _value( Pressure::Values::Error ) { }

        explicit Pressure( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Pressure(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Pressure::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************RPM******************

    // Rotational velocity in revolutions per minute. Ranges from 0 to 8031.875
    class RPM
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64255u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64255u };

        static constexpr auto Span = 64255u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 8u;
        static constexpr auto ScaleMul = 8u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(RPM myRPM);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPM FromConstant( T value )
        {
            return RPM{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RPM() : _value( RPM::Values::Error ) { }

        explicit RPM( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RPM(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RPM::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************RPM, BIPOLAR******************

    // Rotational velocity in revolutions per minute. Ranges from -8032 to 8032
    class RPMBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " RPM";
        static constexpr auto& Units = u8" RPM";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64256u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64256u };

        static constexpr auto Span = 64256u;
        static constexpr auto Offset = -32128;
        static constexpr auto Scale = 4u;
        static constexpr auto ScaleMul = 4u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(RPMBipolar myRPMBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RPMBipolar FromConstant( T value )
        {
            constexpr auto offsetAbs = 32128u;
            return RPMBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr RPMBipolar() : _value( RPMBipolar::Values::Error ) { }

        explicit RPMBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RPMBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RPMBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************VOLTAGE******************

    // DC voltage. Ranges from 0 to 3212.75 V with 50 mV resolution.
    class Voltage
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64255u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64255u };

        static constexpr auto Span = 64255u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20u;
        static constexpr auto ScaleMul = 20u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Voltage myVoltage);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Voltage FromConstant( T value )
        {
            return Voltage{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Voltage() : _value( Voltage::Values::Error ) { }

        explicit Voltage( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Voltage(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Voltage::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************VOLTAGE, LOW******************

    // DC voltage. Ranges from 0 to 321.275 V with 5 mV resolution.
    class VoltageLow
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64255u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64255u };

        static constexpr auto Span = 64255u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 200u;
        static constexpr auto ScaleMul = 200u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageLow myVoltageLow);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageLow FromConstant( T value )
        {
            return VoltageLow{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageLow() : _value( VoltageLow::Values::Error ) { }

        explicit VoltageLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr VoltageLow(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageLow::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************VOLTAGE, SHORTISH******************

    // DC voltage. Ranges from 0 to 4090 V with 1V resolution.
    class VoltageShortish
    {
    public:
        static constexpr uint8_t Width = 12;
        static constexpr auto& UnitsASCII = " V";
        static constexpr auto& Units = u8" V";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffe
            Error = 4094,
            // 0xfff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4090u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4090u };

        static constexpr auto Span = 4090u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(VoltageShortish myVoltageShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr VoltageShortish FromConstant( T value )
        {
            return VoltageShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr VoltageShortish() : _value( VoltageShortish::Values::Error ) { }

        explicit VoltageShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit VoltageShortish( BaseT value ) : _value( value ) { }
        constexpr VoltageShortish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        VoltageShortish operator+( const VoltageShortish& other ) const
        {
            return VoltageShortish( _value + other._value );
        }

        VoltageShortish operator-( const VoltageShortish& other ) const
        {
            return VoltageShortish( _value - other._value );
        }

        // Pre-increment
        VoltageShortish& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        VoltageShortish operator++(int)
        {
            VoltageShortish original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        VoltageShortish& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        VoltageShortish operator--(int)
        {
            VoltageShortish original( _value );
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
            // return true for any type entries marked as valid
            switch (_value)
            {
                case VoltageShortish::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************CURRENT, BIPOLAR******************

    // Current from -32.5 A to 32.5 A with 1 mA resolution.
    class CurrentBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7ffe
            Error = 32766,
            // 0x7fff
            NotFitted,
        };

        static constexpr Values Minimum{ -32500 };
        static constexpr Values Maximum{ 32500 };
        static constexpr Values NominalMinimum{ -32500 };
        static constexpr Values NominalMaximum{ 32500 };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1000;
        static constexpr auto ScaleMul = 1000;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(CurrentBipolar myCurrentBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentBipolar FromConstant( T value )
        {
            return CurrentBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentBipolar() : _value( CurrentBipolar::Values::Error ) { }

        explicit CurrentBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentBipolar( BaseT value ) : _value( value ) { }
        constexpr CurrentBipolar( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentBipolar operator+( const CurrentBipolar& other ) const
        {
            return CurrentBipolar( _value + other._value );
        }

        CurrentBipolar operator-( const CurrentBipolar& other ) const
        {
            return CurrentBipolar( _value - other._value );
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
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CurrentBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************CURRENT, BIPOLAR, ULTRA HIGH******************

    // Current from -32500 to +32500 Amp (+/-32.5kA) with single-Amp resolution.
    // This is designed for high power applications like Electric charging.
    class CurrentBipolarUltraHigh
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7ffe
            Error = 32766,
            // 0x7fff
            NotFitted,
        };

        static constexpr Values Minimum{ -32500 };
        static constexpr Values Maximum{ 32500 };
        static constexpr Values NominalMinimum{ -32500 };
        static constexpr Values NominalMaximum{ 32500 };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(CurrentBipolarUltraHigh myCurrentBipolarUltraHigh);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentBipolarUltraHigh FromConstant( T value )
        {
            return CurrentBipolarUltraHigh{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentBipolarUltraHigh() : _value( CurrentBipolarUltraHigh::Values::Error ) { }

        explicit CurrentBipolarUltraHigh( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentBipolarUltraHigh( BaseT value ) : _value( value ) { }
        constexpr CurrentBipolarUltraHigh( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentBipolarUltraHigh operator+( const CurrentBipolarUltraHigh& other ) const
        {
            return CurrentBipolarUltraHigh( _value + other._value );
        }

        CurrentBipolarUltraHigh operator-( const CurrentBipolarUltraHigh& other ) const
        {
            return CurrentBipolarUltraHigh( _value - other._value );
        }

        // Pre-increment
        CurrentBipolarUltraHigh& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        CurrentBipolarUltraHigh operator++(int)
        {
            CurrentBipolarUltraHigh original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        CurrentBipolarUltraHigh& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        CurrentBipolarUltraHigh operator--(int)
        {
            CurrentBipolarUltraHigh original( _value );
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
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CurrentBipolarUltraHigh::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************CURRENT, BIPOLAR, VERY HIGH, SHORTISH******************

    // Current from -8184 to +8184 Amp (+/-8.184kA) with single-Amp resolution.
    // This is designed for high power applications like Electric charging.
    class CurrentBipolarVeryHighShortish
    {
    public:
        static constexpr uint8_t Width = 14;
        static constexpr auto& UnitsASCII = " A";
        static constexpr auto& Units = u8" A";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x1ffe
            Error = 8190,
            // 0x1fff
            NotFitted,
        };

        static constexpr Values Minimum{ -8184 };
        static constexpr Values Maximum{ 8184 };
        static constexpr Values NominalMinimum{ -8184 };
        static constexpr Values NominalMaximum{ 8184 };

        static constexpr auto Span = 16368u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(CurrentBipolarVeryHighShortish myCurrentBipolarVeryHighShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr CurrentBipolarVeryHighShortish FromConstant( T value )
        {
            return CurrentBipolarVeryHighShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr CurrentBipolarVeryHighShortish() : _value( CurrentBipolarVeryHighShortish::Values::Error ) { }

        explicit CurrentBipolarVeryHighShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit CurrentBipolarVeryHighShortish( BaseT value ) : _value( value ) { }
        constexpr CurrentBipolarVeryHighShortish( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        CurrentBipolarVeryHighShortish operator+( const CurrentBipolarVeryHighShortish& other ) const
        {
            return CurrentBipolarVeryHighShortish( _value + other._value );
        }

        CurrentBipolarVeryHighShortish operator-( const CurrentBipolarVeryHighShortish& other ) const
        {
            return CurrentBipolarVeryHighShortish( _value - other._value );
        }

        // Pre-increment
        CurrentBipolarVeryHighShortish& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        CurrentBipolarVeryHighShortish operator++(int)
        {
            CurrentBipolarVeryHighShortish original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        CurrentBipolarVeryHighShortish& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        CurrentBipolarVeryHighShortish operator--(int)
        {
            CurrentBipolarVeryHighShortish original( _value );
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
            // return true for any type entries marked as valid
            switch (_value)
            {
                case CurrentBipolarVeryHighShortish::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************FREQUENCY, SHORT******************

    class FrequencyShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " Hz";
        static constexpr auto& Units = u8" Hz";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfe
            Error = 254,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FrequencyShort myFrequencyShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FrequencyShort FromConstant( T value )
        {
            return FrequencyShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr FrequencyShort() : _value( FrequencyShort::Values::Error ) { }

        explicit FrequencyShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit FrequencyShort( BaseT value ) : _value( value ) { }
        constexpr FrequencyShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        FrequencyShort operator+( const FrequencyShort& other ) const
        {
            return FrequencyShort( _value + other._value );
        }

        FrequencyShort operator-( const FrequencyShort& other ) const
        {
            return FrequencyShort( _value - other._value );
        }

        // Pre-increment
        FrequencyShort& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        FrequencyShort operator++(int)
        {
            FrequencyShort original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        FrequencyShort& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        FrequencyShort operator--(int)
        {
            FrequencyShort original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case FrequencyShort::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************VELOCITY******************

    // Velocity. The number is signed and if value is unknown then the value will be set to 32768.
    class Velocity
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " mm/second";
        static constexpr auto& Units = u8" mm/second";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65534u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65534u };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = -32767;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Velocity myVelocity);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Velocity FromConstant( T value )
        {
            constexpr auto offsetAbs = 32767u;
            return Velocity{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr Velocity() : _value( Velocity::Values::Error ) { }

        explicit Velocity( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Velocity(BaseT value) : _value( value ) { }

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

    // ****************HEADING******************

    // Heading.
    class Heading
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " degrees";
        static constexpr auto& Units = u8" degrees";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 35999u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 35999u };

        static constexpr auto Span = 35999u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 100u;
        static constexpr auto ScaleMul = 100u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Heading myHeading);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Heading FromConstant( T value )
        {
            return Heading{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Heading() : _value( Heading::Values::Error ) { }

        explicit Heading( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Heading(BaseT value) : _value( value ) { }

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

    // ****************RATE OF TURN******************

    // Rate of turn in degrees per second.
    // The number is signed and if the rate of turn exceeds full scale then the value will saturate to +/-62.58005.
    class RateOfTurn
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " deg/s";
        static constexpr auto& Units = u8" deg/s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65534u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65534u };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = -32767;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 20000000u;
        static constexpr auto ScaleDiv = 38197u;

        static const char* ToString(RateOfTurn myRateOfTurn);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RateOfTurn FromConstant( T value )
        {
            constexpr auto offsetAbs = 32767u;
            return RateOfTurn{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr RateOfTurn() : _value( RateOfTurn::Values::Error ) { }

        explicit RateOfTurn( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RateOfTurn(BaseT value) : _value( value ) { }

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

    // ****************MAXIMUM RATE OF TURN******************

    // Maximum Rate Of Turn in degrees per second.
    // The Maximum Rate Of Turn is limited between 0.25 deg/s and 63.5 deg/s. To have a Maximum Rate of Turn outside these limits use the value Unlimited.
    class MaximumRateOfTurn
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " deg/s";
        static constexpr auto& Units = u8" deg/s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0: No maximum rate of turn will be applied. The rate of turn will be unlimited
            Unlimited = 0,
            // 0xff: No maximum rate of turn will be applied. The rate of turn will be unlimited
            Error = 255,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 4u;
        static constexpr auto ScaleMul = 4u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(MaximumRateOfTurn myMaximumRateOfTurn);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr MaximumRateOfTurn FromConstant( T value )
        {
            return MaximumRateOfTurn{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr MaximumRateOfTurn() : _value( MaximumRateOfTurn::Values::Error ) { }

        explicit MaximumRateOfTurn( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr MaximumRateOfTurn(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case MaximumRateOfTurn::Unlimited:
                    return true;
                default:
                    break;
            }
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

    // ****************MAXIMUM ACCELERATION******************

    // Maximum Acceleration in m/s2. The Maximum Acceleration applies to both acceleration and deceleration of the vessel.
    // The Maximum Acceleration is limited between 0.25 m/s2 and 12.5 m/s2. To have a Maximum Acceleration outside these limits use the value Unlimited.
    // 12.5 m/s2 gives a 0-100 kph time of 2.22 s. A Bugatti Veyron does this in 2.5 s.
    class MaximumAcceleration
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " m/s2";
        static constexpr auto& Units = u8" m/s2";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0: No maximum acceleration will be applied. The acceleration will be unlimited
            Unlimited = 0,
            // 0xff: No maximum acceleration will be applied. The acceleration will be unlimited
            Error = 255,
        };

        static constexpr Values Minimum{ 5u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 5u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 245u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 20u;
        static constexpr auto ScaleMul = 20u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(MaximumAcceleration myMaximumAcceleration);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr MaximumAcceleration FromConstant( T value )
        {
            return MaximumAcceleration{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr MaximumAcceleration() : _value( MaximumAcceleration::Values::Error ) { }

        explicit MaximumAcceleration( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr MaximumAcceleration(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case MaximumAcceleration::Unlimited:
                    return true;
                default:
                    break;
            }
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

    // ****************LATITUDE DEGREES******************

    // Latitude degrees.
    class LatitudeDegrees
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " degrees";
        static constexpr auto& Units = u8" degrees";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            Unknown = 255,
            // 0xff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 180u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 180u };

        static constexpr auto Span = 180u;
        static constexpr auto Offset = -90;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(LatitudeDegrees myLatitudeDegrees);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LatitudeDegrees FromConstant( T value )
        {
            constexpr auto offsetAbs = 90u;
            return LatitudeDegrees{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr LatitudeDegrees() : _value( LatitudeDegrees::Values::Error ) { }

        explicit LatitudeDegrees( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LatitudeDegrees(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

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

    // ****************LONGITUDE DEGREES******************

    // Longitude degrees.
    class LongitudeDegrees
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " degrees";
        static constexpr auto& Units = u8" degrees";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 360u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 360u };

        static constexpr auto Span = 360u;
        static constexpr auto Offset = -180;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(LongitudeDegrees myLongitudeDegrees);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr LongitudeDegrees FromConstant( T value )
        {
            constexpr auto offsetAbs = 180u;
            return LongitudeDegrees{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr LongitudeDegrees() : _value( LongitudeDegrees::Values::Error ) { }

        explicit LongitudeDegrees( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr LongitudeDegrees(BaseT value) : _value( value ) { }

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

    // ****************FRACTION OF A DEGREE******************

    // Fraction term for both latitude and longitude.
    class FractionOfADegree
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " degrees";
        static constexpr auto& Units = u8" degrees";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 4294967295,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4294967290u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4294967290u };

        static constexpr auto Span = 4294967290u;
        static constexpr auto Offset = -2147483645;
        static constexpr auto Scale = 2147483645u;
        static constexpr auto ScaleMul = 2147483645u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(FractionOfADegree myFractionOfADegree);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr FractionOfADegree FromConstant( T value )
        {
            constexpr auto offsetAbs = 2147483645u;
            return FractionOfADegree{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr FractionOfADegree() : _value( FractionOfADegree::Values::Error ) { }

        explicit FractionOfADegree( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr FractionOfADegree(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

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

    // ****************LATITUDE******************

    // Latitude in standard J1939 format. From -210.0 deg (SOUTH) to 211.1008122 deg (NORTH).
    class Latitude
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " degrees";
        static constexpr auto& Units = u8" degrees";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            Unknown = 4294967295,
            // 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 4294967295,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4211008122u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4211008122u };

        static constexpr auto Span = 4211008122u;
        static constexpr auto Offset = -2100000000;
        static constexpr auto Scale = 10000000u;
        static constexpr auto ScaleMul = 10000000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Latitude myLatitude);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Latitude FromConstant( T value )
        {
            constexpr auto offsetAbs = 2100000000u;
            return Latitude{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr Latitude() : _value( Latitude::Values::Error ) { }

        explicit Latitude( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Latitude(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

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

    // ****************LONGITUDE******************

    // Longitude in standard J1939 format. From -210.0 deg (WEST) to 211.1008122 deg (EAST).
    class Longitude
    {
    public:
        static constexpr uint8_t Width = 32;
        static constexpr auto& UnitsASCII = " degrees";
        static constexpr auto& Units = u8" degrees";

        using BaseT = uint32_t;
        enum Values : BaseT
        {
            // 0xffffffff
            Unknown = 4294967295,
            // 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 4294967295,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 4211008122u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 4211008122u };

        static constexpr auto Span = 4211008122u;
        static constexpr auto Offset = -2100000000;
        static constexpr auto Scale = 10000000u;
        static constexpr auto ScaleMul = 10000000u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Longitude myLongitude);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Longitude FromConstant( T value )
        {
            constexpr auto offsetAbs = 2100000000u;
            return Longitude{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr Longitude() : _value( Longitude::Values::Error ) { }

        explicit Longitude( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Longitude(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint32_t() const { return _value; }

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

    // ****************SATELLITES******************

    // Number of satellites.
    class Satellites
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " satellites";
        static constexpr auto& Units = u8" satellites";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            Unknown = 255,
            // 0xff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Satellites mySatellites);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Satellites FromConstant( T value )
        {
            return Satellites{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Satellites() : _value( Satellites::Values::Error ) { }

        explicit Satellites( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Satellites(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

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

    // ****************HDOP******************

    // Horizontal dilution of precision.
    class HDOP
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " Scalar";
        static constexpr auto& Units = u8" Scalar";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            Unknown = 255,
            // 0xff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(HDOP myHDOP);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr HDOP FromConstant( T value )
        {
            return HDOP{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr HDOP() : _value( HDOP::Values::Error ) { }

        explicit HDOP( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr HDOP(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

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

    // ****************ERROR, DISTANCE******************

    // Represents the Advanced Control loop controller error for Surge and Sway (in mm): -32.767 - +32.767 m.
    // NOTE: Known as 'Error' in bA / MECS - renamed in AVX to avoid a name clash.
    class ErrorDistance
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " mm";
        static constexpr auto& Units = u8" mm";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            NotFitted = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65534u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65534u };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = -32767;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ErrorDistance myErrorDistance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ErrorDistance FromConstant( T value )
        {
            constexpr auto offsetAbs = 32767u;
            return ErrorDistance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr ErrorDistance() : _value( ErrorDistance::Values::Error ) { }

        explicit ErrorDistance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ErrorDistance(BaseT value) : _value( value ) { }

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

    // ****************ERROR, ANGULAR******************

    // Represents the Advanced Control loop controller error for Yaw (in 0.1 mrad): -3.2767 - +3.2767 rad.
    // NOTE: Known as 'Error' in bA / MECS - renamed in AVX to avoid a name clash.
    class ErrorAngular
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " mrad";
        static constexpr auto& Units = u8" mrad";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xffff
            Unknown = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            Error = 65535,
            // 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
            NotFitted = 65535,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65534u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65534u };

        static constexpr auto Span = 65534u;
        static constexpr auto Offset = -32767;
        static constexpr auto Scale = 10u;
        static constexpr auto ScaleMul = 10u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ErrorAngular myErrorAngular);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ErrorAngular FromConstant( T value )
        {
            constexpr auto offsetAbs = 32767u;
            return ErrorAngular{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr ErrorAngular() : _value( ErrorAngular::Values::Error ) { }

        explicit ErrorAngular( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ErrorAngular(BaseT value) : _value( value ) { }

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

    // ****************ALARM CODE******************

    // The unique code of an alarm.
    // This code is globally unique. Any module that sends an alarm of this code has the same type of internal fault.
    class AlarmCode
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64255u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64255u };

        static constexpr auto Span = 64255u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AlarmCode myAlarmCode);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AlarmCode FromConstant( T value )
        {
            return AlarmCode{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr AlarmCode() : _value( FromConstant( 0 ) ) { }

        explicit AlarmCode( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AlarmCode(BaseT value) : _value( value ) { }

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

    // ****************ALARM SUBCODE******************

    // The alarm code specific sub code. Provides detail about the fault or alarm.
    class AlarmSubcode
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " None";
        static constexpr auto& Units = u8" None";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 64255u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 64255u };

        static constexpr auto Span = 64255u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AlarmSubcode myAlarmSubcode);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AlarmSubcode FromConstant( T value )
        {
            return AlarmSubcode{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0  None
        constexpr AlarmSubcode() : _value( FromConstant( 0 ) ) { }

        explicit AlarmSubcode( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AlarmSubcode(BaseT value) : _value( value ) { }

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

    // ****************ALARM ORIGIN******************

    // The original source of this alarm.
    // In some situations a module may report a fault that originates from a different module. The alarm generating module may use this
    // field to distinguish between multiple original modules.
    // Note that this field may not correspond to a J1939 address.
    class AlarmOrigin
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff: May be used to indicate that this alarm originates from the source module
            NotApplicable = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 251u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 251u };

        static constexpr auto Span = 251u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(AlarmOrigin myAlarmOrigin);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr AlarmOrigin FromConstant( T value )
        {
            return AlarmOrigin{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: NotApplicable
        constexpr AlarmOrigin() : _value( AlarmOrigin::Values::NotApplicable ) { }

        explicit AlarmOrigin( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr AlarmOrigin(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case AlarmOrigin::NotApplicable:
                    return true;
                default:
                    break;
            }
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

    // ****************ERROR CODE******************

    // The unique code of the error; identifies the error or fault reason.
    // The encoding of the Error Code is defined by the implementation.
    class ErrorCode
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65535u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65535u };

        static constexpr auto Span = 65535u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ErrorCode myErrorCode);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ErrorCode FromConstant( T value )
        {
            return ErrorCode{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr ErrorCode() : _value( FromConstant( 0 ) ) { }

        explicit ErrorCode( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ErrorCode(BaseT value) : _value( value ) { }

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

    // ****************ERROR SUBCODE******************

    // The Error Subcode identifies the location, i.e., the specific component instance to which the error pertains.
    // The encoding of the Error Subcode is defined by the implementation.
    class ErrorSubcode
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65535u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65535u };

        static constexpr auto Span = 65535u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ErrorSubcode myErrorSubcode);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ErrorSubcode FromConstant( T value )
        {
            return ErrorSubcode{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: 0 
        constexpr ErrorSubcode() : _value( FromConstant( 0 ) ) { }

        explicit ErrorSubcode( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ErrorSubcode(BaseT value) : _value( value ) { }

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

    // ****************POWER, BIPOLAR******************

    // Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution.
    class PowerBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " W";
        static constexpr auto& Units = u8" W";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = -32750;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1000u;

        static const char* ToString(PowerBipolar myPowerBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PowerBipolar FromConstant( T value )
        {
            constexpr auto offsetAbs = 32750u;
            return PowerBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) + offsetAbs ) };
        }

        // Well defined default: Error
        constexpr PowerBipolar() : _value( PowerBipolar::Values::Error ) { }

        explicit PowerBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PowerBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PowerBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************ENERGY******************

    // Energy from 0 to 65000 kWh with 1 kWh resolution.
    class Energy
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " kWh";
        static constexpr auto& Units = u8" kWh";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffe
            Error = 65534,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65000u };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Energy myEnergy);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Energy FromConstant( T value )
        {
            return Energy{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Energy() : _value( Energy::Values::Error ) { }

        explicit Energy( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Energy(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Energy::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************ENERGY, SHORTISH******************

    // Energy from 0 to 8000 kWh with 0.5 kWh resolution.
    class EnergyShortish
    {
    public:
        static constexpr uint8_t Width = 14;
        static constexpr auto& UnitsASCII = " kWh";
        static constexpr auto& Units = u8" kWh";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0x3ffe
            Error = 16382,
            // 0x3fff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 16000u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 16000u };

        static constexpr auto Span = 16000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 2u;
        static constexpr auto ScaleMul = 2u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(EnergyShortish myEnergyShortish);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr EnergyShortish FromConstant( T value )
        {
            return EnergyShortish{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr EnergyShortish() : _value( EnergyShortish::Values::Error ) { }

        explicit EnergyShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr EnergyShortish(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case EnergyShortish::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************CONTROL STATION******************

    // The control station location.
    class ControlStation
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0x7
            Error = 7,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 6u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 6u };

        static constexpr auto Span = 5u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ControlStation myControlStation);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ControlStation FromConstant( T value )
        {
            return ControlStation{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ControlStation() : _value( ControlStation::Values::Error ) { }

        explicit ControlStation( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ControlStation(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ControlStation::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************OPERATOR POSITION******************

    // The operator position location within the control station.
    class OperatorPosition
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0x7
            Error = 7,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 4u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 4u };

        static constexpr auto Span = 3u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(OperatorPosition myOperatorPosition);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr OperatorPosition FromConstant( T value )
        {
            return OperatorPosition{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr OperatorPosition() : _value( OperatorPosition::Values::Error ) { }

        explicit OperatorPosition( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr OperatorPosition(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case OperatorPosition::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************CONTROL SET******************

    // The control set instance within the operator position.
    class ControlSet
    {
    public:
        static constexpr uint8_t Width = 3;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0x7
            Error = 7,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 4u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 4u };

        static constexpr auto Span = 3u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ControlSet myControlSet);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ControlSet FromConstant( T value )
        {
            return ControlSet{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ControlSet() : _value( ControlSet::Values::Error ) { }

        explicit ControlSet( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ControlSet(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ControlSet::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************PROPULSION INVERTER******************

    // The propulsion inverter instance within the electric propulsion line.
    class PropulsionInverter
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 13u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(PropulsionInverter myPropulsionInverter);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr PropulsionInverter FromConstant( T value )
        {
            return PropulsionInverter{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr PropulsionInverter() : _value( PropulsionInverter::Values::Error ) { }

        explicit PropulsionInverter( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr PropulsionInverter(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case PropulsionInverter::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************GENSET******************

    // The genset instance within the high voltage power system.
    class Genset
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 13u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Genset myGenset);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Genset FromConstant( T value )
        {
            return Genset{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Genset() : _value( Genset::Values::Error ) { }

        explicit Genset( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Genset(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case Genset::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************BATTERY STRING GROUP******************

    // The battery string group instance within the high voltage electrical system. A string group consists
    // of a DC/DC converter, plus one or more battery strings.
    class BatteryStringGroup
    {
    public:
        static constexpr uint8_t Width = 5;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0x1f
            Error = 31,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 30u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 30u };

        static constexpr auto Span = 29u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(BatteryStringGroup myBatteryStringGroup);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr BatteryStringGroup FromConstant( T value )
        {
            return BatteryStringGroup{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr BatteryStringGroup() : _value( BatteryStringGroup::Values::Error ) { }

        explicit BatteryStringGroup( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr BatteryStringGroup(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case BatteryStringGroup::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************BATTERY STRING******************

    // The battery string instance within the high voltage electrical system.
    class BatteryString
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0xff
            Error = 255,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(BatteryString myBatteryString);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr BatteryString FromConstant( T value )
        {
            return BatteryString{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr BatteryString() : _value( BatteryString::Values::Error ) { }

        explicit BatteryString( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr BatteryString(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case BatteryString::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************BATTERY STACK******************

    // The battery stack instance within the battery system. A battery stack consists of one
    // or more modules physically stacked together.
    class BatteryStack
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0xff
            Error = 255,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 253u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(BatteryStack myBatteryStack);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr BatteryStack FromConstant( T value )
        {
            return BatteryStack{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr BatteryStack() : _value( BatteryStack::Values::Error ) { }

        explicit BatteryStack( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr BatteryStack(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case BatteryStack::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************ELECTRIC CONVERTER******************

    // Each converter instance is identified by the combination of the Function + Subsystem + Converter fields.
    // Each converter instance within a subsystem is enumerated from 1 to N.
    class ElectricConverter
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 13u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ElectricConverter myElectricConverter);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ElectricConverter FromConstant( T value )
        {
            return ElectricConverter{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ElectricConverter() : _value( ElectricConverter::Values::Error ) { }

        explicit ElectricConverter( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ElectricConverter(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ElectricConverter::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************SHORE CHARGING INLET******************

    // The shore charging inlet instance within the high voltage electrical system.
    class ShoreChargingInlet
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 13u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(ShoreChargingInlet myShoreChargingInlet);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr ShoreChargingInlet FromConstant( T value )
        {
            return ShoreChargingInlet{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr ShoreChargingInlet() : _value( ShoreChargingInlet::Values::Error ) { }

        explicit ShoreChargingInlet( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr ShoreChargingInlet(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case ShoreChargingInlet::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************HOUSE LOAD******************

    // The house load instance within the high voltage electrical system.
    class HouseLoad
    {
    public:
        static constexpr uint8_t Width = 4;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0x0
            Unknown = 0,
            // 0xf
            Error = 15,
        };

        static constexpr Values Minimum{ 1u };
        static constexpr Values Maximum{ 14u };
        static constexpr Values NominalMinimum{ 1u };
        static constexpr Values NominalMaximum{ 14u };

        static constexpr auto Span = 13u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(HouseLoad myHouseLoad);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr HouseLoad FromConstant( T value )
        {
            return HouseLoad{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr HouseLoad() : _value( HouseLoad::Values::Error ) { }

        explicit HouseLoad( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr HouseLoad(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case HouseLoad::Unknown:
                    return true;
                default:
                    break;
            }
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

    // ****************COUNT******************

    // Generic count
    class Count
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = "";
        static constexpr auto& Units = u8"";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xff
            Error = 255,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 254u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 254u };

        static constexpr auto Span = 254u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(Count myCount);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr Count FromConstant( T value )
        {
            return Count{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr Count() : _value( Count::Values::Error ) { }

        explicit Count( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr Count(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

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

    // ****************RANGE, DISTANCE******************

    // Distance from 0 to 6,550km with 100m resolution.
    class RangeDistance
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " m";
        static constexpr auto& Units = u8" m";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffd
            Unlimited = 65533,
            // 0xfffe
            Error,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 100u;

        static const char* ToString(RangeDistance myRangeDistance);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RangeDistance FromConstant( T value )
        {
            return RangeDistance{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RangeDistance() : _value( RangeDistance::Values::Error ) { }

        explicit RangeDistance( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RangeDistance(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RangeDistance::Unlimited:
                case RangeDistance::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************RANGE, TIME******************

    // Time from 0 to 6,550 minutes (~4.5 days) with 6 second (0.1 minute) resolution.
    class RangeTime
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffd
            Unlimited = 65533,
            // 0xfffe
            Error,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 6u;

        static const char* ToString(RangeTime myRangeTime);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr RangeTime FromConstant( T value )
        {
            return RangeTime{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr RangeTime() : _value( RangeTime::Values::Error ) { }

        explicit RangeTime( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr RangeTime(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case RangeTime::Unlimited:
                case RangeTime::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************TORQUE, BIPOLAR******************

    // Power from -32500 to 32500 Newton-metres (+/-32.5kN m) with 1N m resolution.
    class TorqueBipolar
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " N m";
        static constexpr auto& Units = u8" N m";

        using BaseT = int16_t;
        enum Values : BaseT
        {
            // 0x7fff
            NotFitted = 32767,
            // 0x7ffe
            Error = 32766,
        };

        static constexpr Values Minimum{ -32500 };
        static constexpr Values Maximum{ 32500 };
        static constexpr Values NominalMinimum{ -32500 };
        static constexpr Values NominalMaximum{ 32500 };

        static constexpr auto Span = 65000u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1;
        static constexpr auto ScaleMul = 1;
        static constexpr auto ScaleDiv = 1;

        static const char* ToString(TorqueBipolar myTorqueBipolar);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TorqueBipolar FromConstant( T value )
        {
            return TorqueBipolar{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TorqueBipolar() : _value( TorqueBipolar::Values::Error ) { }

        explicit TorqueBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TorqueBipolar(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator int16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TorqueBipolar::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************TIME INTERVAL, SHORT******************

    // Time interval from 0 to 250 s with second resolution. Values higher than 250 seconds can be represented by Out of Range High
    class TimeIntervalShort
    {
    public:
        static constexpr uint8_t Width = 8;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint8_t;
        enum Values : BaseT
        {
            // 0xfd
            OutOfRangeHigh = 253,
            // 0xfe
            Error,
            // 0xff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 250u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 250u };

        static constexpr auto Span = 250u;
        static constexpr auto Offset = 0;
        static constexpr auto Scale = 1u;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 1u;

        static const char* ToString(TimeIntervalShort myTimeIntervalShort);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalShort FromConstant( T value )
        {
            return TimeIntervalShort{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalShort() : _value( TimeIntervalShort::Values::Error ) { }

        explicit TimeIntervalShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr explicit TimeIntervalShort( BaseT value ) : _value( value ) { }
        constexpr TimeIntervalShort( Values value ) : _value( value ) { }

        // WARNING: none of these arithmetic operators do any range checking!
        // If you increment/decrement beyond the range of the type you might
        // inadvertently set it equal to a defined Value, or to a value that cannot be encoded
        // when packed! Use with caution!

        TimeIntervalShort operator+( const TimeIntervalShort& other ) const
        {
            return TimeIntervalShort( _value + other._value );
        }

        TimeIntervalShort operator-( const TimeIntervalShort& other ) const
        {
            return TimeIntervalShort( _value - other._value );
        }

        // Pre-increment
        TimeIntervalShort& operator++()
        {
            _value++;
            return *this;
        }

        // Post-increment
        TimeIntervalShort operator++(int)
        {
            TimeIntervalShort original( _value );
            ++_value;
            return original;
        }

        // Pre-decrement
        TimeIntervalShort& operator--()
        {
            _value--;
            return *this;
        }

        // Post-decrement
        TimeIntervalShort operator--(int)
        {
            TimeIntervalShort original( _value );
            --_value;
            return original;
        }
        
        // Note: No * or / as these conflict with dimensional analysis
        // If you have to do this, use a suitable numeric type and then use the explicit conversion.


        // cast the variable back to the base type
        constexpr operator uint8_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalShort::OutOfRangeHigh:
                case TimeIntervalShort::NotFitted:
                    return true;
                default:
                    break;
            }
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

    // ****************TIME INTERVAL, COARSE******************

    // Time interval from 0 to 7.5 days with 10 second resolution
    class TimeIntervalCoarse
    {
    public:
        static constexpr uint8_t Width = 16;
        static constexpr auto& UnitsASCII = " s";
        static constexpr auto& Units = u8" s";

        using BaseT = uint16_t;
        enum Values : BaseT
        {
            // 0xfffd
            OutOfRangeHigh = 65533,
            // 0xfffe
            Error,
            // 0xffff
            NotFitted,
        };

        static constexpr Values Minimum{ 0u };
        static constexpr Values Maximum{ 65500u };
        static constexpr Values NominalMinimum{ 0u };
        static constexpr Values NominalMaximum{ 65500u };

        static constexpr auto Span = 65500u;
        static constexpr auto Offset = 0;
        static constexpr auto ScaleMul = 1u;
        static constexpr auto ScaleDiv = 10u;

        static const char* ToString(TimeIntervalCoarse myTimeIntervalCoarse);

        // PENDING: consteval. Treat as if it's consteval until C++20. If changing this to consteval will break your code, don't use it.
        // That means value should only ever be a constant expression, and ideally, only ever invoked in a constexpr context.
        // This allows floating point numbers to be used while never requiring floating point operations to be done on target.
        template<typename T>
        static constexpr TimeIntervalCoarse FromConstant( T value )
        {
            return TimeIntervalCoarse{ static_cast<BaseT>( ( ( value * ScaleMul ) / ScaleDiv ) - Offset ) };
        }

        // Well defined default: Error
        constexpr TimeIntervalCoarse() : _value( TimeIntervalCoarse::Values::Error ) { }

        explicit TimeIntervalCoarse( HamJet::Data::Utilities::Unpacker& unpacker ) :
            _value( HamJet::Types::UnpackFrom<BaseT, Width>( unpacker ) )
        {}

        constexpr TimeIntervalCoarse(BaseT value) : _value( value ) { }

        // cast the variable back to the base type
        constexpr operator uint16_t() const { return _value; }

        BaseT BaseValue() const { return _value; }

        constexpr bool IsValid() const
        {
            // return true for any type entries marked as valid
            switch (_value)
            {
                case TimeIntervalCoarse::OutOfRangeHigh:
                case TimeIntervalCoarse::NotFitted:
                    return true;
                default:
                    break;
            }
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

}

namespace HamJet::Types
{
    // Enums cannot have a default constructor (although they may be zero-initialised) so Default<T>() must be used to provide a proper default
    template <>
    constexpr inline XCTypes::Discrete Default<XCTypes::Discrete>()
    {
        return XCTypes::Discrete::Error;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::Discrete>()
    {
        return XCTypes::DiscreteWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::Discrete value )
    {
        switch ( value )
        {
        case XCTypes::Discrete::Off:
        case XCTypes::Discrete::On:
        case XCTypes::Discrete::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::MonitoredStatus Default<XCTypes::MonitoredStatus>()
    {
        return XCTypes::MonitoredStatus::OK;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::MonitoredStatus>()
    {
        return XCTypes::MonitoredStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::MonitoredStatus value )
    {
        switch ( value )
        {
        case XCTypes::MonitoredStatus::Warning:
        case XCTypes::MonitoredStatus::Alarm:
        case XCTypes::MonitoredStatus::OK:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::OperationalStatus Default<XCTypes::OperationalStatus>()
    {
        return XCTypes::OperationalStatus::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::OperationalStatus>()
    {
        return XCTypes::OperationalStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::OperationalStatus value )
    {
        switch ( value )
        {
        case XCTypes::OperationalStatus::Offline:
        case XCTypes::OperationalStatus::PendingOnline:
        case XCTypes::OperationalStatus::Online:
        case XCTypes::OperationalStatus::PendingOffline:
        case XCTypes::OperationalStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::GensetStatus Default<XCTypes::GensetStatus>()
    {
        return XCTypes::GensetStatus::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::GensetStatus>()
    {
        return XCTypes::GensetStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::GensetStatus value )
    {
        switch ( value )
        {
        case XCTypes::GensetStatus::Offline:
        case XCTypes::GensetStatus::StartingDiesel:
        case XCTypes::GensetStatus::Online:
        case XCTypes::GensetStatus::StoppingDiesel:
        case XCTypes::GensetStatus::ReadyToStart:
        case XCTypes::GensetStatus::Tripped:
        case XCTypes::GensetStatus::RampingDownDiesel:
        case XCTypes::GensetStatus::StartingInverter:
        case XCTypes::GensetStatus::StoppingInverter:
        case XCTypes::GensetStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ElectricPropulsionStatus Default<XCTypes::ElectricPropulsionStatus>()
    {
        return XCTypes::ElectricPropulsionStatus::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ElectricPropulsionStatus>()
    {
        return XCTypes::ElectricPropulsionStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ElectricPropulsionStatus value )
    {
        switch ( value )
        {
        case XCTypes::ElectricPropulsionStatus::Offline:
        case XCTypes::ElectricPropulsionStatus::PendingOnline:
        case XCTypes::ElectricPropulsionStatus::Running:
        case XCTypes::ElectricPropulsionStatus::PendingOffline:
        case XCTypes::ElectricPropulsionStatus::ReadyToStart:
        case XCTypes::ElectricPropulsionStatus::Tripped:
        case XCTypes::ElectricPropulsionStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::HouseLoadStatus Default<XCTypes::HouseLoadStatus>()
    {
        return XCTypes::HouseLoadStatus::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::HouseLoadStatus>()
    {
        return XCTypes::HouseLoadStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::HouseLoadStatus value )
    {
        switch ( value )
        {
        case XCTypes::HouseLoadStatus::Offline:
        case XCTypes::HouseLoadStatus::StartingInGridMode:
        case XCTypes::HouseLoadStatus::OnlineInGridMode:
        case XCTypes::HouseLoadStatus::StoppingInGridMode:
        case XCTypes::HouseLoadStatus::ReadyToStart:
        case XCTypes::HouseLoadStatus::Tripped:
        case XCTypes::HouseLoadStatus::StartingInShoreMode:
        case XCTypes::HouseLoadStatus::OnlineInShoreMode:
        case XCTypes::HouseLoadStatus::StoppingInShoreMode:
        case XCTypes::HouseLoadStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::BatteryStringGroupStatus Default<XCTypes::BatteryStringGroupStatus>()
    {
        return XCTypes::BatteryStringGroupStatus::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::BatteryStringGroupStatus>()
    {
        return XCTypes::BatteryStringGroupStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::BatteryStringGroupStatus value )
    {
        switch ( value )
        {
        case XCTypes::BatteryStringGroupStatus::Offline:
        case XCTypes::BatteryStringGroupStatus::ConverterStarting:
        case XCTypes::BatteryStringGroupStatus::Online:
        case XCTypes::BatteryStringGroupStatus::ConverterStopping:
        case XCTypes::BatteryStringGroupStatus::ReadyToStart:
        case XCTypes::BatteryStringGroupStatus::Tripped:
        case XCTypes::BatteryStringGroupStatus::ESSStarting:
        case XCTypes::BatteryStringGroupStatus::ESSStopping:
        case XCTypes::BatteryStringGroupStatus::RampingDownCurrent:
        case XCTypes::BatteryStringGroupStatus::Standby:
        case XCTypes::BatteryStringGroupStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::Function Default<XCTypes::Function>()
    {
        return XCTypes::Function::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::Function>()
    {
        return XCTypes::FunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::Function value )
    {
        switch ( value )
        {
        case XCTypes::Function::Station:
        case XCTypes::Function::WaterjetController:
        case XCTypes::Function::EngineController:
        case XCTypes::Function::ExternalControlInterface:
        case XCTypes::Function::JETanchor:
        case XCTypes::Function::AdvancedControlInterface:
        case XCTypes::Function::ElectricalSystemInterface:
        case XCTypes::Function::ElectricPowertrain:
        case XCTypes::Function::HighVoltagePowerSystem:
        case XCTypes::Function::ElectricalSystemAlarmController:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::TransmissionGear Default<XCTypes::TransmissionGear>()
    {
        return XCTypes::TransmissionGear::Error;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::TransmissionGear>()
    {
        return XCTypes::TransmissionGearWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::TransmissionGear value )
    {
        switch ( value )
        {
        case XCTypes::TransmissionGear::Unknown:
        case XCTypes::TransmissionGear::Reverse:
        case XCTypes::TransmissionGear::Reverse2:
        case XCTypes::TransmissionGear::Neutral:
        case XCTypes::TransmissionGear::Drive:
        case XCTypes::TransmissionGear::Drive2:
        case XCTypes::TransmissionGear::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ShiftDetail Default<XCTypes::ShiftDetail>()
    {
        return XCTypes::ShiftDetail::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ShiftDetail>()
    {
        return XCTypes::ShiftDetailWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ShiftDetail value )
    {
        switch ( value )
        {
        case XCTypes::ShiftDetail::Shifted:
        case XCTypes::ShiftDetail::OK:
        case XCTypes::ShiftDetail::NoGearbox:
        case XCTypes::ShiftDetail::UnknownPosition:
        case XCTypes::ShiftDetail::Inhibited:
        case XCTypes::ShiftDetail::LocalControl:
        case XCTypes::ShiftDetail::InvalidDemands:
        case XCTypes::ShiftDetail::InvalidTransition:
        case XCTypes::ShiftDetail::ThrottleHigh:
        case XCTypes::ShiftDetail::InvalidGear:
        case XCTypes::ShiftDetail::NotInControl:
        case XCTypes::ShiftDetail::NotZero:
        case XCTypes::ShiftDetail::Local:
        case XCTypes::ShiftDetail::ForcedLocal:
        case XCTypes::ShiftDetail::Test:
        case XCTypes::ShiftDetail::OnDPI:
        case XCTypes::ShiftDetail::OnACP:
        case XCTypes::ShiftDetail::InBackup:
        case XCTypes::ShiftDetail::Denied:
        case XCTypes::ShiftDetail::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ShaftDirection Default<XCTypes::ShaftDirection>()
    {
        return XCTypes::ShaftDirection::Error;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ShaftDirection>()
    {
        return XCTypes::ShaftDirectionWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ShaftDirection value )
    {
        switch ( value )
        {
        case XCTypes::ShaftDirection::Unknown:
        case XCTypes::ShaftDirection::Reverse:
        case XCTypes::ShaftDirection::Stopped:
        case XCTypes::ShaftDirection::Forward:
        case XCTypes::ShaftDirection::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::SupplySource Default<XCTypes::SupplySource>()
    {
        return XCTypes::SupplySource::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::SupplySource>()
    {
        return XCTypes::SupplySourceWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::SupplySource value )
    {
        switch ( value )
        {
        case XCTypes::SupplySource::Unknown:
        case XCTypes::SupplySource::A:
        case XCTypes::SupplySource::B:
        case XCTypes::SupplySource::Feed:
        case XCTypes::SupplySource::Reserved1:
        case XCTypes::SupplySource::Reserved2:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::TransferDetail Default<XCTypes::TransferDetail>()
    {
        return XCTypes::TransferDetail::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::TransferDetail>()
    {
        return XCTypes::TransferDetailWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::TransferDetail value )
    {
        switch ( value )
        {
        case XCTypes::TransferDetail::InControl:
        case XCTypes::TransferDetail::Matched:
        case XCTypes::TransferDetail::AtZeroSpeed:
        case XCTypes::TransferDetail::MatchedHeadingAndVelocity:
        case XCTypes::TransferDetail::Prohibited:
        case XCTypes::TransferDetail::CurrentlyChanging:
        case XCTypes::TransferDetail::CurrentlyInConflict:
        case XCTypes::TransferDetail::InvalidDemands:
        case XCTypes::TransferDetail::InBackup:
        case XCTypes::TransferDetail::OtherIsLocked:
        case XCTypes::TransferDetail::IncorrectDemands:
        case XCTypes::TransferDetail::ReverseNonZero:
        case XCTypes::TransferDetail::ThrottleHigh:
        case XCTypes::TransferDetail::AlarmPresent:
        case XCTypes::TransferDetail::Denied:
        case XCTypes::TransferDetail::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::AlarmSeverity Default<XCTypes::AlarmSeverity>()
    {
        return XCTypes::AlarmSeverity{ 0 };
    }

    template<>
    constexpr inline uint32_t Width<XCTypes::AlarmSeverity>()
    {
        return XCTypes::AlarmSeverityWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::AlarmSeverity value )
    {
        switch ( value )
        {
        case XCTypes::AlarmSeverity::Excursion:
        case XCTypes::AlarmSeverity::Caution:
        case XCTypes::AlarmSeverity::Warning:
        case XCTypes::AlarmSeverity::Alarm:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::AdvancedControlMode Default<XCTypes::AdvancedControlMode>()
    {
        return XCTypes::AdvancedControlMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::AdvancedControlMode>()
    {
        return XCTypes::AdvancedControlModeWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::AdvancedControlMode value )
    {
        switch ( value )
        {
        case XCTypes::AdvancedControlMode::NotInControl:
        case XCTypes::AdvancedControlMode::VelocityMode:
        case XCTypes::AdvancedControlMode::StationKeeping:
        case XCTypes::AdvancedControlMode::VirtualAnchor:
        case XCTypes::AdvancedControlMode::VesselHeadingAndVelocity:
        case XCTypes::AdvancedControlMode::VesselThrustLimbo:
        case XCTypes::AdvancedControlMode::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::SensorStatus Default<XCTypes::SensorStatus>()
    {
        return XCTypes::SensorStatus::None;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::SensorStatus>()
    {
        return XCTypes::SensorStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::SensorStatus value )
    {
        switch ( value )
        {
        case XCTypes::SensorStatus::None:
        case XCTypes::SensorStatus::SensorFault:
        case XCTypes::SensorStatus::SensorDegraded:
        case XCTypes::SensorStatus::SensorAcquiringLock:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ControlStatus Default<XCTypes::ControlStatus>()
    {
        return XCTypes::ControlStatus::None;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ControlStatus>()
    {
        return XCTypes::ControlStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ControlStatus value )
    {
        switch ( value )
        {
        case XCTypes::ControlStatus::None:
        case XCTypes::ControlStatus::CantHoldWarning:
        case XCTypes::ControlStatus::CantHoldAlarm:
        case XCTypes::ControlStatus::ControlFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::AdvancedControlDetail Default<XCTypes::AdvancedControlDetail>()
    {
        return XCTypes::AdvancedControlDetail::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::AdvancedControlDetail>()
    {
        return XCTypes::AdvancedControlDetailWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::AdvancedControlDetail value )
    {
        switch ( value )
        {
        case XCTypes::AdvancedControlDetail::AdvancedControlOK:
        case XCTypes::AdvancedControlDetail::InsufficientPropulsionLinesAvailable:
        case XCTypes::AdvancedControlDetail::ControlFault:
        case XCTypes::AdvancedControlDetail::SensorFault:
        case XCTypes::AdvancedControlDetail::DPIActive:
        case XCTypes::AdvancedControlDetail::APIActive:
        case XCTypes::AdvancedControlDetail::Denied:
        case XCTypes::AdvancedControlDetail::Unknown:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ElectricMachineMode Default<XCTypes::ElectricMachineMode>()
    {
        return XCTypes::ElectricMachineMode::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ElectricMachineMode>()
    {
        return XCTypes::ElectricMachineModeWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ElectricMachineMode value )
    {
        switch ( value )
        {
        case XCTypes::ElectricMachineMode::Unknown:
        case XCTypes::ElectricMachineMode::Off:
        case XCTypes::ElectricMachineMode::RPM:
        case XCTypes::ElectricMachineMode::Power:
        case XCTypes::ElectricMachineMode::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ElectricalSystemFaultFlagID Default<XCTypes::ElectricalSystemFaultFlagID>()
    {
        return XCTypes::ElectricalSystemFaultFlagID::Count;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ElectricalSystemFaultFlagID>()
    {
        return XCTypes::ElectricalSystemFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ElectricalSystemFaultFlagID value )
    {
        switch ( value )
        {
        case XCTypes::ElectricalSystemFaultFlagID::ElectricControlSystemFault:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterFault:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterCommunications:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterEmergencyStop:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterLocalControl:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterHighCurrent:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterHighVoltage:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterHighTemperatureWarning:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterHighTemperature:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryConverterCooling:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryFault:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryControlSystemFault:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryCommunication:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryLocalControl:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryEmergencyStop:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryInterlocked:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryHighCurrentWarning:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryHighCurrent:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryLowVoltage:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryHighVoltage:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryHighTemperatureWarning:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryHighTemperature:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryLowTemperature:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryCooling:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryFireDetectionFault:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryFireDetected:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryGasDetectionFault:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryGasDetected:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryRoomDoorOpen:
        case XCTypes::ElectricalSystemFaultFlagID::BatteryLowStateOfCharge:
        case XCTypes::ElectricalSystemFaultFlagID::BusFault:
        case XCTypes::ElectricalSystemFaultFlagID::BusHighVoltage:
        case XCTypes::ElectricalSystemFaultFlagID::BusLowVoltage:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ElectricPropulsionFaultFlagID Default<XCTypes::ElectricPropulsionFaultFlagID>()
    {
        return XCTypes::ElectricPropulsionFaultFlagID::Count;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ElectricPropulsionFaultFlagID>()
    {
        return XCTypes::ElectricPropulsionFaultFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ElectricPropulsionFaultFlagID value )
    {
        switch ( value )
        {
        case XCTypes::ElectricPropulsionFaultFlagID::ElectricPropulsionCooling:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterFault:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterCommunications:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterEmergencyStop:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterLocalControl:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterHighCurrent:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterHighVoltage:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterLowInputVoltage:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterPowerLimit:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperatureWarning:
        case XCTypes::ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperature:
        case XCTypes::ElectricPropulsionFaultFlagID::ElectricMachineFault:
        case XCTypes::ElectricPropulsionFaultFlagID::ElectricMachineTemperatureWarning:
        case XCTypes::ElectricPropulsionFaultFlagID::ElectricMachineTemperature:
        case XCTypes::ElectricPropulsionFaultFlagID::ElectricMachineACIsolatorOpen:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::EnergyStorageSystemStatus Default<XCTypes::EnergyStorageSystemStatus>()
    {
        return XCTypes::EnergyStorageSystemStatus::Unknown;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::EnergyStorageSystemStatus>()
    {
        return XCTypes::EnergyStorageSystemStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::EnergyStorageSystemStatus value )
    {
        switch ( value )
        {
        case XCTypes::EnergyStorageSystemStatus::Disconnected:
        case XCTypes::EnergyStorageSystemStatus::Discharging:
        case XCTypes::EnergyStorageSystemStatus::VesselCharging:
        case XCTypes::EnergyStorageSystemStatus::ShoreCharging:
        case XCTypes::EnergyStorageSystemStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::VesselPowerMode Default<XCTypes::VesselPowerMode>()
    {
        return XCTypes::VesselPowerMode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::VesselPowerMode>()
    {
        return XCTypes::VesselPowerModeWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::VesselPowerMode value )
    {
        switch ( value )
        {
        case XCTypes::VesselPowerMode::Diesel:
        case XCTypes::VesselPowerMode::Electric:
        case XCTypes::VesselPowerMode::Generation:
        case XCTypes::VesselPowerMode::Boost:
        case XCTypes::VesselPowerMode::Automatic:
        case XCTypes::VesselPowerMode::HybridGensetNominal:
        case XCTypes::VesselPowerMode::HybridGensetMaximum:
        case XCTypes::VesselPowerMode::Failsafe:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::PropulsionLinePowerMode Default<XCTypes::PropulsionLinePowerMode>()
    {
        return XCTypes::PropulsionLinePowerMode::Error;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::PropulsionLinePowerMode>()
    {
        return XCTypes::PropulsionLinePowerModeWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::PropulsionLinePowerMode value )
    {
        switch ( value )
        {
        case XCTypes::PropulsionLinePowerMode::Diesel:
        case XCTypes::PropulsionLinePowerMode::Electric:
        case XCTypes::PropulsionLinePowerMode::Generation:
        case XCTypes::PropulsionLinePowerMode::Boost:
        case XCTypes::PropulsionLinePowerMode::EngagingDiesel:
        case XCTypes::PropulsionLinePowerMode::EngagingElectric:
        case XCTypes::PropulsionLinePowerMode::EngagingGeneration:
        case XCTypes::PropulsionLinePowerMode::EngagingBoost:
        case XCTypes::PropulsionLinePowerMode::EngagingFailsafe:
        case XCTypes::PropulsionLinePowerMode::Failsafe:
        case XCTypes::PropulsionLinePowerMode::Error:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ShoreChargingPlugState Default<XCTypes::ShoreChargingPlugState>()
    {
        return XCTypes::ShoreChargingPlugState::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ShoreChargingPlugState>()
    {
        return XCTypes::ShoreChargingPlugStateWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ShoreChargingPlugState value )
    {
        switch ( value )
        {
        case XCTypes::ShoreChargingPlugState::PlugNotConnected:
        case XCTypes::ShoreChargingPlugState::PlugConnected:
        case XCTypes::ShoreChargingPlugState::PlugConnectedAndLockInProgress:
        case XCTypes::ShoreChargingPlugState::PlugConnectedAndLocked:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ShoreChargingFaultsFlagID Default<XCTypes::ShoreChargingFaultsFlagID>()
    {
        return XCTypes::ShoreChargingFaultsFlagID::Count;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ShoreChargingFaultsFlagID>()
    {
        return XCTypes::ShoreChargingFaultsFlagIDWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ShoreChargingFaultsFlagID value )
    {
        switch ( value )
        {
        case XCTypes::ShoreChargingFaultsFlagID::PlugFault:
        case XCTypes::ShoreChargingFaultsFlagID::LockFault:
        case XCTypes::ShoreChargingFaultsFlagID::EVSEFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ShoreChargingChargeState Default<XCTypes::ShoreChargingChargeState>()
    {
        return XCTypes::ShoreChargingChargeState::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ShoreChargingChargeState>()
    {
        return XCTypes::ShoreChargingChargeStateWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ShoreChargingChargeState value )
    {
        switch ( value )
        {
        case XCTypes::ShoreChargingChargeState::Idle:
        case XCTypes::ShoreChargingChargeState::SignalToConnectPlug:
        case XCTypes::ShoreChargingChargeState::ConnectedWithPermissionToCharge:
        case XCTypes::ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge:
        case XCTypes::ShoreChargingChargeState::LockedAndStartCharging:
        case XCTypes::ShoreChargingChargeState::LockedAndCharging:
        case XCTypes::ShoreChargingChargeState::LockedAndChargingComplete:
        case XCTypes::ShoreChargingChargeState::LockedAndStopCharging:
        case XCTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete:
        case XCTypes::ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped:
        case XCTypes::ShoreChargingChargeState::ChargingFault:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ElectricConverterFunction Default<XCTypes::ElectricConverterFunction>()
    {
        return XCTypes::ElectricConverterFunction::Error;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ElectricConverterFunction>()
    {
        return XCTypes::ElectricConverterFunctionWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ElectricConverterFunction value )
    {
        switch ( value )
        {
        case XCTypes::ElectricConverterFunction::Propulsion:
        case XCTypes::ElectricConverterFunction::Battery:
        case XCTypes::ElectricConverterFunction::Genset:
        case XCTypes::ElectricConverterFunction::House:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::BatteryChargeLevel Default<XCTypes::BatteryChargeLevel>()
    {
        return XCTypes::BatteryChargeLevel::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::BatteryChargeLevel>()
    {
        return XCTypes::BatteryChargeLevelWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::BatteryChargeLevel value )
    {
        switch ( value )
        {
        case XCTypes::BatteryChargeLevel::High:
        case XCTypes::BatteryChargeLevel::Medium:
        case XCTypes::BatteryChargeLevel::Low:
        case XCTypes::BatteryChargeLevel::Invalid:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ShaftBrakeStatus Default<XCTypes::ShaftBrakeStatus>()
    {
        return XCTypes::ShaftBrakeStatus::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ShaftBrakeStatus>()
    {
        return XCTypes::ShaftBrakeStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ShaftBrakeStatus value )
    {
        switch ( value )
        {
        case XCTypes::ShaftBrakeStatus::Active:
        case XCTypes::ShaftBrakeStatus::Inhibited:
        case XCTypes::ShaftBrakeStatus::Failed:
        case XCTypes::ShaftBrakeStatus::Inactive:
        case XCTypes::ShaftBrakeStatus::Error:
        case XCTypes::ShaftBrakeStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ElectricalSystemStartStopStatus Default<XCTypes::ElectricalSystemStartStopStatus>()
    {
        return XCTypes::ElectricalSystemStartStopStatus::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ElectricalSystemStartStopStatus>()
    {
        return XCTypes::ElectricalSystemStartStopStatusWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ElectricalSystemStartStopStatus value )
    {
        switch ( value )
        {
        case XCTypes::ElectricalSystemStartStopStatus::None:
        case XCTypes::ElectricalSystemStartStopStatus::SwitchboardStartInitiated:
        case XCTypes::ElectricalSystemStartStopStatus::GensetStartInitiated:
        case XCTypes::ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp:
        case XCTypes::ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad:
        case XCTypes::ElectricalSystemStartStopStatus::GensetStartGensetOnline:
        case XCTypes::ElectricalSystemStartStopStatus::GensetStartHotelStarting:
        case XCTypes::ElectricalSystemStartStopStatus::GensetStartHotelOnline:
        case XCTypes::ElectricalSystemStartStopStatus::StopInProgress:
        case XCTypes::ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline:
        case XCTypes::ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting:
        case XCTypes::ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline:
        case XCTypes::ElectricalSystemStartStopStatus::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::ElectricalSystemPowerMode Default<XCTypes::ElectricalSystemPowerMode>()
    {
        return XCTypes::ElectricalSystemPowerMode::Invalid;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::ElectricalSystemPowerMode>()
    {
        return XCTypes::ElectricalSystemPowerModeWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::ElectricalSystemPowerMode value )
    {
        switch ( value )
        {
        case XCTypes::ElectricalSystemPowerMode::Off:
        case XCTypes::ElectricalSystemPowerMode::Electric:
        case XCTypes::ElectricalSystemPowerMode::GensetNominal:
        case XCTypes::ElectricalSystemPowerMode::GensetMaximum:
        case XCTypes::ElectricalSystemPowerMode::DieselElectric:
        case XCTypes::ElectricalSystemPowerMode::EngagingOff:
        case XCTypes::ElectricalSystemPowerMode::EngagingElectric:
        case XCTypes::ElectricalSystemPowerMode::EngagingGensetNominal:
        case XCTypes::ElectricalSystemPowerMode::EngagingGensetMaximum:
        case XCTypes::ElectricalSystemPowerMode::EngagingDieselElectric:
        case XCTypes::ElectricalSystemPowerMode::NotFitted:
            return true;
        default:
            return false;
        }
    }


    template <>
    constexpr inline XCTypes::BreakerState Default<XCTypes::BreakerState>()
    {
        return XCTypes::BreakerState::NotFitted;
    }
    template<>
    constexpr inline uint32_t Width<XCTypes::BreakerState>()
    {
        return XCTypes::BreakerStateWidth;
    }

    template<>
    constexpr inline bool IsValid( XCTypes::BreakerState value )
    {
        switch ( value )
        {
        case XCTypes::BreakerState::Open:
        case XCTypes::BreakerState::Closed:
        case XCTypes::BreakerState::Tripped:
        case XCTypes::BreakerState::NotFitted:
            return true;
        default:
            return false;
        }
    }


}


namespace HamJet::Types::XCTypes
{
    // Structures

    //*****************MONITORED TEMPERATURE******************

    struct MonitoredTemperature
    {
        MonitoredTemperature() = default;


        constexpr MonitoredTemperature( HamJet::Types::XCTypes::Temperature initialValue,
                                        HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredTemperature( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::Temperature>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::Temperature Value = HamJet::Types::Default<HamJet::Types::XCTypes::Temperature>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::Temperature>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredTemperature NotFitted;
    };

    bool operator==(const MonitoredTemperature& a, const MonitoredTemperature& b);
    bool operator!=(const MonitoredTemperature& a, const MonitoredTemperature& b);

    //*****************MONITORED TEMPERATURE, FINE******************

    struct MonitoredTemperatureFine
    {
        MonitoredTemperatureFine() = default;


        constexpr MonitoredTemperatureFine( HamJet::Types::XCTypes::TemperatureFine initialValue,
                                            HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredTemperatureFine( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TemperatureFine>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::TemperatureFine Value = HamJet::Types::Default<HamJet::Types::XCTypes::TemperatureFine>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::TemperatureFine>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredTemperatureFine NotFitted;
    };

    bool operator==(const MonitoredTemperatureFine& a, const MonitoredTemperatureFine& b);
    bool operator!=(const MonitoredTemperatureFine& a, const MonitoredTemperatureFine& b);

    //*****************MONITORED PERCENTAGE, SHORT******************

    struct MonitoredPercentageShort
    {
        MonitoredPercentageShort() = default;


        constexpr MonitoredPercentageShort( HamJet::Types::XCTypes::PercentageShort initialValue,
                                            HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredPercentageShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PercentageShort>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::PercentageShort Value = HamJet::Types::Default<HamJet::Types::XCTypes::PercentageShort>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::PercentageShort>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredPercentageShort NotFitted;
    };

    bool operator==(const MonitoredPercentageShort& a, const MonitoredPercentageShort& b);
    bool operator!=(const MonitoredPercentageShort& a, const MonitoredPercentageShort& b);

    //*****************MONITORED VOLTAGE, SHORTISH******************

    struct MonitoredVoltageShortish
    {
        MonitoredVoltageShortish() = default;


        constexpr MonitoredVoltageShortish( HamJet::Types::XCTypes::VoltageShortish initialValue,
                                            HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredVoltageShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::VoltageShortish>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::VoltageShortish Value = HamJet::Types::Default<HamJet::Types::XCTypes::VoltageShortish>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::VoltageShortish>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredVoltageShortish NotFitted;
    };

    bool operator==(const MonitoredVoltageShortish& a, const MonitoredVoltageShortish& b);
    bool operator!=(const MonitoredVoltageShortish& a, const MonitoredVoltageShortish& b);

    //*****************MONITORED VOLTAGE, LOW******************

    struct MonitoredVoltageLow
    {
        MonitoredVoltageLow() = default;


        constexpr MonitoredVoltageLow( HamJet::Types::XCTypes::VoltageLow initialValue,
                                       HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredVoltageLow( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::VoltageLow>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::VoltageLow Value = HamJet::Types::Default<HamJet::Types::XCTypes::VoltageLow>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::VoltageLow>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredVoltageLow NotFitted;
    };

    bool operator==(const MonitoredVoltageLow& a, const MonitoredVoltageLow& b);
    bool operator!=(const MonitoredVoltageLow& a, const MonitoredVoltageLow& b);

    //*****************MONITORED CURRENT, BIPOLAR, VERY HIGH, SHORTISH******************

    struct MonitoredCurrentBipolarVeryHighShortish
    {
        MonitoredCurrentBipolarVeryHighShortish() = default;


        constexpr MonitoredCurrentBipolarVeryHighShortish( HamJet::Types::XCTypes::CurrentBipolarVeryHighShortish initialValue,
                                                           HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredCurrentBipolarVeryHighShortish( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::CurrentBipolarVeryHighShortish>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::CurrentBipolarVeryHighShortish Value = HamJet::Types::Default<HamJet::Types::XCTypes::CurrentBipolarVeryHighShortish>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::CurrentBipolarVeryHighShortish>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredCurrentBipolarVeryHighShortish NotFitted;
    };

    bool operator==(const MonitoredCurrentBipolarVeryHighShortish& a, const MonitoredCurrentBipolarVeryHighShortish& b);
    bool operator!=(const MonitoredCurrentBipolarVeryHighShortish& a, const MonitoredCurrentBipolarVeryHighShortish& b);

    //*****************MONITORED POWER, BIPOLAR******************

    struct MonitoredPowerBipolar
    {
        MonitoredPowerBipolar() = default;


        constexpr MonitoredPowerBipolar( HamJet::Types::XCTypes::PowerBipolar initialValue,
                                         HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredPowerBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::PowerBipolar>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::PowerBipolar Value = HamJet::Types::Default<HamJet::Types::XCTypes::PowerBipolar>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::PowerBipolar>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredPowerBipolar NotFitted;
    };

    bool operator==(const MonitoredPowerBipolar& a, const MonitoredPowerBipolar& b);
    bool operator!=(const MonitoredPowerBipolar& a, const MonitoredPowerBipolar& b);

    //*****************MONITORED FREQUENCY, SHORT******************

    struct MonitoredFrequencyShort
    {
        MonitoredFrequencyShort() = default;


        constexpr MonitoredFrequencyShort( HamJet::Types::XCTypes::FrequencyShort initialValue,
                                           HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredFrequencyShort( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::FrequencyShort>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::FrequencyShort Value = HamJet::Types::Default<HamJet::Types::XCTypes::FrequencyShort>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::FrequencyShort>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredFrequencyShort NotFitted;
    };

    bool operator==(const MonitoredFrequencyShort& a, const MonitoredFrequencyShort& b);
    bool operator!=(const MonitoredFrequencyShort& a, const MonitoredFrequencyShort& b);

    //*****************MONITORED TORQUE, BIPOLAR******************

    struct MonitoredTorqueBipolar
    {
        MonitoredTorqueBipolar() = default;


        constexpr MonitoredTorqueBipolar( HamJet::Types::XCTypes::TorqueBipolar initialValue,
                                          HamJet::Types::XCTypes::MonitoredStatus initialStatus ) :
            Value( initialValue ),
            Status( initialStatus )
        {}

        explicit MonitoredTorqueBipolar( HamJet::Data::Utilities::Unpacker& unpacker ) :
            Value( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::TorqueBipolar>( unpacker ) ),
            Status( HamJet::Types::UnpackFrom<HamJet::Types::XCTypes::MonitoredStatus>( unpacker ) )
        {}

        HamJet::Types::XCTypes::TorqueBipolar Value = HamJet::Types::Default<HamJet::Types::XCTypes::TorqueBipolar>();
        HamJet::Types::XCTypes::MonitoredStatus Status = HamJet::Types::Default<HamJet::Types::XCTypes::MonitoredStatus>();

        static constexpr uint32_t Width = HamJet::Types::Width<HamJet::Types::XCTypes::TorqueBipolar>() +
                                          HamJet::Types::Width<HamJet::Types::XCTypes::MonitoredStatus>();

        constexpr bool IsValid() const
        {
            return HamJet::Types::IsValid( Value ) &&
                   HamJet::Types::IsValid( Status );
        }

        constexpr bool IsInRange() const
        {
            return HamJet::Types::IsInRange( Value ) &&
                   HamJet::Types::IsInRange( Status );
        }

        void PackInto( HamJet::Data::Utilities::Packer& packer ) const
        {
            HamJet::Types::PackInto( Value, packer );
            HamJet::Types::PackInto( Status, packer );
        }

        static const MonitoredTorqueBipolar NotFitted;
    };

    bool operator==(const MonitoredTorqueBipolar& a, const MonitoredTorqueBipolar& b);
    bool operator!=(const MonitoredTorqueBipolar& a, const MonitoredTorqueBipolar& b);


}
