""" Protocol level ISO11783Types formats definition, version 5.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/ISO11783Types/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

''' Unique identifier for use in the NAME field in IOS11783 '''
class IndustryGroup(Enum):
    # 0x0
    Global = 0
    OnHighway = 1
    AgricultureForestry = 2
    Construction = 3
    Marine = 4
    IndustrialProcessControl = 5
    # 0x6
    Reserved0 = 6
    # 0x7
    Reserved1 = 7

''' Provide a common NAME for a group of functions within a
connected network; when combined with an industry group can be correlated
to a common NAME, e.g. "planter" with "agricultural equipment" '''
class DeviceClass(Enum):
    # 0x0
    Reserved2000 = 0
    # 0xa
    SystemTools = 10
    # 0x14
    SafetySystems = 20
    # 0x19
    InternetworkDevice = 25
    # 0x1e
    PowerManagementLighting = 30
    # 0x28
    Steering = 40
    # 0x32
    Propulsion = 50
    # 0x3c
    Navigation = 60
    # 0x46
    Communications = 70
    # 0x50
    InstrumentationGeneral = 80
    # 0x5a
    HVAC = 90
    # 0x64
    DeckCargoFishing = 100

''' When value is 0-127, it is independent of any other field.
When value is 128-253, definition depends on device class.
When combined with industry group and device class, can be
correlated to a common NAME for specific hardware. '''
class Function(Enum):
    # 0x82
    InternetworkGateway = 130
    # 0x8c
    InternetworkRouter = 140
    # 0x96
    InternetworkBridge = 150
    # 0xa0
    InternetworkRepeater = 160

''' Indicates manufacturer of ECU for which the NAME is being
referenced; independent of any other NAME field '''
class ManufacturerCode(Enum):
    # 0x11b
    HamiltonJet = 283
    # 0xae
    ABVolvoVolvoPenta = 174
    # 0xc7
    ActiaCorporation = 199
    # 0xd7
    AetnaEngineering = 215
    # 0x87
    Airmar = 135
    # 0xb9
    BeedeElectrical = 185
    # 0x94
    BlueWaterData = 148
    # 0xa3
    Bombardier = 163
    # 0xa5
    CPacSystemsAB = 165
    # 0xd3
    DNAGroup = 211
    # 0xc9
    DisenosYTechnologia = 201
    # 0xe0
    EMMINetwork = 224
    # 0xf3
    ERide = 243
    # 0xeb
    EvinrudeBRP = 235
    # 0x4e
    FWMurphy = 78
    # 0x747
    FariaInstruments = 1863
    # 0xc0
    FloscanInstrument = 192
    # 0x73f
    FurunoUSA = 1855
    # 0xe5
    Garmin = 229
    # 0x58
    HemisphereGPS = 88
    # 0x101
    HondaMotor = 257
    # 0x73d
    JapanRadionCo = 1853
    # 0xc1
    JeppesenMarine = 193
    # 0x743
    KvasarAB = 1859
    # 0x742
    LITTON = 1858
    # 0x8c
    LowranceElectronics = 140
    # 0x744
    MMP = 1860
    # 0x89
    Maretron = 137
    # 0x90
    MercuryMarine = 144
    # 0xb0
    MoritzAerospace = 176
    # 0xc6
    MysticValleyCommunications = 198
    # 0x93
    NautibusElectronic = 147
    # 0x73c
    Navionics = 1852
    # 0x73e
    NorthstarTechnologies = 1854
    # 0xa1
    OffshoreSystemsUK = 161
    # 0x73b
    Raymarine = 1851
    # 0x746
    SanshinIndustries = 1862
    # 0x741
    Simrad = 1857
    # 0x73a
    Teleflex = 1850
    # 0x740
    Trimble = 1856
    # 0x745
    VectorCantech = 1861
    # 0x9a
    Westerbeke = 154
    # 0xa8
    XantrexTechnology = 168
    # 0xe9
    YachtMonitoringSolutions = 233
    # 0xac
    Yanmar = 172
    # 0xe4
    ZFMarineElectronics = 228

''' Type of acknowledgement '''
class AcknowledgementType(Enum):
    # 0x0: Positive Acknowledge.
    ACK = 0
    # 0x1: Negative Acknowledge.
    NACK = 1
    # 0x2: Access denied (PGN supported but access denied)
    NACK_AD = 2
    # 0x3: Cannot respond (PGN supported but ECU cannot respond now). Re-request the data at a later time.
    NACK_Busy = 3

class GroupFunction(Enum):
    # 0x10
    ConnectionModeRequestToSend = 16
    # 0x11
    ConnectionModeClearToSend = 17
    # 0x13
    EndOfMessageAcknowledgement = 19
    # 0x20
    BroadcastAnnounceMessage = 32
    # 0xff
    ConnectionAbort = 255


# Other stuff

'''*****************ADDRESS******************'''
""" ISO11783 CAN device address. Values 0-251 identify devices; 252-255 are reserved for system use. """
class Address:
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
        # 0xfd: Invalid address for internal use only
        Invalid = 253
        # 0xfe: Null address, not a usable device identity
        Null = 254
        # 0xff: Broadcast destination, not a usable device identity
        Global = 255

    Minimum = 0
    Maximum = 251
    NominalMinimum = 0
    NominalMaximum = 251
    Span = 251
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DEVICE CLASS INSTANCE******************'''
class DeviceClassInstance:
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

'''*****************FUNCTION INSTANCE******************'''
""" Indicates specific occurrence of a function on a particular
device system of a network """
class FunctionInstance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 31)

    Minimum = 0
    Maximum = 31
    NominalMinimum = 0
    NominalMaximum = 31
    Span = 31
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ECU INSTANCE******************'''
""" Indicates which of a group of ECUs associated with a given
function is referenced """
class ECUInstance:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 7)

    Minimum = 0
    Maximum = 7
    NominalMinimum = 0
    NominalMaximum = 7
    Span = 7
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************SECONDS******************'''
""" SPN 959: Seconds
The seconds component of the current time of day. This should be reported as the seconds component of the current
time at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the seconds component of the
current time at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the time of day
(SPNs 959, 960, and 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
Data Range: 0 to 62.5 s (0 to 250).
Reserved Special Value Range: 251 to 255.
Operational Range: 0 to 59.75 s (0 to 239), which determines the range of this type. """
class Seconds:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 239)

    class Values(Enum):
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 0
    Maximum = 239
    NominalMinimum = 0
    NominalMaximum = 239
    Span = 239
    Offset = 0
    Scale = 4
    ScaleMul = 4 
    ScaleDiv = 1

'''*****************MINUTES******************'''
""" SPN 960: Minutes
The minutes component of the current time of day. This should be reported as the minutes component of the current time
at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the minutes component of the current
time at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the time of day (SPNs 959,
960, and 961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
Data Range: 0 to 250 min.
Reserved Special Value Range: 251 to 255.
Operational Range: 0 to 59 min, which determines the range of this type. """
class Minutes:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 59)

    class Values(Enum):
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 0
    Maximum = 59
    NominalMinimum = 0
    NominalMaximum = 59
    Span = 59
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************HOURS******************'''
""" SPN 961: Hours
The hour component of the current time of day. This should be reported as the hour component of the current time at
UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the hour component of the current time at
a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if time of day (SPNs 959, 960, and
961) is the current UTC time or a local time zone time. Refer to SPN 1602 for details.
Data Range: 0 to 250 h.
Reserved Special Value Range: 251 to 255.
Operational Range: 0 to 23 h, i.e. a 24-hour clock, which determines the range of this type. """
class Hours:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 23)

    class Values(Enum):
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 0
    Maximum = 23
    NominalMinimum = 0
    NominalMaximum = 23
    Span = 23
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************MONTH******************'''
""" SPN 963: Month
The month component of the current calendar date. This should be reported as the month component of the current date
at UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the month component of the current
date at a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs
962, 963, and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
NOTE - A value of 0 for the month is null. The value 1 identifies January; 2 identifies February; etc
Data Range: 0 to 250 months.
Reserved Special Value Range: 251 to 255.
Operational Range: 1 to 12 (January to December), which determines the range of this type. """
class Month:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 12)

    class Values(Enum):
        # 0x0
        Null = 0
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 1
    Maximum = 12
    NominalMinimum = 1
    NominalMaximum = 12
    Span = 11
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************DAY OF MONTH******************'''
""" SPN 962: Day (renamed here to Day Of Month for additional clarity).
The day component of the current calendar date. This should be reported as the day component of the current date at
UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the day component of the current date at a
local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs 962, 963,
and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
NOTE - A value of 0 for the date is null. The values 1, 2, 3, and 4 are used to identify the first day of the month; 5, 6, 7,
and 8 identify the second day of the month; etc.
Data Range: 0 to 62.5 days (0 to 250).
Reserved Special Value Range: 251 to 255.
Operational Range: 0.25 to 31.75 (1 to 127), which determines the range of this type.
If converting from integer days, 1 to 31 (BaseT: 4 to 124).

Editors Note:
There are two ways to deal with this strange seeming resolution at the application level:
1) Deal in whole integer days
The usual type conversion functions handle this correctly, but take care if using the base value directly.
A source that is converting from integer days will send BaseT: 4, 8, 12... which will be correctly converted back to 1, 2, 3...
2) Deal in fractional days
The usual type conversions can also handle this correctly, but only if the source value is first modified to correctly represent fractional days.
For the first of the month: 0.25 => 00:00 to 05:59, 0.50 => 06:00 to 11:59, 0.75 => 12:00 to 17:59, 1.00 => 18:00 to 23:59.
e.g., given integer hour and day values:
int quarter_of_day = (hour / 6) + 1; // 1 to 4
float day_of_month = (day - 1) + (0.25f * quarter_of_day)
The motivation to deal in fractional days is to allow simplified handling for constrained devices, and for redundancy that allows cross-validation,
particularly in the case where fields are updated/cached individually and non-atomically, especially around midnight.
For example, seeing time=00:00 (midnight) with day=1.00 means that it's likely that a race has happened and the time and day values are not synchronised yet.
The application can then decide whether to discard/reconcile/retry, etc.
If this race condition happened where the source and/or client only dealt in integer days, it would cause the client to jump back in time by a day.

I couldn't find anything in the spec that says which approach should be taken, so I think this is just up to the application to decide.
A robust consumer would tolerate either type of sender. A source that is sending fractional days (e.g. BaseT: 5, day: 1.25) will correctly be decoded to 1.25,
but the usual techniques of rounding or flooring (via a conversion function or native type conversion) to integer would result in an incorrect value of 1.
The correct way to find the integer day from this type, regardless of the sender, is therefore to always round up. """
class DayOfMonth:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (1 <= self.Value <= 127)

    class Values(Enum):
        # 0x0
        Null = 0
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 1
    Maximum = 127
    NominalMinimum = 1
    NominalMaximum = 127
    Span = 126
    Offset = 0
    Scale = 4
    ScaleMul = 4 
    ScaleDiv = 1

'''*****************YEAR******************'''
""" SPN 964: Year
The year component of the current calendar date. This should be reported as the year component of the current date at
UTC (Universal Time Coordinate), a.k.a. GMT; however, it may be reported as the year component of the current date at
a local time zone. The Local Hour Offset parameter (SPN 1602) is used to indicate if the calendar date (SPNs 962, 963,
and 964) is the current UTC date or a local time zone date. Refer to SPN 1602 for details.
NOTE - A value of 0 for the year identifies the year 1985; a value of 1 identifies 1986; etc.
Data Range: 1985 to 2235 (0 to 250).
Reserved Special Value Range: 251 to 255.
Operational Range: 1985 to 2235 (same as Data Range), which determines the range of this type. """
class Year:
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
    Offset = 1985
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************LOCAL MINUTE OFFSET******************'''
""" SPN 1601: Local minute offset
The minute component of the offset between the UTC time and date and a local time zone time and date. This is the
number of minutes to add to UTC (Universal Time Coordinate) time and date to convert to the time and date in the local
time zone. The Local Offset is a positive value for time zones East of the Prime Meridian to the International Date Line.
The Local Offset is a negative value for time zones West of the Prime Meridian to the International Date Line.
The Local Minute Offset is only applicable when the Time and Date parameters are reported as UTC time and date.
Refer to SPN 1602 for details.
Data Range: -125 to 125 min (0 to 250).
Reserved Special Value Range: 251 to 255.
Operational Range: -59 to +59 min (66 to 184), which determines the range of this type. """
class LocalMinuteOffset:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (66 <= self.Value <= 184)

    class Values(Enum):
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 66
    Maximum = 184
    NominalMinimum = 66
    NominalMaximum = 184
    Span = 118
    Offset = -125
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************LOCAL HOUR OFFSET******************'''
""" SPN 1602: Local hour offset
The hour component of the offset between the UTC (Universal Time Coordinate) time and date and a local time zone time
and date. This is the number of hours to add to UTC, a.k.a. GMT, time and date to convert to the time and date in the
local time zone. This parameter indicates the time reference of the data reported in the Time and Date SPNs 959, 960.
961, 962, 963, and 964. The Local Offset is a positive value for time zones East of the Prime Meridian to the International
Date Line. The Local Offset is a negative value for time zones West of the Prime Meridian to the International Date Line.
The Local Hour Offset is only applicable when the Time and Date parameters are reported as UTC time and date.
Recommended Settings:
Applications should not use the "Not Fitted" (0xFF) if using the Time and Date parameters due to some ambiguity of the
time standard for the reported time and date values. The recommended settings for the Local Hour Offset settings are:
If reporting the Time and Date as Local time, then Local Hour Offset must be reported as "Report Is Local Time" (0xFA).
If reporting the Time and Date as UTC time and Local Hour Offset is not supported or not known, then Local Hour Offset
must be reported as "Report Is UTC, Local Time Unknown" (0xF9).
If reporting the Time and Date as UTC time and Local Hour Offset is known, then Local Hour Offset must be reported as an In-Range value.
Data Range: -125 to 125 h (0 to 250)
Reserved Special Value Range: 251 to 255.
Operational Range: -23 to +23 h (102 to 148), which determines the range of this type. """
class LocalHourOffset:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (102 <= self.Value <= 148)

    class Values(Enum):
        # 0xf9
        ReportIsUTCLocalTimeUnknown = 249
        # 0xfa
        ReportIsLocalTime = 250
        # 0xfe
        Error = 254
        # 0xff
        NotFitted = 255

    Minimum = 102
    Maximum = 148
    NominalMinimum = 102
    NominalMaximum = 148
    Span = 46
    Offset = -125
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************IDENTITY NUMBER******************'''
""" Necessary where the NAME is not unique (i.e. two identical
NAMEs on the same network) """
class IdentityNumber:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 2097152)

    Minimum = 0
    Maximum = 2097152
    NominalMinimum = 0
    NominalMaximum = 2097152
    Span = 2097152
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

