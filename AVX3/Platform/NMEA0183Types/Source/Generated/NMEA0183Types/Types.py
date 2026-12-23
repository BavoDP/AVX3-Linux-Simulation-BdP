""" Protocol level NMEA0183Types formats definition, version 1.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/NMEA0183Types/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

''' Identifying who's talking. '''
class TalkerID(Enum):
    # 0x0
    GPS = 0
    Proprietary = 1
    ProprietaryVShip = 2
    ReceiverResponse = 3
    PropulsionMachineryIncludingRemoteControlSystem = 4
    SteeringGear = 5
    CWFHamiltonCoSpecific = 6
    GNSS = 7
    Gyro = 8
    TurnIndicator = 9
    Count = 10
    # 0xff
    Unknown = 255

''' The Proprietary sub-sentence IDs for the PSAT Sentence '''
class HemisphereProprietaryID(Enum):
    Unknown = 0
    GBS = 1
    HPR = 2
    INTLT = 3

''' The Mode of the Heading measurement '''
class HeadingMode(Enum):
    Unknown = 0
    Gyro = 1
    GPS = 2
    Invalid = 3

''' System Type '''
class SystemType(Enum):
    Unknown = 0
    AVX = 1

''' NMEA0183 Standard Control Station Name.
Enum values are chosen to match the valid range for Control Station ID. '''
class ControlStationName(Enum):
    # 0x0
    Bridge = 0
    # 0x1
    PortWing = 1
    # 0x2
    StarboardWing = 2
    # 0x3
    EngineControlRoom = 3
    # 0x4
    EngineSide = 4
    # 0x5
    Wing = 5
    # 0x7
    _None = 7

''' Shaft Speed Source '''
class ShaftSpeedSource(Enum):
    NotFitted = 0
    Engine = 1
    JetShaft = 2

''' bool '''
class TransducerSwitchState(Enum):
    # 0x0
    Normal = 0
    # 0x1
    NotNormal = 1
    # 0x3
    Unknown = 3

''' General Switch State '''
class SwitchState(Enum):
    # 0x0
    Off = 0
    # 0x1
    On = 1
    # 0x3
    Unknown = 3

''' bool '''
class ValidState(Enum):
    Unknown = 0
    _True = 1
    _False = 2

''' bool '''
class RPMValidState(Enum):
    Unknown = 0
    _True = 1
    _False = 2

''' bool '''
class PercentageValidState(Enum):
    Unknown = 0
    _True = 1
    _False = 2

''' Cardinal Direction '''
class CardinalDirection(Enum):
    Unknown = 0
    North = 1
    South = 2
    East = 3
    West = 4

''' Satellite Mode '''
class SatelliteMode(Enum):
    Unknown = 0
    NotUsed = 1
    NoFix = 2
    Autonomous = 3
    Differential = 4
    Precise = 5
    RTK = 6
    FloatRTK = 7
    Estimated = 8
    ManualInput = 9
    Simulator = 10

''' Navigational Status '''
class NavigationalStatus(Enum):
    Unknown = 0
    Safe = 1
    Caution = 2
    Unsafe = 3
    NotValidForNavigation = 4

class GPSQuality(Enum):
    # 0x0
    NoGPS = 0
    # 0x1
    GPSFix = 1
    # 0x2
    DGPSFix = 2
    # 0x3
    PreciseGPS = 3
    # 0x4
    RTKFixedInteger = 4
    # 0x5
    RTKFloat = 5
    # 0xe
    Error = 14
    # 0xf
    Unknown = 15

class GearboxState(Enum):
    # 0x1
    Drive = 1
    # 0x2
    Neutral = 2
    # 0x4
    Backflush = 4
    # 0x9
    DriveAuto = 9
    # 0xa
    NeutralAuto = 10
    # 0xf
    Unknown = 15

class GearboxRatio(Enum):
    # 0x1
    LowRatio = 1
    # 0x2
    HighRatio = 2
    # 0xf
    Unknown = 15

''' JETfighter State of a single Propulsion-Line. '''
class JETfighterState(Enum):
    # 0x0
    Inactive = 0
    # 0x1
    Priming = 1
    # 0x2
    Active = 2
    # 0x3
    PumpStationMode = 3
    # 0xf
    Unknown = 15


# Other stuff

'''*****************JET ID******************'''
class JetID:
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
        # 0xff
        Invalid = 255

    Minimum = 0
    Maximum = 6
    NominalMinimum = 0
    NominalMaximum = 6
    Span = 6
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************FAULT FLAGS******************'''
""" This is a Type rather than an Enum as it is not an enumeration of FlagIDs,
but rather the result of the union of all present Fault Flag IDs ( 1 lsh 0 ) | ... | (1 lsh 32 ).
There are no special values defined as all combinations are Valid and InRange.
Note that this is uint32_t as a full-range uint64_t is not supported by all code-gens """
class FaultFlags:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 4294967295)

    Minimum = 0
    Maximum = 4294967295
    NominalMinimum = 0
    NominalMaximum = 4294967295
    Span = 4294967295
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DEPRECATED NOTIFICATION ID******************'''
""" The Identity Number of a Notification. The actual ID definition is defined
in the specific system type. e.g. AVX3 notification ID definition is in AVX3Types. """
class DEPRECATEDNotificationID:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 255)

    class Values(Enum):
        # 0x0
        Error = 0

    Minimum = 1
    Maximum = 255
    NominalMinimum = 1
    NominalMaximum = 255
    Span = 254
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************NOTIFICATION ID******************'''
""" The Identity Number of a Notification. The actual ID definition is defined
in the specific system type. e.g. AVX3 notification ID definition is in AVX3Types. """
class NotificationID:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 999)

    class Values(Enum):
        # 0x0
        Error = 0

    Minimum = 1
    Maximum = 999
    NominalMinimum = 1
    NominalMaximum = 999
    Span = 998
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************UNIT TYPE******************'''
""" Associates a Unit Type name with an ID for the AVX3 Product Family. """
class UnitType:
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
        # 0x0: An invalid value
        Error = 0
        # 0xff: Probably unprogrammed Flash
        Unknown = 255

    Minimum = 1
    Maximum = 254
    NominalMinimum = 1
    NominalMaximum = 254
    Span = 253
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************RPM, BIPOLAR******************'''
""" Revolutions Per Minute from 0 to 8100 with single resolution """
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

    Minimum = -8100
    Maximum = 8100
    NominalMinimum = -8100
    NominalMaximum = 8100
    Span = 16200
    Offset = 0
    Scale = 1
    ScaleMul = 1 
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

    Minimum = -20000
    Maximum = 20000
    NominalMinimum = -20000
    NominalMaximum = 20000
    Span = 40000
    Offset = 0
    Scale = 200
    ScaleMul = 200 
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

    Minimum = 0
    Maximum = 20000
    NominalMinimum = 0
    NominalMaximum = 20000
    Span = 20000
    Offset = 0
    Scale = 200
    ScaleMul = 200 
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

    Minimum = 0
    Maximum = 100
    NominalMinimum = 0
    NominalMaximum = 100
    Span = 100
    Offset = 0
    Scale = 1
    ScaleMul = 1 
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

    Minimum = -4000
    Maximum = 24000
    NominalMinimum = 0
    NominalMaximum = 20000
    Span = 28000
    Offset = 0
    Scale = 200
    ScaleMul = 200 
    ScaleDiv = 1

'''*****************CONTROL STATION ID******************'''
""" Control Station Identifier within the Vessel (maximum of 6 Control Stations per Vessel) """
class ControlStationID:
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
In UTM this is Easting 627885.74, Northing 5178106.32 (Zone = 59G). """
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

'''*****************ANGLE DEGREES, BIPOLAR, HIGH, LONGISH******************'''
""" Angle from -360.0 to 360.0 degrees with 0.01 degree resolution """
class AngleDegreesBipolarHighLongish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-36000 <= self.Value <= 36000)

    class Values(Enum):
        # 0xffff
        NotFitted = 65535
        # 0xfffe
        Error = 65534

    Minimum = -36000
    Maximum = 36000
    NominalMinimum = -36000
    NominalMaximum = 36000
    Span = 72000
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************ANGLE DEGREES, BIPOLAR, SUPER HIGH, LONGISH******************'''
""" Angle from -40000.0 to 40000.0 degrees with 0.1 degree resolution """
class AngleDegreesBipolarSuperHighLongish:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-400000 <= self.Value <= 400000)

    class Values(Enum):
        # 0x7ffff
        NotFitted = 524287
        # 0x7fffe
        Error = 524286

    Minimum = -400000
    Maximum = 400000
    NominalMinimum = -400000
    NominalMaximum = 400000
    Span = 800000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************VELOCITY, BIPOLAR******************'''
""" Velocity from -65.50 m/s to 65.50 m/s with 0.002 m/s resolution. """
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
        Error = 268435455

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
        Error = 0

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
        Error = 15

    Minimum = 0
    Maximum = 14
    NominalMinimum = 0
    NominalMaximum = 14
    Span = 14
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

'''*****************SPEED, KNOTS******************'''
""" Speed from 0 to 655 knots with 0.01 knot resolution """
class SpeedKnots:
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

'''*****************SPEED******************'''
""" Speed from 0 to 655 meters per second with 0.01 m/s resolution """
class Speed:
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

'''*****************SPEED, KPH******************'''
""" Speed from 0 to 655 km per hour with 0.01 km/hr resolution """
class SpeedKPH:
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

'''*****************FAULT FLAGS, LONG******************'''
class FaultFlagsLong:
    def __init__(self, first32flags, second32flags, first32extendedflags, second32extendedflags):
        self.First32Flags = first32flags
        self.Second32Flags = second32flags
        self.First32ExtendedFlags = first32extendedflags
        self.Second32ExtendedFlags = second32extendedflags
    
    def __str__(self):
        return ', '.join([str(self.First32Flags), str(self.Second32Flags), str(self.First32ExtendedFlags), str(self.Second32ExtendedFlags)])
    
    def __repr__(self):
        return ', '.join([str(self.First32Flags), str(self.Second32Flags), str(self.First32ExtendedFlags), str(self.Second32ExtendedFlags)])
    
    def IsValid(self):
        return self.First32Flags.IsValid() and self.Second32Flags.IsValid() and self.First32ExtendedFlags.IsValid() and self.Second32ExtendedFlags.IsValid()


'''*****************TIME IN DAY******************'''
class TimeInDay:
    def __init__(self, hour, minute, second, centiseconds):
        self.Hour = hour
        self.Minute = minute
        self.Second = second
        self.CentiSeconds = centiseconds
    
    def __str__(self):
        return ', '.join([str(self.Hour), str(self.Minute), str(self.Second), str(self.CentiSeconds)])
    
    def __repr__(self):
        return ', '.join([str(self.Hour), str(self.Minute), str(self.Second), str(self.CentiSeconds)])
    
    def IsValid(self):
        return self.Hour.IsValid() and self.Minute.IsValid() and self.Second.IsValid() and self.CentiSeconds.IsValid()


'''*****************SATELLITES MODE INDICATOR******************'''
class SatellitesModeIndicator:
    def __init__(self, gps, glonass, other):
        self.GPS = gps
        self.GLONASS = glonass
        self.Other = other
    
    def __str__(self):
        return ', '.join([str(self.GPS), str(self.GLONASS), str(self.Other)])
    
    def __repr__(self):
        return ', '.join([str(self.GPS), str(self.GLONASS), str(self.Other)])
    
    def IsValid(self):
        return self.GPS.IsValid() and self.GLONASS.IsValid() and self.Other.IsValid()


'''*****************DATE******************'''
class Date:
    def __init__(self, day, month, year):
        self.Day = day
        self.Month = month
        self.Year = year
    
    def __str__(self):
        return ', '.join([str(self.Day), str(self.Month), str(self.Year)])
    
    def __repr__(self):
        return ', '.join([str(self.Day), str(self.Month), str(self.Year)])
    
    def IsValid(self):
        return self.Day.IsValid() and self.Month.IsValid() and self.Year.IsValid()


