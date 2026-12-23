""" Protocol level DanfossECSTypes formats definition, version 1.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/DanfossECSTypes/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

class V1ConverterStatusFlagID(Enum):
    # 0x0
    Running = 0
    Tripped = 1
    LocalControl = 2
    CANFailure = 3

class V1ModuleState(Enum):
    # 0x0
    Initializing = 0
    Offline = 1
    PendingOnline = 2
    Online = 3
    PendingOffline = 4
    Tripped = 5
    AppError = 6

class InverterFault1FlagID(Enum):
    # 0x0
    InverterFault = 0
    # 0x2
    SubSystemInitializationFault = 2
    # 0x3
    SubSystemGoToOnlineTimeoutFault = 3
    # 0x4
    InverterStartTimeoutFault = 4
    # 0x6
    MotorDEndBearingOverTemperatureFault = 6
    # 0x7
    MotorNEndBearingOverTemperatureFault = 7

class InverterFault2FlagID(Enum):
    # 0x0
    InverterOverCurrentFaultHW = 0
    # 0x1
    InverterOverVoltageFaultHW = 1
    # 0x2
    InverterShortCircuitFault = 2
    # 0x3
    InverterIGBTFault = 3
    # 0x4
    InverterOverTemperatureFault = 4
    # 0x5
    InverterOverCurrentFaultSW = 5
    # 0x6
    InverterOverVoltageFaultSW = 6
    # 0x7
    InverterOverSpeedFault = 7
    # 0x8
    InverterOverFrequencyFault = 8
    # 0x9
    InverterEmergencyStop = 9
    # 0xa
    InverterSoftwareFault = 10
    # 0xb
    MotorWindingOverTemperatureFault = 11
    # 0xc
    InverterDCLinkUnderVoltageFault = 12

class V1InverterWarningFlagID(Enum):
    # 0x0
    MotorWindingOverTemperatureWarning = 0
    # 0x1
    InverterOverTemperatureWarning = 1
    # 0x3
    MotorDEndBearingOverTemperatureWarning = 3
    # 0x4
    MotorNEndBearingOverTemperatureWarning = 4
    # 0x7
    InverterCANCommunicationTimeoutWarning = 7
    # 0x8
    InverterPowerLimitedWarning = 8

class EnergyStorageSystemFaultFlagID(Enum):
    # 0x0
    BatteryConverterFault = 0
    # 0x1
    BatteryFault = 1
    # 0x3
    BatterySubsystemInitializationFault = 3
    # 0x6
    BatteryGoToOnlineTimeoutFault = 6

class EnergyStorageSystemWarningFlagID(Enum):
    # 0x0
    BatteryCommunicationTimeoutWarning = 0
    # 0x1
    BatteryConverterCANCommunicationTimeoutWarning = 1
    # 0x3
    BatteryFilterCoilPackOverTemperatureWarning = 3
    # 0x4
    BatteryConverterOverTemperatureWarning = 4
    # 0x7
    BatteryTemperatureWarning = 7
    # 0x8
    BatteryOverCurrentWarning = 8
    # 0xa
    BatteryOverVoltageWarning = 10

class DCLinkStatusFlagID(Enum):
    # 0x4
    DCLinkUp = 4

class DCLinkWarningFlagID(Enum):
    # 0x0
    Warning = 0
    InsulationFault = 1

class ModeStatusFlagID(Enum):
    # 0x0
    Off = 0
    DieselElectric = 1
    Hybrid = 2
    Electric = 3
    ShoreCharging = 4

class VesselStatus1FlagID(Enum):
    # 0x4
    ModeTimeout = 4

class V1ConverterFaultFlagID(Enum):
    # 0x0
    ConverterOverCurrentFaultHW = 0
    # 0x1
    ConverterOverVoltageFaultHW = 1
    # 0x2
    ConverterShortCircuitFault = 2
    # 0x3
    ConverterIGBTFault = 3
    # 0x4
    ConverterOverTemperatureFault = 4
    # 0x5
    ConverterOverCurrentFaultSW = 5
    # 0x6
    ConverterOverVoltageFaultSW = 6
    # 0x9
    ConverterEmergencyStop = 9
    # 0xa
    ConverterSoftwareFault = 10
    # 0xb
    FilterCoilPackOverTemperatureFault = 11

class PropulsionMode(Enum):
    # 0x0
    Unknown = 0
    PropOff = 1
    PropPTI = 2
    PropPTO = 3
    PropPTIBoost = 4

class AllowedPropulsionModesFlagID(Enum):
    # 0x0
    PropOff = 0
    PropPTI = 1
    PropPTO = 2
    PropPTIBoost = 3

class VesselRequirementsFlagID(Enum):
    # 0x0
    CoolingFlowNotOK = 0
    ReferenceNotAtZero = 1
    ACIsolatorsOpen = 2
    FusesNotOK = 3

class PropulsionStateFlagID(Enum):
    # 0x0
    PropulsionOff = 0
    PropulsionRunning = 1
    PropulsionTransitioning = 2
    PropulsionFailed = 3

class BatteryConnectionMode(Enum):
    # 0x0
    Unknown = 0
    Discharge = 1
    Charge = 2

class PowerplantNotificationFlagID(Enum):
    # 0x0
    AutomaticGeneratorStartDeactivated = 0
    AutomaticGeneratorStartBecauseBatteryIsNotAvailable = 1
    AutomaticGeneratorStartBecauseLowBatterySOC = 2

class ManualEnableFlagID(Enum):
    # 0x0
    EnablePowerplant = 0

class ManualDisableFlagID(Enum):
    # 0x0
    DisablePowerplant = 0

class FuseStatusFlagID(Enum):
    # 0x0
    SBPropInverterFuseStatus = 0
    PSPropInverterFuseStatus = 1
    CoolerFuseStatus = 2
    BatteryFuseStatus = 3

class FuseWarningsFlagID(Enum):
    # 0x0
    SBOuterPropInverterFuseNotOK = 0
    # 0x1
    PSOuterPropInverterFuseNotOK = 1
    # 0x2
    CoolerFuseNotOK = 2
    # 0x4
    BatteryFuseNotOK = 4

class AlarmStatusFlagID(Enum):
    # 0x0
    FaultActive = 0
    NewFaultPulse = 1
    WarningActive = 2
    NewWarningPulse = 3

class IOWarningWord1FlagID(Enum):
    # 0x0
    IOTerminalError = 0
    # 0x1
    BusBarVoltageSignalInvalid = 1
    # 0x2
    GeneratorEngineRPMFeedbackSignalInvalid = 2
    # 0x3
    EnergyStorage0VoltageSignalInvalid = 3
    # 0x4
    EnergyStorage1VoltageSignalInvalid = 4
    # 0x5
    EnergyStorage2VoltageSignalInvalid = 5
    # 0x6
    EnergyStorage3VoltageSignalInvalid = 6
    # 0x7
    EnergyStorage4VoltageSignalInvalid = 7
    # 0x8
    EnergyStorage5VoltageSignalInvalid = 8
    # 0x9
    EnergyStorage6VoltageSignalInvalid = 9
    # 0xa
    EnergyStorage7VoltageSignalInvalid = 10
    # 0xb
    EnergyStorage8VoltageSignalInvalid = 11
    # 0xc
    EnergyStorage9VoltageSignalInvalid = 12
    # 0xd
    EnergyStorage10VoltageSignalInvalid = 13
    # 0xe
    EnergyStorage11VoltageSignalInvalid = 14
    # 0xf: Further Diode Cooling Module flags are in Word 2
    Diode0CoolingModuleSignalInvalid = 15

class IOWarningWord2FlagID(Enum):
    # 0x0
    Diode1CoolingModuleSignalInvalid = 0
    # 0x1
    Diode2CoolingModuleSignalInvalid = 1
    # 0x2
    Diode3CoolingModuleSignalInvalid = 2
    # 0x3
    GeneratorDCCurrentSignalInvalid = 3

class ConnectionLostWarningWordFlagID(Enum):
    # 0x0
    ConnectionToOtherECSLostWarning = 0

class ECSStatusFlagID(Enum):
    # 0x0
    ECSRedundantPowerSupplyOK = 0
    # 0x1
    EthernetRingOK = 1
    # 0x2
    HouseInverterBreakerClosed = 2
    # 0x3
    CorvusControlACPresent = 3
    # 0x4
    DCLinkBenderDeactivated = 4
    # 0x5
    PropulsionPowerLimitActive = 5

class ECSWarningWord1FlagID(Enum):
    # 0x0
    ECSRedundantPowerSupplyFailure = 0
    # 0x1
    ECSEthernetRingFailure = 1
    # 0x2
    ECSShoreChargingRedundantPowerSupplyFailure = 2
    # 0x3
    DCLinkRedundantPowerSupplyFailure = 3
    # 0x4
    GeneratorInverterRedundantPowerSupplyFailure = 4
    # 0x5
    BatteryConverterGroup0RedundantPowerSupplyFailure = 5
    # 0x6
    BatteryConverterGroup1RedundantPowerSupplyFailure = 6
    # 0x7
    HotelInverterRedundantPowerSupplyFailure = 7
    # 0x8: May be Port Outer or Port Inner based on which ECS
    Propulsion0InverterRedundantPowerSupplyFailure = 8
    # 0x9: May be Starboard Inner or Starboard Outer based on which ECS
    Propulsion1InverterRedundantPowerSupplyFailure = 9
    # 0xa
    DCLinkInsulationMonitorAlarm = 10
    # 0xb
    DCLinkCapacitorPressureAlarm = 11
    # 0xc
    DCLinkTemperatureHigh = 12
    # 0xd
    DCLinkTemperatureHighHigh = 13
    # 0xe
    ECS24VBreakerTripped = 14
    # 0xf
    DiodeOverTemperature = 15

class ECSWarningWord2FlagID(Enum):
    # 0x0
    Propulsion0InverterLocalControlEmergencyStopLineFault = 0
    # 0x1
    Propulsion1InverterLocalControlEmergencyStopLineFault = 1
    # 0x2
    AVXLiveCounter0Timeout = 2
    # 0x3
    AVXLiveCounter1Timeout = 3

class ECSFaultFlagID(Enum):
    # 0x0
    BatterySpaceGasDetected = 0
    # 0x1: diode cooling module temperature trip or forced stop - awaiting clarification on meaning of forced stop
    DiodeOverTemperature = 1

class VesselWarningsFlagID(Enum):
    # 0x0
    ECSSBOuterMotorDBearingTempInvalid = 0
    ECSSBOuterMotorNBearingTempInvalid = 1
    ECSPSOuterMotorDBearingTempInvalid = 2
    ECSPSOuterMotorNBearingTempInvalid = 3
    ECS24VSupplyRedundancyFailure = 4
    DCLink24VSupplyRedundancyFailure = 5
    SBOuterPropInverter24VSupplyRedundancyFailure = 6
    PSOuterPropInverter24VSupplyRedundancyFailure = 7
    BatteryConverter24VSupplyRedundancyFailure = 8
    DCLinkInsulationAlarm = 9
    DCLinkCapacitorOverPressureAlarm = 10
    ECSDCVoltageMeasurementInvalid = 11
    ECSBatteryVoltageMeasurementInvalid = 12
    ECSSBOuterPropulsionCoolingNotOK = 13
    ECSPSOuterPropulsionCoolingNotOK = 14
    ECSBatteryCoolingNotOK = 15

class ACIsolatorStatusFlagID(Enum):
    # 0x0
    ECSSBOuterPropACIsolatorClosed = 0
    ECSPSOuterPropACIsolatorClosed = 1

class RemoteControlStatus(Enum):
    # 0x0
    RemoteControlActive = 0
    LocalControlActive = 1
    WaitingForRemoteControl = 2
    # 0xffff: Not specified by Danfoss
    Invalid = 65535

class RCSControlStationStatusFlagID(Enum):
    # 0x0
    ControlStationIsInControl = 0
    ControlStationIsRequestingControl = 1

class StartInterlockedNotificationFlagID(Enum):
    # 0x0
    RCSNotAtZero = 0
    ManagerDoesNotAllowStart = 1
    SubsystemIsNotReady = 2
    SubsystemIsTripped = 3
    SubsystemIsInLocalControl = 4

class RCSControlStationNotificationFlagID(Enum):
    # 0x0
    ControlStationRecoveringFromInvalidReference = 0
    ControlStationControlChangeFailed = 1

class SeriesMode(Enum):
    # 0x0
    Off = 0
    DieselElectric = 1
    Hybrid = 2
    Electric = 3
    ShoreCharging = 4

class ModuleManualStatusFlagID(Enum):
    # 0x0
    ManualControl = 0

class GensetModuleState(Enum):
    # 0x0
    Offline = 0
    # 0x1
    ReadyToStart = 1
    # 0x2
    StartingDiesel = 2
    # 0x3
    StartingInverter = 3
    # 0x4
    Online = 4
    # 0x5
    RampingDownDiesel = 5
    # 0x6
    StoppingInverter = 6
    # 0x7
    StoppingDiesel = 7
    # 0x8
    Tripped = 8
    # 0xffff
    Unknown = 65535

class PropulsionInverterStatusFlagID(Enum):
    # 0x0
    Running = 0
    # 0x2
    Tripped = 2
    # 0x5
    DCUnderVoltageLimitActive = 5
    # 0x6
    CommunicationOK = 6
    # 0x7
    LocalControl = 7
    # 0x8
    FuseOK = 8
    # 0xb
    MotorStandbyHeaterOn = 11
    # 0xc
    ThermalCurrentLimitActive = 12
    # 0xd
    RemoteControl = 13

class GensetInverterStatusFlagID(Enum):
    # 0x0
    Running = 0
    # 0x2
    Tripped = 2
    # 0x5
    CommunicationOK = 5
    # 0x6
    LocalControl = 6
    # 0x7
    FuseOK = 7
    # 0xa
    GeneratorStandbyHeaterOn = 10
    # 0xb
    ThermalCurrentLimitActive = 11

class HouseInverterStatusFlagID(Enum):
    # 0x0
    Running = 0
    # 0x2
    Tripped = 2
    # 0x3
    CommunicationOK = 3
    # 0x4
    LocalControl = 4
    # 0x5
    FuseOK = 5
    # 0x7
    TransformerStandbyHeaterOn = 7
    # 0x8
    DCVoltageAtRef = 8

class V2InverterStatus1FlagID(Enum):
    # 0x0
    LocalPanelCommunicationOK = 0

class V2ElectricMachineInverterFaultFlagID(Enum):
    # 0x0
    ACOverCurrent = 0
    # 0x1
    DCOverVoltage = 1
    # 0x2
    DCUnderVoltage = 2
    # 0x3
    OverTemperature = 3
    # 0x4
    EmergencyStop = 4
    # 0x5
    OverSpeed = 5
    # 0x6
    OverFrequency = 6
    # 0x7
    ShortCircuit = 7
    # 0x8
    HardwareFault = 8
    # 0x9
    FirmwareFault = 9
    # 0xa
    ResolverError = 10
    # 0xb
    EarthFault = 11
    # 0xc
    PhaseLoss = 12
    # 0xd
    StartTimeout = 13
    # 0xe
    FuseNotOK = 14

class V2HouseLoadInverterFault1FlagID(Enum):
    # 0x0
    ACOverCurrent = 0
    # 0x1
    DCOverVoltage = 1
    # 0x2
    DCUnderVoltage = 2
    # 0x3
    OverTemperature = 3
    # 0x4
    EmergencyStop = 4
    # 0x5
    UnderFrequency = 5
    # 0x6
    OverFrequency = 6
    # 0x7
    ShortCircuit = 7
    # 0x8
    HardwareFault = 8
    # 0x9
    FirmwareFault = 9
    # 0xa
    IGBTFault = 10
    # 0xc
    StartTimeout = 12
    # 0xd
    FuseNotOK = 13

class V2HouseLoadInverterFault2FlagID(Enum):
    # 0x0
    SwitchTouGridControlFailed = 0

class V2InverterWarning1FlagID(Enum):
    # 0x0
    CommunicationTimeout = 0
    # 0x1
    JunctionOverTemperature = 1
    # 0x2
    BasePlateOverTemperature = 2
    # 0x3
    Derating = 3

class V2InverterWarning2FlagID(Enum):
    # 0x0
    LocalPanelCommunicationTimeout = 0

class EngineStatusFlagID(Enum):
    # 0x0
    ReadyToLoad = 0
    # 0x1
    RemoteControl = 1
    # 0x2
    EmergencyStop = 2

class EngineFaultFlagID(Enum):
    # 0x0
    ECUTripped = 0
    # 0x1
    ReadyToLoadLost = 1
    # 0x2
    StartTimeout = 2
    # 0x3
    EmergencyStop = 3
    # 0x4
    NotFollowingReference = 4

class EngineWarningFlagID(Enum):
    # 0x0
    NotFollowingReference = 0
    # 0x2
    ReadyToLoadDropped = 2

class GensetFaultFlagID(Enum):
    # 0x2
    UWindingOverTemperatureFault = 2
    # 0x3
    VWindingOverTemperatureFault = 3
    # 0x4
    WWindingOverTemperatureFault = 4

class MotorFaultFlagID(Enum):
    # 0x0
    DEndBearingOverTemperatureFault = 0
    # 0x1
    NEndBearingOverTemperatureFault = 1
    # 0x2
    UWindingOverTemperatureFault = 2
    # 0x3
    VWindingOverTemperatureFault = 3
    # 0x4
    WWindingOverTemperatureFault = 4

class TransformerFaultFlagID(Enum):
    # 0x0
    FilterOverTemperatureFault = 0
    # 0x2
    UWindingOverTemperatureFault = 2
    # 0x3
    VWindingOverTemperatureFault = 3
    # 0x4
    WWindingOverTemperatureFault = 4

class MotorWarningFlagID(Enum):
    # 0x0
    DEndBearingOverTemperatureWarning = 0
    # 0x1
    NEndBearingOverTemperatureWarning = 1
    # 0x2
    UWindingOverTemperatureWarning = 2
    # 0x3
    VWindingOverTemperatureWarning = 3
    # 0x4
    WWindingOverTemperatureWarning = 4
    # 0x5
    DEndBearingPt100Invalid = 5
    # 0x6
    NEndBearingPt100Invalid = 6
    # 0x7
    UWindingPt100Invalid = 7
    # 0x8
    VWindingPt100Invalid = 8
    # 0x9
    WWindingPt100Invalid = 9

class GensetWarningFlagID(Enum):
    # 0x2
    UWindingOverTemperatureWarning = 2
    # 0x3
    VWindingOverTemperatureWarning = 3
    # 0x4
    WWindingOverTemperatureWarning = 4
    # 0x7
    UWindingPt100Invalid = 7
    # 0x8
    VWindingPt100Invalid = 8
    # 0x9
    WWindingPt100Invalid = 9

class TransformerWarningFlagID(Enum):
    # 0x0
    FilterOverTemperatureWarning = 0
    # 0x2
    UWindingOverTemperatureWarning = 2
    # 0x3
    VWindingOverTemperatureWarning = 3
    # 0x4
    WWindingOverTemperatureWarning = 4
    # 0x5
    FilterPt100Invalid = 5
    # 0x7
    UWindingPt100Invalid = 7
    # 0x8
    VWindingPt100Invalid = 8
    # 0x9
    WWindingPt100Invalid = 9

class V2ConverterState(Enum):
    # 0x0
    NotRunning = 0
    # 0x1
    Running = 1
    # 0x2
    Tripped = 2
    # 0x3
    CommunicationLoss = 3
    # 0x4
    CommunicationInitializing = 4
    # 0x5
    CommunicationError = 5

class V2StoreModuleState(Enum):
    # 0x0
    ConverterStarting = 0
    # 0x1
    ConverterStopping = 1
    # 0x2
    ESSStarting = 2
    # 0x3
    ESSStopping = 3
    # 0x4
    Offline = 4
    # 0x5
    ReadyToStart = 5
    # 0x6
    Online = 6
    # 0x7
    LimitRampDownWait = 7
    # 0x8
    Tripped = 8
    # 0x9
    Standby = 9
    # 0xa
    LimitRampDownWaitForStandby = 10
    # 0xb
    ConverterStoppingForStandby = 11
    # 0xc
    ConverterStartingFromStandby = 12
    # 0xffff
    Unknown = 65535

class V2DCDCConverterStatusFlagID(Enum):
    # 0x0
    Running = 0
    # 0x1
    ReadyToRun = 1
    # 0x2
    Tripped = 2
    # 0x5
    CommunicationOK = 5
    # 0x7
    FuseOK = 7

class V2DCDCConverterFaultFlagID(Enum):
    # 0x0
    ACOvercurrent = 0
    # 0x1
    DCOvervoltage = 1
    # 0x2
    DCUndervoltage = 2
    # 0x3
    OverTemperature = 3
    # 0x4
    EmergencyStop = 4
    # 0x7
    ShortCircuit = 7
    # 0x8
    HardwareFault = 8
    # 0x9
    FirmwareFault = 9
    # 0xa
    InductorUTemperatureFault = 10
    # 0xb
    InductorVTemperatureFault = 11
    # 0xc
    InductorWTemperatureFault = 12
    # 0xd
    ConverterUnexpectedStop = 13
    # 0xe
    FuseNotOK = 14
    # 0xf
    Tripped = 15

class V2DCDCConverterWarningFlagID(Enum):
    # 0x0
    BaseplateTemperatureWarning = 0
    # 0x1
    CommunicationTimeout = 1
    # 0x2
    InductorUOverTemperature = 2
    # 0x3
    InductorVOverTemperature = 3
    # 0x4
    InductorWOverTemperature = 4
    # 0x5
    InductorUPt100Invalid = 5
    # 0x6
    InductorVPt100Invalid = 6
    # 0x7
    InductorWPt100Invalid = 7
    # 0x8
    JunctionTemperatureWarning = 8

class BatteryStringGroupStatusFlagID(Enum):
    # 0x0
    BatteryFuseOK = 0
    # 0x1
    CircuitBreakerClosed = 1

class BatteryStringGroupWarningFlagID(Enum):
    # 0x2
    CommunicationTimeout = 2
    # 0x3
    SOCLow = 3
    # 0x4
    SOCLowLow = 4

class BatteryStringGroupFaultFlagID(Enum):
    # 0x0
    BatteryFuseNotOK = 0
    # 0x1
    Tripped = 1
    # 0x2
    UnexpectedStop = 2
    # 0x3
    EmergencyStop = 3
    # 0x4
    ConnectionBoxCircuitBreakerTripped = 4
    # 0x5
    CircuitBreakerUnexpectedlyOpenedWhileRunning = 5

class HotelModuleState(Enum):
    # 0x0
    Offline = 0
    # 0x1
    ReadyToStart = 1
    # 0x2
    StartingInGridMode = 2
    # 0x3
    StartingInShoreMode = 3
    # 0x4
    OnlineInGridMode = 4
    # 0x5
    OnlineInShoreMode = 5
    # 0x6
    StoppingInShoreMode = 6
    # 0x7
    StoppingInGridMode = 7
    # 0x8
    Tripped = 8
    # 0xffff
    Unknown = 65535

class PropulsionModuleState(Enum):
    # 0x0
    Offline = 0
    # 0x1
    ReadyToStart = 1
    # 0x2
    Running = 2
    # 0x3
    Tripped = 3
    # 0xffff
    Unknown = 65535

class ModuleResetCommandFlagID(Enum):
    # 0x0
    Reset = 0

class ModeResetCommand(Enum):
    # 0x0
    NoAction = 0
    # 0x1
    ModeReset = 1

class ModuleManualCommandFlagID(Enum):
    # 0x0
    ManualControl = 0
    # 0x1
    Start = 1
    # 0x2
    Stop = 2

class GensetInverterSubSections(Enum):
    # 0x0
    Binding = 0
    InverterLayout1 = 1
    InverterLayout2 = 2

class PropulsionInverterSubSections(Enum):
    # 0x0
    Binding = 0
    InverterLayout1 = 1
    InverterLayout2 = 2

class HouseInverterSubSections(Enum):
    # 0x0
    Binding = 0
    InverterLayout1 = 1
    InverterLayout2 = 2

class FilterSubSections(Enum):
    # 0x0
    Binding = 0
    Layout = 1

class DCDCConverterSubSections(Enum):
    # 0x0
    Binding = 0
    Layout = 1

class BatteryStringGroupSubSections(Enum):
    # 0x0
    Binding = 0
    Layout = 1


# Other stuff

'''*****************POWER******************'''
class Power:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        Invalid = 32767

    Minimum = -32768
    Maximum = 32766
    NominalMinimum = -32768
    NominalMaximum = 32766
    Span = 65534
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 1000

'''*****************TORQUE******************'''
class Torque:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        Invalid = 32767

    Minimum = -32768
    Maximum = 32766
    NominalMinimum = -32768
    NominalMaximum = 32766
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************RPM******************'''
class RPM:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        Invalid = 32767

    Minimum = -32768
    Maximum = 32766
    NominalMinimum = -32768
    NominalMaximum = 32766
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TEMPERATURE******************'''
class Temperature:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        Invalid = 32767

    Minimum = -32768
    Maximum = 32766
    NominalMinimum = -32768
    NominalMaximum = 32766
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PERCENTAGE******************'''
class Percentage:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        Invalid = 32767

    Minimum = -32768
    Maximum = 32766
    NominalMinimum = -32768
    NominalMaximum = 32766
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VOLTAGE******************'''
class Voltage:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        Invalid = 32767

    Minimum = -32768
    Maximum = 32766
    NominalMinimum = -32768
    NominalMaximum = 32766
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CURRENT******************'''
class Current:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        Invalid = 32767

    Minimum = -32768
    Maximum = 32766
    NominalMinimum = -32768
    NominalMaximum = 32766
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME******************'''
class Time:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65534)

    class Values(Enum):
        # 0xffff
        Invalid = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 60

'''*****************FREQUENCY******************'''
class Frequency:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32750 <= self.Value <= 32750)

    class Values(Enum):
        # 0x7fff
        Invalid = 32767

    Minimum = -32750
    Maximum = 32750
    NominalMinimum = -32750
    NominalMaximum = 32750
    Span = 65500
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************V1 INVERTER LAYOUT BINDING******************'''
class V1InverterLayoutBinding:
    def __init__(self, statusoffset, highesttemperatureoffset, faults1offset, faults2offset, warningoffset):
        self.StatusOffset = statusoffset
        self.HighestTemperatureOffset = highesttemperatureoffset
        self.Faults1Offset = faults1offset
        self.Faults2Offset = faults2offset
        self.WarningOffset = warningoffset
    
    def __str__(self):
        return ', '.join([str(self.StatusOffset), str(self.HighestTemperatureOffset), str(self.Faults1Offset), str(self.Faults2Offset), str(self.WarningOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.StatusOffset), str(self.HighestTemperatureOffset), str(self.Faults1Offset), str(self.Faults2Offset), str(self.WarningOffset)])
    
    def IsValid(self):
        return self.StatusOffset.IsValid() and self.HighestTemperatureOffset.IsValid() and self.Faults1Offset.IsValid() and self.Faults2Offset.IsValid() and self.WarningOffset.IsValid()


'''*****************V2 INVERTER LAYOUT 1 BINDING******************'''
class V2InverterLayout1Binding:
    def __init__(self, statusoffset, faultsoffset, warning1offset, junctiontemperatureoffset, baseplatetemperatureoffset):
        self.StatusOffset = statusoffset
        self.FaultsOffset = faultsoffset
        self.Warning1Offset = warning1offset
        self.JunctionTemperatureOffset = junctiontemperatureoffset
        self.BasePlateTemperatureOffset = baseplatetemperatureoffset
    
    def __str__(self):
        return ', '.join([str(self.StatusOffset), str(self.FaultsOffset), str(self.Warning1Offset), str(self.JunctionTemperatureOffset), str(self.BasePlateTemperatureOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.StatusOffset), str(self.FaultsOffset), str(self.Warning1Offset), str(self.JunctionTemperatureOffset), str(self.BasePlateTemperatureOffset)])
    
    def IsValid(self):
        return self.StatusOffset.IsValid() and self.FaultsOffset.IsValid() and self.Warning1Offset.IsValid() and self.JunctionTemperatureOffset.IsValid() and self.BasePlateTemperatureOffset.IsValid()


'''*****************V2 INVERTER LAYOUT 2 BINDING******************'''
class V2InverterLayout2Binding:
    def __init__(self, stateoffset, warning2offset):
        self.StateOffset = stateoffset
        self.Warning2Offset = warning2offset
    
    def __str__(self):
        return ', '.join([str(self.StateOffset), str(self.Warning2Offset)])
    
    def __repr__(self):
        return ', '.join([str(self.StateOffset), str(self.Warning2Offset)])
    
    def IsValid(self):
        return self.StateOffset.IsValid() and self.Warning2Offset.IsValid()


'''*****************INVERTER BINDING******************'''
class InverterBinding:
    def __init__(self, baseaddress1, baseaddress2):
        self.BaseAddress1 = baseaddress1
        self.BaseAddress2 = baseaddress2
    
    def __str__(self):
        return ', '.join([str(self.BaseAddress1), str(self.BaseAddress2)])
    
    def __repr__(self):
        return ', '.join([str(self.BaseAddress1), str(self.BaseAddress2)])
    
    def IsValid(self):
        return self.BaseAddress1.IsValid() and self.BaseAddress2.IsValid()


'''*****************PROPULSION INVERTER BINDING******************'''
class PropulsionInverterBinding:
    def __init__(self, globalindex, status, faults):
        self.GlobalIndex = globalindex
        self.Status = status
        self.Faults = faults
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.Status), str(self.Faults)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.Status), str(self.Faults)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.Status.IsValid() and self.Faults.IsValid()


'''*****************GENSET INVERTER BINDING******************'''
class GensetInverterBinding:
    def __init__(self, globalindex, status, faults):
        self.GlobalIndex = globalindex
        self.Status = status
        self.Faults = faults
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.Status), str(self.Faults)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.Status), str(self.Faults)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.Status.IsValid() and self.Faults.IsValid()


'''*****************HOUSE INVERTER BINDING******************'''
class HouseInverterBinding:
    def __init__(self, globalindex, status, faults1, faults2):
        self.GlobalIndex = globalindex
        self.Status = status
        self.Faults1 = faults1
        self.Faults2 = faults2
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.Status), str(self.Faults1), str(self.Faults2)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.Status), str(self.Faults1), str(self.Faults2)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.Status.IsValid() and self.Faults1.IsValid() and self.Faults2.IsValid()


'''*****************EDITRON CONTROL SYSTEM BINDING******************'''
class EditronControlSystemBinding:
    def __init__(self, globalindex, livecounter, versionmajor, versionminor, versioninternal, iowarningword1, connectiontootherecsok, connectionlostwarningword1, connectionlostwarningword2, ecsstatusword, ecswarningword, ecsfaultword):
        self.GlobalIndex = globalindex
        self.LiveCounter = livecounter
        self.VersionMajor = versionmajor
        self.VersionMinor = versionminor
        self.VersionInternal = versioninternal
        self.IOWarningWord1 = iowarningword1
        self.ConnectionToOtherECSOK = connectiontootherecsok
        self.ConnectionLostWarningWord1 = connectionlostwarningword1
        self.ConnectionLostWarningWord2 = connectionlostwarningword2
        self.ECSStatusWord = ecsstatusword
        self.ECSWarningWord = ecswarningword
        self.ECSFaultWord = ecsfaultword
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.LiveCounter), str(self.VersionMajor), str(self.VersionMinor), str(self.VersionInternal), str(self.IOWarningWord1), str(self.ConnectionToOtherECSOK), str(self.ConnectionLostWarningWord1), str(self.ConnectionLostWarningWord2), str(self.ECSStatusWord), str(self.ECSWarningWord), str(self.ECSFaultWord)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.LiveCounter), str(self.VersionMajor), str(self.VersionMinor), str(self.VersionInternal), str(self.IOWarningWord1), str(self.ConnectionToOtherECSOK), str(self.ConnectionLostWarningWord1), str(self.ConnectionLostWarningWord2), str(self.ECSStatusWord), str(self.ECSWarningWord), str(self.ECSFaultWord)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.LiveCounter.IsValid() and self.VersionMajor.IsValid() and self.VersionMinor.IsValid() and self.VersionInternal.IsValid() and self.IOWarningWord1.IsValid() and self.ConnectionToOtherECSOK.IsValid() and self.ConnectionLostWarningWord1.IsValid() and self.ConnectionLostWarningWord2.IsValid() and self.ECSStatusWord.IsValid() and self.ECSWarningWord.IsValid() and self.ECSFaultWord.IsValid()


'''*****************EDITRON CONTROL SYSTEM BINDING 2******************'''
class EditronControlSystemBinding2:
    def __init__(self, globalindex, livecounter, iowarningword1, iowarningword2, ecsstatusword, ecswarningword1, ecswarningword2, ecsfaultword):
        self.GlobalIndex = globalindex
        self.LiveCounter = livecounter
        self.IOWarningWord1 = iowarningword1
        self.IOWarningWord2 = iowarningword2
        self.ECSStatusWord = ecsstatusword
        self.ECSWarningWord1 = ecswarningword1
        self.ECSWarningWord2 = ecswarningword2
        self.ECSFaultWord = ecsfaultword
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.LiveCounter), str(self.IOWarningWord1), str(self.IOWarningWord2), str(self.ECSStatusWord), str(self.ECSWarningWord1), str(self.ECSWarningWord2), str(self.ECSFaultWord)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.LiveCounter), str(self.IOWarningWord1), str(self.IOWarningWord2), str(self.ECSStatusWord), str(self.ECSWarningWord1), str(self.ECSWarningWord2), str(self.ECSFaultWord)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.LiveCounter.IsValid() and self.IOWarningWord1.IsValid() and self.IOWarningWord2.IsValid() and self.ECSStatusWord.IsValid() and self.ECSWarningWord1.IsValid() and self.ECSWarningWord2.IsValid() and self.ECSFaultWord.IsValid()


'''*****************ELECTRIC PROPULSION LINE BINDING******************'''
class ElectricPropulsionLineBinding:
    def __init__(self, globalindex, modulestate, propulsionmode, allowedpropulsionmodes, vesselrequirements, propulsionstate, remotecontrolstatus, rcspropulsionready, rcspropulsionrunning, rcsisincontrol, rcsreferenceout, rcsreferencein, rcscontrolstationstatus, rcscontrolstationnotification, powerfeedback, torquefeedback, rpmfeedback, drivereference, torquepercent, motorfault, motorwarning, notification, modulemanualstatus, propulsionmodulestate, remotecontrolrequest, rcsrequestcontrol, propulsionmodecommand, rcsstart, rcsstop, powerreference, torquereference, rpmreference, livecounter, resetcommand):
        self.GlobalIndex = globalindex
        self.ModuleState = modulestate
        self.PropulsionMode = propulsionmode
        self.AllowedPropulsionModes = allowedpropulsionmodes
        self.VesselRequirements = vesselrequirements
        self.PropulsionState = propulsionstate
        self.RemoteControlStatus = remotecontrolstatus
        self.RCSPropulsionReady = rcspropulsionready
        self.RCSPropulsionRunning = rcspropulsionrunning
        self.RCSIsInControl = rcsisincontrol
        self.RCSReferenceOut = rcsreferenceout
        self.RCSReferenceIn = rcsreferencein
        self.RCSControlStationStatus = rcscontrolstationstatus
        self.RCSControlStationNotification = rcscontrolstationnotification
        self.PowerFeedback = powerfeedback
        self.TorqueFeedback = torquefeedback
        self.RPMFeedback = rpmfeedback
        self.DriveReference = drivereference
        self.TorquePercent = torquepercent
        self.MotorFault = motorfault
        self.MotorWarning = motorwarning
        self.Notification = notification
        self.ModuleManualStatus = modulemanualstatus
        self.PropulsionModuleState = propulsionmodulestate
        self.RemoteControlRequest = remotecontrolrequest
        self.RCSRequestControl = rcsrequestcontrol
        self.PropulsionModeCommand = propulsionmodecommand
        self.RCSStart = rcsstart
        self.RCSStop = rcsstop
        self.PowerReference = powerreference
        self.TorqueReference = torquereference
        self.RPMReference = rpmreference
        self.LiveCounter = livecounter
        self.ResetCommand = resetcommand
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.ModuleState), str(self.PropulsionMode), str(self.AllowedPropulsionModes), str(self.VesselRequirements), str(self.PropulsionState), str(self.RemoteControlStatus), str(self.RCSPropulsionReady), str(self.RCSPropulsionRunning), str(self.RCSIsInControl), str(self.RCSReferenceOut), str(self.RCSReferenceIn), str(self.RCSControlStationStatus), str(self.RCSControlStationNotification), str(self.PowerFeedback), str(self.TorqueFeedback), str(self.RPMFeedback), str(self.DriveReference), str(self.TorquePercent), str(self.MotorFault), str(self.MotorWarning), str(self.Notification), str(self.ModuleManualStatus), str(self.PropulsionModuleState), str(self.RemoteControlRequest), str(self.RCSRequestControl), str(self.PropulsionModeCommand), str(self.RCSStart), str(self.RCSStop), str(self.PowerReference), str(self.TorqueReference), str(self.RPMReference), str(self.LiveCounter), str(self.ResetCommand)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.ModuleState), str(self.PropulsionMode), str(self.AllowedPropulsionModes), str(self.VesselRequirements), str(self.PropulsionState), str(self.RemoteControlStatus), str(self.RCSPropulsionReady), str(self.RCSPropulsionRunning), str(self.RCSIsInControl), str(self.RCSReferenceOut), str(self.RCSReferenceIn), str(self.RCSControlStationStatus), str(self.RCSControlStationNotification), str(self.PowerFeedback), str(self.TorqueFeedback), str(self.RPMFeedback), str(self.DriveReference), str(self.TorquePercent), str(self.MotorFault), str(self.MotorWarning), str(self.Notification), str(self.ModuleManualStatus), str(self.PropulsionModuleState), str(self.RemoteControlRequest), str(self.RCSRequestControl), str(self.PropulsionModeCommand), str(self.RCSStart), str(self.RCSStop), str(self.PowerReference), str(self.TorqueReference), str(self.RPMReference), str(self.LiveCounter), str(self.ResetCommand)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.ModuleState.IsValid() and self.PropulsionMode.IsValid() and self.AllowedPropulsionModes.IsValid() and self.VesselRequirements.IsValid() and self.PropulsionState.IsValid() and self.RemoteControlStatus.IsValid() and self.RCSPropulsionReady.IsValid() and self.RCSPropulsionRunning.IsValid() and self.RCSIsInControl.IsValid() and self.RCSReferenceOut.IsValid() and self.RCSReferenceIn.IsValid() and self.RCSControlStationStatus.IsValid() and self.RCSControlStationNotification.IsValid() and self.PowerFeedback.IsValid() and self.TorqueFeedback.IsValid() and self.RPMFeedback.IsValid() and self.DriveReference.IsValid() and self.TorquePercent.IsValid() and self.MotorFault.IsValid() and self.MotorWarning.IsValid() and self.Notification.IsValid() and self.ModuleManualStatus.IsValid() and self.PropulsionModuleState.IsValid() and self.RemoteControlRequest.IsValid() and self.RCSRequestControl.IsValid() and self.PropulsionModeCommand.IsValid() and self.RCSStart.IsValid() and self.RCSStop.IsValid() and self.PowerReference.IsValid() and self.TorqueReference.IsValid() and self.RPMReference.IsValid() and self.LiveCounter.IsValid() and self.ResetCommand.IsValid()


'''*****************ELECTRIC PROPULSION LINE BINDING 2******************'''
class ElectricPropulsionLineBinding2:
    def __init__(self, globalindex, modulestate, propulsionmode, allowedpropulsionmodes, vesselrequirements, propulsionstate, remotecontrolstatus, rcspropulsionready, rcspropulsionrunning, rcsisincontrol, rcsreferenceout, rcsreferencein, rcscontrolstationstatus, rcscontrolstationnotification, powerfeedback, torquefeedback, rpmfeedback, drivereference, torquepercent, motorfault, motorwarning, notification, modulemanualstatus, propulsionmodulestate, remotecontrolrequest, rcsrequestcontrol, propulsionmodecommand, rcsstart, rcsstop, powerreference, torquereference, rpmreference, livecounter, moduleresetcommand, modulemanualcommand):
        self.GlobalIndex = globalindex
        self.ModuleState = modulestate
        self.PropulsionMode = propulsionmode
        self.AllowedPropulsionModes = allowedpropulsionmodes
        self.VesselRequirements = vesselrequirements
        self.PropulsionState = propulsionstate
        self.RemoteControlStatus = remotecontrolstatus
        self.RCSPropulsionReady = rcspropulsionready
        self.RCSPropulsionRunning = rcspropulsionrunning
        self.RCSIsInControl = rcsisincontrol
        self.RCSReferenceOut = rcsreferenceout
        self.RCSReferenceIn = rcsreferencein
        self.RCSControlStationStatus = rcscontrolstationstatus
        self.RCSControlStationNotification = rcscontrolstationnotification
        self.PowerFeedback = powerfeedback
        self.TorqueFeedback = torquefeedback
        self.RPMFeedback = rpmfeedback
        self.DriveReference = drivereference
        self.TorquePercent = torquepercent
        self.MotorFault = motorfault
        self.MotorWarning = motorwarning
        self.Notification = notification
        self.ModuleManualStatus = modulemanualstatus
        self.PropulsionModuleState = propulsionmodulestate
        self.RemoteControlRequest = remotecontrolrequest
        self.RCSRequestControl = rcsrequestcontrol
        self.PropulsionModeCommand = propulsionmodecommand
        self.RCSStart = rcsstart
        self.RCSStop = rcsstop
        self.PowerReference = powerreference
        self.TorqueReference = torquereference
        self.RPMReference = rpmreference
        self.LiveCounter = livecounter
        self.ModuleResetCommand = moduleresetcommand
        self.ModuleManualCommand = modulemanualcommand
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.ModuleState), str(self.PropulsionMode), str(self.AllowedPropulsionModes), str(self.VesselRequirements), str(self.PropulsionState), str(self.RemoteControlStatus), str(self.RCSPropulsionReady), str(self.RCSPropulsionRunning), str(self.RCSIsInControl), str(self.RCSReferenceOut), str(self.RCSReferenceIn), str(self.RCSControlStationStatus), str(self.RCSControlStationNotification), str(self.PowerFeedback), str(self.TorqueFeedback), str(self.RPMFeedback), str(self.DriveReference), str(self.TorquePercent), str(self.MotorFault), str(self.MotorWarning), str(self.Notification), str(self.ModuleManualStatus), str(self.PropulsionModuleState), str(self.RemoteControlRequest), str(self.RCSRequestControl), str(self.PropulsionModeCommand), str(self.RCSStart), str(self.RCSStop), str(self.PowerReference), str(self.TorqueReference), str(self.RPMReference), str(self.LiveCounter), str(self.ModuleResetCommand), str(self.ModuleManualCommand)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.ModuleState), str(self.PropulsionMode), str(self.AllowedPropulsionModes), str(self.VesselRequirements), str(self.PropulsionState), str(self.RemoteControlStatus), str(self.RCSPropulsionReady), str(self.RCSPropulsionRunning), str(self.RCSIsInControl), str(self.RCSReferenceOut), str(self.RCSReferenceIn), str(self.RCSControlStationStatus), str(self.RCSControlStationNotification), str(self.PowerFeedback), str(self.TorqueFeedback), str(self.RPMFeedback), str(self.DriveReference), str(self.TorquePercent), str(self.MotorFault), str(self.MotorWarning), str(self.Notification), str(self.ModuleManualStatus), str(self.PropulsionModuleState), str(self.RemoteControlRequest), str(self.RCSRequestControl), str(self.PropulsionModeCommand), str(self.RCSStart), str(self.RCSStop), str(self.PowerReference), str(self.TorqueReference), str(self.RPMReference), str(self.LiveCounter), str(self.ModuleResetCommand), str(self.ModuleManualCommand)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.ModuleState.IsValid() and self.PropulsionMode.IsValid() and self.AllowedPropulsionModes.IsValid() and self.VesselRequirements.IsValid() and self.PropulsionState.IsValid() and self.RemoteControlStatus.IsValid() and self.RCSPropulsionReady.IsValid() and self.RCSPropulsionRunning.IsValid() and self.RCSIsInControl.IsValid() and self.RCSReferenceOut.IsValid() and self.RCSReferenceIn.IsValid() and self.RCSControlStationStatus.IsValid() and self.RCSControlStationNotification.IsValid() and self.PowerFeedback.IsValid() and self.TorqueFeedback.IsValid() and self.RPMFeedback.IsValid() and self.DriveReference.IsValid() and self.TorquePercent.IsValid() and self.MotorFault.IsValid() and self.MotorWarning.IsValid() and self.Notification.IsValid() and self.ModuleManualStatus.IsValid() and self.PropulsionModuleState.IsValid() and self.RemoteControlRequest.IsValid() and self.RCSRequestControl.IsValid() and self.PropulsionModeCommand.IsValid() and self.RCSStart.IsValid() and self.RCSStop.IsValid() and self.PowerReference.IsValid() and self.TorqueReference.IsValid() and self.RPMReference.IsValid() and self.LiveCounter.IsValid() and self.ModuleResetCommand.IsValid() and self.ModuleManualCommand.IsValid()


'''*****************ELECTRIC MACHINE BINDING******************'''
class ElectricMachineBinding:
    def __init__(self, globalindex, dendbearingtemperature, nendbearingtemperature, windingtemperature, uwindingtemperature, vwindingtemperature, wwindingtemperature):
        self.GlobalIndex = globalindex
        self.DEndBearingTemperature = dendbearingtemperature
        self.NEndBearingTemperature = nendbearingtemperature
        self.WindingTemperature = windingtemperature
        self.UWindingTemperature = uwindingtemperature
        self.VWindingTemperature = vwindingtemperature
        self.WWindingTemperature = wwindingtemperature
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.DEndBearingTemperature), str(self.NEndBearingTemperature), str(self.WindingTemperature), str(self.UWindingTemperature), str(self.VWindingTemperature), str(self.WWindingTemperature)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.DEndBearingTemperature), str(self.NEndBearingTemperature), str(self.WindingTemperature), str(self.UWindingTemperature), str(self.VWindingTemperature), str(self.WWindingTemperature)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.DEndBearingTemperature.IsValid() and self.NEndBearingTemperature.IsValid() and self.WindingTemperature.IsValid() and self.UWindingTemperature.IsValid() and self.VWindingTemperature.IsValid() and self.WWindingTemperature.IsValid()


'''*****************ENERGY STORAGE SYSTEM BINDING******************'''
class EnergyStorageSystemBinding:
    def __init__(self, globalindex):
        self.GlobalIndex = globalindex
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid()


'''*****************V1 BATTERY STRING GROUP LAYOUT BINDING******************'''
class V1BatteryStringGroupLayoutBinding:
    def __init__(self, modulestateoffset, warningsoffset, faultsoffset, poweroffset, voltageoffset, coilpacktemperatureoffset, connectedstringcountoffset, stateofchargeoffset):
        self.ModuleStateOffset = modulestateoffset
        self.WarningsOffset = warningsoffset
        self.FaultsOffset = faultsoffset
        self.PowerOffset = poweroffset
        self.VoltageOffset = voltageoffset
        self.CoilPackTemperatureOffset = coilpacktemperatureoffset
        self.ConnectedStringCountOffset = connectedstringcountoffset
        self.StateOfChargeOffset = stateofchargeoffset
    
    def __str__(self):
        return ', '.join([str(self.ModuleStateOffset), str(self.WarningsOffset), str(self.FaultsOffset), str(self.PowerOffset), str(self.VoltageOffset), str(self.CoilPackTemperatureOffset), str(self.ConnectedStringCountOffset), str(self.StateOfChargeOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.ModuleStateOffset), str(self.WarningsOffset), str(self.FaultsOffset), str(self.PowerOffset), str(self.VoltageOffset), str(self.CoilPackTemperatureOffset), str(self.ConnectedStringCountOffset), str(self.StateOfChargeOffset)])
    
    def IsValid(self):
        return self.ModuleStateOffset.IsValid() and self.WarningsOffset.IsValid() and self.FaultsOffset.IsValid() and self.PowerOffset.IsValid() and self.VoltageOffset.IsValid() and self.CoilPackTemperatureOffset.IsValid() and self.ConnectedStringCountOffset.IsValid() and self.StateOfChargeOffset.IsValid()


'''*****************V2 BATTERY STRING GROUP LAYOUT BINDING******************'''
class V2BatteryStringGroupLayoutBinding:
    def __init__(self, statusoffset, modulestateoffset, modulemanualstatusoffset, warningsoffset, faultsoffset, poweroffset, voltageoffset, batterybusvoltageoffset, inductorutemperatureoffset, inductorvtemperatureoffset, inductorwtemperatureoffset, connectedstringcountoffset, stateofchargeoffset, estimatedremainingbatterytimeoffset):
        self.StatusOffset = statusoffset
        self.ModuleStateOffset = modulestateoffset
        self.ModuleManualStatusOffset = modulemanualstatusoffset
        self.WarningsOffset = warningsoffset
        self.FaultsOffset = faultsoffset
        self.PowerOffset = poweroffset
        self.VoltageOffset = voltageoffset
        self.BatteryBusVoltageOffset = batterybusvoltageoffset
        self.InductorUTemperatureOffset = inductorutemperatureoffset
        self.InductorVTemperatureOffset = inductorvtemperatureoffset
        self.InductorWTemperatureOffset = inductorwtemperatureoffset
        self.ConnectedStringCountOffset = connectedstringcountoffset
        self.StateOfChargeOffset = stateofchargeoffset
        self.EstimatedRemainingBatteryTimeOffset = estimatedremainingbatterytimeoffset
    
    def __str__(self):
        return ', '.join([str(self.StatusOffset), str(self.ModuleStateOffset), str(self.ModuleManualStatusOffset), str(self.WarningsOffset), str(self.FaultsOffset), str(self.PowerOffset), str(self.VoltageOffset), str(self.BatteryBusVoltageOffset), str(self.InductorUTemperatureOffset), str(self.InductorVTemperatureOffset), str(self.InductorWTemperatureOffset), str(self.ConnectedStringCountOffset), str(self.StateOfChargeOffset), str(self.EstimatedRemainingBatteryTimeOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.StatusOffset), str(self.ModuleStateOffset), str(self.ModuleManualStatusOffset), str(self.WarningsOffset), str(self.FaultsOffset), str(self.PowerOffset), str(self.VoltageOffset), str(self.BatteryBusVoltageOffset), str(self.InductorUTemperatureOffset), str(self.InductorVTemperatureOffset), str(self.InductorWTemperatureOffset), str(self.ConnectedStringCountOffset), str(self.StateOfChargeOffset), str(self.EstimatedRemainingBatteryTimeOffset)])
    
    def IsValid(self):
        return self.StatusOffset.IsValid() and self.ModuleStateOffset.IsValid() and self.ModuleManualStatusOffset.IsValid() and self.WarningsOffset.IsValid() and self.FaultsOffset.IsValid() and self.PowerOffset.IsValid() and self.VoltageOffset.IsValid() and self.BatteryBusVoltageOffset.IsValid() and self.InductorUTemperatureOffset.IsValid() and self.InductorVTemperatureOffset.IsValid() and self.InductorWTemperatureOffset.IsValid() and self.ConnectedStringCountOffset.IsValid() and self.StateOfChargeOffset.IsValid() and self.EstimatedRemainingBatteryTimeOffset.IsValid()


'''*****************BATTERY STRING GROUP BINDING******************'''
class BatteryStringGroupBinding:
    def __init__(self, globalindex, baseaddress, resetcommand):
        self.GlobalIndex = globalindex
        self.BaseAddress = baseaddress
        self.ResetCommand = resetcommand
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress), str(self.ResetCommand)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress), str(self.ResetCommand)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.BaseAddress.IsValid() and self.ResetCommand.IsValid()


'''*****************BATTERY STRING GROUP BINDING 2******************'''
class BatteryStringGroupBinding2:
    def __init__(self, globalindex, baseaddress, moduleresetcommand, modulemanualcommand):
        self.GlobalIndex = globalindex
        self.BaseAddress = baseaddress
        self.ModuleResetCommand = moduleresetcommand
        self.ModuleManualCommand = modulemanualcommand
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress), str(self.ModuleResetCommand), str(self.ModuleManualCommand)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress), str(self.ModuleResetCommand), str(self.ModuleManualCommand)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.BaseAddress.IsValid() and self.ModuleResetCommand.IsValid() and self.ModuleManualCommand.IsValid()


'''*****************V1 DC-DC CONVERTER LAYOUT BINDING******************'''
class V1DCDCConverterLayoutBinding:
    def __init__(self, statusoffset, faultsoffset, highesttemperatureoffset):
        self.StatusOffset = statusoffset
        self.FaultsOffset = faultsoffset
        self.HighestTemperatureOffset = highesttemperatureoffset
    
    def __str__(self):
        return ', '.join([str(self.StatusOffset), str(self.FaultsOffset), str(self.HighestTemperatureOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.StatusOffset), str(self.FaultsOffset), str(self.HighestTemperatureOffset)])
    
    def IsValid(self):
        return self.StatusOffset.IsValid() and self.FaultsOffset.IsValid() and self.HighestTemperatureOffset.IsValid()


'''*****************V2 DC-DC CONVERTER LAYOUT BINDING******************'''
class V2DCDCConverterLayoutBinding:
    def __init__(self, statusoffset, stateoffset, warningsoffset, faultsoffset, junctiontemperatureoffset, baseplatetemperatureoffset):
        self.StatusOffset = statusoffset
        self.StateOffset = stateoffset
        self.WarningsOffset = warningsoffset
        self.FaultsOffset = faultsoffset
        self.JunctionTemperatureOffset = junctiontemperatureoffset
        self.BasePlateTemperatureOffset = baseplatetemperatureoffset
    
    def __str__(self):
        return ', '.join([str(self.StatusOffset), str(self.StateOffset), str(self.WarningsOffset), str(self.FaultsOffset), str(self.JunctionTemperatureOffset), str(self.BasePlateTemperatureOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.StatusOffset), str(self.StateOffset), str(self.WarningsOffset), str(self.FaultsOffset), str(self.JunctionTemperatureOffset), str(self.BasePlateTemperatureOffset)])
    
    def IsValid(self):
        return self.StatusOffset.IsValid() and self.StateOffset.IsValid() and self.WarningsOffset.IsValid() and self.FaultsOffset.IsValid() and self.JunctionTemperatureOffset.IsValid() and self.BasePlateTemperatureOffset.IsValid()


'''*****************DC-DC CONVERTER BINDING******************'''
class DCDCConverterBinding:
    def __init__(self, globalindex, baseaddress):
        self.GlobalIndex = globalindex
        self.BaseAddress = baseaddress
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.BaseAddress.IsValid()


'''*****************GENSET BINDING******************'''
class GensetBinding:
    def __init__(self, globalindex, powerfeedback, modulemanualstatus, modulestate, torque, torquepercent, enginestatus, enginefaults, enginewarnings, enginespeed, generatorfaults, generatorwarnings, resetcommand):
        self.GlobalIndex = globalindex
        self.PowerFeedback = powerfeedback
        self.ModuleManualStatus = modulemanualstatus
        self.ModuleState = modulestate
        self.Torque = torque
        self.TorquePercent = torquepercent
        self.EngineStatus = enginestatus
        self.EngineFaults = enginefaults
        self.EngineWarnings = enginewarnings
        self.EngineSpeed = enginespeed
        self.GeneratorFaults = generatorfaults
        self.GeneratorWarnings = generatorwarnings
        self.ResetCommand = resetcommand
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.PowerFeedback), str(self.ModuleManualStatus), str(self.ModuleState), str(self.Torque), str(self.TorquePercent), str(self.EngineStatus), str(self.EngineFaults), str(self.EngineWarnings), str(self.EngineSpeed), str(self.GeneratorFaults), str(self.GeneratorWarnings), str(self.ResetCommand)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.PowerFeedback), str(self.ModuleManualStatus), str(self.ModuleState), str(self.Torque), str(self.TorquePercent), str(self.EngineStatus), str(self.EngineFaults), str(self.EngineWarnings), str(self.EngineSpeed), str(self.GeneratorFaults), str(self.GeneratorWarnings), str(self.ResetCommand)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.PowerFeedback.IsValid() and self.ModuleManualStatus.IsValid() and self.ModuleState.IsValid() and self.Torque.IsValid() and self.TorquePercent.IsValid() and self.EngineStatus.IsValid() and self.EngineFaults.IsValid() and self.EngineWarnings.IsValid() and self.EngineSpeed.IsValid() and self.GeneratorFaults.IsValid() and self.GeneratorWarnings.IsValid() and self.ResetCommand.IsValid()


'''*****************GENSET BINDING 2******************'''
class GensetBinding2:
    def __init__(self, globalindex, powerfeedback, modulemanualstatus, modulestate, torque, torquepercent, enginestatus, enginefaults, enginewarnings, enginespeed, generatorfaults, generatorwarnings, moduleresetcommand, modulemanualcommand):
        self.GlobalIndex = globalindex
        self.PowerFeedback = powerfeedback
        self.ModuleManualStatus = modulemanualstatus
        self.ModuleState = modulestate
        self.Torque = torque
        self.TorquePercent = torquepercent
        self.EngineStatus = enginestatus
        self.EngineFaults = enginefaults
        self.EngineWarnings = enginewarnings
        self.EngineSpeed = enginespeed
        self.GeneratorFaults = generatorfaults
        self.GeneratorWarnings = generatorwarnings
        self.ModuleResetCommand = moduleresetcommand
        self.ModuleManualCommand = modulemanualcommand
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.PowerFeedback), str(self.ModuleManualStatus), str(self.ModuleState), str(self.Torque), str(self.TorquePercent), str(self.EngineStatus), str(self.EngineFaults), str(self.EngineWarnings), str(self.EngineSpeed), str(self.GeneratorFaults), str(self.GeneratorWarnings), str(self.ModuleResetCommand), str(self.ModuleManualCommand)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.PowerFeedback), str(self.ModuleManualStatus), str(self.ModuleState), str(self.Torque), str(self.TorquePercent), str(self.EngineStatus), str(self.EngineFaults), str(self.EngineWarnings), str(self.EngineSpeed), str(self.GeneratorFaults), str(self.GeneratorWarnings), str(self.ModuleResetCommand), str(self.ModuleManualCommand)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.PowerFeedback.IsValid() and self.ModuleManualStatus.IsValid() and self.ModuleState.IsValid() and self.Torque.IsValid() and self.TorquePercent.IsValid() and self.EngineStatus.IsValid() and self.EngineFaults.IsValid() and self.EngineWarnings.IsValid() and self.EngineSpeed.IsValid() and self.GeneratorFaults.IsValid() and self.GeneratorWarnings.IsValid() and self.ModuleResetCommand.IsValid() and self.ModuleManualCommand.IsValid()


'''*****************DC-LINK MONITOR BINDING******************'''
class DCLinkMonitorBinding:
    def __init__(self, globalindex, voltage, status, warnings):
        self.GlobalIndex = globalindex
        self.Voltage = voltage
        self.Status = status
        self.Warnings = warnings
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.Voltage), str(self.Status), str(self.Warnings)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.Voltage), str(self.Status), str(self.Warnings)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.Voltage.IsValid() and self.Status.IsValid() and self.Warnings.IsValid()


'''*****************SYSTEM CONTROLLER BINDING******************'''
class SystemControllerBinding:
    def __init__(self, globalindex, sochighlimit, soclowlimit, soclowlowlimit, batteryconnectionmode, currentvesselmode, vesselmodechangenotcompleted, manualenablestatus, manualdisablestatus, modulemanualenablerequest, modulemanualdisablerequest, allowedvesselmodes, fallbackmode, vesselstatusword1, sochighlimitcommand, soclowlimitcommand, soclowlowlimitcommand, batteryconnectionmodecommand, iaslivecounter, seriesmodecommand, gensetpowerlimitforconstantloadmode, alarmstatusword, fusestatus, acisolatorstatus, vesselwarnings, fusewarnings, iasstatusword, vesselresetfaultsrequest, shoremoderequest, shoremodestatus, storebmscurrentlimitcharge, storedccurrentlimitbuck):
        self.GlobalIndex = globalindex
        self.SOCHighLimit = sochighlimit
        self.SOCLowLimit = soclowlimit
        self.SOCLowLowLimit = soclowlowlimit
        self.BatteryConnectionMode = batteryconnectionmode
        self.CurrentVesselMode = currentvesselmode
        self.VesselModeChangeNotCompleted = vesselmodechangenotcompleted
        self.ManualEnableStatus = manualenablestatus
        self.ManualDisableStatus = manualdisablestatus
        self.ModuleManualEnableRequest = modulemanualenablerequest
        self.ModuleManualDisableRequest = modulemanualdisablerequest
        self.AllowedVesselModes = allowedvesselmodes
        self.FallbackMode = fallbackmode
        self.VesselStatusWord1 = vesselstatusword1
        self.SOCHighLimitCommand = sochighlimitcommand
        self.SOCLowLimitCommand = soclowlimitcommand
        self.SOCLowLowLimitCommand = soclowlowlimitcommand
        self.BatteryConnectionModeCommand = batteryconnectionmodecommand
        self.IASLiveCounter = iaslivecounter
        self.SeriesModeCommand = seriesmodecommand
        self.GensetPowerLimitForConstantLoadMode = gensetpowerlimitforconstantloadmode
        self.AlarmStatusWord = alarmstatusword
        self.FuseStatus = fusestatus
        self.ACIsolatorStatus = acisolatorstatus
        self.VesselWarnings = vesselwarnings
        self.FuseWarnings = fusewarnings
        self.IASStatusWord = iasstatusword
        self.VesselResetFaultsRequest = vesselresetfaultsrequest
        self.ShoreModeRequest = shoremoderequest
        self.ShoreModeStatus = shoremodestatus
        self.StoreBMSCurrentLimitCharge = storebmscurrentlimitcharge
        self.StoreDCCurrentLimitBuck = storedccurrentlimitbuck
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.SOCHighLimit), str(self.SOCLowLimit), str(self.SOCLowLowLimit), str(self.BatteryConnectionMode), str(self.CurrentVesselMode), str(self.VesselModeChangeNotCompleted), str(self.ManualEnableStatus), str(self.ManualDisableStatus), str(self.ModuleManualEnableRequest), str(self.ModuleManualDisableRequest), str(self.AllowedVesselModes), str(self.FallbackMode), str(self.VesselStatusWord1), str(self.SOCHighLimitCommand), str(self.SOCLowLimitCommand), str(self.SOCLowLowLimitCommand), str(self.BatteryConnectionModeCommand), str(self.IASLiveCounter), str(self.SeriesModeCommand), str(self.GensetPowerLimitForConstantLoadMode), str(self.AlarmStatusWord), str(self.FuseStatus), str(self.ACIsolatorStatus), str(self.VesselWarnings), str(self.FuseWarnings), str(self.IASStatusWord), str(self.VesselResetFaultsRequest), str(self.ShoreModeRequest), str(self.ShoreModeStatus), str(self.StoreBMSCurrentLimitCharge), str(self.StoreDCCurrentLimitBuck)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.SOCHighLimit), str(self.SOCLowLimit), str(self.SOCLowLowLimit), str(self.BatteryConnectionMode), str(self.CurrentVesselMode), str(self.VesselModeChangeNotCompleted), str(self.ManualEnableStatus), str(self.ManualDisableStatus), str(self.ModuleManualEnableRequest), str(self.ModuleManualDisableRequest), str(self.AllowedVesselModes), str(self.FallbackMode), str(self.VesselStatusWord1), str(self.SOCHighLimitCommand), str(self.SOCLowLimitCommand), str(self.SOCLowLowLimitCommand), str(self.BatteryConnectionModeCommand), str(self.IASLiveCounter), str(self.SeriesModeCommand), str(self.GensetPowerLimitForConstantLoadMode), str(self.AlarmStatusWord), str(self.FuseStatus), str(self.ACIsolatorStatus), str(self.VesselWarnings), str(self.FuseWarnings), str(self.IASStatusWord), str(self.VesselResetFaultsRequest), str(self.ShoreModeRequest), str(self.ShoreModeStatus), str(self.StoreBMSCurrentLimitCharge), str(self.StoreDCCurrentLimitBuck)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.SOCHighLimit.IsValid() and self.SOCLowLimit.IsValid() and self.SOCLowLowLimit.IsValid() and self.BatteryConnectionMode.IsValid() and self.CurrentVesselMode.IsValid() and self.VesselModeChangeNotCompleted.IsValid() and self.ManualEnableStatus.IsValid() and self.ManualDisableStatus.IsValid() and self.ModuleManualEnableRequest.IsValid() and self.ModuleManualDisableRequest.IsValid() and self.AllowedVesselModes.IsValid() and self.FallbackMode.IsValid() and self.VesselStatusWord1.IsValid() and self.SOCHighLimitCommand.IsValid() and self.SOCLowLimitCommand.IsValid() and self.SOCLowLowLimitCommand.IsValid() and self.BatteryConnectionModeCommand.IsValid() and self.IASLiveCounter.IsValid() and self.SeriesModeCommand.IsValid() and self.GensetPowerLimitForConstantLoadMode.IsValid() and self.AlarmStatusWord.IsValid() and self.FuseStatus.IsValid() and self.ACIsolatorStatus.IsValid() and self.VesselWarnings.IsValid() and self.FuseWarnings.IsValid() and self.IASStatusWord.IsValid() and self.VesselResetFaultsRequest.IsValid() and self.ShoreModeRequest.IsValid() and self.ShoreModeStatus.IsValid() and self.StoreBMSCurrentLimitCharge.IsValid() and self.StoreDCCurrentLimitBuck.IsValid()


'''*****************SYSTEM CONTROLLER BINDING 2******************'''
class SystemControllerBinding2:
    def __init__(self, globalindex, sochighlimit, soclowlimit, soclowlowlimit, batteryconnectionmode, currentvesselmode, vesselmodechangenotcompleted, manualenablestatus, manualdisablestatus, modulemanualenablerequest, modulemanualdisablerequest, allowedvesselmodes, fallbackmode, vesselstatusword1, sochighlimitcommand, soclowlimitcommand, soclowlowlimitcommand, batteryconnectionmodecommand, iaslivecounter, seriesmodecommand, gensetpowerlimitforconstantloadmode, alarmstatusword, fusestatus, acisolatorstatus, vesselwarnings, fusewarnings, iasstatusword, vesselresetfaultsrequest, shoremoderequest, shoremodestatus, storebmscurrentlimitcharge, storedccurrentlimitbuck, vesselmodefeedback, modereset, moderesetfeedback, minimumnumberofgensetscommand, totalesschargepowerlimit):
        self.GlobalIndex = globalindex
        self.SOCHighLimit = sochighlimit
        self.SOCLowLimit = soclowlimit
        self.SOCLowLowLimit = soclowlowlimit
        self.BatteryConnectionMode = batteryconnectionmode
        self.CurrentVesselMode = currentvesselmode
        self.VesselModeChangeNotCompleted = vesselmodechangenotcompleted
        self.ManualEnableStatus = manualenablestatus
        self.ManualDisableStatus = manualdisablestatus
        self.ModuleManualEnableRequest = modulemanualenablerequest
        self.ModuleManualDisableRequest = modulemanualdisablerequest
        self.AllowedVesselModes = allowedvesselmodes
        self.FallbackMode = fallbackmode
        self.VesselStatusWord1 = vesselstatusword1
        self.SOCHighLimitCommand = sochighlimitcommand
        self.SOCLowLimitCommand = soclowlimitcommand
        self.SOCLowLowLimitCommand = soclowlowlimitcommand
        self.BatteryConnectionModeCommand = batteryconnectionmodecommand
        self.IASLiveCounter = iaslivecounter
        self.SeriesModeCommand = seriesmodecommand
        self.GensetPowerLimitForConstantLoadMode = gensetpowerlimitforconstantloadmode
        self.AlarmStatusWord = alarmstatusword
        self.FuseStatus = fusestatus
        self.ACIsolatorStatus = acisolatorstatus
        self.VesselWarnings = vesselwarnings
        self.FuseWarnings = fusewarnings
        self.IASStatusWord = iasstatusword
        self.VesselResetFaultsRequest = vesselresetfaultsrequest
        self.ShoreModeRequest = shoremoderequest
        self.ShoreModeStatus = shoremodestatus
        self.StoreBMSCurrentLimitCharge = storebmscurrentlimitcharge
        self.StoreDCCurrentLimitBuck = storedccurrentlimitbuck
        self.VesselModeFeedback = vesselmodefeedback
        self.ModeReset = modereset
        self.ModeResetFeedback = moderesetfeedback
        self.MinimumNumberOfGensetsCommand = minimumnumberofgensetscommand
        self.TotalESSChargePowerLimit = totalesschargepowerlimit
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.SOCHighLimit), str(self.SOCLowLimit), str(self.SOCLowLowLimit), str(self.BatteryConnectionMode), str(self.CurrentVesselMode), str(self.VesselModeChangeNotCompleted), str(self.ManualEnableStatus), str(self.ManualDisableStatus), str(self.ModuleManualEnableRequest), str(self.ModuleManualDisableRequest), str(self.AllowedVesselModes), str(self.FallbackMode), str(self.VesselStatusWord1), str(self.SOCHighLimitCommand), str(self.SOCLowLimitCommand), str(self.SOCLowLowLimitCommand), str(self.BatteryConnectionModeCommand), str(self.IASLiveCounter), str(self.SeriesModeCommand), str(self.GensetPowerLimitForConstantLoadMode), str(self.AlarmStatusWord), str(self.FuseStatus), str(self.ACIsolatorStatus), str(self.VesselWarnings), str(self.FuseWarnings), str(self.IASStatusWord), str(self.VesselResetFaultsRequest), str(self.ShoreModeRequest), str(self.ShoreModeStatus), str(self.StoreBMSCurrentLimitCharge), str(self.StoreDCCurrentLimitBuck), str(self.VesselModeFeedback), str(self.ModeReset), str(self.ModeResetFeedback), str(self.MinimumNumberOfGensetsCommand), str(self.TotalESSChargePowerLimit)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.SOCHighLimit), str(self.SOCLowLimit), str(self.SOCLowLowLimit), str(self.BatteryConnectionMode), str(self.CurrentVesselMode), str(self.VesselModeChangeNotCompleted), str(self.ManualEnableStatus), str(self.ManualDisableStatus), str(self.ModuleManualEnableRequest), str(self.ModuleManualDisableRequest), str(self.AllowedVesselModes), str(self.FallbackMode), str(self.VesselStatusWord1), str(self.SOCHighLimitCommand), str(self.SOCLowLimitCommand), str(self.SOCLowLowLimitCommand), str(self.BatteryConnectionModeCommand), str(self.IASLiveCounter), str(self.SeriesModeCommand), str(self.GensetPowerLimitForConstantLoadMode), str(self.AlarmStatusWord), str(self.FuseStatus), str(self.ACIsolatorStatus), str(self.VesselWarnings), str(self.FuseWarnings), str(self.IASStatusWord), str(self.VesselResetFaultsRequest), str(self.ShoreModeRequest), str(self.ShoreModeStatus), str(self.StoreBMSCurrentLimitCharge), str(self.StoreDCCurrentLimitBuck), str(self.VesselModeFeedback), str(self.ModeReset), str(self.ModeResetFeedback), str(self.MinimumNumberOfGensetsCommand), str(self.TotalESSChargePowerLimit)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.SOCHighLimit.IsValid() and self.SOCLowLimit.IsValid() and self.SOCLowLowLimit.IsValid() and self.BatteryConnectionMode.IsValid() and self.CurrentVesselMode.IsValid() and self.VesselModeChangeNotCompleted.IsValid() and self.ManualEnableStatus.IsValid() and self.ManualDisableStatus.IsValid() and self.ModuleManualEnableRequest.IsValid() and self.ModuleManualDisableRequest.IsValid() and self.AllowedVesselModes.IsValid() and self.FallbackMode.IsValid() and self.VesselStatusWord1.IsValid() and self.SOCHighLimitCommand.IsValid() and self.SOCLowLimitCommand.IsValid() and self.SOCLowLowLimitCommand.IsValid() and self.BatteryConnectionModeCommand.IsValid() and self.IASLiveCounter.IsValid() and self.SeriesModeCommand.IsValid() and self.GensetPowerLimitForConstantLoadMode.IsValid() and self.AlarmStatusWord.IsValid() and self.FuseStatus.IsValid() and self.ACIsolatorStatus.IsValid() and self.VesselWarnings.IsValid() and self.FuseWarnings.IsValid() and self.IASStatusWord.IsValid() and self.VesselResetFaultsRequest.IsValid() and self.ShoreModeRequest.IsValid() and self.ShoreModeStatus.IsValid() and self.StoreBMSCurrentLimitCharge.IsValid() and self.StoreDCCurrentLimitBuck.IsValid() and self.VesselModeFeedback.IsValid() and self.ModeReset.IsValid() and self.ModeResetFeedback.IsValid() and self.MinimumNumberOfGensetsCommand.IsValid() and self.TotalESSChargePowerLimit.IsValid()


'''*****************AC HOUSE LOAD BINDING******************'''
class ACHouseLoadBinding:
    def __init__(self, globalindex, modulestate, modulemanualstatus, transformerwarnings, transformerfaults, frequency, acvoltage, dcvoltage, current, power, transformeruwindingtemperature, transformervwindingtemperature, transformerwwindingtemperature, filtertemperature, resetcommand):
        self.GlobalIndex = globalindex
        self.ModuleState = modulestate
        self.ModuleManualStatus = modulemanualstatus
        self.TransformerWarnings = transformerwarnings
        self.TransformerFaults = transformerfaults
        self.Frequency = frequency
        self.ACVoltage = acvoltage
        self.DCVoltage = dcvoltage
        self.Current = current
        self.Power = power
        self.TransformerUWindingTemperature = transformeruwindingtemperature
        self.TransformerVWindingTemperature = transformervwindingtemperature
        self.TransformerWWindingTemperature = transformerwwindingtemperature
        self.FilterTemperature = filtertemperature
        self.ResetCommand = resetcommand
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.ModuleState), str(self.ModuleManualStatus), str(self.TransformerWarnings), str(self.TransformerFaults), str(self.Frequency), str(self.ACVoltage), str(self.DCVoltage), str(self.Current), str(self.Power), str(self.TransformerUWindingTemperature), str(self.TransformerVWindingTemperature), str(self.TransformerWWindingTemperature), str(self.FilterTemperature), str(self.ResetCommand)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.ModuleState), str(self.ModuleManualStatus), str(self.TransformerWarnings), str(self.TransformerFaults), str(self.Frequency), str(self.ACVoltage), str(self.DCVoltage), str(self.Current), str(self.Power), str(self.TransformerUWindingTemperature), str(self.TransformerVWindingTemperature), str(self.TransformerWWindingTemperature), str(self.FilterTemperature), str(self.ResetCommand)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.ModuleState.IsValid() and self.ModuleManualStatus.IsValid() and self.TransformerWarnings.IsValid() and self.TransformerFaults.IsValid() and self.Frequency.IsValid() and self.ACVoltage.IsValid() and self.DCVoltage.IsValid() and self.Current.IsValid() and self.Power.IsValid() and self.TransformerUWindingTemperature.IsValid() and self.TransformerVWindingTemperature.IsValid() and self.TransformerWWindingTemperature.IsValid() and self.FilterTemperature.IsValid() and self.ResetCommand.IsValid()


'''*****************AC HOUSE LOAD BINDING 2******************'''
class ACHouseLoadBinding2:
    def __init__(self, globalindex, modulestate, modulemanualstatus, transformerwarnings, transformerfaults, frequency, acvoltage, dcvoltage, current, power, transformeruwindingtemperature, transformervwindingtemperature, transformerwwindingtemperature, filtertemperature, moduleresetcommand, modulemanualcommand):
        self.GlobalIndex = globalindex
        self.ModuleState = modulestate
        self.ModuleManualStatus = modulemanualstatus
        self.TransformerWarnings = transformerwarnings
        self.TransformerFaults = transformerfaults
        self.Frequency = frequency
        self.ACVoltage = acvoltage
        self.DCVoltage = dcvoltage
        self.Current = current
        self.Power = power
        self.TransformerUWindingTemperature = transformeruwindingtemperature
        self.TransformerVWindingTemperature = transformervwindingtemperature
        self.TransformerWWindingTemperature = transformerwwindingtemperature
        self.FilterTemperature = filtertemperature
        self.ModuleResetCommand = moduleresetcommand
        self.ModuleManualCommand = modulemanualcommand
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.ModuleState), str(self.ModuleManualStatus), str(self.TransformerWarnings), str(self.TransformerFaults), str(self.Frequency), str(self.ACVoltage), str(self.DCVoltage), str(self.Current), str(self.Power), str(self.TransformerUWindingTemperature), str(self.TransformerVWindingTemperature), str(self.TransformerWWindingTemperature), str(self.FilterTemperature), str(self.ModuleResetCommand), str(self.ModuleManualCommand)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.ModuleState), str(self.ModuleManualStatus), str(self.TransformerWarnings), str(self.TransformerFaults), str(self.Frequency), str(self.ACVoltage), str(self.DCVoltage), str(self.Current), str(self.Power), str(self.TransformerUWindingTemperature), str(self.TransformerVWindingTemperature), str(self.TransformerWWindingTemperature), str(self.FilterTemperature), str(self.ModuleResetCommand), str(self.ModuleManualCommand)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.ModuleState.IsValid() and self.ModuleManualStatus.IsValid() and self.TransformerWarnings.IsValid() and self.TransformerFaults.IsValid() and self.Frequency.IsValid() and self.ACVoltage.IsValid() and self.DCVoltage.IsValid() and self.Current.IsValid() and self.Power.IsValid() and self.TransformerUWindingTemperature.IsValid() and self.TransformerVWindingTemperature.IsValid() and self.TransformerWWindingTemperature.IsValid() and self.FilterTemperature.IsValid() and self.ModuleResetCommand.IsValid() and self.ModuleManualCommand.IsValid()


