""" Protocol level XCTypes formats definition, version 1.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/XCTypes/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

''' A discrete value. Discrete values are used to represent parameters that may
be in error or may not be installed, and to represent commands that may be omitted. '''
class Discrete(Enum):
    # Disabled/Off/Passive
    Off = 0
    # Enabled/On/Active
    On = 1
    # Error indicator
    Error = 2
    # Not available or not installed
    NotFitted = 3

class MonitoredStatus(Enum):
    # 0x1
    Warning = 1
    # 0x2
    Alarm = 2
    # 0x3: May also represent Not Fitted
    OK = 3

class OperationalStatus(Enum):
    # 0x0
    Offline = 0
    PendingOnline = 1
    Online = 2
    PendingOffline = 3
    # 0xf
    NotFitted = 15
    # 0xe
    Invalid = 14

class GensetStatus(Enum):
    # 0x0
    Offline = 0
    StartingDiesel = 1
    Online = 2
    StoppingDiesel = 3
    ReadyToStart = 4
    Tripped = 5
    RampingDownDiesel = 6
    StartingInverter = 7
    StoppingInverter = 8
    # 0xf
    NotFitted = 15
    # 0xe
    Invalid = 14

class ElectricPropulsionStatus(Enum):
    # 0x0
    Offline = 0
    PendingOnline = 1
    Running = 2
    PendingOffline = 3
    ReadyToStart = 4
    Tripped = 5
    # 0xf
    NotFitted = 15
    # 0xe
    Invalid = 14

class HouseLoadStatus(Enum):
    # 0x0
    Offline = 0
    StartingInGridMode = 1
    OnlineInGridMode = 2
    StoppingInGridMode = 3
    ReadyToStart = 4
    Tripped = 5
    StartingInShoreMode = 6
    OnlineInShoreMode = 7
    StoppingInShoreMode = 8
    # 0xf
    NotFitted = 15
    # 0xe
    Invalid = 14

class BatteryStringGroupStatus(Enum):
    # 0x0
    Offline = 0
    ConverterStarting = 1
    Online = 2
    ConverterStopping = 3
    ReadyToStart = 4
    Tripped = 5
    ESSStarting = 6
    ESSStopping = 7
    RampingDownCurrent = 8
    Standby = 9
    # 0xf
    NotFitted = 15
    # 0xe
    Invalid = 14

''' Function used in ISO11783 Names '''
class Function(Enum):
    # 0xc8: Non-XCI station
    Station = 200
    # Module controlling a waterjet
    WaterjetController = 201
    # Module controlling an engine
    EngineController = 202
    # External control interface
    ExternalControlInterface = 203
    # JETanchor control module
    JETanchor = 204
    # MECS ACI module
    AdvancedControlInterface = 205
    # Electrical system interface
    ElectricalSystemInterface = 206
    # System controlling Electric Machines, Inverters, AC-Isolators and other Electric Propulsion functions
    ElectricPowertrain = 207
    # System containing DC-Link and attached modules, such as Batteries, Shore Charging, etc
    HighVoltagePowerSystem = 208
    # Reports and controls alarms relating to the Electrical System 
    ElectricalSystemAlarmController = 209
    # 0xff: Invalid value used internally by software
    Invalid = 255

''' Represents the demanded gear and the current gear the transmission is
in. '''
class TransmissionGear(Enum):
    # The gear is temporarily unknown.
    Unknown = 0
    # The first or main reverse gear.
    Reverse = 1
    # The second reverse gear, if any.
    Reverse2 = 2
    # Transmission disengaged.
    Neutral = 3
    # The first or main drive gear.
    Drive = 4
    # The second drive gear, if any.
    Drive2 = 5
    # The transmission gear is invalid or inconsistent.
    Error = 6
    # No transmission gearbox is fitted.
    NotFitted = 7

''' Provides detail about the transmission interlocks currently present. '''
class ShiftDetail(Enum):
    # 0x0: The transmission is in the currently demanded position.
    Shifted = 0
    # 0x1: The requested shift is OK. The transmission is currently shifting.
    OK = 1
    # 0x20: The system has no transmission.
    NoGearbox = 32
    # The current transmission position is unknown.
    UnknownPosition = 33
    # The transmission has denied the change.
    Inhibited = 34
    # The engine is currently under local control and does not allow transmission changes.
    LocalControl = 35
    # The current throttle demands are unknown and cannot be checked.
    InvalidDemands = 36
    # An invalid transition such as from drive to reverse has been requested.
    InvalidTransition = 37
    # The throttle demand is too high.
    ThrottleHigh = 38
    # The requested gear is invalid.
    InvalidGear = 39
    # The external controller is not in control and cannot change the gearbox.
    NotInControl = 40
    # The current reverse demand is not zero - not implemented in AVX.
    NotZero = 41
    # The XCI is in local control and does not allow transmission changes - not implemented in AVX.
    Local = 42
    # The XCI is in local control and does not allow transmission changes - not implemented in AVX.
    ForcedLocal = 43
    # The XCI is in test mode and does not allow transmission changes - not implemented in AVX.
    Test = 44
    # The waterjet is under DPI control and does not allow transmission changes.
    OnDPI = 45
    # The waterjet is under ACP override control and does not allow transmission changes - not implemented in AVX.
    OnACP = 46
    # The waterjet is in backup mode and does not accept transmission changes from the remote system.
    InBackup = 47
    # 0x3f: Shifting is not allowed for some other reason.
    Denied = 63
    # 0x40: The current reason is unknown.
    Unknown = 64

''' Represents the direction of a shaft referenced to the waterjet. Coupled
with a shaft speed. '''
class ShaftDirection(Enum):
    # The sensor is not designed to detect shaft direction.
    Unknown = 0
    # The shaft is spinning in reverse. The waterjet is not developing thrust.
    Reverse = 1
    # The shaft is currently stopped. The corresponding shaft speed will be zero.
    Stopped = 2
    # The shaft is spinning in the forward direction. The waterjet may be developing thrust.
    Forward = 3
    # Reserved
    Error = 4
    # No sensor is fitted to this shaft.
    NotFitted = 5

''' Represents the source of a power supply. '''
class SupplySource(Enum):
    # The power source is unknown.
    Unknown = 0
    # The source is the A or primary input to this module.
    A = 1
    # The source is the B or secondary input to this module.
    B = 2
    # The source is from an internal feed derived from A and/or B.
    Feed = 3
    # Reserved for future use.
    Reserved1 = 4
    # Reserved for future use.
    Reserved2 = 5

''' Provides further detail about the transfer state over and above
the `Transfer OK` field. '''
class TransferDetail(Enum):
    # The gateway is currently in control
    InControl = 0
    # 0x10: The external controller demands match those of the currently in control module. The external controller may take control.
    Matched = 16
    # The external controller demands are for zero speed. The external controller may take control.
    AtZeroSpeed = 17
    # The external controller demands for heading and velocity match those of the vessel. The external controller may take control.
    MatchedHeadingAndVelocity = 18
    # 0x20: The external controller is not allowed to take control under any circumstances. External control may be configured off.
    Prohibited = 32
    # Control is currently changing from one module to another. Try again in 1 s.
    CurrentlyChanging = 33
    # More than one module claims to be in control. Wait 1 s for the problem to correct.
    CurrentlyInConflict = 34
    # Transfer cannot occur because one or more of the external demands is missing, in error, or otherwise invalid
    InvalidDemands = 35
    # The system is in backup. Exit backup before taking control
    InBackup = 36
    # The in control module is currently locked. Unlock it before transferring
    OtherIsLocked = 37
    # The current demands are not at zero speed, do not match the in control station, or are in some other way inappropriate for transfer.
    IncorrectDemands = 38
    # The reverse demand is not at zero speed.
    ReverseNonZero = 39
    # The throttle demand is too high for transfer.
    ThrottleHigh = 40
    # There is an alarm present blocking transfer.
    AlarmPresent = 41
    # 0x3f: Transfer is not allowed for some other reason
    Denied = 63
    # 0x40: The current transfer state is unknown. Wait 1 s.
    Unknown = 64

''' The severity of an alarm. '''
class AlarmSeverity(Enum):
    # 0x2: Internal alarm. Represents an early warning of a condition that may later be promoted to a audible alarm.
    Excursion = 2
    # 0x5: Shown but not sounded
    Caution = 5
    # 0x8: Shown and sounds for a short time
    Warning = 8
    # 0xb: Shows and keeps sounding
    Alarm = 11

''' Provides detail on the Advanced Control mode. '''
class AdvancedControlMode(Enum):
    # 0x1: The Advanced Controls are not in control.
    NotInControl = 1
    # 0x2: The Advanced Controls are controlling in velocity mode.
    VelocityMode = 2
    # 0x4: The Advanced Controls are controlling in station keeping mode.
    StationKeeping = 4
    # 0x5: The Advanced Controls are controlling in virtual anchor mode.
    VirtualAnchor = 5
    # 0xe: The Advanced Controls are controlling in vessel heading and velocity mode.
    VesselHeadingAndVelocity = 14
    # 0x11: The Advanced Controls are controlling in a zero thrust mode due to a limbo state on controller.
    VesselThrustLimbo = 17
    # 0xff: The Advanced Controls mode is unknown.
    Unknown = 255

''' Provides detail on the Advanced Control sensors. This is a binary word which can contain any of the following bits. '''
class SensorStatus(Enum):
    # 0x0: No flags set.
    _None = 0
    # 0x1: The Advanced Control has a sensor fault. It is not possible to control the vessel with JETanchor if a sensor fault has occurred. See the User Guide for the Control System for a full list of possible causes for the sensor fault.
    SensorFault = 1
    # 0x2: The Advanced Control sensor(s) have been degraded. JETanchor is available, but the system's performance is degraded due to low quality or erratic GPS or IMU data. See the User Guide for the Control System for a full list of causes for the sensor degraded.
    SensorDegraded = 2
    # 0x4: The Advanced Control sensor(s) are still trying to acquire lock.
    SensorAcquiringLock = 4

''' Provides detail on the Advanced Control. This is a binary word which can contain any of the following bits. '''
class ControlStatus(Enum):
    # 0x0: No flags set.
    _None = 0
    # 0x1: JETanchor is having difficulty holding the vessel within the alarm radius (heading, position or too much effort). See the User Guide for the Control System for a full explanation.
    CantHoldWarning = 1
    # 0x2: JETanchor cannot hold the vessel within the alarm radius (heading, position or too much effort). See the User Guide for the Control System for a full explanation. Interrogate the alarm system for more information on the axis that cannot hold.
    CantHoldAlarm = 2
    # 0x8: The Advanced Control has a control fault. The possible causes are: Missing module; System in backup; OR System in shutdown.
    ControlFault = 8

''' Provides further detail about the Advanced Control availability
over above the `Advanced Control OK` field. '''
class AdvancedControlDetail(Enum):
    # 0x0: The system is available for Advanced Control.
    AdvancedControlOK = 0
    # 0x1: A minimum of two operational Propulsion-Lines are required for Advanced Control.
    InsufficientPropulsionLinesAvailable = 1
    # 0x2: The system is in a state that prevents Advanced Control.
    ControlFault = 2
    # 0x3: The sensor data is incomplete or faulted.
    SensorFault = 3
    # 0x4: The system is already under DPI control.
    DPIActive = 4
    # 0x5: The system is already under autopilot control.
    APIActive = 5
    # 0xfe: Advanced Control is not allowed for some other reason
    Denied = 254
    # 0xff: The Advanced Control Detail is unknown.
    Unknown = 255

''' Electric Machine operating mode. '''
class ElectricMachineMode(Enum):
    # The electric machine operating mode is unknown
    Unknown = 0
    # The electric machine is off
    Off = 1
    # The electric machine is in RPM (PTI) mode
    RPM = 2
    # The electric machine is in Power (PTO) mode
    Power = 3
    # 0x7: An electric machine is not installed
    NotFitted = 7

''' Indicates what faults are currently present in the electrical system. '''
class ElectricalSystemFaultFlagID(Enum):
    ElectricControlSystemFault = 0
    BatteryConverterFault = 1
    BatteryConverterCommunications = 2
    BatteryConverterEmergencyStop = 3
    BatteryConverterLocalControl = 4
    BatteryConverterHighCurrent = 5
    BatteryConverterHighVoltage = 6
    BatteryConverterHighTemperatureWarning = 7
    BatteryConverterHighTemperature = 8
    BatteryConverterCooling = 9
    BatteryFault = 10
    BatteryControlSystemFault = 11
    BatteryCommunication = 12
    BatteryLocalControl = 13
    BatteryEmergencyStop = 14
    BatteryInterlocked = 15
    BatteryHighCurrentWarning = 16
    BatteryHighCurrent = 17
    BatteryLowVoltage = 18
    BatteryHighVoltage = 19
    BatteryHighTemperatureWarning = 20
    BatteryHighTemperature = 21
    BatteryLowTemperature = 22
    BatteryCooling = 23
    BatteryFireDetectionFault = 24
    BatteryFireDetected = 25
    BatteryGasDetectionFault = 26
    BatteryGasDetected = 27
    BatteryRoomDoorOpen = 28
    BatteryLowStateOfCharge = 29
    BusFault = 30
    BusHighVoltage = 31
    BusLowVoltage = 32
    Count = 33

''' Indicates what faults are currently present in an electric propulsion-line (electric machine and propulsion inverter). '''
class ElectricPropulsionFaultFlagID(Enum):
    ElectricPropulsionCooling = 0
    PropulsionInverterFault = 1
    PropulsionInverterCommunications = 2
    PropulsionInverterEmergencyStop = 3
    PropulsionInverterLocalControl = 4
    PropulsionInverterHighCurrent = 5
    PropulsionInverterHighVoltage = 6
    PropulsionInverterLowInputVoltage = 7
    PropulsionInverterPowerLimit = 8
    PropulsionInverterHighTemperatureWarning = 9
    PropulsionInverterHighTemperature = 10
    ElectricMachineFault = 11
    ElectricMachineTemperatureWarning = 12
    ElectricMachineTemperature = 13
    ElectricMachineACIsolatorOpen = 14
    Count = 15

''' Charge / discharge status for an energy storage or battery system. '''
class EnergyStorageSystemStatus(Enum):
    # The energy storage system status is unknown
    Unknown = 0
    # The energy storage system is not connected to the system
    Disconnected = 1
    # The energy storage system is discharging
    Discharging = 2
    # The energy storage system is charging from a vessel based power supply
    VesselCharging = 3
    # The energy storage system is charging from a shore based power supply
    ShoreCharging = 4
    # 0xf: An energy storage system is not installed
    NotFitted = 15

''' The vessel's overall power mode. This is intended to cover modes for all vessel types: Parallel, Series,
Electric-only, and ICE-only. '''
class VesselPowerMode(Enum):
    Diesel = 0
    Electric = 1
    Generation = 2
    Boost = 3
    Automatic = 4
    HybridGensetNominal = 5
    HybridGensetMaximum = 6
    # 0xe
    Failsafe = 14
    # 0xf
    Invalid = 15

''' The power mode of an individual propulsion line. Engaging modes indicate a transition is in progress. '''
class PropulsionLinePowerMode(Enum):
    Diesel = 0
    Electric = 1
    Generation = 2
    Boost = 3
    EngagingDiesel = 4
    EngagingElectric = 5
    EngagingGeneration = 6
    EngagingBoost = 7
    # 0xd
    EngagingFailsafe = 13
    # 0xe
    Failsafe = 14
    # 0xf
    Error = 15

''' The plug state of a shore charging inlet, also includes the plug's lock state. '''
class ShoreChargingPlugState(Enum):
    PlugNotConnected = 0
    PlugConnected = 1
    PlugConnectedAndLockInProgress = 2
    PlugConnectedAndLocked = 3
    # 0x7
    Invalid = 7

''' Indicates the fault state of a shore charging inlet. '''
class ShoreChargingFaultsFlagID(Enum):
    PlugFault = 0
    LockFault = 1
    EVSEFault = 2
    Count = 3

''' The charging state of a shore charging inlet. '''
class ShoreChargingChargeState(Enum):
    Idle = 0
    SignalToConnectPlug = 1
    ConnectedWithPermissionToCharge = 2
    ConnectedAwaitingPermissionToCharge = 3
    LockedAndStartCharging = 4
    LockedAndCharging = 5
    LockedAndChargingComplete = 6
    LockedAndStopCharging = 7
    SignalToRemovePlugAndChargingComplete = 8
    SignalToRemovePlugAndChargingStopped = 9
    ChargingFault = 10
    # 0xf
    Invalid = 15

''' Indicates the subsystem that the battery converter is attached to. As multiple subsystems can be
attached to each high voltage power system, the Subsystem field on the Electric Converter Parameter Group
should be used to identify the subsystem instance. '''
class ElectricConverterFunction(Enum):
    Propulsion = 0
    Battery = 1
    Genset = 2
    House = 3
    # 0xf
    Error = 15

''' Discrete battery charge levels, each correspond to a battery State of Charge range. '''
class BatteryChargeLevel(Enum):
    High = 0
    Medium = 1
    Low = 2
    # 0xf
    Invalid = 15

''' Indicates the status of a propulsion-line's shaft brake. '''
class ShaftBrakeStatus(Enum):
    Active = 0
    Inhibited = 1
    Failed = 2
    Inactive = 3
    # 0x6
    Error = 6
    # 0x7
    NotFitted = 7

class ElectricalSystemStartStopStatus(Enum):
    # 0x0
    _None = 0
    SwitchboardStartInitiated = 1
    GensetStartInitiated = 2
    GensetStartGensetWarmingUp = 3
    GensetStartGensetReadyToLoad = 4
    GensetStartGensetOnline = 5
    GensetStartHotelStarting = 6
    GensetStartHotelOnline = 7
    StopInProgress = 8
    SwitchboardStartBatteriesOnline = 9
    SwitchboardStartHotelStarting = 10
    SwitchboardStartHotelOnline = 11
    # 0xe
    Error = 14
    # 0xf
    NotFitted = 15

''' Indicates the power source currently providing energy to an electrical system. Also indicates the mode that
the source is operating in, e.g, an electrical system sourced by gensets can be in "Nominal" or "Maximum"
mode, which determines the amount of power provided by the gensets. '''
class ElectricalSystemPowerMode(Enum):
    Off = 0
    Electric = 1
    GensetNominal = 2
    GensetMaximum = 3
    DieselElectric = 4
    EngagingOff = 5
    EngagingElectric = 6
    EngagingGensetNominal = 7
    EngagingGensetMaximum = 8
    EngagingDieselElectric = 9
    # 0xe
    Invalid = 14
    # 0xf
    NotFitted = 15

''' Indicates the state of circuit breaker. '''
class BreakerState(Enum):
    # 0x0
    Open = 0
    Closed = 1
    Tripped = 2
    # 0x6
    Error = 6
    # 0x7
    NotFitted = 7


# Other stuff

'''*****************ADDRESS******************'''
class Address:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 247)

    class Values(Enum):
        # 0x0
        First = 0
        # 0xd0
        XCI1 = 208
        # 0xd1
        XCI2 = 209
        # 0xd2
        Station1 = 210
        # 0xd3
        Station2 = 211
        # 0xd4
        Waterjet1 = 212
        # 0xd5
        Waterjet2 = 213
        # 0xd6
        Engine1 = 214
        # 0xd7
        Engine2 = 215
        # 0xd9
        AdvancedController1 = 217
        # 0xdc
        Station3 = 220
        # 0xdd
        Station4 = 221
        # 0xde
        Station5 = 222
        # 0xdf
        Station6 = 223
        # 0xe0
        Waterjet3 = 224
        # 0xe1
        Waterjet4 = 225
        # 0xe2
        Waterjet5 = 226
        # 0xe3
        Waterjet6 = 227
        # 0xe4
        Engine3 = 228
        # 0xe5
        Engine4 = 229
        # 0xe6
        Engine5 = 230
        # 0xe7
        Engine6 = 231
        # 0xe8
        ElectricalSystemInterface1 = 232
        # 0xe9
        ElectricalSystemInterface2 = 233
        # 0xea
        ElectricPowertrain1 = 234
        # 0xeb
        ElectricPowertrain2 = 235
        # 0xec
        HighVoltagePowerSystem1 = 236
        # 0xee
        ElectricalSystemAlarmController = 238
        # 0xf2
        ElectricPowertrain3 = 242
        # 0xf3
        ElectricPowertrain4 = 243
        # 0xf4
        ElectricPowertrain5 = 244
        # 0xf5
        ElectricPowertrain6 = 245
        # 0xf6
        HighVoltagePowerSystem2 = 246
        # 0xf7
        LastAssigned = 247
        # 0xf8
        Reserved = 248
        # 0xf9
        OffBoardDiagnosticTool1 = 249
        # 0xfa
        OffBoardDiagnosticTool2 = 250
        # 0xfb
        OffBoardDataLogger = 251
        # 0xfc
        Experimental = 252
        # 0xfd
        OEM = 253
        # 0xfe: May be used by modules that have not yet acquired an address.
        Null = 254
        # 0xff: The global broadcast address.
        Global = 255

    Minimum = 0
    Maximum = 247
    NominalMinimum = 0
    NominalMaximum = 247
    Span = 247
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PERCENTAGE******************'''
""" Represents the percentage of an attribute. """
class Percentage:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 50000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 50000
    NominalMinimum = 0
    NominalMaximum = 50000
    Span = 50000
    Offset = -25000
    Scale = 250
    ScaleMul = 250 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORTISH******************'''
""" Represents the percentage (10 bit) of an attribute. """
class PercentageShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 1000)

    class Values(Enum):
        # 0x3ff
        NotFitted = 1023
        # 0x3fe
        Error = 1022

    Minimum = 0
    Maximum = 1000
    NominalMinimum = 0
    NominalMaximum = 1000
    Span = 1000
    Offset = -500
    Scale = 5
    ScaleMul = 5 
    ScaleDiv = 1

'''*****************PERCENTAGE, SINGLE SIDED******************'''
""" Represents the percentage (single sided) of an attribute. """
class PercentageSingleSided:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 50000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 50000
    NominalMinimum = 0
    NominalMaximum = 50000
    Span = 50000
    Offset = 0
    Scale = 500
    ScaleMul = 500 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORT******************'''
class PercentageShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 250)

    class Values(Enum):
        # 0xff
        NotFitted = 255
        # 0xfe
        Error = 254

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TEMPERATURE******************'''
""" Temperature with range -40 to 210 """
class Temperature:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 250)

    class Values(Enum):
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = -40
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TEMPERATURE, FINE******************'''
""" High resolution temperature with range -40.00 to 210.00°C """
class TemperatureFine:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 25000)

    class Values(Enum):
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 25000
    NominalMinimum = 0
    NominalMaximum = 25000
    Span = 25000
    Offset = -4000
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************PRESSURE******************'''
""" An absolute pressure. """
class Pressure:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 250)

    class Values(Enum):
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************RPM******************'''
""" Rotational velocity in revolutions per minute. Ranges from 0 to 8031.875 """
class RPM:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64255)

    class Values(Enum):
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 64255
    NominalMinimum = 0
    NominalMaximum = 64255
    Span = 64255
    Offset = 0
    Scale = 8
    ScaleMul = 8 
    ScaleDiv = 1

'''*****************RPM, BIPOLAR******************'''
""" Rotational velocity in revolutions per minute. Ranges from -8032 to 8032 """
class RPMBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64256)

    class Values(Enum):
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 64256
    NominalMinimum = 0
    NominalMaximum = 64256
    Span = 64256
    Offset = -32128
    Scale = 4
    ScaleMul = 4 
    ScaleDiv = 1

'''*****************VOLTAGE******************'''
""" DC voltage. Ranges from 0 to 3212.75 V with 50 mV resolution. """
class Voltage:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64255)

    class Values(Enum):
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 64255
    NominalMinimum = 0
    NominalMaximum = 64255
    Span = 64255
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************VOLTAGE, LOW******************'''
""" DC voltage. Ranges from 0 to 321.275 V with 5 mV resolution. """
class VoltageLow:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64255)

    class Values(Enum):
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 64255
    NominalMinimum = 0
    NominalMaximum = 64255
    Span = 64255
    Offset = 0
    Scale = 200
    ScaleMul = 200 
    ScaleDiv = 1

'''*****************VOLTAGE, SHORTISH******************'''
""" DC voltage. Ranges from 0 to 4090 V with 1V resolution. """
class VoltageShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4090)

    class Values(Enum):
        # 0xffe
        Error = 4094
        # 0xfff
        NotFitted = 4095

    Minimum = 0
    Maximum = 4090
    NominalMinimum = 0
    NominalMaximum = 4090
    Span = 4090
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CURRENT, BIPOLAR******************'''
""" Current from -32.5 A to 32.5 A with 1 mA resolution. """
class CurrentBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32500 <= self.Value <= 32500)

    class Values(Enum):
        # 0x7ffe
        Error = 32766
        # 0x7fff
        NotFitted = 32767

    Minimum = -32500
    Maximum = 32500
    NominalMinimum = -32500
    NominalMaximum = 32500
    Span = 65000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************CURRENT, BIPOLAR, ULTRA HIGH******************'''
""" Current from -32500 to +32500 Amp (+/-32.5kA) with single-Amp resolution.
This is designed for high power applications like Electric charging. """
class CurrentBipolarUltraHigh:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32500 <= self.Value <= 32500)

    class Values(Enum):
        # 0x7ffe
        Error = 32766
        # 0x7fff
        NotFitted = 32767

    Minimum = -32500
    Maximum = 32500
    NominalMinimum = -32500
    NominalMaximum = 32500
    Span = 65000
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CURRENT, BIPOLAR, VERY HIGH, SHORTISH******************'''
""" Current from -8184 to +8184 Amp (+/-8.184kA) with single-Amp resolution.
This is designed for high power applications like Electric charging. """
class CurrentBipolarVeryHighShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-8184 <= self.Value <= 8184)

    class Values(Enum):
        # 0x1ffe
        Error = 8190
        # 0x1fff
        NotFitted = 8191

    Minimum = -8184
    Maximum = 8184
    NominalMinimum = -8184
    NominalMaximum = 8184
    Span = 16368
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************FREQUENCY, SHORT******************'''
class FrequencyShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 250)

    class Values(Enum):
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VELOCITY******************'''
""" Velocity. The number is signed and if value is unknown then the value will be set to 32768. """
class Velocity:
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
        Unknown = 65535
        # 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = -32767
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************HEADING******************'''
""" Heading. """
class Heading:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 35999)

    class Values(Enum):
        # 0xffff
        Unknown = 65535
        # 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 65535

    Minimum = 0
    Maximum = 35999
    NominalMinimum = 0
    NominalMaximum = 35999
    Span = 35999
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************RATE OF TURN******************'''
""" Rate of turn in degrees per second.
The number is signed and if the rate of turn exceeds full scale then the value will saturate to +/-62.58005. """
class RateOfTurn:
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
        Unknown = 65535
        # 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = -32767
    Scale = 1
    ScaleMul = 20000000 
    ScaleDiv = 38197

'''*****************MAXIMUM RATE OF TURN******************'''
""" Maximum Rate Of Turn in degrees per second.
The Maximum Rate Of Turn is limited between 0.25 deg/s and 63.5 deg/s. To have a Maximum Rate of Turn outside these limits use the value Unlimited. """
class MaximumRateOfTurn:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 254)

    class Values(Enum):
        # 0x0: No maximum rate of turn will be applied. The rate of turn will be unlimited
        Unlimited = 0
        # 0xff: No maximum rate of turn will be applied. The rate of turn will be unlimited
        Error = 255

    Minimum = 1
    Maximum = 254
    NominalMinimum = 1
    NominalMaximum = 254
    Span = 253
    Offset = 0
    Scale = 4
    ScaleMul = 4 
    ScaleDiv = 1

'''*****************MAXIMUM ACCELERATION******************'''
""" Maximum Acceleration in m/s2. The Maximum Acceleration applies to both acceleration and deceleration of the vessel.
The Maximum Acceleration is limited between 0.25 m/s2 and 12.5 m/s2. To have a Maximum Acceleration outside these limits use the value Unlimited.
12.5 m/s2 gives a 0-100 kph time of 2.22 s. A Bugatti Veyron does this in 2.5 s. """
class MaximumAcceleration:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (5 <= self.Value <= 250)

    class Values(Enum):
        # 0x0: No maximum acceleration will be applied. The acceleration will be unlimited
        Unlimited = 0
        # 0xff: No maximum acceleration will be applied. The acceleration will be unlimited
        Error = 255

    Minimum = 5
    Maximum = 250
    NominalMinimum = 5
    NominalMaximum = 250
    Span = 245
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************LATITUDE DEGREES******************'''
""" Latitude degrees. """
class LatitudeDegrees:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 180)

    class Values(Enum):
        # 0xff
        Unknown = 255
        # 0xff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 255

    Minimum = 0
    Maximum = 180
    NominalMinimum = 0
    NominalMaximum = 180
    Span = 180
    Offset = -90
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************LONGITUDE DEGREES******************'''
""" Longitude degrees. """
class LongitudeDegrees:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 360)

    class Values(Enum):
        # 0xffff
        Unknown = 65535
        # 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 65535

    Minimum = 0
    Maximum = 360
    NominalMinimum = 0
    NominalMaximum = 360
    Span = 360
    Offset = -180
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************FRACTION OF A DEGREE******************'''
""" Fraction term for both latitude and longitude. """
class FractionOfADegree:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967290)

    class Values(Enum):
        # 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 4294967295

    Minimum = 0
    Maximum = 4294967290
    NominalMinimum = 0
    NominalMaximum = 4294967290
    Span = 4294967290
    Offset = -2147483645
    Scale = 2147483645
    ScaleMul = 2147483645 
    ScaleDiv = 1

'''*****************LATITUDE******************'''
""" Latitude in standard J1939 format. From -210.0 deg (SOUTH) to 211.1008122 deg (NORTH). """
class Latitude:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4211008122)

    class Values(Enum):
        # 0xffffffff
        Unknown = 4294967295
        # 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 4294967295

    Minimum = 0
    Maximum = 4211008122
    NominalMinimum = 0
    NominalMaximum = 4211008122
    Span = 4211008122
    Offset = -2100000000
    Scale = 10000000
    ScaleMul = 10000000 
    ScaleDiv = 1

'''*****************LONGITUDE******************'''
""" Longitude in standard J1939 format. From -210.0 deg (WEST) to 211.1008122 deg (EAST). """
class Longitude:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4211008122)

    class Values(Enum):
        # 0xffffffff
        Unknown = 4294967295
        # 0xffffffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 4294967295

    Minimum = 0
    Maximum = 4211008122
    NominalMinimum = 0
    NominalMaximum = 4211008122
    Span = 4211008122
    Offset = -2100000000
    Scale = 10000000
    ScaleMul = 10000000 
    ScaleDiv = 1

'''*****************SATELLITES******************'''
""" Number of satellites. """
class Satellites:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 250)

    class Values(Enum):
        # 0xff
        Unknown = 255
        # 0xff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 255

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************HDOP******************'''
""" Horizontal dilution of precision. """
class HDOP:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 250)

    class Values(Enum):
        # 0xff
        Unknown = 255
        # 0xff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 255

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************ERROR, DISTANCE******************'''
""" Represents the Advanced Control loop controller error for Surge and Sway (in mm): -32.767 - +32.767 m.
NOTE: Known as 'Error' in bA / MECS - renamed in AVX to avoid a name clash. """
class ErrorDistance:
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
        Unknown = 65535
        # 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 65535
        # 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
        NotFitted = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = -32767
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ERROR, ANGULAR******************'''
""" Represents the Advanced Control loop controller error for Yaw (in 0.1 mrad): -3.2767 - +3.2767 rad.
NOTE: Known as 'Error' in bA / MECS - renamed in AVX to avoid a name clash. """
class ErrorAngular:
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
        Unknown = 65535
        # 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
        Error = 65535
        # 0xffff: Not used - only here for alignment with standard HJ and AVX Types.
        NotFitted = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = -32767
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************ALARM CODE******************'''
""" The unique code of an alarm.
This code is globally unique. Any module that sends an alarm of this code has the same type of internal fault. """
class AlarmCode:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64255)

    Minimum = 0
    Maximum = 64255
    NominalMinimum = 0
    NominalMaximum = 64255
    Span = 64255
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ALARM SUBCODE******************'''
""" The alarm code specific sub code. Provides detail about the fault or alarm. """
class AlarmSubcode:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64255)

    Minimum = 0
    Maximum = 64255
    NominalMinimum = 0
    NominalMaximum = 64255
    Span = 64255
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ALARM ORIGIN******************'''
""" The original source of this alarm.
In some situations a module may report a fault that originates from a different module. The alarm generating module may use this
field to distinguish between multiple original modules.
Note that this field may not correspond to a J1939 address. """
class AlarmOrigin:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 251)

    class Values(Enum):
        # 0xff: May be used to indicate that this alarm originates from the source module
        NotApplicable = 255

    Minimum = 0
    Maximum = 251
    NominalMinimum = 0
    NominalMaximum = 251
    Span = 251
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ERROR CODE******************'''
""" The unique code of the error; identifies the error or fault reason.
The encoding of the Error Code is defined by the implementation. """
class ErrorCode:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65535)

    Minimum = 0
    Maximum = 65535
    NominalMinimum = 0
    NominalMaximum = 65535
    Span = 65535
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ERROR SUBCODE******************'''
""" The Error Subcode identifies the location, i.e., the specific component instance to which the error pertains.
The encoding of the Error Subcode is defined by the implementation. """
class ErrorSubcode:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65535)

    Minimum = 0
    Maximum = 65535
    NominalMinimum = 0
    NominalMaximum = 65535
    Span = 65535
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************POWER, BIPOLAR******************'''
""" Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution. """
class PowerBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65500)

    class Values(Enum):
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = -32750
    ScaleMul = 1 
    ScaleDiv = 1000

'''*****************ENERGY******************'''
""" Energy from 0 to 65000 kWh with 1 kWh resolution. """
class Energy:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65000)

    class Values(Enum):
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 65000
    NominalMinimum = 0
    NominalMaximum = 65000
    Span = 65000
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ENERGY, SHORTISH******************'''
""" Energy from 0 to 8000 kWh with 0.5 kWh resolution. """
class EnergyShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 16000)

    class Values(Enum):
        # 0x3ffe
        Error = 16382
        # 0x3fff
        NotFitted = 16383

    Minimum = 0
    Maximum = 16000
    NominalMinimum = 0
    NominalMaximum = 16000
    Span = 16000
    Offset = 0
    Scale = 2
    ScaleMul = 2 
    ScaleDiv = 1

'''*****************CONTROL STATION******************'''
""" The control station location. """
class ControlStation:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 6)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0x7
        Error = 7

    Minimum = 1
    Maximum = 6
    NominalMinimum = 1
    NominalMaximum = 6
    Span = 5
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************OPERATOR POSITION******************'''
""" The operator position location within the control station. """
class OperatorPosition:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 4)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0x7
        Error = 7

    Minimum = 1
    Maximum = 4
    NominalMinimum = 1
    NominalMaximum = 4
    Span = 3
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CONTROL SET******************'''
""" The control set instance within the operator position. """
class ControlSet:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 4)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0x7
        Error = 7

    Minimum = 1
    Maximum = 4
    NominalMinimum = 1
    NominalMaximum = 4
    Span = 3
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PROPULSION INVERTER******************'''
""" The propulsion inverter instance within the electric propulsion line. """
class PropulsionInverter:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 14)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0xf
        Error = 15

    Minimum = 1
    Maximum = 14
    NominalMinimum = 1
    NominalMaximum = 14
    Span = 13
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************GENSET******************'''
""" The genset instance within the high voltage power system. """
class Genset:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 14)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0xf
        Error = 15

    Minimum = 1
    Maximum = 14
    NominalMinimum = 1
    NominalMaximum = 14
    Span = 13
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************BATTERY STRING GROUP******************'''
""" The battery string group instance within the high voltage electrical system. A string group consists
of a DC/DC converter, plus one or more battery strings. """
class BatteryStringGroup:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 30)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0x1f
        Error = 31

    Minimum = 1
    Maximum = 30
    NominalMinimum = 1
    NominalMaximum = 30
    Span = 29
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************BATTERY STRING******************'''
""" The battery string instance within the high voltage electrical system. """
class BatteryString:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 254)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0xff
        Error = 255

    Minimum = 1
    Maximum = 254
    NominalMinimum = 1
    NominalMaximum = 254
    Span = 253
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************BATTERY STACK******************'''
""" The battery stack instance within the battery system. A battery stack consists of one
or more modules physically stacked together. """
class BatteryStack:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 254)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0xff
        Error = 255

    Minimum = 1
    Maximum = 254
    NominalMinimum = 1
    NominalMaximum = 254
    Span = 253
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ELECTRIC CONVERTER******************'''
""" Each converter instance is identified by the combination of the Function + Subsystem + Converter fields.
Each converter instance within a subsystem is enumerated from 1 to N. """
class ElectricConverter:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 14)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0xf
        Error = 15

    Minimum = 1
    Maximum = 14
    NominalMinimum = 1
    NominalMaximum = 14
    Span = 13
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************SHORE CHARGING INLET******************'''
""" The shore charging inlet instance within the high voltage electrical system. """
class ShoreChargingInlet:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 14)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0xf
        Error = 15

    Minimum = 1
    Maximum = 14
    NominalMinimum = 1
    NominalMaximum = 14
    Span = 13
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************HOUSE LOAD******************'''
""" The house load instance within the high voltage electrical system. """
class HouseLoad:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 14)

    class Values(Enum):
        # 0x0
        Unknown = 0
        # 0xf
        Error = 15

    Minimum = 1
    Maximum = 14
    NominalMinimum = 1
    NominalMaximum = 14
    Span = 13
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************COUNT******************'''
""" Generic count """
class Count:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 254)

    class Values(Enum):
        # 0xff
        Error = 255

    Minimum = 0
    Maximum = 254
    NominalMinimum = 0
    NominalMaximum = 254
    Span = 254
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************RANGE, DISTANCE******************'''
""" Distance from 0 to 6,550km with 100m resolution. """
class RangeDistance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65500)

    class Values(Enum):
        # 0xfffd
        Unlimited = 65533
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************RANGE, TIME******************'''
""" Time from 0 to 6,550 minutes (~4.5 days) with 6 second (0.1 minute) resolution. """
class RangeTime:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65500)

    class Values(Enum):
        # 0xfffd
        Unlimited = 65533
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 6

'''*****************TORQUE, BIPOLAR******************'''
""" Power from -32500 to 32500 Newton-metres (+/-32.5kN m) with 1N m resolution. """
class TorqueBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32500 <= self.Value <= 32500)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32500
    Maximum = 32500
    NominalMinimum = -32500
    NominalMaximum = 32500
    Span = 65000
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME INTERVAL, SHORT******************'''
""" Time interval from 0 to 250 s with second resolution. Values higher than 250 seconds can be represented by Out of Range High """
class TimeIntervalShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 250)

    class Values(Enum):
        # 0xfd
        OutOfRangeHigh = 253
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME INTERVAL, COARSE******************'''
""" Time interval from 0 to 7.5 days with 10 second resolution """
class TimeIntervalCoarse:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65500)

    class Values(Enum):
        # 0xfffd
        OutOfRangeHigh = 65533
        # 0xfffe
        Error = 65534
        # 0xffff
        NotFitted = 65535

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 10

'''*****************MONITORED TEMPERATURE******************'''
class MonitoredTemperature:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredTemperature.NotFitted = MonitoredTemperature(Temperature.Values.NotFitted, MonitoredStatus.OK)

'''*****************MONITORED TEMPERATURE, FINE******************'''
class MonitoredTemperatureFine:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredTemperatureFine.NotFitted = MonitoredTemperatureFine(TemperatureFine.Values.NotFitted, MonitoredStatus.OK)

'''*****************MONITORED PERCENTAGE, SHORT******************'''
class MonitoredPercentageShort:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredPercentageShort.NotFitted = MonitoredPercentageShort(PercentageShort.Values.NotFitted, MonitoredStatus.OK)

'''*****************MONITORED VOLTAGE, SHORTISH******************'''
class MonitoredVoltageShortish:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredVoltageShortish.NotFitted = MonitoredVoltageShortish(VoltageShortish.Values.NotFitted, MonitoredStatus.OK)

'''*****************MONITORED VOLTAGE, LOW******************'''
class MonitoredVoltageLow:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredVoltageLow.NotFitted = MonitoredVoltageLow(VoltageLow.Values.NotFitted, MonitoredStatus.OK)

'''*****************MONITORED CURRENT, BIPOLAR, VERY HIGH, SHORTISH******************'''
class MonitoredCurrentBipolarVeryHighShortish:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredCurrentBipolarVeryHighShortish.NotFitted = MonitoredCurrentBipolarVeryHighShortish(CurrentBipolarVeryHighShortish.Values.NotFitted, MonitoredStatus.OK)

'''*****************MONITORED POWER, BIPOLAR******************'''
class MonitoredPowerBipolar:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredPowerBipolar.NotFitted = MonitoredPowerBipolar(PowerBipolar.Values.NotFitted, MonitoredStatus.OK)

'''*****************MONITORED FREQUENCY, SHORT******************'''
class MonitoredFrequencyShort:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredFrequencyShort.NotFitted = MonitoredFrequencyShort(FrequencyShort.Values.NotFitted, MonitoredStatus.OK)

'''*****************MONITORED TORQUE, BIPOLAR******************'''
class MonitoredTorqueBipolar:
    def __init__(self, value, status):
        self.Value = value
        self.Status = status
    
    def __str__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def __repr__(self):
        return ', '.join([str(self.Value), str(self.Status)])
    
    def IsValid(self):
        return self.Value.IsValid() and self.Status.IsValid()

MonitoredTorqueBipolar.NotFitted = MonitoredTorqueBipolar(TorqueBipolar.Values.NotFitted, MonitoredStatus.OK)

