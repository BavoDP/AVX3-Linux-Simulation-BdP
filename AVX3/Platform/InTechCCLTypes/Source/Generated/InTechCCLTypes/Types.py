""" Protocol level InTechCCLTypes formats definition, version 0.21, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/InTechCCLTypes/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

class Discrete(Enum):
    # 0x0
    _False = 0
    # 0x1
    _True = 1
    # 0x3
    SignalNotAvailable = 3

class ButtonState(Enum):
    # 0x0
    NotPressed = 0
    # 0x1
    Pressed = 1
    # 0x2
    Error = 2
    # 0x3
    SignalNotAvailable = 3

class SleepRequest(Enum):
    # 0x0
    _None = 0
    # 0x1
    PreventSleep = 1
    # 0x2
    ForceSleep = 2
    # 0x3
    SignalNotAvailable = 3

class SilentRequest(Enum):
    # 0x0
    _None = 0
    # 0x1
    ForceSilent = 1
    # 0x3
    SignalNotAvailable = 3

class SwitchStateDemand(Enum):
    # 0x0
    Open = 0
    # 0x1
    Closed = 1
    # 0x3
    SignalNotAvailable = 3

class RestartSignal(Enum):
    # 0x0
    _False = 0
    # 0x1
    _True = 1
    # 0x2
    Abort = 2

class SwitchStateFeedback(Enum):
    # 0x0
    Open = 0
    # 0x1
    Closed = 1
    # 0x2
    Error = 2
    # 0x3
    SignalNotAvailable = 3

class AggregatedSwitchStateFeedback(Enum):
    # 0x0: Both 0b00 and 0b11 are defined in the dbc as SNA.
    SignalNotAvailable0b00 = 0
    # 0x1
    Low = 1
    # 0x2
    High = 2
    # 0x3: Both 0b00 and 0b11 are defined in the dbc as SNA.
    SignalNotAvailable0b11 = 3

class FakeDisconnectDemand(Enum):
    # 0x0
    SignalNotAvailable = 0
    # 0x1
    Default = 1
    # 0x2
    Disconnect = 2

class AirConditioningPrecondition(Enum):
    # 0x0
    OnlyWarmWaterandVentilation = 0
    # 0x1
    HotWaterandHeating = 1
    # 0x2
    NoHotWaterCoolingorVent = 2
    # 0x3
    SignalNotAvailable = 3

class LockState(Enum):
    # 0x0
    LockOpen = 0
    # 0x1
    LockClosed = 1
    # 0x2
    Error = 2
    # 0x3
    Moving = 3
    # 0x4
    Unclear = 4
    # 0xf
    SignalNotAvailable = 15

class CCSPlugType(Enum):
    # 0x0
    NotConnected = 0
    # 0x1
    Type1NotLatched = 1
    # 0x2
    Type1Latched = 2
    # 0x3
    Type2Connected13A = 3
    # 0x4
    Type2Connected20A = 4
    # 0x5
    Type2Connected32A = 5
    # 0x6
    Type2Connected63A = 6
    # 0xe
    Invalid = 14
    # 0xf
    SignalNotAvailable = 15

class EVSEIDSequenceNumber(Enum):
    # 0x0
    EVSEID1 = 0
    # 0x1
    EVSEID2 = 1
    # 0x2
    EVSEID3 = 2
    # 0x3
    EVSEID4 = 3
    # 0x4
    EVSEID5 = 4
    # 0x5
    EVSEID6 = 5
    # 0x6
    muxLen = 6
    # 0xf
    SignalNotAvailable = 15

class CCLState(Enum):
    # 0x0
    StartUp = 0
    # 0x1
    StandBy = 1
    # 0x2
    Connected = 2
    # 0x3
    Charging = 3
    # 0x4
    SafeState = 4
    # 0x5
    DiagnosticCCL = 5
    # 0x6
    DiagnosticCMS = 6
    # 0x7
    ACSleep = 7
    # 0xf
    SignalNotAvailable = 15

class WakeupReason(Enum):
    # 0x0
    Unknown = 0
    # 0x1
    WU_IN = 1
    # 0x2
    PlugConnectRelease = 2
    # 0x3
    VCU_CAN = 3
    # 0x4
    CHARGING_CAN = 4
    # 0x5
    PlugConnect = 5
    # 0x6
    PlugRelease = 6
    # 0x7
    EVSE = 7
    # 0x8
    MCUFaultPin = 8
    # 0x9
    AutoWakeUp = 9
    # 0xa
    LongDurationTimer = 10
    # 0xf
    SignalNotAvailable = 15

class EVSEACDCParameterID(Enum):
    # 0x0
    DCMaxDischargeValues = 0
    # 0x1
    DCMinDischargeValues = 1
    # 0x2
    ACDCMinChargePower = 2
    # 0x3
    ACMaxChargePower = 3
    # 0x4
    ACPresentActivePower = 4
    # 0x5
    ACTargetActivePower = 5
    # 0x6
    ACTargetReactivePower = 6
    # 0x7
    muxLen = 7
    # 0xf
    SignalNotAvailable = 15

class HighVoltageSwitchState(Enum):
    # 0x0
    Open = 0
    # 0x1
    ReadyToClose = 1
    # 0x2
    Closed = 2
    # 0x3
    Error = 3
    # 0xf
    SignalNotAvailable = 15

class EVSEStatus(Enum):
    # 0x0
    EVSENotReady = 0
    # 0x1
    EVSEReady = 1
    # 0x2
    EVSEShutdown = 2
    # 0x3
    EVSEUtilityInterruptEvent = 3
    # 0x4
    EVSEIsolationMonitoringActive = 4
    # 0x5
    EVSEEmergencyShutdown = 5
    # 0x6
    EVSEMalfunction = 6
    # 0xe
    Invalid = 14
    # 0xf
    SignalNotAvailable = 15

class ChargingProtocol(Enum):
    # 0x0
    NotDefined = 0
    # 0x1
    DIN70121 = 1
    # 0x2
    ISO15118 = 2
    # 0x3
    NotSupported = 3
    # 0x4
    ISO1511820DC = 4
    # 0x5
    ISO1511820AC = 5
    # 0xf
    SignalNotAvailable = 15

class ChargingMode(Enum):
    # 0x0
    _None = 0
    # 0x1
    NotSupported = 1
    # 0x2
    Mode1 = 2
    # 0x3
    Mode2 = 3
    # 0x4
    Mode3 = 4
    # 0x5
    Mode4 = 5
    # 0x7
    SignalNotAvailable = 7

class PlugState(Enum):
    # 0x0
    NoPlug = 0
    # 0x1
    PlugPresent = 1
    # 0x2
    ACPlugPresent = 2
    # 0x3
    Defect = 3
    # 0xf
    SignalNotAvailable = 15

class EVSEState(Enum):
    # 0x0
    Default = 0
    # 0x1
    Init = 1
    # 0x2
    Authentification = 2
    # 0x3
    Parameter = 3
    # 0x4
    Isolation = 4
    # 0x5
    PreCharge = 5
    # 0x6
    Charge = 6
    # 0x7
    Welding = 7
    # 0x8
    StopCharge = 8
    # 0x9
    SessionStop = 9
    # 0xa
    ShutOff = 10
    # 0xb
    Paused = 11
    # 0xc
    Error = 12
    # 0xd
    Resume = 13
    # 0xf
    SignalNotAvailable = 15

class VDV261VehicleConditioningParameterID(Enum):
    # 0x0
    MultiplexedMessageNo0 = 0
    # 0x1
    MultiplexedMessageNo1 = 1
    # 0x2
    MultiplexedMessageNo2 = 2
    # 0x3
    MultiplexedMessageNo3 = 3
    # 0x4
    MultiplexedMessageNo4 = 4
    # 0xf
    SignalNotAvailable = 15

class ControlPilotState(Enum):
    # 0x0
    A = 0
    # 0x1
    B = 1
    # 0x2
    C = 2
    # 0x3
    D = 3
    # 0x4
    E = 4
    # 0x5
    F = 5
    # 0xe
    Invalid = 14
    # 0xf
    SignalNotAvailable = 15

class VCUErrorNumber(Enum):
    # 0x0
    NoError = 0
    # 0x1
    FailedRESSTemperatureInhibit = 1
    # 0x2
    FailedEVShiftPosition = 2
    # 0x3
    FailedChargerConnectorLockFault = 3
    # 0x4
    FailedEVRESSMalfunction = 4
    # 0x5
    FailedChargingCurrentDiff = 5
    # 0x6
    FailedChargingVoltageOOR = 6
    # 0x7
    ReservedA = 7
    # 0x8
    ReservedB = 8
    # 0x9
    ReservedC = 9
    # 0xa: Incom-patible? -plete?
    FailedChargingSystemIncom = 10
    # 0xb
    NoData = 11

''' Precondition here is in the sense of VDV261, where the EVSE supplies power to "precondition" the vehicle for passengers: i.e. Hotel for Air Con/Heating, etc.
It is not Precondition in the usual logical sense of "A is a precondition for B" '''
class EVSEPrecondition(Enum):
    # 0x0
    No = 0
    # 0x1
    Yes = 1
    # 0xff
    SignalNotAvailable = 255

class CCLErrorNumber(Enum):
    # 0x0
    NoError = 0
    # 0x1: [sic]
    CommnicationIncompatible = 1
    # 0x2
    CommunicationIntermitted = 2
    # 0x3
    PlugNotDetected = 3
    # 0x4: [sic]
    TemperatureToHigh = 4
    # 0x5
    IsolationError = 5
    # 0x6
    PaymentIncompatible = 6
    # 0x7
    PreChargeError = 7
    # 0x8
    UnknownDCTemperature = 8
    # 0x9
    LockingNotPossible = 9
    # 0xa
    SECCError = 10
    # 0xb
    HVReadyTimeout = 11
    # 0xc
    IsolationTimeout = 12
    # 0xd
    HVSWTimeout = 13
    # 0xe
    UnknownACTemperature = 14
    # 0xf
    UnknownSwitchState = 15
    # 0x10
    UnknownStatemachineState = 16
    # 0x11
    LockLost = 17
    # 0x12
    ReverseCurrentFlowOverLimit = 18
    # 0x13
    EmergencyDisconnectReceived = 19
    # 0x14
    CPValueOutOfRange = 20
    # 0x15
    HVSWStartupError = 21
    # 0x16
    S2OpenRequestReceived = 22
    # 0x17
    MinCurrentIncompatible = 23
    # 0x18
    MinVoltageIncompatible = 24
    # 0x19
    MaxVoltageIncompatible = 25
    # 0x1a
    StopReceivedByCommunication = 26
    # 0x1b
    ExternalSwitchFailure = 27
    # 0x1c
    MissingLockPermission = 28
    # 0x1d
    MissingEVMaxCurrent = 29
    # 0x1e
    MissingEVMaxVoltage = 30
    # 0x1f
    MissingDCHighLevelCommunication = 31
    # 0x20
    MissingEVSELimits = 32
    # 0x21
    UnknownVehicleVoltage = 33
    # 0x22
    UnknownInletVoltage = 34
    # 0x23
    UnknownChargingCurrent = 35
    # 0x24
    VCUCANComIntermitted = 36
    # 0x25
    CHARGINGCANComIntermitted = 37
    # 0x26
    PPMeasuringError = 38
    # 0x27: [sic]
    BCBNotSucessful = 39
    # 0x28
    NormalShutdownTimeout = 40
    # 0x29: Was Communication Stack Error
    EVErrorDetected = 41
    # 0x2a
    MissingCpSignal = 42
    # 0x2b
    EVSEIncompatible = 43
    # 0x2c
    MissingChargePermission = 44
    # 0x2d
    WeldingSequenceError = 45
    # 0x2e
    UnlockPermissionFailure = 46
    # 0x2f
    WeldingTimeout = 47
    # 0x30: [sic]
    LostOfHvReady = 48
    # 0x31
    ACUnintendedUnlockpermisson = 49
    # 0x32
    SwitchNotClosedWhileCharging = 50
    # 0x33
    LockError = 51
    # 0x34
    UnknownEVSOC = 52
    # 0x35
    EVSEBABNotSuccessful = 53
    # 0x36
    CMSCommunicationIntermitted = 54
    # 0x37
    HLCProtocolIssue = 55
    # 0x38
    SLACCommunicationError = 56
    # 0x39
    VDV261CommunicationIssue = 57
    # 0x3a
    DutyCycleStartUpIssue = 58
    # 0x3b
    CertificateIssue = 59
    # 0x63: Appl->Application?
    SafeStateApplStateError = 99
    # 0x64
    SafeStateSwitchCtrl = 100
    # 0x65
    SafeStateInletCtrl = 101
    # 0x66
    SafeStateTempCtrl = 102
    # 0x67
    SafeStateCPPlugCtrl = 103
    # 0x68
    SafeStateNoLockWhileHV = 104
    # 0x69
    SafeStateNegativeCurrentWhileCharging = 105
    # 0x6a
    SafeStateOvertemp = 106
    # 0x6b
    SafeStateNoPlugWhileCharging = 107
    # 0x6c
    SafeStateOvervoltage = 108
    # 0x6d
    SafeStateUndervoltage = 109
    # 0x6e
    SafeStateOvercurrent = 110
    # 0x6f
    SafeStateE2EProtectionCRC = 111
    # 0x70
    SafeStateE2EProtectionSEQ = 112
    # 0x71
    SafeStatePlatformOvertemperature = 113
    # 0x72
    SafeStateEmergencyDisconnect = 114
    # 0x73
    SafeStateParamCheck = 115
    # 0x74
    SafeStateOutDatedBootloader = 116
    # 0x75
    SafeStateInterlockCtrl = 117
    # 0x76
    SafeStateSafetySupervisor = 118
    # 0x77
    SafeStateInternalSupply = 119
    # 0xffff
    SignalNotAvailable = 65535

class VDV261ChargeState(Enum):
    # 0x0
    ReadyToCharge = 0
    # 0x1
    Charging = 1
    # 0x2
    ChargingImpossible = 2
    # 0xff
    SignalNotAvailable = 255


# Other stuff

'''*****************ISO15118-20 LIMIT SETTINGS PARAMETER ID******************'''
class ISO1511820LimitSettingsParameterID:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4)

    Minimum = 0
    Maximum = 4
    NominalMinimum = 0
    NominalMaximum = 4
    Span = 4
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************COUNTER, SHORT******************'''
""" A value from 0 to 15, usually as a wrapping sequence counter """
class CounterShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 15)

    Minimum = 0
    Maximum = 15
    NominalMinimum = 0
    NominalMaximum = 15
    Span = 15
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************POWER SCHEDULE INDEX******************'''
""" Actually works like a bitmask, but the values aren't defined in the dbc. """
class PowerScheduleIndex:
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
        # 0x1: 0b01
        Scheduled = 1
        # 0x2: 0b10
        Dynamic = 2
        # 0x3: 0b11
        Both = 3
        # 0xff: was: Description for the value '0x0'
        SignalNotAvailable = 255

    Minimum = 0
    Maximum = 254
    NominalMinimum = 0
    NominalMaximum = 254
    Span = 254
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************EVSE FINAL ID SEGMENT, TRUNCATED******************'''
class EVSEFinalIDSegmentTruncated:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 16777215)

    Minimum = 0
    Maximum = 16777215
    NominalMinimum = 0
    NominalMaximum = 16777215
    Span = 16777215
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VDC261 FINAL ID SEGMENT, TRUNCATED******************'''
class VDC261FinalIDSegmentTruncated:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 16777215)

    class Values(Enum):
        # 0xffffff
        SignalNotAvailable = 16777215

    Minimum = 0
    Maximum = 16777215
    NominalMinimum = 0
    NominalMaximum = 16777215
    Span = 16777215
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CHECKSUM, 32******************'''
class Checksum32:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967295)

    class Values(Enum):
        # 0xffffffff
        SignalNotAvailable = 4294967295

    Minimum = 0
    Maximum = 4294967295
    NominalMinimum = 0
    NominalMaximum = 4294967295
    Span = 4294967295
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************UNIX TIME******************'''
class UnixTime:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 281474976710655)

    Minimum = 0
    Maximum = 281474976710655
    NominalMinimum = 0
    NominalMaximum = 281474976710655
    Span = 281474976710655
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ID SEGMENT******************'''
class IDSegment:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 72057594037927904)

    Minimum = 0
    Maximum = 72057594037927904
    NominalMinimum = 0
    NominalMaximum = 72057594037927904
    Span = 72057594037927904
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DUTY CYCLE******************'''
""" Duty Cycle from 0% to 100% with 1% resolution. """
class DutyCycle:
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
        # 0x7e
        Invalid = 126
        # 0x7f
        SignalNotAvailable = 127

    Minimum = 0
    Maximum = 100
    NominalMinimum = 0
    NominalMaximum = 100
    Span = 100
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************STATE OF CHARGE******************'''
""" Percentage of SoC from 0% to 100% with 0.5% resolution. """
class StateOfCharge:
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
        SignalNotAvailable = 255

    Minimum = 0
    Maximum = 200
    NominalMinimum = 0
    NominalMaximum = 200
    Span = 200
    Offset = 0
    Scale = 2
    ScaleMul = 2 
    ScaleDiv = 1

'''*****************LED BRIGHTNESS******************'''
""" LED Brightness from 0% to 100% with 0.1% resolution. """
class LEDBrightness:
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
        SignalNotAvailable = 1023

    Minimum = 0
    Maximum = 1000
    NominalMinimum = 0
    NominalMaximum = 1000
    Span = 1000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************RAMP RATE******************'''
class RampRate:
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
        # 0xff: was: Description for the value '0x0'
        SignalNotAvailable = 255

    Minimum = 0
    Maximum = 254
    NominalMinimum = 0
    NominalMaximum = 254
    Span = 254
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************CURRENT, VERY LOW, SHORT******************'''
""" Current from 0A to 50A with 200mA resolution. """
class CurrentVeryLowShort:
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
        SignalNotAvailable = 255

    Minimum = 0
    Maximum = 250
    NominalMinimum = 0
    NominalMaximum = 250
    Span = 250
    Offset = 0
    Scale = 5
    ScaleMul = 5 
    ScaleDiv = 1

'''*****************CURRENT******************'''
""" Current from 0A to 3,276A with 100mA resolution. """
class Current:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 32760)

    class Values(Enum):
        # 0xffff
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 32760
    NominalMinimum = 0
    NominalMaximum = 32760
    Span = 32760
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************CURRENT, BIPOLAR******************'''
""" Current from -3,250A to 3,250A with 100mA resolution. """
class CurrentBipolar:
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
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 65000
    NominalMinimum = 0
    NominalMaximum = 65000
    Span = 65000
    Offset = -32500
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************CURRENT, HIGH******************'''
""" Current from 0A to 6,500A with 100mA resolution. """
class CurrentHigh:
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
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 65000
    NominalMinimum = 0
    NominalMaximum = 65000
    Span = 65000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************CURRENT, DISCHARGE******************'''
""" Current from 0 to 3,250A with 100mA resolution.

Not standard HJ convention naming, but this has the same range as the negative values as Current, Bipolar, and is only used for Discharge.
It seems like this type has been deliberately chosen to be convenient like this, so this naming reflects that. """
class CurrentDischarge:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 32500)

    class Values(Enum):
        # 0xffff
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 32500
    NominalMinimum = 0
    NominalMaximum = 32500
    Span = 32500
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************TEMPERATURE, AMBIENT******************'''
class TemperatureAmbient:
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
        SignalNotAvailable = 255

    Minimum = 0
    Maximum = 254
    NominalMinimum = 0
    NominalMaximum = 254
    Span = 254
    Offset = -50
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TEMPERATURE******************'''
""" Temperature from -50 degrees-Celsius to 150 degrees-Celsius with 0.1 degrees-Celsius resolution. """
class Temperature:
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
        # 0xffe1
        High = 65505
        # 0xfff0
        Low = 65520
        # 0xfffe
        Error = 65534
        # 0xffff
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 2000
    NominalMinimum = 0
    NominalMaximum = 2000
    Span = 2000
    Offset = -500
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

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
        return (0 <= self.Value <= 4094)

    class Values(Enum):
        # 0xfff
        SignalNotAvailable = 4095

    Minimum = 0
    Maximum = 4094
    NominalMinimum = 0
    NominalMaximum = 4094
    Span = 4094
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************RESISTANCE, SHORT******************'''
class ResistanceShort:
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
        SignalNotAvailable = 255

    Minimum = 0
    Maximum = 254
    NominalMinimum = 0
    NominalMaximum = 254
    Span = 254
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 20

'''*****************RESISTANCE******************'''
class Resistance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 1600)

    class Values(Enum):
        # 0xfffd
        VALIDHIGH = 65533
        # 0xfffe
        Error = 65534
        # 0xffff
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 1600
    NominalMinimum = 0
    NominalMaximum = 1600
    Span = 1600
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VOLTAGE******************'''
""" Voltage from 0A to 6,500V with 100mV resolution. """
class Voltage:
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
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 65000
    NominalMinimum = 0
    NominalMaximum = 65000
    Span = 65000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************VOLTAGE, REDUCED RANGE******************'''
class VoltageReducedRange:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 32760)

    class Values(Enum):
        # 0xffff
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 32760
    NominalMinimum = 0
    NominalMaximum = 32760
    Span = 32760
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************POWER, SHORTISH******************'''
class PowerShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4094)

    class Values(Enum):
        # 0xfff
        SignalNotAvailable = 4095

    Minimum = 0
    Maximum = 4094
    NominalMinimum = 0
    NominalMaximum = 4094
    Span = 4094
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************POWER, HIGH******************'''
""" Power from 0W to 3,276,700W with 100W resolution. """
class PowerHigh:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 32768)

    class Values(Enum):
        # 0xffff
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 32768
    NominalMinimum = 0
    NominalMaximum = 32768
    Span = 32768
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************POWER, BIPOLAR******************'''
""" Power from -3,276,700W to 3,276,700W with 100W resolution. """
class PowerBipolar:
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
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = -32767
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************BATTERY ENERGY, BIPOLAR, SHORTISH******************'''
""" Energy from -1,638.3kWh to 1,638.3kWh with 100Wh resolution. """
class BatteryEnergyBipolarShortish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        SignalNotAvailable = 32767

    Minimum = 0
    Maximum = 32766
    NominalMinimum = 0
    NominalMaximum = 32766
    Span = 32766
    Offset = -16383
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************BATTERY ENERGY******************'''
""" Energy from 0kWh to 3,276.7kWh with 100Wh resolution. """
class BatteryEnergy:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 32767)

    class Values(Enum):
        # 0xffff
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 32767
    NominalMinimum = 0
    NominalMaximum = 32767
    Span = 32767
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************BATTERY ENERGY, BIPOLAR******************'''
""" Energy from -3,276.7kWh to 3,276.7kWh with 100Wh resolution. """
class BatteryEnergyBipolar:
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
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = -32767
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************BATTERY ENERGY, COARSE******************'''
class BatteryEnergyCoarse:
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
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DISTANCE, ODOMETER******************'''
class DistanceOdometer:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967294)

    class Values(Enum):
        # 0xffffffff
        SignalNotAvailable = 4294967295

    Minimum = 0
    Maximum = 4294967294
    NominalMinimum = 0
    NominalMaximum = 4294967294
    Span = 4294967294
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME INTERVAL, SHORT******************'''
class TimeIntervalShort:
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
        SignalNotAvailable = 255

    Minimum = 0
    Maximum = 254
    NominalMinimum = 0
    NominalMaximum = 254
    Span = 254
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 60

'''*****************TIME INTERVAL******************'''
class TimeInterval:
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
        SignalNotAvailable = 65535

    Minimum = 0
    Maximum = 65534
    NominalMinimum = 0
    NominalMaximum = 65534
    Span = 65534
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME INTERVAL, LONGISH******************'''
""" Time from 0s to 48hrs with 1s resolution. """
class TimeIntervalLongish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 172800)

    class Values(Enum):
        # 0x3ffff
        SignalNotAvailable = 262143

    Minimum = 0
    Maximum = 172800
    NominalMinimum = 0
    NominalMaximum = 172800
    Span = 172800
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME INTERVAL, LONG******************'''
class TimeIntervalLong:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967294)

    class Values(Enum):
        # 0xffffffff
        SignalNotAvailable = 4294967295

    Minimum = 0
    Maximum = 4294967294
    NominalMinimum = 0
    NominalMaximum = 4294967294
    Span = 4294967294
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

