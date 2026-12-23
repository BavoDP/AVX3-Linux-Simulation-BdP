""" Protocol level TransfluidTypes formats definition, version 1.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/TransfluidTypes/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

''' Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect Parameter Number) in SAE-J1939.
Specific to Transfluid Hybrid Systems BUT MUST NOT OVERLAP with AVX3 or HJ or anything else used with Transfluid System Support. '''
class DiagnosticCode(Enum):
    # 0x0
    _None = 0
    # 0xb100
    CommandStationIsEnabled = 45312
    CommandStationIsRequestingCommand = 45313
    CommandStationIsInCommand = 45314
    CommandStationIsInThrottleWarmUp = 45315
    GearboxDemand = 45316
    ThrottleDemand = 45317
    DriveMode = 45318
    IsDemandingBoostMode = 45319
    ToggleGenerationMode = 45320
    ActivateDieselMode = 45321
    ActivateElectricMode = 45322
    DieselModeAvailable = 45323
    ElectricModeAvailable = 45324
    BoostModeAvailable = 45325
    GenerationModeAvailable = 45326
    RPMOutput = 45327
    ThrottleAttenuation = 45328
    # 0xffff
    Invalid = 65535

''' CANopen Node ID as used in Transfluid Lever-controlled Hybrid System.
NOTE that this is a pretty loose usage of Node ID - treat with a healthy suspicion. As such we don't actually use it in the Protocol,
this is only here for reference really. '''
class NodeID(Enum):
    # 0x0
    Broadcast = 0
    # 0x1
    TransfluidStation = 1
    # 0x2
    HJStation = 2
    # 0x3
    PortThrottleAttenuation = 3
    # 0x4
    StarboardThrottleAttenuation = 4
    # 0x7
    PortControlFeedback = 7
    # 0x8
    StarboardControlFeedback = 8

class GearState(Enum):
    # 0x0
    Neutral = 0
    # 0xff
    Forward = 255

class HeartbeatStatus(Enum):
    # 0x0
    Bootup = 0
    # 0x4
    Stopped = 4
    # 0x5
    Operational = 5
    # 0x7f
    Preoperational = 127

class DriveMode(Enum):
    NoControl = 0
    DieselMode = 1
    ElectricMode = 2
    BoostMode = 3
    GenerationMode = 4
    TransitionMode = 5


# Other stuff

'''*****************PERCENT******************'''
class Percent:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 100)

    Minimum = 0
    Maximum = 100
    NominalMinimum = 0
    NominalMaximum = 100
    Span = 100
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

