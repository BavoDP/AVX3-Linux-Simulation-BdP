""" Protocol level HJTypes formats definition, version 1.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/HJTypes/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

''' Boot message '''
class BootMessageID(Enum):
    # 0x0: DEPRECATED - Uses old 48-bit GUIDs - use new 'Find Nodes' with 32-bit GUIDs instead
    DEPRECATEDCommandFindNodes = 0
    # 0x1: DEPRECATED - Uses old 48-bit GUIDs - use new 'Find Nodes' with 32-bit GUIDs instead
    DEPRECATEDResponseNode = 1
    # 0x2
    CommandSelect = 2
    # 0x3
    ResponseSelected = 3
    # 0x4
    CommandStartWrite = 4
    # 0x5
    ResponseStarted = 5
    # 0x6
    CommandWrite = 6
    # 0x7
    ResponseWrittenUNUSED = 7
    # 0x8
    CommandGetCRC = 8
    # 0x9
    ResponseCRC = 9
    # 0xa
    CommandGo = 10
    # 0xb
    ResponseDone = 11
    # 0xc
    CommandExit = 12
    # 0xd
    ResponseExiting = 13
    # 0xe
    CommandDeselect = 14
    # 0xf
    ResponseDeselected = 15
    # 0x10
    CommandPingBoot = 16
    # 0x11
    ResponseBootPong = 17
    # 0x12
    CommandGetBootStatus = 18
    # 0x13
    ResponseBootStatus = 19
    # 0x14
    CommandFindNodes = 20
    # 0x15
    ResponseNodeFound = 21
    # 0x1a
    CommandGetPackageVersion = 26
    # 0x1b
    ResponsePackageVersion = 27
    # 0x1c
    CommandGetAppVersion = 28
    # 0x1d
    ResponseAppVersion = 29
    # 0x1e
    CommandGetBootVersion = 30
    # 0x1f
    ResponseBootVersion = 31
    # 0x20
    CommandUnlockReset = 32
    # 0x21
    ResponseUnlockedUNUSED = 33
    # 0x22
    CommandResetProcessor = 34
    # 0x23
    ResponseResetUNUSED = 35

''' Codes for special warm-reset instructions from App => Boot-Loader.
Format is effectively IIII~IIII
Where IIII = Instruction Code.
The NOT-check-nybble limits the number of these to a maximum of 16. '''
class BootInstructionCode(Enum):
    # 0xf
    NoOp = 15
    # 0x1e
    WritePin = 30

''' Specifies a Node F/W type AND its current H/W-S/W interface for the
HJ-Generic Product Family.
Whenever a H/W change is made that is incompatible with existing S/W a new
number is allocated.
There is no partitioning of this number space into Node types - you just
allocate the next available number. '''
class EnvironmentDescriptor(Enum):
    # 0x0: An invalid value
    Invalid = 0
    # 0x1
    E1_F3DiscoveryF303 = 1
    # 0x2
    E2_F4DiscoveryF407 = 2
    # 0x3
    E3_PLEmainF303 = 3
    # 0x4
    E4_PLEmainF303_v1 = 4
    # 0x5
    E5_DMIUmainF405 = 5
    # 0x6
    E6_DMIUmainF405_v1 = 6
    # 0x7
    E7_DMIUsecF303 = 7
    # 0x8
    E8_DMIUsecF303_v1 = 8
    # 0x9
    E9_PLEmainF405 = 9
    # 0xa
    E10_PLEmainF405_v2 = 10
    # 0xb
    E11_PLEethF469 = 11
    # 0xc
    E12_PLEethF469_v2 = 12
    # 0xd
    E13_ESCUmainF303 = 13
    # 0xe
    E14_ESCUethF469 = 14
    # 0xffff: Probably unprogrammed Flash
    Unknown = 65535

''' Associates an application name with an ID for the HJ-Generic Product Family.
Applications are specific to a Unit Micro but can support multiple
EnvironmentDescriptors. '''
class AppType(Enum):
    # 0x0: An invalid value
    Invalid = 0
    # 0x1
    F3DiscoveryBootloader = 1
    # 0x2
    F4DiscoveryBootloader = 2
    # 0x3: Part No. 327337 (F3) or 327339 (F4)
    PLEmainBootloader = 3
    # 0x4: Part No. 327336 (F3) or 327343 (F4)
    PLEmainHWV = 4
    # 0x5: Part No. 327338 (F3) or 327341 (F4)
    PropulsionLineEmulator = 5
    # 0x6: Part No. 348121
    DMIUmainBootloader = 6
    # 0x7: Part No. 348122
    DMIUsecBootloader = 7
    # 0x8: Part No. 348120
    DMIUApplicationFirmware = 8
    # 0x9: Part No. 327340
    PLEethBootloader = 9
    # 0xa: Part No. 327345
    PLEethHWV = 10
    # 0xb: Part No. 327342
    PLEEthernetExtension = 11
    # 0xc: Part No. TBA
    DMIUmainHWV = 12
    # 0xd: Part No. TBA
    DMIUsecHWV = 13
    # 0xe: Part No. TBA
    ESCUControlNode = 14
    # 0xf: Part No. TBA
    ESCUBusGuardianNode = 15
    # 0x10: Part No. TBA
    ESCUmainHWV = 16
    # 0x11: Part No. TBA
    ESCUethHWV = 17
    # 0xfe
    Experiment = 254
    # 0xffff: Probably unprogrammed Flash
    Unknown = 65535

''' Associates a Unit Type name with an ID for the HJ-Generic Product Family. '''
class UnitType(Enum):
    # 0x0: An invalid value
    Invalid = 0
    # 0x1
    PLE = 1
    # 0x2
    DMIU = 2
    # 0x3
    ESCU = 3
    # 0xff: Probably unprogrammed Flash
    Unknown = 255

''' Version Stages. '''
class VersionStage(Enum):
    # 0x0: Release - Final Release and stable (never changes). Preferred deployment to customers.
    Release = 0
    # 0x1: Release Candidate - Intended Release and quite stable. Allows bug-fixes but doesn't allow additional features or changes to the interface. Permitted but not recommended deployment to customers.
    ReleaseCandidate = 1
    # 0x2: Beta - Frozen and somewhat stable. Allows bug-fixes but doesn't allow additional features or changes to the interface. Permitted but not recommended deployment to customers
    Beta = 2
    # 0x3: In Development - Most volatile and unstable. Allows any change to occur. Must not be deployed to external customers.
    InDevelopment = 3

''' Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect
Parameter Number) in SAE-J1939. '''
class DiagnosticCode(Enum):
    # 0x0
    _None = 0
    # 0x1
    HJFirstSPN = 1
    # 0xb000
    FirstElectricalSystemDiagnosticCode = 45056
    # 0xb0ff
    LastElectricalSystemDiagnosticCode = 45311
    # 0xffff
    Invalid = 65535

''' Error Code - Identifies the status of a diagnostic entry. Analogous to FMI
(Failure Mode Indicator) in SAE-J1939. '''
class FailureCode(Enum):
    NoFailure = 0
    Failure = 1
    AboveHighThresholdFailure = 2
    BelowLowThresholdFailure = 3
    LostFunctionalityFailure = 4
    LostRedundancyFailure = 5
    NeverRedundantFailure = 6
    NeverFunctionalFailure = 7
    # 0xf
    NotAvailable = 15

''' Non-volatile file-system directory names. This is the base type that all specific
systems should emulate to define their specific list of directories. '''
class DirectoryID(Enum):
    # 0x0
    Root = 0
    # 0xf
    Last = 15

''' Types of processor resets that can occur. '''
class ResetType(Enum):
    # 0x0: Cause of Reset could not be determined
    Unknown = 0
    # Started up normally from cold
    Normal = 1
    # The watchdog fired
    Watchdog = 2
    # The power browned out
    Brownout = 3
    # Software forced a reset
    SoftwareReset = 4
    # Entering a Low-Power Mode (e.g. Standby; Stop) triggered a reset
    LowPowerManagement = 5
    # The RESET pin of the device triggered a reset
    ResetPin = 6
    # The device reset was triggered by an on-chip temperature sensor
    OverTemperature = 7
    # 0x10: Cause a Software Reset with a longer than normal boot time-out. '16' makes '@' when added to 0x30.
    ToBoot = 16
    # 0x11: First uP Exception reset - start at 0x11 ('A' when added to 0x30)
    HardFault = 17
    # Access Violation error - may be Data or Instruction
    MemManageFault = 18
    # Bus error - may be due to Instruction Fetch, Vector Table Load, or Data Access
    BusFault = 19
    # Undefined Instruction error
    UsageFault = 20
    SoftwareInterrupt = 21
    NonMaskableInterrupt = 22
    # 0x20: The application aborted abnormally - i.e. due to a failed Trace::Assert(). '32' makes 'P' when added to 0x30.
    ProgramAbort = 32
    # 0xff
    Invalid = 255

''' Defines a group of products such as a Control System.
Used to indicate how to interpret other Identity elements (such as
HWDescriptor and ApplicationID). '''
class ProductFamily(Enum):
    # 0x0: An invalid value
    Invalid = 0
    blueArrow = 1
    bA2 = 2
    AVX3 = 3
    # 0xfe
    HJGeneric = 254
    # 0xff: Probably un-programmed Flash
    Unknown = 255

''' Describes the type of target processor.
Used to check software compatibility with the actual platform. '''
class uPType(Enum):
    # 0x0: An invalid value
    Invalid = 0
    STM32F10x = 1
    STM32F2xx = 2
    OMAP3 = 3
    imx6 = 4
    # 0x3f
    STM32F3xx = 63
    # 0x4f
    STM32F4xx = 79
    # 0xff: Probably un-programmed Flash
    Unknown = 255

class LabelType(Enum):
    # 0x0
    Invalid = 0
    IdentityUnitPartNumber = 1
    IdentityUnitSerialNumber = 2
    IdentityUnitRevision = 3
    IdentitySubAssemblyPartNumber = 4
    IdentitySubAssemblySerialNumber = 5
    IdentitySubAssemblyRevision = 6

''' Defines the 'maturity' of a produced Unit.
Used to indicate if a Unit is OK to go on a real live vessel and actively
participate in vessel control.
Values were chosen so that 'OK' is around mid-range, and are designed as [nybble][~nybble].
This may or may not prove to be a useful convention to continue with. Feel free to abandon it if it becomes a pain. '''
class UnitMaturity(Enum):
    # 0x0
    Invalid = 0
    # 0xf
    Virgin = 15
    # 0x69
    ReturnedFromField = 105
    # 0x87: Good to go out in the big wide world!.
    FieldReady = 135
    # 0xff: Probably unprogrammed Flash
    Unknown = 255

''' State of a button '''
class ButtonState(Enum):
    # 0x0
    IsUnknown = 0
    IsUp = 1
    IsPressed = 2
    IsHeld = 3
    IsStuck = 4
    # 0x7
    IsNotFitted = 7

''' Event caused by interpretation of received ButtonStates '''
class ButtonEvent(Enum):
    # 0x0: The Button state did not change since last time
    _None = 0
    # The Button state just changed to Is Pressed
    Pressed = 1
    # The Button state just changed to Is Held
    Held = 2
    # The Button state just changed to Is Stuck
    Stuck = 3
    # The Button state just changed to Is Up from Is Pressed
    ShortPress = 4
    # The Button state just changed to Is Up from Is Held
    LongPress = 5
    # The Button state just changed to Is Up from Is Stuck
    Unstuck = 6
    # The Button state just changed to NotFitted
    Invalid = 7

''' The language used when displaying information to the user. '''
class LanguageCode(Enum):
    # 0x0
    English = 0

class VesselImage(Enum):
    GenericFlatBow = 0
    GenericPointyBow = 1
    # 0x3f
    Unknown = 63

''' State of an LED '''
class LEDState(Enum):
    # 0x0
    Off = 0
    On = 1

''' State of a basic switch '''
class SwitchState(Enum):
    # 0x0
    Invalid = 0
    Open = 1
    Closed = 2
    NotFitted = 3

''' The PCU system shall allow each Aux. relay and Throttle Idle Switch to enable different functions. '''
class RelayFunction(Enum):
    # 0x0: Relay switch can be set to closed to enable a 24V 100mA power supply for engine related features.
    Output24V = 0
    # Relay switch can be set to indicate when the trim tabs should be parked.
    TrimTabPark = 1
    # Relay switch can be set to supply (or remove) power from the Engine Ignition
    EngineIgnition = 2
    # Relay switch can be set to start the Engine
    EngineStart = 3
    # Relay switch can be set to indicate when the propulsion line has a fault.
    PropulsionLineFault = 4
    # Relay switch can be set to indicate when the AVX System has a fault.
    SystemFault = 5
    # Relay switch can be set to indicate when the Jet Control Unit has a fault.
    JetFault = 6
    # Relay switch can be set to run a lubrication pump.
    RunLubricationPump = 7
    # Relay switch can be set to indicate when the PCU is in Local Control Mode.
    LocalControl = 8
    # Relay switch can be set to indicate when the Start interlock is active.
    StartInterlock = 9
    # Relay switch can be set to indicate when the throttle lever is at idle.
    IdleSwitch = 10
    # Relay switch can be set to indicate when the throttle demand has exceeded a configurable threshold.
    HighThrottleSwitch = 11
    # The Aux. Relay switch can be set to enable bow thruster activation.
    BowThrusterEnable = 12
    NotFitted = 13
    # Relay switch can be set to indicate when the PCU is in Backup or Local Control Mode.
    BackupOrLocalControl = 14

''' Generalised Output Functions. Each Function may be assigned to none, one, or multiple Output(s).
Which Outputs and Functions are available depends on the Node App and the Hardware it is running on. '''
class OutputFunction(Enum):
    # 0x0: On some Outputs will enable a 24V 100mA power supply for engine related features.
    AlwaysActive = 0
    # Indicate when the trim tabs should be parked.
    TrimTabPark = 1
    # Supply (or remove) power from the Engine Ignition
    EngineIgnition = 2
    # Start the Engine
    EngineStart = 3
    # Indicate when there is a Fault with Propulsion-Line Control.
    PropulsionLineFault = 4
    # Indicate when the AVX System has a fault.
    SystemFault = 5
    # Indicate when there is a Fault with Jet Control.
    JetFault = 6
    # Run a lubrication pump when the Jet Shaft is expected to be spinning.
    RunLubricationPump = 7
    # Indicate when the Propulsion-Line is in Local Control Mode.
    PropulsionLineInLocalControl = 8
    # Indicate when the Start interlock is active.
    EngineStartInterlock = 9
    # Indicate when the throttle lever is at idle.
    IdleSwitch = 10
    # Indicate when the throttle demand has exceeded a configurable threshold.
    HighThrottleSwitch = 11
    # Enable bow thruster activation.
    BowThrusterEnable = 12
    # Drive the Gearbox's Drive Solenoid
    DriveGearboxSolenoid = 13
    # Drive the Gearbox's Neutral Solenoid
    NeutralGearboxSolenoid = 14
    # Drive the Gearbox's Backflush Solenoid
    BackflushGearboxSolenoid = 15
    # Inc/Dec Throttle Increment Output
    IncrementThrottle = 16
    # Inc/Dec Throttle Decrement Output
    DecrementThrottle = 17
    # Primary/Secondary Throttle Select Output. Active means Primary.
    ThrottleSelect = 18
    # Indicate when the Propulsion-Line is in Backup Control Mode.
    PropulsionLineInBackupControl = 19
    # Indicate when the Propulsion-Line is in Backup or Local Control Mode.
    PropulsionLineInBackupOrLocalControl = 20
    # Indicate when the engine is in Running State.
    EngineRunning = 21
    # Drive the Engage solenoid for the Auxiliary Clutch
    AuxiliaryClutchEngage = 22
    # Drive the Disengage solenoid for the Auxiliary Clutch
    AuxiliaryClutchDisengage = 23
    # JETfighter is available for fire fighting.
    FiFiAvailable = 24
    # JETfighter is active.
    FiFiActive = 25
    # JETfighter is active in pump station mode.
    FiFiPumpStationActive = 26
    # JETfighter is activated and priming.
    FiFiPriming = 27
    # An interlock from JETfighter to the Fire-Fighting System pump clutch to control clutch engagement.
    FFSPumpClutchInterlock = 28
    # JETfighter is requesting the high gearbox ratio. This signal is required for Shared engine configurations which use a fire fighting gearbox ratio.
    HighRatioGearbox = 29
    # JETfighter is requesting the low gearbox ratio. This signal is required for Shared engine configurations which use a fire fighting gearbox ratio.
    LowRatioGearbox = 30
    # This signal is a mirror of the High Ratio Gearbox Feedback signal input.
    HighRatioGearboxFeedbackMirror = 31
    # Drive the Shaft Brake's Engagement
    DriveShaftBrake = 32
    # JETfighter is activated (Priming or Active).
    FiFiActivated = 33
    # The Fire-Fighting System pump clutch alarm is present. The fire pump clutch is erroneously engaged when not requested.
    FFSPumpClutchAlarm = 34
    # 0xff
    NotFitted = 255

''' Generalised Input Functions. Each Function is assignable to a single Input, or none.
Which Inputs and Functions are available depends on the Node App and the Hardware it is running on. '''
class InputFunction(Enum):
    # When active, will inhibit Gearbox Shifts
    GearboxShiftInhibit1 = 0
    # A second Function with identical behaviour to Gearbox Shift Inhibit 1
    GearboxShiftInhibit2 = 1
    # Whether the Gearbox has engaged Drive
    DriveGearboxFeedback = 2
    # Whether the Gearbox has engaged Neutral
    NeutralGearboxFeedback = 3
    # Whether the Gearbox has engaged Backflush
    BackflushGearboxFeedback = 4
    # Whether the Gearbox has engaged the Auxiliary Clutch
    AuxiliaryClutchFeedback = 5
    # When active, will inhibit Auxiliary Clutch Engagement
    AuxiliaryClutchEngageInhibit = 6
    # The fire fighting system is primed and ready for fire fighting.
    FFSSystemReady = 7
    # The fire pump clutch is engaged.
    FFSPumpClutchEngaged = 8
    # JETfighter pump station mode request. Only used by fire fighting systems which require pump station mode.
    FiFiPumpStationRequest = 9
    # The fire fighting system is requesting JETfighter active mode. This is used for systems with no FFCU.
    FiFiRequest = 10
    # The fire fighting system has a fault which renders the system inoperable.
    FFSSystemFault = 11
    # Feedback from the gearbox that the high gearbox ratio is engaged. This signal is required for Shared engine configurations which use a fire fighting gearbox ratio.
    HighRatioGearboxFeedback = 12
    # Whether the Shaft Brake has engaged
    ShaftBrakeEngaged = 13
    # Whether the shaft Brake has Failed
    ShaftBrakeFailed = 14
    # When active, will inhibit Shaft Brake
    ShaftBrakeInhibit = 15
    # The fire fighting system allows fire fighting.
    FFSSystemAllowed = 16
    # 0xff
    NotFitted = 255

''' Generalised Analog Output Functions. Each Function may be assigned to none, one, or multiple Analog Output(s).
Which Outputs and Functions are available depends on the Node App and the Hardware it is running on. '''
class AnalogOutputFunction(Enum):
    # 0xff
    NotFitted = 255

''' Generalised Analog Input Functions. Each Function is assignable to a single Analog Input, or none.
Which Inputs and Functions are available depends on the Node App and the Hardware it is running on. '''
class AnalogInputFunction(Enum):
    # The Throttle Demand supplied by the external FFS when in JETfighter Pump Station Mode.
    PumpStationThrottleDemand = 0
    # 0xff
    NotFitted = 255

''' A discrete value. Discrete values are used to represent parameters that may
be in error or may not be installed, and to represent commands that may be omitted. '''
class Discrete(Enum):
    # 0x0: Disabled/Off/Passive/Unavailable/Disengaged
    Off = 0
    # Enabled/On/Active/Available/Engaged
    On = 1
    # Error indicator
    Error = 2
    # Not able to be read/set, not installed, or not relevant
    NotFitted = 3

class ThrottleSurface(Enum):
    # 0x0
    Invalid = 0
    Primary = 1
    Secondary = 2
    IncrementDecrement = 3

class ThrottleType(Enum):
    # 0x0
    Invalid = 0
    Unset = 1
    Voltage = 2
    Current = 3
    Frequency = 4
    PWM = 5
    # 0xf
    NotFitted = 15

class AnalogIOType(Enum):
    Voltage = 0
    Current = 1
    Frequency = 2
    PWM = 3
    # 0xf
    NotFitted = 15

''' The method used to detect whether the propulsion-line has hydraulic power. '''
class HydraulicPowerDetectionMethod(Enum):
    # 0x0
    Invalid = 0
    GearboxFeedback = 1
    JetShaftRPMInput = 2
    EngineRunningInput = 3
    EngineRPMInput = 4
    HydraulicPressureInput = 5
    # 0x7
    NotFitted = 7

''' The method used to detect whether the propulsion-line has thrust. '''
class ThrustDetectionMethod(Enum):
    # 0x0
    Invalid = 0
    GearboxFeedback = 1
    JetShaftRPMInput = 2
    EngineRunningInput = 3
    EngineRPMInput = 4
    # 0x7
    NotFitted = 7

''' Types of protocol used to communicate with external systems such
as Integrated Bridge Systems. '''
class ExternalProtocolType(Enum):
    # 0x0
    Invalid = 0
    # 0x1
    HJXCP = 1

class AutopilotInputType(Enum):
    # 0x0
    Invalid = 0
    BangBang = 1
    Analog = 2
    # 0x3
    NotFitted = 3

class DEPRECATEDAutopilotFeedbackType(Enum):
    # 0x0
    Invalid = 0
    Voltage = 1
    Frequency = 2
    # 0x3
    NotFitted = 3

class AutopilotFeedbackType(Enum):
    # 0x0
    Invalid = 0
    Voltage = 1
    Frequency = 2
    PWM = 3
    Current = 4
    # 0xf
    NotFitted = 15

class AnalogOutputSource(Enum):
    # 0x0
    Invalid = 0
    SteeringFeedback = 1
    RemoteSteeringInput = 2
    # 0xf
    NotFitted = 15

class AutopilotState(Enum):
    # 0x0
    NoRequest = 0
    Error = 1
    Engaged = 2
    Disengaged = 3

''' State of a Gearbox. Abbreviations should be one character only. '''
class GearboxState(Enum):
    # 0x0
    Unknown = 0
    Backflush = 1
    Neutral = 2
    Drive = 3
    AutoNeutral = 4
    AutoDrive = 5
    # 0x7
    NotFitted = 7

''' The method for controlling the connected gearbox. '''
class GearboxOutputType(Enum):
    # Drive and neutral gears only, controlled by a single drive solenoid
    OneSolenoid = 0
    # Drive, neutral, and backflush gears. One solenoid controls drive and the other controls backflush.
    TwoSolenoid = 1
    # Drive, neutral, and backflush. One solenoid for each position.
    ThreeSolenoid = 2
    # No transmission
    NotFitted = 3

''' Describes the feedback wired from the gearbox to PCU. '''
class GearboxFeedbackType(Enum):
    # Simulates the feedback based on the demand
    Simulated = 0
    # A single line asserted when in neutral. When 'Not in Neutral' (NiN) we are in drive or backflush
    OneSignal = 1
    # Two lines, one asserted in drive and one in backflush.
    TwoSignal = 2
    # Simulates the feedback based on the demand (same as Simulated)
    NotFitted = 3

''' Shaft Direction. Represents the direction of a shaft referenced to the waterjet. '''
class ShaftDirection(Enum):
    # 0x0: The sensor is not designed to detect shaft direction
    Unknown = 0
    # 0x1: The shaft is spinning in reverse. The waterjet is not developing thrust.
    Reverse = 1
    # 0x2: The shaft is currently stopped. The corresponding shaft speed
    Stopped = 2
    # 0x3: The shaft is spinning in the forward direction. The waterjet may be developing thrust.
    Forward = 3
    # 0xe: Error
    Error = 14
    # 0xf: No sensor is fitted to this shaft
    NotFitted = 15

''' A demand/output to (or feedback from) an Increment/Decrement controller. '''
class IncDec(Enum):
    # 0x0
    _None = 0
    Increment = 1
    Decrement = 2
    Invalid = 3

''' The location of the propulsion-line on the vessel. The maximum length for abbreviated Propulsion-Line Locations is 8 chars.
Caution: some code assumes that the valid Propulsion-Line Locations are contiguous from 0 to (Count-1)
in order to loop over all possible Propulsion-Lines. '''
class PropulsionLineLocation(Enum):
    # 0x0
    PortOuter = 0
    StarboardOuter = 1
    PortInner = 2
    StarboardInner = 3
    Centre = 4
    CentrePort = 5
    CentreStarboard = 6
    # 0x7
    Unknown = 7
    # 0x7
    Count = 7

''' Role of the waterjet. Also defines its physical configuration. '''
class JetRole(Enum):
    # 0x0: Normal Jet - has both steering nozzle and reverse duct.
    Normal = 0
    # 0x1: Boost Jet with steering nozzle but no reverse duct.
    SteeringBoost = 1
    # 0x2: Boost Jet with neither steering nozzle or reverse duct.
    Boost = 2
    # 0x3
    Unknown = 3
    # 0x3
    Count = 3

''' Location of the control set. '''
class ControlSetLocation(Enum):
    # 0x0: Control set is on the console.
    Console = 0
    # 0x1: Control set is on a seat.
    Seat = 1

''' DEPRECATED - Not to be used for new messages.
Type of control set. '''
class DEPRECATEDControlSetType(Enum):
    # 0x0: Control set is Standard (Helm + Levers).
    Standard = 0
    # 0x1: Control set is a ThreeAxis controller.
    ThreeAxis = 1
    # 0x2: Control set is individual per-Propulsion-Line S/R/T.
    Targeted = 2
    # 0x3
    _None = 3

''' Type of control set. '''
class ControlSetType(Enum):
    # 0x0: Control set is Standard (Helm + Levers).
    Standard = 0
    # Control set is a ThreeAxis controller.
    ThreeAxis = 1
    # Control set is individual per-Propulsion-Line S/R/T.
    Targeted = 2
    # Control set uses Advanced Navigation-based Control Modes such as Heading and Velocity, etc.
    Navigation = 3
    # Control set specifically for Throttle control (e.g. Boost Lever or Throttle portion of XCIU Standard Control)
    Throttle = 4
    # 0x7
    _None = 7

''' Type of control mode. The maximum length for abbreviated Control Mode is 8 chars '''
class ControlMode(Enum):
    # 0x0
    Thrust = 0
    Velocity = 1
    VirtualAnchor = 2
    StationKeeping = 3
    AdvancedControlExternal = 4
    ThreeAxisExternal = 5
    StabilisedHelm = 6
    HeadingAndVelocity = 7
    HeadingAndSurgeThrust = 8
    YawThrustAndVelocity = 9
    Number = 10
    # 0xf
    Invalid = 15

''' Type of Control Action in each control mode '''
class ControlAction(Enum):
    # 0x0
    Manoeuvring = 0
    Holding = 1
    Transiting = 2
    # 0x3
    Invalid = 3

''' Specifies if demands and feedback are represented as Vectored X/Y ('Thrust Vector'), or Steering, Reverse and Throttle ('Direct Surface') '''
class ControlMethod(Enum):
    # 0x0
    DirectSurface = 0
    ThrustVector = 1

''' Type of set-point. '''
class SetpointType(Enum):
    Tracking = 0
    PositionAndHeading = 1
    Mooring = 2
    HeadingOnly = 3
    # 0xf
    _None = 15

''' PropulsionLine target for a control input '''
class InputTarget(Enum):
    # 0x0
    Centre = 0
    Port = 1
    Starboard = 2
    All = 3
    # 0x7
    _None = 7

''' PropulsionLine target for a control input '''
class MixedLeverOrientation(Enum):
    # 0x0
    ThrottleRight = 0
    ThrottleLeft = 1
    ThrottleOuter = 2
    ThrottleInner = 3
    # 0x7
    NotFitted = 7

''' The Type of a Helm control input.
Deprecated as it is unused in favour of inferring from the Unit Type in System Code.
In Field Support and Project Designer, an extended version is used to properly support
the extended set of Helm Types, such as Tiller and SteeringJoystick. '''
class DEPRECATEDHelmType(Enum):
    # 0x0
    Wheel = 0
    Joystick = 1

''' The Type of a Helm control input.
Has a 1:1 mapping to a Helm Unit Type. '''
class HelmType(Enum):
    # 0x0: HWU
    Wheel = 0
    # HJU
    Joystick = 1
    # HTU
    Tiller = 2
    # SJU
    SteeringJoystick = 3

''' Approved names for Control Stations for AVX3
Station naming rules:
1) Maximum length, including spaces, is 17 characters
2) Maximum length of single word is 8 characters
3) Minimum length is 1 character
4) Each station must have a different name

Abbreviation naming rules:
1) Maximum length, including spaces, is 8 characters
3) Minimum length is 1 character
4) Each station must have a different name '''
class ControlStationName(Enum):
    # 0x0
    Unknown = 0
    Aft = 1
    AftBridge = 2
    AftCabin = 3
    AftDeck = 4
    AftFacing = 5
    AftFly = 6
    AftMain = 7
    AftPosition = 8
    AftSteering = 9
    AftStrPos = 10
    Bow = 11
    BowCabin = 12
    BowDeck = 13
    BowPosition = 14
    BowSteering = 15
    BowStrPos = 16
    Bridge = 17
    Cabin = 18
    Deck = 19
    Fly = 20
    FlyBridge = 21
    FlyWing = 22
    Fore = 23
    ForeCabin = 24
    ForeDeck = 25
    ForeFly = 26
    ForeStrPos = 27
    LowerBridge = 28
    LowerCabin = 29
    LowerDeck = 30
    LowerMain = 31
    LowerStrPos = 32
    Main = 33
    MainCabin = 34
    MOBPos = 35
    PilotHouse = 36
    Port = 37
    PortBridge = 38
    PortCabin = 39
    PortDeck = 40
    PortFly = 41
    PortMain = 42
    PortStrPos = 43
    Stbd = 44
    StbdBridge = 45
    StbdCabin = 46
    StbdDeck = 47
    StbdFly = 48
    StbdMain = 49
    StbdStrPos = 50
    Stern = 51
    SternCabin = 52
    SternDeck = 53
    UpperBridge = 54
    UpperCabin = 55
    UpperDeck = 56
    UpperMain = 57
    UpperStrPos = 58
    WheelHouse = 59
    Wing = 60
    JETlink = 61
    JETlink1 = 62
    JETlink2 = 63
    # Sea Machines Robotics / HJ JETsense Product.
    JETsense = 64
    # Transfluid Hybrid Control Lever.
    TFLever = 65
    # 0xff: Special value only used in Errors and Alerts.
    Multiple = 255

''' Approved roles for Engineering Stations for AVX3
There can be 1 per Propulsion-Line Engineering space, plus one of each of the other Roles.
There are 9 roles but a maximum of 8 as it's not possible to have both Centre (1, 3, 5 jets) and Centre Port/Starboard (6 jets).
Follows the Control Station naming rules:
1) Maximum length, including spaces, is 17 characters
2) Maximum length of single word is 8 characters
3) Minimum length is 1 character
4) Each station must have a different name

Abbreviation naming rules:
1) Maximum length, including spaces, is 8 characters
3) Minimum length is 1 character
4) Each station must have a different name '''
class EngineeringStationRole(Enum):
    # 0x0
    Unknown = 0
    PortOuter = 1
    StarboardOuter = 2
    PortInner = 3
    StarboardInner = 4
    Centre = 5
    CentrePort = 6
    CentreStarboard = 7
    Vessel = 8

class JetAxis(Enum):
    # 0x0
    Steering = 0
    # 0x1
    Reverse = 1

class ControlSurface(Enum):
    # 0x0
    Steering = 0
    # 0x1
    Reverse = 1
    # 0x2
    Throttle = 2
    # 0x3
    Combined = 3

class ControlAllocationMethod(Enum):
    Reverse = 0
    Steering = 1
    Both = 2
    # 0x3
    Invalid = 3
    # 0x3
    Count = 3

class SwayAllocationMethod(Enum):
    JetOnly = 0
    JetAndBowThruster = 1
    # 0x2
    Invalid = 2
    # 0x2
    Count = 2
    # 0x3
    NotFitted = 3

class GPSType(Enum):
    # 0x0
    Invalid = 0
    # 0x1
    VectorV104 = 1
    # 0x2
    VShip = 2
    # 0x3
    VectorV200 = 3
    # 0x4
    VectorV123 = 4
    # 0x5
    Generic = 5

''' Defines the fix that the GNSS System has obtained.
Note that Unknown is valid here: with a missing or poorly configured GPS
the Fix Status really can be Unknown through no fault of our System,
therefore we do not wish to raise Source Faults on it. '''
class PositionFixStatus(Enum):
    # 0x0
    NoFix = 0
    # 0x1
    Fix2D = 1
    # 0x2
    Fix2DDifferential = 2
    # 0x3
    Fix3D = 3
    # 0x4
    Fix3DDifferential = 4
    # 0xd
    Unknown = 13
    # 0xe
    Error = 14
    # 0xf
    NotFitted = 15

class HeadingMode(Enum):
    # 0x0
    Gyro = 0
    # 0x1
    GPS = 1
    # 0xd
    Unknown = 13
    # 0xe
    Error = 14
    # 0xf
    NotFitted = 15

''' Defines movements around or along three perpendicular axes of the Vessel according
to the "Ship Motions", which are defined by the "Six degrees of freedom (6DoF)" -
which refer to the freedom of movement of a rigid body in three-dimensional space.
Specifically, the body is free to change position as forward/backward translation
along the longitudinal axis (surge), left/right translation along the lateral axis
(sway), and up/down translation along the vertical axis (heave); combined with
changes in orientation through rotation about the longitudinal axis
(roll), rotation about the lateral axis (pitch), and rotation about the vertical
axis (yaw). '''
class VesselAxis(Enum):
    Surge = 0
    Sway = 1
    Heave = 2
    Roll = 3
    Pitch = 4
    Yaw = 5
    # 0x6
    Count = 6
    # 0x6
    Invalid = 6

class ThreeAxisInput(Enum):
    Surge = 0
    Sway = 1
    Yaw = 2

''' See specification BA2-0058 "AVX Jet Sensor Requirements Spec.xls". '''
class SignalType(Enum):
    ResistanceHigh = 0
    ResistanceVeryLow = 1
    Ratio = 2
    Voltage = 3
    Current = 4
    SwitchNormallyOpen = 5
    SwitchNormallyClosed = 6
    HJ3PoleShaftEncoder = 7
    Invalid = 8
    NotFitted = 9
    TTLSwitchNormallyHigh = 10
    TTLSwitchNormallyLow = 11

class IlluminationStep(Enum):
    # 0x0
    Off = 0
    Minimum = 1
    Dark = 2
    Dim = 3
    Normal = 4
    Bright = 5
    Maximum = 6
    Unbalanced = 7
    Count = 8
    Invalid = 9
    # 0xf
    NotFitted = 15

class DuplexMode(Enum):
    # 0x0
    Half = 0
    Full = 1
    Invalid = 2
    NotFitted = 3

class EthernetSpeed(Enum):
    # 0x0
    Speed10M = 0
    Speed100M = 1
    Invalid = 2
    # 0x7
    NotFitted = 7

class GearboxFeedbackSource(Enum):
    Drive = 0
    Neutral = 1
    Backflush = 2
    # 0x6
    Invalid = 6
    # 0x7
    NotFitted = 7

class GenericStatus(Enum):
    # 0x0
    Offline = 0
    PendingOnline = 1
    Online = 2
    PendingOffline = 3
    Fault = 4
    InLocal = 5
    # 0x6
    Invalid = 6
    # 0x7
    NotFitted = 7

class OperationalStatus(Enum):
    # 0x0
    Offline = 0
    PendingOnline = 1
    Online = 2
    PendingOffline = 3
    # 0xe
    Invalid = 14
    # 0xf
    NotFitted = 15

class ElectricMachineMode(Enum):
    Unknown = 0
    Off = 1
    RPM = 2
    Power = 3
    Torque = 4
    # 0x7
    NotFitted = 7

class VesselPropulsionType(Enum):
    InternalCombustion = 0
    ParallelHybrid = 1
    SeriesHybrid = 2
    Electric = 3
    ExternalHybrid = 4
    # 0xf
    Invalid = 15

class ElectricalSystemInterfaceType(Enum):
    DanfossEditronControlSystem = 0
    XCP = 1
    XCPFlagBased = 2
    HJECS = 3
    # 0xe
    Error = 14
    # 0xf
    NotFitted = 15

class EnergyStorageSystemInterfaceType(Enum):
    Corvus = 0
    XCP = 1
    # 0xe
    Error = 14
    # 0xf
    NotFitted = 15

''' Model type for Diagnostic retrieval purposes. XCP not included as that uses a different model for diagnostics. '''
class ElectricalSystemModelType(Enum):
    DanfossECS = 0
    CorvusESS = 1
    # 0x7
    NotFitted = 7

class ChargeControllerInterfaceType(Enum):
    InTechCCL = 0
    # 0xe
    Error = 14
    # 0xf
    NotFitted = 15

''' A top level system function in an Electrical System Model '''
class ElectricalSystemFunction(Enum):
    # 0x0
    Invalid = 0
    ElectricPropulsionLine = 1
    BatteryStringGroup = 2
    DCHouseLoad = 3
    ACHouseLoad = 4
    Genset = 5
    # 0xf
    _None = 15

''' A component of an Electrical System. Note that some components are supersets of other components '''
class ElectricalSystemComponent(Enum):
    # 0x0
    Invalid = 0
    ElectricalSystem = 1
    ElectricalSystemInterface = 2
    ElectricalControlSystem = 3
    ElectricPropulsionLine = 4
    PropulsionInverter = 5
    EnergyStorageSystem = 6
    # A Battery String Group consists of a Battery Converter and an Array of Battery Strings
    BatteryStringGroup = 7
    BatteryConverter = 8
    # One or more Battery Strings connected to a common bus
    BatteryStringArray = 9
    BatteryString = 10
    DCHouseLoad = 11
    DCHouseLoadConverter = 12
    ACHouseLoad = 13
    ACHouseLoadInverter = 14
    Genset = 15
    GensetInverter = 16
    # The physical layout of Battery Modules, independent to the electrical String layout
    BatteryStack = 17
    # May contain multiple Inlets connected to the same Energy Storage System
    ShoreChargingSystem = 18
    # An individual Inlet, and associated Charge Controller, contactors, etc
    ShoreChargingInlet = 19
    ElectricMachine = 20
    # 0x1f
    _None = 31

class BatteryConnectionMode(Enum):
    # 0x0
    Unknown = 0
    Discharge = 1
    Charge = 2
    # 0x7
    NotFitted = 7

class ParameterInstance(Enum):
    # 0x0
    _None = 0
    Steering = 1
    Reverse = 2
    YawUsingSteeringSwayUsingJetOnly = 3
    YawUsingDifferentialSwayUsingJetOnly = 4
    YawUsingDifferentialAndSteeringSwayUsingJetOnly = 5
    YawUsingSteeringSwayUsingJetAndBowThruster = 6
    YawUsingDifferentialSwayUsingJetAndBowThruster = 7
    YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster = 8
    Surge = 9
    Sway = 10
    Yaw = 11
    Primary = 12
    Secondary = 13
    Generation = 14
    AllSpeedBoost = 15
    HighSpeedBoost = 16

class ElectricalSystemScope(Enum):
    # 0x0
    Vessel = 0
    Port = 1
    Starboard = 2
    PortOuter = 3
    StarboardOuter = 4
    PortInner = 5
    StarboardInner = 6
    Centre = 7
    CentrePort = 8
    CentreStarboard = 9
    # 0xa
    Count = 10
    # 0xe
    _None = 14
    # 0xf
    Unknown = 15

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

class ElectricMachineCoupling(Enum):
    Direct = 0
    AuxiliaryClutch = 1
    Gearbox = 2
    # 0xf
    NotFitted = 15

''' Status flags representing the status of a shore charging inlet Plug and Lock.
The actual Charging State is reflected in the Shore Charging Charge State enum.
Each entry corresponds to a bit position in a 12-bit Flags collection (determined by the type of the field in AVX3Protocol).
No bits being set at all represents NotFitted.
These flags are selected so that they can be sensibly aggregated by a simple bit-field union across multiple inlets,
so Plug Not Present and Plug Locked may both be true simultaneously, despite it not being possible for a single inlet
to have both flags set at the same time. '''
class ShoreChargingInletStatusFlagID(Enum):
    # No plug is connected to the inlet
    PlugNotPresent = 0
    # A plug is connected to the inlet
    PlugConnected = 1
    # The lock is either Moving (locking OR unlocking) or Unclear
    PlugLockInProgress = 2
    # The lock is engaged
    PlugLocked = 3
    # No/missing data from the charge controller
    CommsFault = 4
    # A plug or the inlet is defective
    PlugFault = 5
    # The lock is defective
    LockFault = 6
    # The charge controller is reporting Unknown (or equivalent) for the plug
    PlugUnknown = 7
    # The charge controller is reporting Unknown (or equivalent) for the lock
    LockUnknown = 8

''' The charging state of a shore charging inlet.
Designed to be convertible to the XCTypes enum of the same name, most values are numerically identical,
although there are some extensions that aren't currently present in XCTypes. '''
class ShoreChargingChargeState(Enum):
    IdlePreCharge = 0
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
    IdlePostCharge = 11
    # 0xe
    Error = 14
    # 0xf
    NotFitted = 15

class MonitoredStatus(Enum):
    # 0x1
    Warning = 1
    # 0x2
    Alarm = 2
    # 0x3: May also represent Not Fitted
    OK = 3

class BatteryChargeLevel(Enum):
    Full = 0
    High = 1
    Medium = 2
    Low = 3
    Flat = 4
    # 0xf
    Unknown = 15

''' State of a single Bow Thruster. '''
class BowThrusterState(Enum):
    # 0x0
    Unknown = 0
    Fault = 1
    Available = 2
    Deploying = 3
    Active = 4
    Recovering = 5
    ContinuousUseRecovery = 6
    # 0xf
    NotFitted = 15

''' State of the FFS Interface for a single Propulsion-Line. '''
class JETfighterState(Enum):
    # 0x0
    Unknown = 0
    Unavailable = 1
    Available = 2
    Priming = 3
    Active = 4
    PumpStationMode = 5
    ThrottleShutdown = 6
    # 0xf
    NotFitted = 15

''' Enum of reasons that request to enter JETfighter is denied. '''
class JETfighterRequestDeniedReason(Enum):
    # 0x0
    _None = 0
    # 0x1
    NotSupportedOperatingPosition = 1
    # 0x2
    ThrottleTooHigh = 2
    # 0x3
    GearboxEngaged = 3
    # 0x4
    ThreeAxisInControl = 4
    # 0x5
    OtherCriteriaNotMet = 5
    # 0xf
    Error = 15

''' Value used for defining the Priority level for Direct Propulsion Control.
Designed for easy use with Flags. '''
class DirectPropulsionControlPriority(Enum):
    # 0x0
    One = 0
    Two = 1
    Three = 2
    _None = 3

class TriggeringType(Enum):
    EdgeTriggered = 0
    LevelTriggered = 1
    # 0x3
    Invalid = 3

class ShaftBrakeConfiguration(Enum):
    Manual = 0
    Auto = 1
    EmergencyDisengage = 2
    # 0x7
    NotFitted = 7

class ShaftBrakeStatus(Enum):
    Active = 0
    Inhibited = 1
    Failed = 2
    Inactive = 3
    # 0x6
    Error = 6
    # 0x7
    NotFitted = 7

class PreChargingState(Enum):
    Off = 0
    InProgress = 1
    Done = 2


# Other stuff

'''*****************GUID32******************'''
class GUID32:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 4294967294)

    class Values(Enum):
        # 0x0
        _None = 0
        # 0xffffffff
        Invalid = 4294967295

    Minimum = 1
    Maximum = 4294967294
    NominalMinimum = 1
    NominalMaximum = 4294967294
    Span = 4294967293
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************GUID28******************'''
class GUID28:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 268435454)

    class Values(Enum):
        # 0x0
        _None = 0
        # 0xfffffff
        Invalid = 268435455

    Minimum = 1
    Maximum = 268435454
    NominalMinimum = 1
    NominalMaximum = 268435454
    Span = 268435453
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************KEY32******************'''
class Key32:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 4294967295)

    class Values(Enum):
        # 0x0
        _None = 0

    Minimum = 1
    Maximum = 4294967295
    NominalMinimum = 1
    NominalMaximum = 4294967295
    Span = 4294967294
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************NODE NUMBER******************'''
class NodeNumber:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 14)

    class Values(Enum):
        # 0xf
        Invalid = 15

    Minimum = 0
    Maximum = 14
    NominalMinimum = 0
    NominalMaximum = 14
    Span = 14
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************FIELD VALUE******************'''
""" Field Value from 0 to 65535 with single resolution """
class FieldValue:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65535)

    class Values(Enum):
        # 0x1ffff
        NotFitted = 131071
        # 0x1fffe
        Error = 131070
        # 0x1fffd
        OutOfRange = 131069
        # 0x1fffc
        OutOfRangeHigh = 131068
        # 0x1fffb
        OutOfRangeLow = 131067
        # 0x1fffa
        InvalidCalibration = 131066

    Minimum = 0
    Maximum = 65535
    NominalMinimum = 0
    NominalMaximum = 65535
    Span = 65535
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************RPM******************'''
""" Revolutions Per Minute from 0 to 8100 with single resolution """
class RPM:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 8100)

    class Values(Enum):
        # 0x1fff
        NotFitted = 8191
        # 0x1ffe
        Error = 8190
        # 0x1ffd
        OutOfRange = 8189
        # 0x1ffc
        OutOfRangeHigh = 8188
        # 0x1ffb
        OutOfRangeLow = 8187
        # 0x1ffa
        InvalidCalibration = 8186
        # 0x1ff9
        Stopped = 8185
        # 0x1ff8
        Running = 8184
        # 0x1ff7
        Unknown = 8183

    Minimum = 0
    Maximum = 8100
    NominalMinimum = 0
    NominalMaximum = 8100
    Span = 8100
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************RPM, BIPOLAR******************'''
""" Revolutions Per Minute from -8100 to 8100 with single resolution """
class RPMBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-8100 <= self.Value <= 8100)

    class Values(Enum):
        # 0x1fff
        NotFitted = 8191
        # 0x1ffe
        Error = 8190
        # 0x1ffd
        OutOfRange = 8189
        # 0x1ffc
        OutOfRangeHigh = 8188
        # 0x1ffb
        OutOfRangeLow = 8187
        # 0x1ffa
        InvalidCalibration = 8186
        # 0x1ff9
        Stopped = 8185
        # 0x1ff8
        Running = 8184
        # 0x1ff7
        Unknown = 8183

    Minimum = -8100
    Maximum = 8100
    NominalMinimum = -8100
    NominalMaximum = 8100
    Span = 16200
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************RPM, UNIPOLAR, COARSE******************'''
""" Revolutions Per Minute from 0 to 8100 with 2 RPM resolution """
class RPMUnipolarCoarse:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4050)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094

    Minimum = 0
    Maximum = 4050
    NominalMinimum = 0
    NominalMaximum = 4050
    Span = 4050
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 2

'''*****************RPM, BIPOLAR, COARSE******************'''
""" Revolutions Per Minute from -8100 to 8100 with 2 RPM resolution """
class RPMBipolarCoarse:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-4050 <= self.Value <= 4050)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094

    Minimum = -4050
    Maximum = 4050
    NominalMinimum = -4050
    NominalMaximum = 4050
    Span = 8100
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 2

'''*****************TEMPERATURE, BIPOLAR******************'''
""" Temperature from -327.0 to 327.0 degrees-Celsius with centi-degrees resolution. """
class TemperatureBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32700 <= self.Value <= 32700)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32700
    Maximum = 32700
    NominalMinimum = -32700
    NominalMaximum = 32700
    Span = 65400
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************TEMPERATURE, BIPOLAR, SHORTISH******************'''
""" Temperature from -256 to 250 degrees-Celsius with single degree-Celsius resolution """
class TemperatureBipolarShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-256 <= self.Value <= 250)

    class Values(Enum):
        # 0xff
        NotFitted = 255
        # 0xfe
        Error = 254
        # 0xfd
        OK = 253
        # 0xfc
        OutOfLimit = 252

    Minimum = -256
    Maximum = 250
    NominalMinimum = -256
    NominalMaximum = 250
    Span = 506
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TEMPERATURE, BIPOLAR, SHORT******************'''
""" Temperature from -128 to 120 degrees-Celsius with single degree-Celsius resolution """
class TemperatureBipolarShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-128 <= self.Value <= 120)

    class Values(Enum):
        # 0x7f
        NotFitted = 127
        # 0x7e
        Error = 126
        # 0x7d
        OK = 125
        # 0x7c
        OutOfLimit = 124

    Minimum = -128
    Maximum = 120
    NominalMinimum = -128
    NominalMaximum = 120
    Span = 248
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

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

'''*****************TORQUE, TREMENDOUSLY HIGH, LONGER******************'''
""" Torque from 0 to 280,000,000,000  Newton-metres with 1 mN m resolution. """
class TorqueTremendouslyHighLonger:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 280000000000000)

    class Values(Enum):
        # 0xffffffffffff
        NotFitted = 281474976710655
        # 0xfffffffffffe
        Error = 281474976710654

    Minimum = 0
    Maximum = 280000000000000
    NominalMinimum = 0
    NominalMaximum = 280000000000000
    Span = 280000000000000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************VOLTAGE, LOW, SHORTISH******************'''
""" Voltage from 0 to 5 V with deci-V resolution """
class VoltageLowShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 500)

    class Values(Enum):
        # 0x1ff
        NotFitted = 511
        # 0x1fe
        Error = 510

    Minimum = 0
    Maximum = 500
    NominalMinimum = 0
    NominalMaximum = 500
    Span = 500
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************VOLTAGE******************'''
""" Voltage from 0 to 65.5 V with milli-V resolution """
class Voltage:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534
        # 0xfffd
        Floating = 65533
        # 0xfffc: Special-use value that was added for #6298; but then not required.
        MidRange = 65532

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************VOLTAGE, BIPOLAR******************'''
""" Bipolar voltage from -32.7 V to 32.7 V with milli-V resolution """
class VoltageBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32700 <= self.Value <= 32700)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766
        # 0x7ffd
        Floating = 32765
        # 0x7ffc: Special-use value that was added for #6298; but then not required.
        MidRange = 32764

    Minimum = -32700
    Maximum = 32700
    NominalMinimum = -32700
    NominalMaximum = 32700
    Span = 65400
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************VOLTAGE, BIPOLAR, LONG******************'''
""" Bipolar voltage from -2000.0 V to 2000 V with micro-V resolution.
Generally intended for internal use more than on-the-wire and designed to span all potential uses of Voltage. """
class VoltageBipolarLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2000000000 <= self.Value <= 2000000000)

    class Values(Enum):
        # 0x7fffffff
        NotFitted = 2147483647
        # 0x7ffffffe
        Error = 2147483646
        # 0x7ffffffd
        Floating = 2147483645

    Minimum = -2000000000
    Maximum = 2000000000
    NominalMinimum = -2000000000
    NominalMaximum = 2000000000
    Span = 4000000000
    Offset = 0
    Scale = 1000000
    ScaleMul = 1000000 
    ScaleDiv = 1

'''*****************VOLTAGE, VERY HIGH******************'''
""" Voltage from 0 to 6,550 V with 0.1 V resolution """
class VoltageVeryHigh:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534
        # 0xfffd
        Floating = 65533

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************VOLTAGE SLEW RATE, VERY HIGH, SHORT******************'''
""" Voltage Slew Rate from 1 to 250 V/s with 1 V/s resolution.
Designed to interoperate nicely with Voltage, Very High at a 100ms tick rate. """
class VoltageSlewRateVeryHighShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 250)

    class Values(Enum):
        # 0x0: Numerically, a slew rate of 0 means the value can never move at all. This needs special treatment in code, so has been assigned an OOR value.
        _None = 0
        # 0xff
        NotFitted = 255
        # 0xfe
        Error = 254

    Minimum = 1
    Maximum = 250
    NominalMinimum = 1
    NominalMaximum = 250
    Span = 249
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PERCENTAGE, UNIPOLAR******************'''
""" Percentage from 0 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand type. """
class PercentageUnipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 20000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766
        # 0x7ffd
        Unknown = 32765

    Minimum = 0
    Maximum = 20000
    NominalMinimum = 0
    NominalMaximum = 20000
    Span = 20000
    Offset = 0
    Scale = 200
    ScaleMul = 200 
    ScaleDiv = 1

'''*****************PERCENTAGE, BIPOLAR******************'''
""" Percentage from -100 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand, Bipolar type. """
class PercentageBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-20000 <= self.Value <= 20000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766
        # 0x7ffd
        Unknown = 32765

    Minimum = -20000
    Maximum = 20000
    NominalMinimum = -20000
    NominalMaximum = 20000
    Span = 40000
    Offset = 0
    Scale = 200
    ScaleMul = 200 
    ScaleDiv = 1

'''*****************PERCENTAGE, LOW, SHORT******************'''
""" Percentage from 0 to 25.0 percent with centi-percent resolution """
class PercentageLowShort:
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
        # 0xfd
        Unknown = 253

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************PERCENTAGE, LOW, SHORTER******************'''
""" Percentage from 0 to 60 percent with single percent resolution """
class PercentageLowShorter:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 60)

    class Values(Enum):
        # 0x3f
        NotFitted = 63
        # 0x3e
        Error = 62
        # 0x3d
        Unknown = 61

    Minimum = 0
    Maximum = 60
    NominalMinimum = 0
    NominalMaximum = 60
    Span = 60
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORTER******************'''
""" Percentage from 0 to 100 percent with single percent resolution """
class PercentageShorter:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 100)

    class Values(Enum):
        # 0x7f
        NotFitted = 127
        # 0x7e
        Error = 126
        # 0x7d
        Unknown = 125

    Minimum = 0
    Maximum = 100
    NominalMinimum = 0
    NominalMaximum = 100
    Span = 100
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORT******************'''
""" Percentage from 0 to 100 percent with single percent resolution """
class PercentageShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 100)

    class Values(Enum):
        # 0xff
        NotFitted = 255
        # 0xfe
        Error = 254
        # 0xfd
        OK = 253
        # 0xfc
        OutOfLimit = 252

    Minimum = 0
    Maximum = 100
    NominalMinimum = 0
    NominalMaximum = 100
    Span = 100
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORT, BIPOLAR******************'''
""" Percentage from -100 to 100 percent with single percent resolution """
class PercentageShortBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-100 <= self.Value <= 100)

    class Values(Enum):
        # 0x7f
        NotFitted = 127
        # 0x7e
        Error = 126

    Minimum = -100
    Maximum = 100
    NominalMinimum = -100
    NominalMaximum = 100
    Span = 200
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORT, FINE******************'''
""" Percentage from 0 to 100 % with 0.5% resolution. """
class PercentageShortFine:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 200)

    class Values(Enum):
        # 0xff
        NotFitted = 255
        # 0xfe
        Error = 254
        # 0xfd
        Unknown = 253

    Minimum = 0
    Maximum = 200
    NominalMinimum = 0
    NominalMaximum = 200
    Span = 200
    Offset = 0
    Scale = 2
    ScaleMul = 2 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORTISH******************'''
""" Percentage from 0 to 100 percent with 1/10th of a percent resolution """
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
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORTISHISHER******************'''
""" Percentage from 0 to 100 percent with 0.05% resolution """
class PercentageShortishisher:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 2000)

    class Values(Enum):
        # 0x7ff
        NotFitted = 2047
        # 0x7fe
        Error = 2046

    Minimum = 0
    Maximum = 2000
    NominalMinimum = 0
    NominalMaximum = 2000
    Span = 2000
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************PERCENTAGE, SHORTISHISH******************'''
""" Percentage from 0 to 100 percent with 25-milli-% (1/40th) resolution """
class PercentageShortishish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4000)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094

    Minimum = 0
    Maximum = 4000
    NominalMinimum = 0
    NominalMaximum = 4000
    Span = 4000
    Offset = 0
    Scale = 40
    ScaleMul = 40 
    ScaleDiv = 1

'''*****************PERCENTAGE, BIPOLAR, SHORTISH******************'''
""" Percentage from -100 to 100 percent with 0.05 percent resolution """
class PercentageBipolarShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2000 <= self.Value <= 2000)

    class Values(Enum):
        # 0x7ff
        NotFitted = 2047
        # 0x7fe
        Error = 2046
        # 0x7fd
        Unknown = 2045

    Minimum = -2000
    Maximum = 2000
    NominalMinimum = -2000
    NominalMaximum = 2000
    Span = 4000
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************RATIO******************'''
""" Ratio from 0 to 1 with 20-micro resolution """
class Ratio:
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
        # 0xfffd
        ReferenceMissing = 65533
        # 0xfffc
        ReferenceLow = 65532
        # 0xfffb
        ReferenceHigh = 65531

    Minimum = 0
    Maximum = 50000
    NominalMinimum = 0
    NominalMaximum = 50000
    Span = 50000
    Offset = 0
    Scale = 50000
    ScaleMul = 50000 
    ScaleDiv = 1

'''*****************RATIO, HIGH, SHORT******************'''
""" Ratio from 0 to 10 with 0.05 resolution """
class RatioHighShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 200)

    class Values(Enum):
        # 0xff
        NotFitted = 255
        # 0xfe
        Error = 254

    Minimum = 0
    Maximum = 200
    NominalMinimum = 0
    NominalMaximum = 200
    Span = 200
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************RATIO, HIGH******************'''
""" Ratio from 0 to 65.000 with 0.001 resolution """
class RatioHigh:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65000
    NominalMinimum = 0
    NominalMaximum = 65000
    Span = 65000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************RATIO, VERY HIGH, BIPOLAR, SHORTISH******************'''
""" Ratio from -200.0 to +200.0 with 0.1 resolution. """
class RatioVeryHighBipolarShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2000 <= self.Value <= 2000)

    class Values(Enum):
        # 0x7ff
        NotFitted = 2047
        # 0x7fe
        Error = 2046

    Minimum = -2000
    Maximum = 2000
    NominalMinimum = -2000
    NominalMaximum = 2000
    Span = 4000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************RATIO, ULTRA HIGH, BIPOLAR******************'''
""" Ratio from -3000.0 to +3000.0 with 0.1 resolution. """
class RatioUltraHighBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-30000 <= self.Value <= 30000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -30000
    Maximum = 30000
    NominalMinimum = -30000
    NominalMaximum = 30000
    Span = 60000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************RESISTANCE******************'''
""" Resistance from 0 to 65500  (65.5 kΩ) with Ω resolution """
class Resistance:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534
        # 0xfffd
        Futile = 65533

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************RESISTANCE, HIGH******************'''
""" Resistance from 0 to 655000 ohm (655 kilo-ohm) with deca-ohm resolution """
class ResistanceHigh:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 10

'''*****************RESISTANCE, VERY LOW******************'''
""" Resistance from 0 to 655.00 ohm with centi-ohm resolution """
class ResistanceVeryLow:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************RESISTANCE, SUPER LOW******************'''
""" Resistance from 0 to 6.5500 ohm with 100-micro-ohm resolution """
class ResistanceSuperLow:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************CURRENT******************'''
""" Current from 0 to 65.500 amp with milli-amp resolution """
class Current:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************CURRENT, ULTRA LOW******************'''
""" Current from 0 to 0.0655 amp (65.5 mA) with micro-amp (0.001 mA) resolution """
class CurrentUltraLow:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1000000
    ScaleMul = 1000000 
    ScaleDiv = 1

'''*****************CURRENT, BIPOLAR******************'''
""" Current from -32.500 to +32.500 Amp with milli-Amp resolution """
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

'''*****************CURRENT SLEW RATE, ULTRA HIGH, SHORT******************'''
""" Current Slew Rate from 10 to 2500 A/s with 10 A/s resolution.
Designed to interoperate nicely with Current, Bipolar, Ultra High at a 100ms tick rate. """
class CurrentSlewRateUltraHighShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 250)

    class Values(Enum):
        # 0x0: Numerically, a slew rate of 0 means the value can never move at all. This needs special treatment in code, so has been assigned an OOR value.
        _None = 0
        # 0xff
        NotFitted = 255
        # 0xfe
        Error = 254

    Minimum = 1
    Maximum = 250
    NominalMinimum = 1
    NominalMaximum = 250
    Span = 249
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 10

'''*****************GAIN******************'''
""" Gain from 0 to 65.500 with milli resolution """
class Gain:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************GAIN, BIPOLAR******************'''
""" Gain from -32.700 to 32.700 with milli resolution """
class GainBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32700 <= self.Value <= 32700)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32700
    Maximum = 32700
    NominalMinimum = -32700
    NominalMaximum = 32700
    Span = 65400
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************GAIN, LOW******************'''
""" Gain from 0 to 6.5500 with 100 micro resolution """
class GainLow:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************GAIN, SUPER HIGH, LONG******************'''
""" Gain from 0 to 4,200,000 with milli resolution """
class GainSuperHighLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4200000000)

    class Values(Enum):
        # 0xffffffff
        NotFitted = 4294967295
        # 0xfffffffe
        Error = 4294967294

    Minimum = 0
    Maximum = 4200000000
    NominalMinimum = 0
    NominalMaximum = 4200000000
    Span = 4200000000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************GAIN, TREMENDOUSLY HIGH, LONGER******************'''
""" Gain from 0 to 280,000,000,000 with milli resolution """
class GainTremendouslyHighLonger:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 280000000000000)

    class Values(Enum):
        # 0xffffffffffff
        NotFitted = 281474976710655
        # 0xfffffffffffe
        Error = 281474976710654

    Minimum = 0
    Maximum = 280000000000000
    NominalMinimum = 0
    NominalMaximum = 280000000000000
    Span = 280000000000000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************GAIN, BIPOLAR, HIGH******************'''
""" Gain from -327.00 to 327.00 with centi resolution """
class GainBipolarHigh:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32700 <= self.Value <= 32700)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32700
    Maximum = 32700
    NominalMinimum = -32700
    NominalMaximum = 32700
    Span = 65400
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************POSITION******************'''
""" Axis position from -0.2 to 1.2 with 20-micro resolution. Nominal range is 0 to 1 but PV can exceed by +/-20% """
class Position:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-10000 <= self.Value <= 60000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534
        # 0xfffd
        OutOfRange = 65533
        # 0xfffc
        OutOfRangeHigh = 65532
        # 0xfffb
        OutOfRangeLow = 65531
        # 0xfffa
        InvalidCalibration = 65530

    Minimum = -10000
    Maximum = 60000
    NominalMinimum = 0
    NominalMaximum = 50000
    Span = 70000
    Offset = 0
    Scale = 50000
    ScaleMul = 50000 
    ScaleDiv = 1

'''*****************PRESSURE, BIPOLAR******************'''
""" Pressure from -32500 to +32500 kilo-Pascal with kilo-Pascal resolution (-325.00 to +325.00 bar with centi-bar resolution) """
class PressureBipolar:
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

'''*****************PRESSURE, SHORT******************'''
""" Pressure from 0 to 25000 kilo-Pascal with hecto-kilo-Pascal resolution (0 to 250 bar with bar resolution) """
class PressureShort:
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
        # 0xfd
        OK = 253
        # 0xfc
        OutOfLimit = 252

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************PRESSURE, BIPOLAR, SHORT******************'''
""" Pressure from -12500 to +12500 kilo-Pascal with hecto-kilo-Pascal resolution (-125 to +125 bar with bar resolution) """
class PressureBipolarShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-125 <= self.Value <= 125)

    class Values(Enum):
        # 0x7f
        NotFitted = 127
        # 0x7e
        Error = 126

    Minimum = -125
    Maximum = 125
    NominalMinimum = -125
    NominalMaximum = 125
    Span = 250
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************TIME INTERVAL******************'''
""" Time interval from 0 to 65.5 s with milli-second resolution """
class TimeInterval:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************TIME INTERVAL, SHORT******************'''
""" Time interval from 0 to 25.0 s with deci-second resolution """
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
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************TIME INTERVAL, SHORTER******************'''
""" Time interval from 0 to 60 s with second resolution. Values higher than 60 seconds can be represented by Out of Range High """
class TimeIntervalShorter:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 60)

    class Values(Enum):
        # 0x3d
        OutOfRangeHigh = 61
        # 0x3f
        NotFitted = 63
        # 0x3e
        Error = 62

    Minimum = 0
    Maximum = 60
    NominalMinimum = 0
    NominalMaximum = 60
    Span = 60
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME INTERVAL, ULTRA LOW******************'''
""" Time interval from 0 to 65.5 ms with micro-second resolution
WARNING: Units are ms, unlike all the other "Time Interval" types (apart from Very Low).
Use with caution!! """
class TimeIntervalUltraLow:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************TIME INTERVAL, VERY LOW******************'''
""" Time interval from 0 to 655 ms with 10 micro-second resolution.
WARNING: Units are ms, unlike all the other "Time Interval" types (apart from Ultra Low).
Use with caution!! """
class TimeIntervalVeryLow:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************TIME INTERVAL, LOW, SHORT******************'''
""" Time interval from 0 to 2.50 s with centi-second resolution """
class TimeIntervalLowShort:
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
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************TIME INTERVAL, HIGH******************'''
""" Time interval from 0 to 655 s (10 minutes 55 seconds) with centi-second resolution. """
class TimeIntervalHigh:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************TIME INTERVAL, HIGH, SHORT, FINE******************'''
""" Time interval from 0 to 250 s (4 minutes, 10 seconds) with second resolution. """
class TimeIntervalHighShortFine:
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

'''*****************TIME INTERVAL, VERY HIGH******************'''
""" Time interval from 0 to 6550 s (1hr 49 minutes 10 seconds) with deci-second resolution.
Values higher than 6550 seconds can be represented by Out of Range High """
class TimeIntervalVeryHigh:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************TIME INTERVAL, VERY HIGH, SHORT, FINE******************'''
""" Time interval from 0 to 2,500 s (41 minutes, 40 s) with ten-second resolution. """
class TimeIntervalVeryHighShortFine:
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
    ScaleMul = 1 
    ScaleDiv = 10

'''*****************TIME INTERVAL, ULTRA HIGH******************'''
""" Time interval from 0 to 65500 s (18 hours 11 minutes 40 seconds) with second resolution """
class TimeIntervalUltraHigh:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME INTERVAL, SUPER HIGH******************'''
""" Time from 0 to 393,300 s (=6,550 minutes, ~4.5 days) with 6 second (0.1 minute) resolution.
Values higher than this can be represented by Out of Range High """
class TimeIntervalSuperHigh:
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
    ScaleDiv = 6

'''*****************TIME INTERVAL, SUPER HIGH, SHORTISH******************'''
""" Time from 0 to 240,000 s (=4,000 minutes, ~2.7 days) with 60 second (1 minute) resolution.
Values higher than this can be represented by Out of Range High """
class TimeIntervalSuperHighShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4000)

    class Values(Enum):
        # 0xffd
        OutOfRangeHigh = 4093
        # 0xffe
        Error = 4094
        # 0xfff
        NotFitted = 4095

    Minimum = 0
    Maximum = 4000
    NominalMinimum = 0
    NominalMaximum = 4000
    Span = 4000
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 60

'''*****************TIME INTERVAL, SUPER HIGH, SHORTISHER******************'''
""" Time from 0 to 120,000 s (=2,000 minutes, ~1.38 days) with 60 second (1 minute) resolution.
Values higher than this can be represented by Out of Range High """
class TimeIntervalSuperHighShortisher:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 2000)

    class Values(Enum):
        # 0x7fd
        OutOfRangeHigh = 2045
        # 0x7fe
        Error = 2046
        # 0x7ff
        NotFitted = 2047

    Minimum = 0
    Maximum = 2000
    NominalMinimum = 0
    NominalMaximum = 2000
    Span = 2000
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 60

'''*****************TIME INTERVAL, TREMENDOUSLY HIGH, LONG******************'''
""" Time interval from 0 to 4,294,967,280 s (~136 years) with second resolution """
class TimeIntervalTremendouslyHighLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967280)

    class Values(Enum):
        # 0xffffffff
        NotFitted = 4294967295
        # 0xfffffffe
        Error = 4294967294

    Minimum = 0
    Maximum = 4294967280
    NominalMinimum = 0
    NominalMaximum = 4294967280
    Span = 4294967280
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************AREA INDEX******************'''
""" Area Index (maximum of 6 Areas) """
class AreaIndex:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 5)

    class Values(Enum):
        # 0x7
        _None = 7

    Minimum = 0
    Maximum = 5
    NominalMinimum = 0
    NominalMaximum = 5
    Span = 5
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ENGINEERING STATION INDEX******************'''
""" Engineering Station Index (maximum of 8 Engineering Stations per Area (and total))
This is one per Propulsion-Line Location, plus one for the Vessel Status, plus one for Hybrid Status
This may be increased to up to 14 in future if there are more specific and complementary Roles created
See Engineering Station Role """
class EngineeringStationIndex:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 8)

    class Values(Enum):
        # 0xf
        _None = 15

    Minimum = 0
    Maximum = 8
    NominalMinimum = 0
    NominalMaximum = 8
    Span = 8
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CONTROL STATION INDEX******************'''
""" Control Station Index (maximum of 6 Control Stations per Area (and total)) """
class ControlStationIndex:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 5)

    class Values(Enum):
        # 0x7
        _None = 7

    Minimum = 0
    Maximum = 5
    NominalMinimum = 0
    NominalMaximum = 5
    Span = 5
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************OPERATING POSITION INDEX******************'''
""" Operating Position Index (maximum of 4 Operating Positions per Control Station) """
class OperatingPositionIndex:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 3)

    class Values(Enum):
        # 0x7
        _None = 7

    Minimum = 0
    Maximum = 3
    NominalMinimum = 0
    NominalMaximum = 3
    Span = 3
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CONTROL SET INDEX******************'''
""" Control Set Index (maximum of 4 Control Sets (of any one type) per Operating Position) """
class ControlSetIndex:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 3)

    class Values(Enum):
        # 0x7
        _None = 7

    Minimum = 0
    Maximum = 3
    NominalMinimum = 0
    NominalMaximum = 3
    Span = 3
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************INSTANCE******************'''
""" Generic Instance (maximum of 31 instances) """
class Instance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 30)

    class Values(Enum):
        # 0x1f
        _None = 31

    Minimum = 0
    Maximum = 30
    NominalMinimum = 0
    NominalMaximum = 30
    Span = 30
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************INSTANCE, LONGER******************'''
""" Generic Instance (maximum of 127 instances) """
class InstanceLonger:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 126)

    class Values(Enum):
        # 0x7f
        _None = 127

    Minimum = 0
    Maximum = 126
    NominalMinimum = 0
    NominalMaximum = 126
    Span = 126
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************SYSTEM INSTANCE******************'''
""" System Instance (maximum of 7 Systems) """
class SystemInstance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 6)

    class Values(Enum):
        # 0x7
        _None = 7

    Minimum = 0
    Maximum = 6
    NominalMinimum = 0
    NominalMaximum = 6
    Span = 6
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************SUB-SYSTEM INSTANCE******************'''
""" Sub-System Instance (maximum of 15 Sub-Systems) """
class SubSystemInstance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 14)

    class Values(Enum):
        # 0xf
        _None = 15

    Minimum = 0
    Maximum = 14
    NominalMinimum = 0
    NominalMaximum = 14
    Span = 14
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DIAGNOSTIC INSTANCE******************'''
""" Diagnostic system instance (maximum of 15 instances). """
class DiagnosticInstance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 14)

    class Values(Enum):
        # 0xf
        NotFitted = 15

    Minimum = 0
    Maximum = 14
    NominalMinimum = 0
    NominalMaximum = 14
    Span = 14
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ILLUMINATION LEVEL******************'''
""" Illumination level """
class IlluminationLevel:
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
        # 0xfd
        Dazzling = 253

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ANGLE DEGREES******************'''
""" Angle from 0 to 360 degrees with centi-degree resolution """
class AngleDegrees:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 36000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 36000
    NominalMinimum = 0
    NominalMaximum = 36000
    Span = 36000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************ANGLE DEGREES, SHORTISH******************'''
""" Angle from 0 to 360 degrees with deci-degree resolution """
class AngleDegreesShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 3600)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094

    Minimum = 0
    Maximum = 3600
    NominalMinimum = 0
    NominalMaximum = 3600
    Span = 3600
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************ANGLE DEGREES, BIPOLAR, SHORTISHER******************'''
""" Angle from -180.00 to +180.00 degrees with half-degree (0.5) resolution """
class AngleDegreesBipolarShortisher:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-360 <= self.Value <= 360)

    class Values(Enum):
        # 0x1ff
        NotFitted = 511
        # 0x1fe
        Error = 510

    Minimum = -360
    Maximum = 360
    NominalMinimum = -360
    NominalMaximum = 360
    Span = 720
    Offset = 0
    Scale = 2
    ScaleMul = 2 
    ScaleDiv = 1

'''*****************ANGLE DEGREES, BIPOLAR, SHORTISH******************'''
""" Angle from -180.00 to +180.00 degrees with 20th degree resolution """
class AngleDegreesBipolarShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-3600 <= self.Value <= 3600)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094

    Minimum = -3600
    Maximum = 3600
    NominalMinimum = -3600
    NominalMaximum = 3600
    Span = 7200
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************ANGLE DEGREES, BIPOLAR******************'''
""" Angle from -180 to 180 degrees with centi-degree resolution """
class AngleDegreesBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-18000 <= self.Value <= 18000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -18000
    Maximum = 18000
    NominalMinimum = -18000
    NominalMaximum = 18000
    Span = 36000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************ANGLE DEGREES, LONG******************'''
""" Angle from 0 to 360 degrees with extremely fine resolution. """
class AngleDegreesLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 3600000000)

    class Values(Enum):
        # 0xffffffff
        NotFitted = 4294967295
        # 0xfffffffe
        Error = 4294967294

    Minimum = 0
    Maximum = 3600000000
    NominalMinimum = 0
    NominalMaximum = 3600000000
    Span = 3600000000
    Offset = 0
    Scale = 10000000
    ScaleMul = 10000000 
    ScaleDiv = 1

'''*****************ANGLE DEGREES, BIPOLAR, LONG******************'''
""" Angle from -180 to 180 degrees with extremely fine resolution (7 DP). Suitable for Lat/Long.
Google Maps works to 6 DP. E.g. -43.539036, 172.582886 is the location of my favourite table at my favourite cafe.
In UTM this is Easting 627885.74, Northing 5178106.32 (Zone = 59G).
According to https://www.gizmodo.com.au/2014/09/how-precise-is-one-degree-of-longitude-or-latitude/:
- The units digit (one decimal degree) gives a position up to 111 kilometers (60 nautical miles, about 69 miles).
It can tell us roughly what large state or country we are in.
- The first decimal place is worth up to 11.1 km:
- it can distinguish the position of one large city from a neighbouring large city.
- The second decimal place is worth up to 1.1 km:
- it can separate one village from the next.
- The third decimal place is worth up to 110 m:
- it can identify a large agricultural field or institutional campus.
- The fourth decimal place is worth up to 11 m:
- it can identify a parcel of land.
It is comparable to the typical accuracy of an uncorrected GPS unit with no interference.
- The fifth decimal place is worth up to 1.1 m:
- it distinguish trees from each other.
Accuracy to this level with commercial GPS units can only be achieved with differential correction.
- The sixth decimal place is worth up to 0.11 m:
- you can use this for laying out structures in detail, for designing landscapes, building roads.
It should be more than good enough for tracking movements of glaciers and rivers.
This can be achieved by taking painstaking measures with GPS, such as differentially corrected GPS. """
class AngleDegreesBipolarLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-1800000000 <= self.Value <= 1800000000)

    class Values(Enum):
        # 0x7fffffff
        NotFitted = 2147483647
        # 0x7ffffffe
        Error = 2147483646

    Minimum = -1800000000
    Maximum = 1800000000
    NominalMinimum = -1800000000
    NominalMaximum = 1800000000
    Span = 3600000000
    Offset = 0
    Scale = 10000000
    ScaleMul = 10000000 
    ScaleDiv = 1

'''*****************ANGLE RADIANS******************'''
""" Angle from 0 rad to 6.2832 rad (~360 deg) with 0.0001 rad (~0.006 deg) resolution. """
class AngleRadians:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 62832)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 62832
    NominalMinimum = 0
    NominalMaximum = 62832
    Span = 62832
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************ANGLE RADIANS, BIPOLAR, SHORTISH******************'''
""" Angle from -3.141 rad to +3.141 rad (~180 deg) with 0.001 rad (~0.06 deg) resolution. """
class AngleRadiansBipolarShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-3141 <= self.Value <= 3141)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094

    Minimum = -3141
    Maximum = 3141
    NominalMinimum = -3141
    NominalMaximum = 3141
    Span = 6282
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************ANGLE RADIANS, BIPOLAR******************'''
""" Angle from -3.1416 rad to +3.1416 rad (~180 deg) with 0.0001 rad (~0.006 deg) resolution. """
class AngleRadiansBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-31416 <= self.Value <= 31416)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -31416
    Maximum = 31416
    NominalMinimum = -31416
    NominalMaximum = 31416
    Span = 62832
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************SIGNAL******************'''
""" Signal from -20 to 120 % with 5-milli-% resolution """
class Signal:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-4000 <= self.Value <= 24000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766
        # 0x7ffd
        OutOfRange = 32765
        # 0x7ffc
        OutOfRangeHigh = 32764
        # 0x7ffb
        OutOfRangeLow = 32763
        # 0x7ffa
        InvalidCalibration = 32762

    Minimum = -4000
    Maximum = 24000
    NominalMinimum = 0
    NominalMaximum = 20000
    Span = 28000
    Offset = 0
    Scale = 200
    ScaleMul = 200 
    ScaleDiv = 1

'''*****************SIGNAL, SHORTISHISHISH******************'''
""" Signal from -20 to 120 % with 10-milli-% (0.01 %) resolution """
class SignalShortishishish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2000 <= self.Value <= 12000)

    class Values(Enum):
        # 0x3fff
        NotFitted = 16383
        # 0x3ffe
        Error = 16382
        # 0x3ffd
        OutOfRange = 16381
        # 0x3ffc
        OutOfRangeHigh = 16380
        # 0x3ffb
        OutOfRangeLow = 16379
        # 0x3ffa
        InvalidCalibration = 16378

    Minimum = -2000
    Maximum = 12000
    NominalMinimum = 0
    NominalMaximum = 10000
    Span = 14000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************SIGNAL, SHORTISHISH******************'''
""" Signal from -20 to 120 % with 20-milli-% (0.02 %) resolution """
class SignalShortishish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-1000 <= self.Value <= 6000)

    class Values(Enum):
        # 0x1fff
        NotFitted = 8191
        # 0x1ffe
        Error = 8190
        # 0x1ffd
        OutOfRange = 8189
        # 0x1ffc
        OutOfRangeHigh = 8188
        # 0x1ffb
        OutOfRangeLow = 8187
        # 0x1ffa
        InvalidCalibration = 8186

    Minimum = -1000
    Maximum = 6000
    NominalMinimum = 0
    NominalMaximum = 5000
    Span = 7000
    Offset = 0
    Scale = 50
    ScaleMul = 50 
    ScaleDiv = 1

'''*****************SIGNAL, SHORTISH******************'''
""" Signal from -20 to 120 % with 50-milli-% resolution """
class SignalShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-400 <= self.Value <= 2400)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094
        # 0xffd
        OutOfRange = 4093
        # 0xffc
        OutOfRangeHigh = 4092
        # 0xffb
        OutOfRangeLow = 4091
        # 0xffa
        InvalidCalibration = 4090

    Minimum = -400
    Maximum = 2400
    NominalMinimum = 0
    NominalMaximum = 2000
    Span = 2800
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************SIGNAL, BIPOLAR******************'''
""" Signal from -120 to 120 % with 5-milli-% resolution. Corresponds to bA2 signal """
class SignalBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-24000 <= self.Value <= 24000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766
        # 0x7ffd
        OutOfRange = 32765
        # 0x7ffc
        OutOfRangeHigh = 32764
        # 0x7ffb
        OutOfRangeLow = 32763
        # 0x7ffa
        InvalidCalibration = 32762

    Minimum = -24000
    Maximum = 24000
    NominalMinimum = -20000
    NominalMaximum = 20000
    Span = 48000
    Offset = 0
    Scale = 200
    ScaleMul = 200 
    ScaleDiv = 1

'''*****************SIGNAL, BIPOLAR, SHORT******************'''
""" Signal from -120 to 120 % with single-% resolution """
class SignalBipolarShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-120 <= self.Value <= 120)

    class Values(Enum):
        # 0x7f
        NotFitted = 127
        # 0x7e
        Error = 126
        # 0x7d
        OutOfRange = 125
        # 0x7c
        OutOfRangeHigh = 124
        # 0x7b
        OutOfRangeLow = 123
        # 0x7a
        InvalidCalibration = 122

    Minimum = -120
    Maximum = 120
    NominalMinimum = -100
    NominalMaximum = 100
    Span = 240
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************SIGNAL, BIPOLAR, SHORTISH******************'''
""" Signal from -400 to 400 % with 50-milli-% resolution. Used for signals that can go way out of nominal range. """
class SignalBipolarShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-8000 <= self.Value <= 8000)

    class Values(Enum):
        # 0x1fff
        NotFitted = 8191
        # 0x1ffe
        Error = 8190

    Minimum = -8000
    Maximum = 8000
    NominalMinimum = -2000
    NominalMaximum = 2000
    Span = 16000
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************SIGNAL, BIPOLAR, SHORTISHER******************'''
""" Signal from -120 to 120 % with 0.05 % resolution """
class SignalBipolarShortisher:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2400 <= self.Value <= 2400)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094
        # 0xffd
        OutOfRange = 4093
        # 0xffc
        OutOfRangeHigh = 4092
        # 0xffb
        OutOfRangeLow = 4091
        # 0xffa
        InvalidCalibration = 4090

    Minimum = -2400
    Maximum = 2400
    NominalMinimum = -2000
    NominalMaximum = 2000
    Span = 4800
    Offset = 0
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************SIGNAL, BIPOLAR, LONGISH******************'''
""" Signal from -300 to 300 % with 5-milli-% resolution. Used for signals that can go way out of nominal range. """
class SignalBipolarLongish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-60000 <= self.Value <= 60000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = -60000
    Maximum = 60000
    NominalMinimum = -20000
    NominalMaximum = 20000
    Span = 120000
    Offset = 0
    Scale = 200
    ScaleMul = 200 
    ScaleDiv = 1

'''*****************VALIDATED UINT4******************'''
""" A 4 bit unsigned integer, slightly truncated to allow for error values. """
class ValidatedUInt4:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 13)

    class Values(Enum):
        # 0xf
        NotFitted = 15
        # 0xe
        Error = 14

    Minimum = 0
    Maximum = 13
    NominalMinimum = 0
    NominalMaximum = 13
    Span = 13
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VALIDATED UINT6******************'''
""" A 6 bit unsigned integer, slightly truncated to allow for error values. """
class ValidatedUInt6:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 62)

    class Values(Enum):
        # 0x3f
        NotFitted = 63
        # 0x3e
        Error = 62

    Minimum = 0
    Maximum = 62
    NominalMinimum = 0
    NominalMaximum = 62
    Span = 62
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VALIDATED UINT8******************'''
""" An 8 bit unsigned integer, slightly truncated to allow for error values. """
class ValidatedUInt8:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 253)

    class Values(Enum):
        # 0xff
        NotFitted = 255
        # 0xfe
        Error = 254

    Minimum = 0
    Maximum = 253
    NominalMinimum = 0
    NominalMaximum = 253
    Span = 253
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VALIDATED INT8******************'''
""" An 8 bit signed integer, slightly truncated to allow for error values. """
class ValidatedInt8:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-128 <= self.Value <= 125)

    class Values(Enum):
        # 0x7f
        NotFitted = 127
        # 0x7e
        Error = 126

    Minimum = -128
    Maximum = 125
    NominalMinimum = -128
    NominalMaximum = 125
    Span = 253
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VALIDATED UINT16******************'''
""" A 16 bit unsigned integer, slightly truncated to allow for error values. """
class ValidatedUInt16:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65533)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65533
    NominalMinimum = 0
    NominalMaximum = 65533
    Span = 65533
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VALIDATED INT16******************'''
""" A 16 bit signed integer, slightly truncated to allow for error values. """
class ValidatedInt16:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32765)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32768
    Maximum = 32765
    NominalMinimum = -32768
    NominalMaximum = 32765
    Span = 65533
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VALIDATED UINT32******************'''
""" A 32 bit unsigned integer, slightly truncated to allow for error values. """
class ValidatedUInt32:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967293)

    class Values(Enum):
        # 0xffffffff
        NotFitted = 4294967295
        # 0xfffffffe
        Error = 4294967294

    Minimum = 0
    Maximum = 4294967293
    NominalMinimum = 0
    NominalMaximum = 4294967293
    Span = 4294967293
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************FOUR DIGIT PIN******************'''
""" A four digit PIN. """
class FourDigitPIN:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 9999)

    class Values(Enum):
        # 0x3fff
        NotFitted = 16383
        # 0x3ffe
        Error = 16382

    Minimum = 0
    Maximum = 9999
    NominalMinimum = 0
    NominalMaximum = 9999
    Span = 9999
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************FIVE DIGIT PIN******************'''
class FiveDigitPIN:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 99999)

    class Values(Enum):
        # 0x1ffff
        NotFitted = 131071
        # 0x1fffe
        Error = 131070

    Minimum = 0
    Maximum = 99999
    NominalMinimum = 0
    NominalMaximum = 99999
    Span = 99999
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************FREQUENCY******************'''
""" Frequency from 0 to 65500 Hz with 1 Hz resolution. """
class Frequency:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************FREQUENCY, HIGH******************'''
""" Frequency from 0 to 655000 Hz with 10 Hz resolution. """
class FrequencyHigh:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 10

'''*****************LENGTH******************'''
""" Length from 0 to 64 metres with 1 mm resolution """
class Length:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 64000
    NominalMinimum = 0
    NominalMaximum = 64000
    Span = 64000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************LENGTH, HIGH******************'''
""" Length from 0 to 640 metres with 10 mm (1 cm) resolution """
class LengthHigh:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 64000
    NominalMinimum = 0
    NominalMaximum = 64000
    Span = 64000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************LENGTH, LOW******************'''
""" Length from 0 to 6.4 metres with 0.1 mm (100 um) resolution """
class LengthLow:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 64000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 64000
    NominalMinimum = 0
    NominalMaximum = 64000
    Span = 64000
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************LENGTH, BIPOLAR******************'''
""" Length from -32 to 32 metres with milli-metre resolution """
class LengthBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32000 <= self.Value <= 32000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32000
    Maximum = 32000
    NominalMinimum = -32000
    NominalMaximum = 32000
    Span = 64000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************VOLUME******************'''
""" Volume from 0 to 65500 cm^3 (0.0655 m^3) with 1 cubic centimeter resolution. This is also the same as milli litre (ml) """
class Volume:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************UNITY SCALAR******************'''
""" Unity Scalar from 0 to 1 with 20 micro resolution. """
class UnityScalar:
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
    Scale = 50000
    ScaleMul = 50000 
    ScaleDiv = 1

'''*****************UNITY SCALAR, SHORTISH******************'''
""" Unity Scalar from 0 to 1 with 250 micro resolution. """
class UnityScalarShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4000)

    class Values(Enum):
        # 0xfff
        NotFitted = 4095
        # 0xffe
        Error = 4094

    Minimum = 0
    Maximum = 4000
    NominalMinimum = 0
    NominalMaximum = 4000
    Span = 4000
    Offset = 0
    Scale = 4000
    ScaleMul = 4000 
    ScaleDiv = 1

'''*****************UNITY SCALAR, BIPOLAR, LONG******************'''
""" Unity Scalar from -1 to 1 with 500 pico resolution. """
class UnityScalarBipolarLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2000000000 <= self.Value <= 2000000000)

    class Values(Enum):
        # 0x7fffffff
        NotFitted = 2147483647
        # 0x7ffffffe
        Error = 2147483646

    Minimum = -2000000000
    Maximum = 2000000000
    NominalMinimum = -2000000000
    NominalMaximum = 2000000000
    Span = 4000000000
    Offset = 0
    Scale = 2000000000
    ScaleMul = 2000000000 
    ScaleDiv = 1

'''*****************VELOCITY******************'''
""" Velocity from 0 to 65.500 m/s with 0.001 m/s resolution. """
class Velocity:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************VELOCITY, BIPOLAR******************'''
""" Velocity from -65.50m/s to 65.50 m/s with 0.002 m/s resolution. """
class VelocityBipolar:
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
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32750
    Maximum = 32750
    NominalMinimum = -32750
    NominalMaximum = 32750
    Span = 65500
    Offset = 0
    Scale = 500
    ScaleMul = 500 
    ScaleDiv = 1

'''*****************ANGULAR VELOCITY, COARSE******************'''
""" Velocity from 0 rad/s to +6.55 rad/s (~375 deg/s) with 0.0001 rad/s (~0.006 deg/s) resolution. """
class AngularVelocityCoarse:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************ANGULAR VELOCITY******************'''
""" Velocity from 0 rad/s to +3.275 rad/s (~188 deg/s) with 0.00005 rad/s (~0.003 deg/s) resolution. """
class AngularVelocity:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 20000
    ScaleMul = 20000 
    ScaleDiv = 1

'''*****************ANGULAR VELOCITY, BIPOLAR******************'''
""" Velocity from -3.275 rad/s to +3.275 rad/s (~188 deg/s) with 0.0001 rad/s (~0.006 deg/s) resolution. """
class AngularVelocityBipolar:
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
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32750
    Maximum = 32750
    NominalMinimum = -32750
    NominalMaximum = 32750
    Span = 65500
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************ACCELERATION, BIPOLAR******************'''
""" Acceleration from -65.50m/s2 to 65.50 m/s2 with 0.002 m/s2 resolution. """
class AccelerationBipolar:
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
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32750
    Maximum = 32750
    NominalMinimum = -32750
    NominalMaximum = 32750
    Span = 65500
    Offset = 0
    Scale = 500
    ScaleMul = 500 
    ScaleDiv = 1

'''*****************DISTANCE, VERY LOW, BIPOLAR******************'''
""" Distance from -320.00 to 320.00 m with 0.01 m resolution. """
class DistanceVeryLowBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32000 <= self.Value <= 32000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32000
    Maximum = 32000
    NominalMinimum = -32000
    NominalMaximum = 32000
    Span = 64000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************DISTANCE, LOW, BIPOLAR******************'''
""" Distance from -3200.0 to 3200.0 m with 0.1 m resolution. """
class DistanceLowBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32000 <= self.Value <= 32000)

    class Values(Enum):
        # 0x7fff
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32000
    Maximum = 32000
    NominalMinimum = -32000
    NominalMaximum = 32000
    Span = 64000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************DISTANCE, SUPER HIGH, BIPOLAR, LONG******************'''
""" Distance from -214748300.0 to 214748300.0 m with 0.1 m resolution. """
class DistanceSuperHighBipolarLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2147483000 <= self.Value <= 2147483000)

    class Values(Enum):
        # 0x7fffffff
        NotFitted = 2147483647
        # 0x7ffffffe
        Error = 2147483646

    Minimum = -2147483000
    Maximum = 2147483000
    NominalMinimum = -2147483000
    NominalMaximum = 2147483000
    Span = 4294966000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************THRUST, LONG******************'''
""" Thrust from 0 to 4,200,000 N with 1 mN resolution. """
class ThrustLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4200000000)

    class Values(Enum):
        # 0xffffffff
        NotFitted = 4294967295
        # 0xfffffffe
        Error = 4294967294

    Minimum = 0
    Maximum = 4200000000
    NominalMinimum = 0
    NominalMaximum = 4200000000
    Span = 4200000000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************THRUST, TREMENDOUSLY HIGH, LONGER******************'''
""" Thrust from 0 to 280,000,000,000 N with 1 mN resolution. """
class ThrustTremendouslyHighLonger:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 280000000000000)

    class Values(Enum):
        # 0xffffffffffff
        NotFitted = 281474976710655
        # 0xfffffffffffe
        Error = 281474976710654

    Minimum = 0
    Maximum = 280000000000000
    NominalMinimum = 0
    NominalMaximum = 280000000000000
    Span = 280000000000000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************DENSITY******************'''
""" Density from 0 to 6550.0 kg/m^3 with 0.1 kg/m^3 resolution. """
class Density:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************VOLUME FLOW RATE******************'''
""" Volume Flow Rate from 0 to 655 l/min with 0.01 l/min ( or 10 ml/min ) resolution """
class VolumeFlowRate:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************POWER, ULTRA HIGH******************'''
""" Power from 0 to 65500000 Watts (65.5 MW) with 1000 W (1 kW) resolution. """
class PowerUltraHigh:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 1000

'''*****************POWER, ULTRA HIGH, BIPOLAR******************'''
""" Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution. """
class PowerUltraHighBipolar:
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
        NotFitted = 32767
        # 0x7ffe
        Error = 32766

    Minimum = -32750
    Maximum = 32750
    NominalMinimum = -32750
    NominalMaximum = 32750
    Span = 65500
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 1000

'''*****************POWER, TREMENDOUSLY HIGH, LONG******************'''
""" Power from 0 to 42,000,000,000.00 Watts (42 TW) with 10 W (0.01 kW) resolution.
An HJ212 has an impeller rating of 1.86 kW.
An HT1000 has an impeller rating of 10.5 MW """
class PowerTremendouslyHighLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4200000000)

    class Values(Enum):
        # 0xffffffff
        NotFitted = 4294967295
        # 0xfffffffe
        Error = 4294967294

    Minimum = 0
    Maximum = 4200000000
    NominalMinimum = 0
    NominalMaximum = 4200000000
    Span = 4200000000
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 10

'''*****************COUNT, SHORTER******************'''
class CountShorter:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 55)

    class Values(Enum):
        # 0x3f
        NotFitted = 63
        # 0x3e
        Error = 62
        # 0x3d
        Unknown = 61
        # 0x38
        OutOfRangeHigh = 56

    Minimum = 0
    Maximum = 55
    NominalMinimum = 0
    NominalMaximum = 55
    Span = 55
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************SEQUENCE NUMBER, SHORTER******************'''
""" Sequence number that goes 0,1, .. 13,14,0,1, ..
15 (0x0F) represents no sequence number """
class SequenceNumberShorter:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 14)

    class Values(Enum):
        # 0xf
        _None = 15

    Minimum = 0
    Maximum = 14
    NominalMinimum = 0
    NominalMaximum = 14
    Span = 14
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DISPLACEMENT, LOW******************'''
""" Displacement from 0 to 6550.0 t with 0.1 t resolution. """
class DisplacementLow:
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65500
    NominalMinimum = 0
    NominalMaximum = 65500
    Span = 65500
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************PATCH NUMBER, SHORT******************'''
class PatchNumberShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 13)

    class Values(Enum):
        # 0xe: The Patch Number is valid, but a greater number than this type allows.
        OutOfRange = 14
        # 0xf
        NotFitted = 15

    Minimum = 0
    Maximum = 13
    NominalMinimum = 0
    NominalMaximum = 13
    Span = 13
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PATCH NUMBER******************'''
class PatchNumber:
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
        NotFitted = 255

    Minimum = 0
    Maximum = 254
    NominalMinimum = 0
    NominalMaximum = 254
    Span = 254
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************UNIX TIME******************'''
""" Point in time expressed as number of seconds since 00:00:00 Thursday, 1 January 1970,
Coordinated Universal Time (UTC), minus leap seconds. Also known as POSIX Time or
Unix Epoch time. This type can represent points in time between 1/1/1970 00:00:00 and
07/02/2106 06:28:13. """
class UnixTime:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967293)

    class Values(Enum):
        # 0xffffffff
        NotFitted = 4294967295
        # 0xfffffffe
        Error = 4294967294

    Minimum = 0
    Maximum = 4294967293
    NominalMinimum = 0
    NominalMaximum = 4294967293
    Span = 4294967293
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CENTI-SECONDS******************'''
""" Hundredths of a second. This type is not a time-interval because this one is restricted
to represent a proper fraction of a second, rather than any arbitrary time interval. """
class CentiSeconds:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 99)

    class Values(Enum):
        # 0x7f
        NotFitted = 127
        # 0x7e
        Error = 126

    Minimum = 0
    Maximum = 99
    NominalMinimum = 0
    NominalMaximum = 99
    Span = 99
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************TIME SOURCE ORDER******************'''
""" Relative Order of the Time Sources. The LOWER the number, the HIGHER the Order. """
class TimeSourceOrder:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 62)

    class Values(Enum):
        # 0x0
        Highest = 0
        # 0x1
        HighestGPS = 1
        # 0x4
        LowestGPS = 4
        # 0x5
        HighestExternal = 5
        # 0x8
        LowestExternal = 8
        # 0x9
        SupportTool = 9
        # 0xa: Time Sources of this Order and below can synchronise to other Time Sources - they are 'Sync-able'. Time Sources above this Order only synchronise to External Sources (GPS, PC, etc).
        HighestLocal = 10
        # 0x1f
        LowestLocal = 31
        # 0x3e: Time Sources of the Lowest Order can never become Time Sources for the rest of the System.
        Lowest = 62
        # 0x3f
        _None = 63

    Minimum = 0
    Maximum = 62
    NominalMinimum = 0
    NominalMaximum = 62
    Span = 62
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ENERGY******************'''
""" Energy from 0 to 6500 kWh with 0.1 kWh resolution. """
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
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = 0
    Maximum = 65000
    NominalMinimum = 0
    NominalMaximum = 65000
    Span = 65000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************FILE ID******************'''
""" Non-volatile file-system file names. This is the base type that all specific
systems should emulate to define their specific files. """
class FileID:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 4294967294)

    class Values(Enum):
        # 0x0
        _None = 0
        # 0xffffffff
        Last = 4294967295

    Minimum = 1
    Maximum = 4294967294
    NominalMinimum = 1
    NominalMaximum = 4294967294
    Span = 4294967293
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************INTERNET PORT******************'''
""" A port number is a 16-bit unsigned integer, thus ranging from 0 to 65535.
For TCP, port number 0 is reserved and cannot be used, while for UDP,
the source port is optional and a value of zero means no port.
Note that this is a 17 bit type only to encode special HJ Not Fitted/Error values.
Therefore IF (and ONLY IF) it Is In Range it can be safely cast to a uint16_t. """
class InternetPort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65535)

    class Values(Enum):
        # 0x1ffff
        NotFitted = 131071
        # 0x1fffe
        Error = 131070

    Minimum = 0
    Maximum = 65535
    NominalMinimum = 0
    NominalMaximum = 65535
    Span = 65535
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************HOLDING REGISTER ADDRESS******************'''
""" A 16 bit unsigned integer representing a MODBUS address, slightly truncated to allow for a NotFitted value.
No Error value is supplied. """
class HoldingRegisterAddress:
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
        NotFitted = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************EXTERNAL ELECTRICAL SYSTEM FUNCTION INDEX******************'''
""" Global index for an external electrical system function """
class ExternalElectricalSystemFunctionIndex:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 1022)

    class Values(Enum):
        # 0x3ff
        NotFitted = 1023

    Minimum = 0
    Maximum = 1022
    NominalMinimum = 0
    NominalMaximum = 1022
    Span = 1022
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************EXTERNAL ELECTRICAL SYSTEM FUNCTION SUB-SECTION******************'''
""" Index for a sub-section of an external electrical system function """
class ExternalElectricalSystemFunctionSubSection:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 7)

    class Values(Enum):
        # 0xc
        NotFitted = 12

    Minimum = 0
    Maximum = 7
    NominalMinimum = 0
    NominalMaximum = 7
    Span = 7
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************STRING GROUP ID******************'''
""" A "String Group" consists of one or more battery strings connected in parallel. Typically a String Group
would connect to the DC-Bus via a DC-DC Converter. """
class StringGroupID:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 62)

    class Values(Enum):
        # 0x3f
        NotFitted = 63

    Minimum = 0
    Maximum = 62
    NominalMinimum = 0
    NominalMaximum = 62
    Span = 62
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************IPV4 SUBNET PREFIX******************'''
""" A 32-bit IPv4 Address is divided into a network prefix and a host identifier.
This type represents the number of bits used for the network prefix, which can range from 0 to 32.
The remainder are used for the host identifier. Common values are multiples of 8.
An IPv4 Address subnet mask based on this prefix can be created via HJTypes::Convert::ToSubnetMask. """
class IPv4SubnetPrefix:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 32)

    class Values(Enum):
        # 0x0: 0.0.0.0
        _0 = 0
        # 0x1: 128.0.0.0
        _1 = 1
        # 0x2: 192.0.0.0
        _2 = 2
        # 0x3: 224.0.0.0
        _3 = 3
        # 0x4: 240.0.0.0
        _4 = 4
        # 0x5: 248.0.0.0
        _5 = 5
        # 0x6: 252.0.0.0
        _6 = 6
        # 0x7: 254.0.0.0
        _7 = 7
        # 0x8: 255.0.0.0
        _8 = 8
        # 0x9: 255.128.0.0
        _9 = 9
        # 0xa: 255.192.0.0
        _10 = 10
        # 0xb: 255.224.0.0
        _11 = 11
        # 0xc: 255.240.0.0
        _12 = 12
        # 0xd: 255.248.0.0
        _13 = 13
        # 0xe: 255.252.0.0
        _14 = 14
        # 0xf: 255.254.0.0
        _15 = 15
        # 0x10: 255.255.0.0
        _16 = 16
        # 0x11: 255.255.128.0
        _17 = 17
        # 0x12: 255.255.192.0
        _18 = 18
        # 0x13: 255.255.224.0
        _19 = 19
        # 0x14: 255.255.240.0
        _20 = 20
        # 0x15: 255.255.248.0
        _21 = 21
        # 0x16: 255.255.252.0
        _22 = 22
        # 0x17: 255.255.254.0
        _23 = 23
        # 0x18: 255.255.255.0
        _24 = 24
        # 0x19: 255.255.255.128
        _25 = 25
        # 0x1a: 255.255.255.192
        _26 = 26
        # 0x1b: 255.255.255.224
        _27 = 27
        # 0x1c: 255.255.255.240
        _28 = 28
        # 0x1d: 255.255.255.248
        _29 = 29
        # 0x1e: 255.255.255.252
        _30 = 30
        # 0x1f: 255.255.255.254
        _31 = 31
        # 0x20: 255.255.255.255
        _32 = 32
        # 0x3f
        NotFitted = 63
        # 0x3e
        Error = 62

    Minimum = 0
    Maximum = 32
    NominalMinimum = 0
    NominalMaximum = 32
    Span = 32
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************STEERING ANGLE - STEERING OUTPUT PAIR******************'''
class SteeringAngleSteeringOutputPair:
    def __init__(self, steeringangle, steeringoutput):
        self.SteeringAngle = steeringangle
        self.SteeringOutput = steeringoutput
    
    def __str__(self):
        return ', '.join([str(self.SteeringAngle), str(self.SteeringOutput)])
    
    def __repr__(self):
        return ', '.join([str(self.SteeringAngle), str(self.SteeringOutput)])
    
    def IsValid(self):
        return self.SteeringAngle.IsValid() and self.SteeringOutput.IsValid()


'''*****************REVERSE CYLINDER - REVERSE OUTPUT PAIR******************'''
class ReverseCylinderReverseOutputPair:
    def __init__(self, reversecylinder, reverseoutput):
        self.ReverseCylinder = reversecylinder
        self.ReverseOutput = reverseoutput
    
    def __str__(self):
        return ', '.join([str(self.ReverseCylinder), str(self.ReverseOutput)])
    
    def __repr__(self):
        return ', '.join([str(self.ReverseCylinder), str(self.ReverseOutput)])
    
    def IsValid(self):
        return self.ReverseCylinder.IsValid() and self.ReverseOutput.IsValid()


'''*****************SHAFT SPEED - THROTTLE DEMAND PAIR******************'''
class ShaftSpeedThrottleDemandPair:
    def __init__(self, shaftspeed, throttledemand):
        self.ShaftSpeed = shaftspeed
        self.ThrottleDemand = throttledemand
    
    def __str__(self):
        return ', '.join([str(self.ShaftSpeed), str(self.ThrottleDemand)])
    
    def __repr__(self):
        return ', '.join([str(self.ShaftSpeed), str(self.ThrottleDemand)])
    
    def IsValid(self):
        return self.ShaftSpeed.IsValid() and self.ThrottleDemand.IsValid()


'''*****************SHAFT SPEED - POWER PAIR******************'''
class ShaftSpeedPowerPair:
    def __init__(self, shaftspeed, power):
        self.ShaftSpeed = shaftspeed
        self.Power = power
    
    def __str__(self):
        return ', '.join([str(self.ShaftSpeed), str(self.Power)])
    
    def __repr__(self):
        return ', '.join([str(self.ShaftSpeed), str(self.Power)])
    
    def IsValid(self):
        return self.ShaftSpeed.IsValid() and self.Power.IsValid()


'''*****************DEPRECATED VESSEL THRUST ALLOCATION ENVELOPE******************'''
class DEPRECATEDVesselThrustAllocationEnvelope:
    def __init__(self, surgemax, swaymax, yawmax):
        self.SurgeMax = surgemax
        self.SwayMax = swaymax
        self.YawMax = yawmax
    
    def __str__(self):
        return ', '.join([str(self.SurgeMax), str(self.SwayMax), str(self.YawMax)])
    
    def __repr__(self):
        return ', '.join([str(self.SurgeMax), str(self.SwayMax), str(self.YawMax)])
    
    def IsValid(self):
        return self.SurgeMax.IsValid() and self.SwayMax.IsValid() and self.YawMax.IsValid()


'''*****************VESSEL THRUST ALLOCATION ENVELOPE******************'''
class VesselThrustAllocationEnvelope:
    def __init__(self, surgeasternmax, swaymax, yawmax, surgeaheadmax):
        self.SurgeAsternMax = surgeasternmax
        self.SwayMax = swaymax
        self.YawMax = yawmax
        self.SurgeAheadMax = surgeaheadmax
    
    def __str__(self):
        return ', '.join([str(self.SurgeAsternMax), str(self.SwayMax), str(self.YawMax), str(self.SurgeAheadMax)])
    
    def __repr__(self):
        return ', '.join([str(self.SurgeAsternMax), str(self.SwayMax), str(self.YawMax), str(self.SurgeAheadMax)])
    
    def IsValid(self):
        return self.SurgeAsternMax.IsValid() and self.SwayMax.IsValid() and self.YawMax.IsValid() and self.SurgeAheadMax.IsValid()


'''*****************VESSEL AXIS CONTROL GAINS******************'''
class VesselAxisControlGains:
    def __init__(self, positionkp, ratekp, rateki, ratekaw, ratekfftb, ratekff):
        self.PositionKp = positionkp
        self.RateKp = ratekp
        self.RateKi = rateki
        self.RateKaw = ratekaw
        self.RateKfftb = ratekfftb
        self.RateKff = ratekff
    
    def __str__(self):
        return ', '.join([str(self.PositionKp), str(self.RateKp), str(self.RateKi), str(self.RateKaw), str(self.RateKfftb), str(self.RateKff)])
    
    def __repr__(self):
        return ', '.join([str(self.PositionKp), str(self.RateKp), str(self.RateKi), str(self.RateKaw), str(self.RateKfftb), str(self.RateKff)])
    
    def IsValid(self):
        return self.PositionKp.IsValid() and self.RateKp.IsValid() and self.RateKi.IsValid() and self.RateKaw.IsValid() and self.RateKfftb.IsValid() and self.RateKff.IsValid()


'''*****************VESSEL AXIS TIME INTERVALS******************'''
class VesselAxisTimeIntervals:
    def __init__(self, surge, sway, yaw):
        self.Surge = surge
        self.Sway = sway
        self.Yaw = yaw
    
    def __str__(self):
        return ', '.join([str(self.Surge), str(self.Sway), str(self.Yaw)])
    
    def __repr__(self):
        return ', '.join([str(self.Surge), str(self.Sway), str(self.Yaw)])
    
    def IsValid(self):
        return self.Surge.IsValid() and self.Sway.IsValid() and self.Yaw.IsValid()


'''*****************JET OFFSET******************'''
class JetOffset:
    def __init__(self, inx, iny):
        self.InX = inx
        self.InY = iny
    
    def __str__(self):
        return ', '.join([str(self.InX), str(self.InY)])
    
    def __repr__(self):
        return ', '.join([str(self.InX), str(self.InY)])
    
    def IsValid(self):
        return self.InX.IsValid() and self.InY.IsValid()


'''*****************SENSOR RATIO - HYDRAULIC EXTENSION PAIR******************'''
class SensorRatioHydraulicExtensionPair:
    def __init__(self, sensorratio, hydraulicextension):
        self.SensorRatio = sensorratio
        self.HydraulicExtension = hydraulicextension
    
    def __str__(self):
        return ', '.join([str(self.SensorRatio), str(self.HydraulicExtension)])
    
    def __repr__(self):
        return ', '.join([str(self.SensorRatio), str(self.HydraulicExtension)])
    
    def IsValid(self):
        return self.SensorRatio.IsValid() and self.HydraulicExtension.IsValid()


'''*****************IPV4 ADDRESS******************'''
class IPv4Address:
    def __init__(self, address0, address1, address2, address3):
        self.Address0 = address0
        self.Address1 = address1
        self.Address2 = address2
        self.Address3 = address3
    
    def __str__(self):
        return ', '.join([str(self.Address0), str(self.Address1), str(self.Address2), str(self.Address3)])
    
    def __repr__(self):
        return ', '.join([str(self.Address0), str(self.Address1), str(self.Address2), str(self.Address3)])
    
    def IsValid(self):
        return self.Address0.IsValid() and self.Address1.IsValid() and self.Address2.IsValid() and self.Address3.IsValid()

IPv4Address.Invalid = IPv4Address(0, 0, 0, 0)

'''*****************INPUT - DEMAND PAIR******************'''
class InputDemandPair:
    def __init__(self, input, demand):
        self.Input = input
        self.Demand = demand
    
    def __str__(self):
        return ', '.join([str(self.Input), str(self.Demand)])
    
    def __repr__(self):
        return ', '.join([str(self.Input), str(self.Demand)])
    
    def IsValid(self):
        return self.Input.IsValid() and self.Demand.IsValid()


'''*****************PROPULSION POWER - GENSET CONTRIBUTION PAIR******************'''
class PropulsionPowerGensetContributionPair:
    def __init__(self, requiredpropulsionpower, gensetcontribution):
        self.RequiredPropulsionPower = requiredpropulsionpower
        self.GensetContribution = gensetcontribution
    
    def __str__(self):
        return ', '.join([str(self.RequiredPropulsionPower), str(self.GensetContribution)])
    
    def __repr__(self):
        return ', '.join([str(self.RequiredPropulsionPower), str(self.GensetContribution)])
    
    def IsValid(self):
        return self.RequiredPropulsionPower.IsValid() and self.GensetContribution.IsValid()


'''*****************MODBUS SOURCE BINDING******************'''
class ModbusSourceBinding:
    def __init__(self, address, sourceid):
        self.Address = address
        self.SourceID = sourceid
    
    def __str__(self):
        return ', '.join([str(self.Address), str(self.SourceID)])
    
    def __repr__(self):
        return ', '.join([str(self.Address), str(self.SourceID)])
    
    def IsValid(self):
        return self.Address.IsValid() and self.SourceID.IsValid()


'''*****************DIO CONFIGURATION******************'''
class DIOConfiguration:
    def __init__(self, output, input, activestate, pulsetime):
        self.Output = output
        self.Input = input
        self.ActiveState = activestate
        self.PulseTime = pulsetime
    
    def __str__(self):
        return ', '.join([str(self.Output), str(self.Input), str(self.ActiveState), str(self.PulseTime)])
    
    def __repr__(self):
        return ', '.join([str(self.Output), str(self.Input), str(self.ActiveState), str(self.PulseTime)])
    
    def IsValid(self):
        return self.Output.IsValid() and self.Input.IsValid() and self.ActiveState.IsValid() and self.PulseTime.IsValid()


'''*****************ELECTRICAL SYSTEM INTERFACE IDENTIFIER******************'''
class ElectricalSystemInterfaceIdentifier:
    def __init__(self, position, instance):
        self.Position = position
        self.Instance = instance
    
    def __str__(self):
        return ', '.join([str(self.Position), str(self.Instance)])
    
    def __repr__(self):
        return ', '.join([str(self.Position), str(self.Instance)])
    
    def IsValid(self):
        return self.Position.IsValid() and self.Instance.IsValid()


'''*****************ELECTRICAL SYSTEM SUB-CODE INSTANCE BASED******************'''
class ElectricalSystemSubCodeInstanceBased:
    def __init__(self, scope, instance):
        self.Scope = scope
        self.Instance = instance
    
    def __str__(self):
        return ', '.join([str(self.Scope), str(self.Instance)])
    
    def __repr__(self):
        return ', '.join([str(self.Scope), str(self.Instance)])
    
    def IsValid(self):
        return self.Scope.IsValid() and self.Instance.IsValid()


'''*****************ELECTRICAL SYSTEM SUB-CODE SYSTEM BASED******************'''
class ElectricalSystemSubCodeSystemBased:
    def __init__(self, scope, system, subsystem):
        self.Scope = scope
        self.System = system
        self.SubSystem = subsystem
    
    def __str__(self):
        return ', '.join([str(self.Scope), str(self.System), str(self.SubSystem)])
    
    def __repr__(self):
        return ', '.join([str(self.Scope), str(self.System), str(self.SubSystem)])
    
    def IsValid(self):
        return self.Scope.IsValid() and self.System.IsValid() and self.SubSystem.IsValid()


