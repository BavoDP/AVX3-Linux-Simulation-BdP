""" Protocol level NMEA2000Types formats definition, version 2.101, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/NMEA2000Types/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

''' DD002: DF52 Bit field '''
class GenericStatusPair(Enum):
    # 0x0: Off/Disabled/Reset/0
    No = 0
    # 0x1: On/Enabled/Set/1
    Yes = 1
    # 0x2
    Error = 2
    # 0x3: Unavailable
    Unknown = 3

''' DD025: DF52 Bit field '''
class ModeData(Enum):
    # 0x0
    AutonomousMode = 0
    # 0x1
    DifferentialEnhancedMode = 1
    # 0x2
    EstimatedMode = 2
    # 0x3
    SimulatorMode = 3
    # 0x4
    ManualMode = 4
    # 0xe
    Error = 14
    # 0xf
    DataNotAvailable = 15

''' DD037: DF52 Bit field '''
class ErrorCodesAcknowledgement(Enum):
    # 0x0: No Error/Acknowledge
    NoErrorAckOK = 0
    # 0x1: PGN not supported
    NotSupported = 1
    # 0x2: PGN temporarily not available
    CurrentlyUnavailable = 2
    # 0x3: Access denied
    AccessDenied = 3
    # 0x4: Request or Command is not supported
    RequestOrCommandNotSupported = 4
    # 0xd: HJ-Specific - One or more parameters were invalid
    HJErrorInvalidParameter = 13
    # 0xe: HJ-Specific - Not all required parameters were supplied
    HJErrorIncompleteParameters = 14
    # 0xf: HJ-Specific - Unknown Error
    HJErrorUnknown = 15

''' DD058: DF52 Bit field '''
class ModeGNSS(Enum):
    # 0x0
    _1D = 0
    # 0x1
    _2D = 1
    # 0x2
    _3D = 2
    # 0x3
    Auto = 3
    # 0x4
    Reserved0 = 4
    # 0x5
    Reserved1 = 5
    # 0x6
    Error = 6
    # 0x7
    Null = 7

''' DD066: DF52 Bit field '''
class TimeSource(Enum):
    # 0x0
    GPS = 0
    # 0x1
    GLONASS = 1
    # 0x2
    WWVorequivalentRadioStationTimeSync = 2
    # 0x3
    LocalCesiumClock = 3
    # 0x4
    LocalRubidiumClock = 4
    # 0x5
    LocalCrystalClock = 5
    # 0xf
    Null = 15

''' DD067: DF52 Bit field
Values 9-13 are Reserved.
Precise GNSS means no deliberate degradation (such as SA) and higher resolution code (P-code),
and 2 frequencies are used to correct atmospheric delays. '''
class QualityGNSS(Enum):
    # 0x0
    NoGPS = 0
    # 0x1
    GNSSFix = 1
    # 0x2
    DGNSSFix = 2
    # 0x3
    PreciseGNSS = 3
    # 0x4
    RTKFixedInteger = 4
    # 0x5
    RTKFloat = 5
    # 0x6
    EstimatedDRMode = 6
    # 0x7
    ManualInput = 7
    # 0x8
    SimulateMode = 8
    # 0xe
    Error = 14
    # 0xf
    Null = 15

''' DD117: DF52 Bit field '''
class DirectionReference(Enum):
    # 0x0: Just 'True' according to the spec but Python can't handle the Truth
    TrueNorth = 0
    # 0x1
    Magnetic = 1
    # 0x2
    Error = 2
    # 0x3
    Null = 3

''' DD119: DF52 Bit field '''
class CalculationType(Enum):
    # 0x0
    GreatCircleCalculations = 0
    # 0x1
    RhumbLineCalculations = 1
    # 0x2
    Error = 2
    # 0x3
    Null = 3

''' DD139: DF52 Bit field '''
class ErrorCodesTransmitIntervalAcknowledgement(Enum):
    # 0x0: No Error/Acknowledge
    NoErrorAckOK = 0
    # 0x1: Transmit Interval /Priority not supported
    NotSupported = 1
    # 0x2: Transmit interval is less than measurement/calculation interval
    IntervalTooSmall = 2
    # 0x3: Access denied
    AccessDenied = 3
    # 0x4: Request or Command is not supported
    RequestOrCommandNotSupported = 4

''' DD141: DF52 Bit field '''
class ErrorCodesCommandAcknowledgement(Enum):
    # 0x0: No Error/Acknowledge
    NoErrorAckOK = 0
    # 0x1: Invalid request or command parameter field
    InvalidField = 1
    # 0x2: Temporarily unable to comply
    CurrentlyUnavailable = 2
    # 0x3: Request or command parameter out of range
    OutOfRange = 3
    # 0x4: Access denied
    AccessDenied = 4
    # 0x5: Request or Command is not supported
    RequestOrCommandNotSupported = 5
    # 0x6: Request or Command is not supported
    ReadOrWriteNotSupported = 6
    # 0xf: HJ-Specific - Unknown Error
    HJErrorUnknown = 15

''' DD144: DF53 Integer, 8 bit unsigned '''
class GroupFunction(Enum):
    # 0x0
    RequestMessage = 0
    # 0x1
    CommandMessage = 1
    # 0x2
    AcknowledgeMessage = 2
    # 0x3
    ReadFields = 3
    # 0x4
    ReadFieldsReply = 4
    # 0x5
    WriteFields = 5
    # 0x6
    WriteFieldsReply = 6

''' DD182: DF52 Bit field '''
class PrioritySet(Enum):
    # 0x8
    DoNotChangePriority = 8
    # 0x9
    ReturnPriorityToDefault = 9

''' DD207: DF52 Bit field
Values 5-15 are reserved for future combinations. '''
class TypeOfSystem(Enum):
    # 0x0
    GPS = 0
    # 0x1
    GLONASS = 1
    # 0x2
    GPSandGLONASS = 2
    # 0x3
    GPSandSBASWAAS = 3
    # 0x4
    GPSandSBASandGLONASS = 4

''' DD209: DF52 Bit field
No Integrity Checking means the receiver does not have this capability '''
class GNSSIntegrity(Enum):
    # 0x0
    NoIntegrityChecking = 0
    # 0x1
    Safe = 1
    # 0x2
    Caution = 2
    # 0x3
    Unsafe = 3

''' DD226: DF53 Integer, 8 bit unsigned
As of February 2015 and Version 2.000 of the NMEA 2000 Main Document, Certification Level Field (7) shall be set to 2
meaning “Not Applicable”. '''
class NMEACertificationLevel(Enum):
    # 0x0
    LevelA = 0
    # 0x1
    LevelB = 1
    # 0x2
    NotApplicable = 2

''' DD384: DF52 Bit field '''
class CANState(Enum):
    # 0x0
    ErrorActive = 0
    # 0x1
    ErrorPassive = 1
    # 0x2
    BusOff = 2
    # 0x3
    NotAvailable = 3

''' DD385: DF52 Bit field '''
class DeviceStatus(Enum):
    # 0x0
    Operational = 0
    # 0x1
    Fault = 1
    # 0x2
    Reserved = 2
    # 0x3
    NotAvailable = 3

''' DD145: DF53 Integer, 8 bit unsigned
Group Function, Transmit and Receive PGN List '''
class TransmittedPGNGroupFunctionCode(Enum):
    # 0x0
    TransmitPGNListMessage = 0
    # 0x1
    ReceivePGNListMessage = 1

''' DD206: DF52 Bit field '''
class EngineDiscreteWarningStatus1FlagID(Enum):
    # 0x0
    CheckEngine = 0
    # 0x1
    OverTemperature = 1
    # 0x2
    LowOilPressure = 2
    # 0x3
    LowOilLevel = 3
    # 0x4
    LowFuelPressure = 4
    # 0x5
    LowSystemVoltage = 5
    # 0x6
    LowCoolantLevel = 6
    # 0x7
    WaterFlow = 7
    # 0x8
    WaterInFuel = 8
    # 0x9
    ChargeIndicator = 9
    # 0xa
    PreheatIndicator = 10
    # 0xb
    HighBoostPressure = 11
    # 0xc
    RevLimitExceeded = 12
    # 0xd
    EGRSystem = 13
    # 0xe
    ThrottlePositionSensor = 14
    # 0xf
    EngineEmergencyStopMode = 15

''' DD223: DF52 Bit field '''
class EngineDiscreteWarningStatus2FlagID(Enum):
    # 0x0
    WarningLevel1 = 0
    # 0x1
    WarningLevel2 = 1
    # 0x2
    PowerReduction = 2
    # 0x3
    MaintenanceNeeded = 3
    # 0x4
    EngineCommError = 4
    # 0x5
    SubOrSecondaryThrottle = 5
    # 0x6
    NeutralStartProtect = 6
    # 0x7
    EngineShuttingDown = 7


# Other stuff

'''*****************PGN******************'''
""" DD009: DF52 Bit field
24-Bit Parameter Group Number (PGN) expressed in binary, LSB is transmitted first """
class PGN:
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

'''*****************GENERIC COUNTER, SHORT******************'''
""" DD006: DF53 Integer, 8 bit unsigned
Numeric count, event counter, sequence counter """
class GenericCounterShort:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 252)

    Minimum = 0
    Maximum = 252
    NominalMinimum = 0
    NominalMaximum = 252
    Span = 252
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************GENERIC NUMERIC ID, MEDIUM******************'''
""" DD007: DF54 Integer, 16 bit unsigned """
class GenericNumericIDMedium:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************GENERIC NUMERIC ID, LARGE******************'''
""" DD010: DF55 Integer, 32 bit unsigned """
class GenericNumericIDLarge:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967292)

    Minimum = 0
    Maximum = 4294967292
    NominalMinimum = 0
    NominalMaximum = 4294967292
    Span = 4294967292
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************LATITUDE, WGS-84******************'''
""" DD022: DF23 Latitude
Latitude from -90 deg to +90 deg with 0.0000001 deg ( ~1.1cm ) resolution. """
class LatitudeWGS84:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-900000000 <= self.Value <= 900000000)

    class Values(Enum):
        # 0x7fffffff
        Error = 2147483647

    Minimum = -900000000
    Maximum = 900000000
    NominalMinimum = -900000000
    NominalMaximum = 900000000
    Span = 1800000000
    Offset = 0
    Scale = 10000000
    ScaleMul = 10000000 
    ScaleDiv = 1

'''*****************LONGITUDE, WGS-84******************'''
""" DD023: DF25 Longitude
Longitude from -180 deg to +180 deg with 0.0000001 deg ( ~1.1cm ) resolution. """
class LongitudeWGS84:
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
        Error = 2147483647

    Minimum = -1800000000
    Maximum = 1800000000
    NominalMinimum = -1800000000
    NominalMaximum = 1800000000
    Span = 3600000000
    Offset = 0
    Scale = 10000000
    ScaleMul = 10000000 
    ScaleDiv = 1

'''*****************GENERIC DATE******************'''
""" DD039: DF41 Date, day count
Days since January 1, 1970. Date is relative to UTC Time. """
class GenericDate:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************GENERIC SPEED******************'''
""" DD044: DF35 Speed
Speed from 0 to +655.32 m/s with 0.01 m/s resolution. """
class GenericSpeed:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    class Values(Enum):
        # 0xffff
        Error = 65535

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************CURRENT FLOW DIRECTION******************'''
""" DD048: DF02 Angle
Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution. """
class CurrentFlowDirection:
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
        Error = 65535

    Minimum = 0
    Maximum = 62832
    NominalMinimum = 0
    NominalMaximum = 62832
    Span = 62832
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************DOP******************'''
""" DD055: DF69 Ratio, Relative measure
Dilution of Precision (DOP) indicates the contribution of satellite configuration geometry to positioning error.
A lower DOP value is preferred because less error is being introduced. Reported as components: HDOP (Horizontal),
VDOP (Vertical), TDOP (Time). Minimum DOP value is 1.0 (no error introduced). """
class DOP:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32764 <= self.Value <= 32764)

    class Values(Enum):
        # 0x7fff
        Error = 32767

    Minimum = -32764
    Maximum = 32764
    NominalMinimum = -32764
    NominalMaximum = 32764
    Span = 65528
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************SEQUENCE ID******************'''
""" DD056: DF52: Integer, 8 bit unsigned
An upward counting number used to tie related information together
between different PGNs. For example, the SID would be used to tie together
the COG, SOG and RAIM values to a given position. 255=no valid position fix
to tie it to. Range 0 to 252 for valid position fixes. """
class SequenceID:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 252)

    class Values(Enum):
        # 0xff
        Invalid = 255

    Minimum = 0
    Maximum = 252
    NominalMinimum = 0
    NominalMaximum = 252
    Span = 252
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************GEOIDAL SEPARATION******************'''
""" DD069: DF15 Distance, signed
Distance from -2.147 *10^7 m to 2.147 *10^7 m with 10^-2 deg (1 cm) resolution. """
class GeoidalSeparation:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-21470000 <= self.Value <= 21470000)

    class Values(Enum):
        # 0x7fffffff
        Error = 2147483647

    Minimum = -21470000
    Maximum = 21470000
    NominalMinimum = -21470000
    NominalMaximum = 21470000
    Span = 42940000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************HEADING SENSOR READING******************'''
""" DD118: DF02 Angle
Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution. """
class HeadingSensorReading:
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
        Error = 65535

    Minimum = 0
    Maximum = 62832
    NominalMinimum = 0
    NominalMaximum = 62832
    Span = 62832
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************XTE******************'''
""" DD114: DF15 Distance, signed
Cross-track-error of a route. "-" = Left of track, need to steer right.
Distance from -2.147 *10^7 m to 2.147 *10^7 m with 10^-2 deg (1 cm) resolution. """
class XTE:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-21470000 <= self.Value <= 21470000)

    class Values(Enum):
        # 0x7fffffff
        Error = 2147483647

    Minimum = -21470000
    Maximum = 21470000
    NominalMinimum = -21470000
    NominalMaximum = 21470000
    Span = 42940000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************MAGNETIC HEADING CORRECTION******************'''
""" DD151: DF04 Angle, Signed
Angle from -3.1416 radians to +3.1416 radians (~180 deg) with 0.0001 radian (~0.006 deg) resolution.
Positive values are Easterly and negative values are Westerly """
class MagneticHeadingCorrection:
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
        Error = 32767

    Minimum = -31416
    Maximum = 31416
    NominalMinimum = -31416
    NominalMaximum = 31416
    Span = 62832
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************GENERIC TIME OF DAY******************'''
""" DD158: DF06 Time of day
24 hour clock, 0 = midnight. Time is in UTC. """
class GenericTimeOfDay:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 86401)

    Minimum = 0
    Maximum = 86401
    NominalMinimum = 0
    NominalMaximum = 86401
    Span = 86401
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************BEARING******************'''
""" DD164: DF02 Angle
Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution. """
class Bearing:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 62831)

    class Values(Enum):
        # 0xffff
        Error = 65535

    Minimum = 0
    Maximum = 62831
    NominalMinimum = 0
    NominalMaximum = 62831
    Span = 62831
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************COURSE-OVER-GROUND******************'''
""" DD165: DF02 Angle
Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution. """
class CourseOverGround:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 62831)

    class Values(Enum):
        # 0xffff
        Error = 65535

    Minimum = 0
    Maximum = 62831
    NominalMinimum = 0
    NominalMaximum = 62831
    Span = 62831
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************DISTANCE, UNSIGNED******************'''
""" DD199: DF09 Distance
Distance from 0 m to 4.295 *10^7 m with 10^-2 deg (1 cm) resolution. """
class DistanceUnsigned:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 42950000)

    class Values(Enum):
        # 0xffffffff
        Error = 4294967295

    Minimum = 0
    Maximum = 42950000
    NominalMinimum = 0
    NominalMaximum = 42950000
    Span = 42950000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************LATITUDE (EXTENDED RESOLUTION)******************'''
""" DD202: DF76 Latitude (Extended)
Latitude from -90 deg to +90 deg with 10^-16 deg ( ~0.01 nm ) resolution. """
class LatitudeExtendedResolution:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-900000000000000000 <= self.Value <= 900000000000000000)

    class Values(Enum):
        # 0x7fffffffffffffff
        Error = 9223372036854775807

    Minimum = -900000000000000000
    Maximum = 900000000000000000
    NominalMinimum = -900000000000000000
    NominalMaximum = 900000000000000000
    Span = 1800000000000000000
    Offset = 0
    Scale = 10000000000000000
    ScaleMul = 10000000000000000 
    ScaleDiv = 1

'''*****************LONGITUDE (EXTENDED RESOLUTION)******************'''
""" DD203: DF77 Longitude (Extended)
Longitude from -180 deg to +180 deg with 10^-16 deg ( ~0.01 nm ) resolution. """
class LongitudeExtendedResolution:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-1800000000000000000 <= self.Value <= 1800000000000000000)

    class Values(Enum):
        # 0x7fffffffffffffff
        Error = 9223372036854775807

    Minimum = -1800000000000000000
    Maximum = 1800000000000000000
    NominalMinimum = -1800000000000000000
    NominalMaximum = 1800000000000000000
    Span = 3600000000000000000
    Offset = 0
    Scale = 10000000000000000
    ScaleMul = 10000000000000000 
    ScaleDiv = 1

'''*****************ALTITUDE (EXTENDED RESOLUTION)******************'''
""" DD204: DF78 Distance (Extended)
Distance from -9.233 *10^12 m to 9.233 *10^12 m with 10^-6 deg ( 1 micro metre ) resolution. """
class AltitudeExtendedResolution:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-9223000000000 <= self.Value <= 9223000000000)

    class Values(Enum):
        # 0x7fffffffffffffff
        Error = 9223372036854775807

    Minimum = -9223000000000
    Maximum = 9223000000000
    NominalMinimum = -9223000000000
    NominalMaximum = 9223000000000
    Span = 18446000000000
    Offset = 0
    Scale = 1000000
    ScaleMul = 1000000 
    ScaleDiv = 1

'''*****************RATE OF TURN******************'''
""" DD224: DF85: Angular rate, signed - Precise
Angular rate from -67.0 radians/second to +67.0 radians/second with 1/32 x 10E-6 rad/s resolution.
+ = Bow turning to starboard, 1 deg/min = .00029 rad/sec """
class RateofTurn:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2144000000 <= self.Value <= 2144000000)

    class Values(Enum):
        # 0x7fffffff
        Error = 2147483647

    Minimum = -2144000000
    Maximum = 2144000000
    NominalMinimum = -2144000000
    NominalMaximum = 2144000000
    Span = 4288000000
    Offset = 0
    Scale = 32000000
    ScaleMul = 32000000 
    ScaleDiv = 1

'''*****************GENERIC SPEED, SIGNED - LARGE******************'''
""" DD228: DF87 Speed, signed - large
Positive values represent ahead or starboard transverse speed and negative values represent astern or port transverse speed.
Speed from 327.66 m/s to +327.32 m/s with 0.01 m/s resolution. """
class GenericSpeedSignedLarge:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32766 <= self.Value <= 32766)

    class Values(Enum):
        # 0x7fff
        Error = 32767

    Minimum = -32766
    Maximum = 32766
    NominalMinimum = -32766
    NominalMaximum = 32766
    Span = 65532
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************LOAD EQUIVALENCY NUMBER******************'''
""" DD257: DF53 Integer, 8 bit unsigned
The "Load Equivalency Number" is defined in the NMEA 2000 Standard's Main
Document in section 2.4.7 Interface Power. Please consult this for details """
class LoadEquivalencyNumber:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 252)

    Minimum = 0
    Maximum = 252
    NominalMinimum = 0
    NominalMaximum = 252
    Span = 252
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DATA INTERVAL******************'''
""" DD383: DF116 Time Interval, .001 sec """
class DataInterval:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    class Values(Enum):
        # 0xffff
        DataNotAvailable = 65535
        # 0xfffe
        Error = 65534
        # 0xfffd
        Reserved = 65533

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************RATE OF ROTATION******************'''
""" DD129: DF72 Rotational Rate, Unsigned """
class RateOfRotation:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    class Values(Enum):
        # 0xffff
        Error = 65535

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    Scale = 4
    ScaleMul = 4 
    ScaleDiv = 1

'''*****************GENERIC PRESSURE******************'''
""" DD049: DF47 Pressure, Medium """
class GenericPressure:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    class Values(Enum):
        # 0xffff
        Error = 65535

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************GENERIC PRESSURE, HIGH******************'''
""" DD225: DF29 Pressure """
class GenericPressureHigh:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    class Values(Enum):
        # 0xffff
        Error = 65535

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 1000

'''*****************GENERIC PERCENT OF RANGE******************'''
""" DD138: DF30 Percent, Relative Measure """
class GenericPercentOfRange:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-124 <= self.Value <= 124)

    class Values(Enum):
        # 0x7f
        Error = 127

    Minimum = -124
    Maximum = 124
    NominalMinimum = -124
    NominalMaximum = 124
    Span = 248
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TEMPERATURE, HIGH******************'''
""" DD130: DF38 Temperature, High """
class TemperatureHigh:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    class Values(Enum):
        # 0xffff
        Error = 65535

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************GENERIC TEMPERATURE******************'''
""" DD043: DF39 Temperature, Low """
class GenericTemperature:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65532)

    class Values(Enum):
        # 0xffff
        Error = 65535

    Minimum = 0
    Maximum = 65532
    NominalMinimum = 0
    NominalMaximum = 65532
    Span = 65532
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************VOLTAGE, DC******************'''
""" DD136: DF42 Voltage, High """
class VoltageDC:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32764 <= self.Value <= 32764)

    class Values(Enum):
        # 0x7fff
        Error = 32767

    Minimum = -32764
    Maximum = 32764
    NominalMinimum = -32764
    NominalMaximum = 32764
    Span = 65528
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************FLOW RATE, LOW******************'''
""" DD131: DF18 Flow Rate, Low """
class FlowRateLow:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32764 <= self.Value <= 32764)

    class Values(Enum):
        # 0x7fff
        Error = 32767

    Minimum = -32764
    Maximum = 32764
    NominalMinimum = -32764
    NominalMaximum = 32764
    Span = 65528
    Offset = 0
    Scale = 10000
    ScaleMul = 10000 
    ScaleDiv = 1

'''*****************RUN TIME, ENGINE******************'''
""" DD132: DF67 Time Interval, Large """
class RunTimeEngine:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294000000)

    class Values(Enum):
        # 0xffffffff
        Error = 4294967295

    Minimum = 0
    Maximum = 4294000000
    NominalMinimum = 0
    NominalMaximum = 4294000000
    Span = 4294000000
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

