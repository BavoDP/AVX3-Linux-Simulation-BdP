""" Protocol level CorvusESSTypes formats definition, version 1.0, patch 
    
    Automagically generated - Do not edit!
    
    Generator:
        BuildTools/CodeGen/TypesGen/Source/TypesGen.py
    XML Model:
        BuildTools/CodeGen/Common/TypesCodeModel.py
    Generator Command Line:
        -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.py.tmpl -o Source/Generated/CorvusESSTypes/Types.py -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml

    $generated
"""

from enum import Enum

# Enums 

class Faults1FlagID(Enum):
    MaintChargeWarning = 0
    xRedFlagLowVoltageSys = 1
    xRedFlagHighTempSys = 2
    xRedFlagHighCurrentSys = 3
    WarningDoorSwitchHVCabinet = 4
    WarningDoorSwitchBatterySpace = 5
    AlarmGroundFaultSystem = 6
    AlarmEmergencyStopActivated = 7
    xStringCurrentDeviation = 8
    xProtFlagUndervoltageSys = 9
    xProtFlagOvervoltageSys = 10
    xProtFlagOverheatSys = 11
    xProtFlagNoCommSys = 12
    xProtFlagHVILSys = 13
    xProtFlagDischrgOvercurrentSys = 14
    xProtFlagChrgOvercurrentSys = 15

class Faults2FlagID(Enum):
    AlarmDriveReadySystem = 0
    AlarmHVILSystemHVCabinet = 1
    AlarmFireDetectionBatterySystem = 2
    AlarmExtractorFanBatterySystem = 3
    AlarmHighAmbientTemperature = 4
    AlarmStringServiceSwitchSystem = 5
    AlarmStringContactorFaultSystem = 6
    AlarmStringHVILConnectorSystem = 7
    AlarmChargeCurrentDeviation = 8
    xCanRxMonitorAlarm = 9
    WarningCO2HighLimitBatteryRoom = 10
    WarningHighCellVoltageSystem = 11
    WarningLowCellTemperatureSystem = 12
    AlarmMissingCurrentSensorSystem = 13
    GasAlarmBatteryRoom = 14
    AlarmCellOverheat = 15

class Faults3FlagID(Enum):
    AlarmModbusCommunicationLostWithIOUnitSystem = 0
    LocalControlBatterySystemActivated = 1
    WarningAllStringsNotActiveReasonUnbalancedVoltages = 2
    WarningAllStringsNotConnected = 3

class StringStatus(Enum):
    Inactive = 0
    Active = 1

''' These fault flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev F)" Section 3.8 (Array Alarms Register Group).
These apply at the Array/String Group Level. Most (but not all) of these flags are identical in name, value, and meaning
compared to the Gen4 String Faults Flag ID, except aggregated over all Strings belonging to this Array. '''
class Gen4FaultsFlagID(Enum):
    # 0x0
    SEOverVoltageFault = 0
    # 0x1
    SEUnderVoltageFault = 1
    # 0x2
    CellOverTemperatureFault = 2
    # 0x4
    EstopActiveFault = 4
    # 0x5
    StringSafetyShutdownFault = 5
    # 0x6
    StringGroundFault = 6
    # 0x7
    StringContactorMalfunctionFault = 7
    # 0x8
    StringLowTemperatureOvercurrentFault = 8
    # 0x9
    StringHighVoltageInterlockOpen = 9

''' These fault flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev A)" Section 2.8.1 (Alarm Details Register). '''
class Gen4StringFaultsFlagID(Enum):
    # 0x0
    SEOverVoltageFault = 0
    # 0x1
    SEUnderVoltageFault = 1
    # 0x2
    CellOverTemperatureFault = 2
    # 0x4
    EstopActiveFault = 4
    # 0x5
    StringSafetyShutdownFault = 5
    # 0x6
    StringGroundFault = 6
    # 0x7
    StringContactorMalfunctionFault = 7
    # 0x8
    StringLowTemperatureOvercurrentFault = 8
    # 0x9
    StringHighVoltageInterlockOpen = 9
    # 0xb
    PowerPathOverTemperatureFault = 11

''' These warning flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev F)" Section 3.8 (Array Alarms Register Group).
These apply at the Array/String Group Level. Most (but not all) of these flags are identical in name, value, and meaning
compared to the Gen4 String Warnings Flag ID, except aggregated over all Strings belonging to this Array. '''
class Gen4WarningsFlagID(Enum):
    # 0x0
    SEOverVoltageWarning = 0
    # 0x1
    SEUnderVoltageWarning = 1
    # 0x2
    CellOverTemperatureWarning = 2
    # 0x3
    InternalCommsWarning = 3
    # 0x4
    OverCurrentWarning = 4

''' These warning flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev A)" Section 2.8.1 (Alarm Details Register). '''
class Gen4StringWarningsFlagID(Enum):
    # 0x0
    SEOverVoltageWarning = 0
    # 0x1
    SEUnderVoltageWarning = 1
    # 0x2
    CellOverTemperatureWarning = 2
    # 0x3
    InternalCommsWarning = 3
    # 0x4
    OverCurrentWarning = 4
    # 0x6
    PowerPathOverTemperatureWarning = 6

class StringRedundancyStatusFlagID(Enum):
    LossOfRedundancyAtString = 0

''' Byte 1 (0:7) is String Pre-charge status flag, defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev D)" Section 3.5.1 (Strings Detailed Status). '''
class Gen4StringStatusFlagID(Enum):
    # 0x0
    Fault = 0
    # 0x1
    Warning = 1
    # 0x2
    Connected = 2
    # 0x3
    Connecting = 3
    # 0x4
    ServiceRequired = 4
    # 0x5
    CellBalancingStatus = 5
    # 0x6
    CellsOutOfBalance = 6

class StringPreChargeStatusFlagID(Enum):
    # 0x0
    NoData = 0
    # 0x1
    Ready = 1
    # 0x2
    PreCharging = 2
    # 0x3
    Finished = 3
    # 0x4
    TimedoutRetryReady = 4
    # 0x5
    TimedoutOverEnergyLimitTriggered = 5
    # 0x6
    OverTemperatureCoolingDown = 6

class PackControllerStatusFlagID(Enum):
    # 0x0
    PackControllerRedundancyLost = 0

''' Byte 1 (0:7) is Minimum Coolant Flow, defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev D)" Section 3.10. '''
class StackAlarmStatusFlagID(Enum):
    # 0x0
    PotentialCoolingLeakDetected = 0
    # 0x1
    InletTemperatureHigh = 1
    # 0x2
    OutletTemperatureHigh = 2
    # 0x3
    CoolantSensorFailure = 3

class ModbusInterfaceVersion(Enum):
    # 0x0
    Unknown = 0
    # 0x1
    Gen1 = 1
    # 0x2
    Gen4 = 2

class BatterySystemControllerSubSections(Enum):
    # 0x0
    Layout = 0
    Faults = 1

class BatteryStringSubSections(Enum):
    # 0x0
    Layout = 0
    Faults = 1

class BatteryStackSubSections(Enum):
    # 0x0
    Binding = 0
    Layout = 1


# Other stuff

'''*****************NUMERIC VALUE, BIPOLAR******************'''
""" Place-holder type for Modbus registers where the scaling is not known """
class NumericValueBipolar:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-2147483647 <= self.Value <= 2147483647)

    Minimum = -2147483647
    Maximum = 2147483647
    NominalMinimum = -2147483647
    NominalMaximum = 2147483647
    Span = 4294967294
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************PERCENTAGE******************'''
""" Percentage from 0 to 100% with 1% resolution """
class Percentage:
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

'''*****************PERCENTAGE, SHORT******************'''
""" Percentage from 0 to 100% with 1% resolution """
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

    Minimum = 0
    Maximum = 100
    NominalMinimum = 0
    NominalMaximum = 100
    Span = 100
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************PERCENTAGE, FINE******************'''
""" Percentage from 0 to 100% with 0.1% resolution """
class PercentageFine:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 1000)

    Minimum = 0
    Maximum = 1000
    NominalMinimum = 0
    NominalMaximum = 1000
    Span = 1000
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************TEMPERATURE******************'''
""" Temperature from -100 to 154 degC with 0.1 degC resolution """
class Temperature:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-1000 <= self.Value <= 1540)

    Minimum = -1000
    Maximum = 1540
    NominalMinimum = -1000
    NominalMaximum = 1540
    Span = 2540
    Offset = 0
    Scale = 10
    ScaleMul = 10 
    ScaleDiv = 1

'''*****************TEMPERATURE, COARSE******************'''
""" Temperature from -100 to 154 degC with 1 degC resolution """
class TemperatureCoarse:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-100 <= self.Value <= 154)

    Minimum = -100
    Maximum = 154
    NominalMinimum = -100
    NominalMaximum = 154
    Span = 254
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VOLTAGE******************'''
""" Voltage from -32,768 to 32,767 V with 1 V resolution.
The range isn't actually specified by Corvus, we infer it from the range of int16 """
class Voltage:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32767)

    Minimum = -32768
    Maximum = 32767
    NominalMinimum = -32768
    NominalMaximum = 32767
    Span = 65535
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************VOLTAGE, LOW******************'''
""" Voltage from 0 to 4.55 V with 0.01 V resolution. """
class VoltageLow:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 455)

    Minimum = 0
    Maximum = 455
    NominalMinimum = 0
    NominalMaximum = 455
    Span = 455
    Offset = 0
    Scale = 100
    ScaleMul = 100 
    ScaleDiv = 1

'''*****************VOLTAGE, FINE******************'''
""" Voltage from 0 to 65.0 V with 0.001 V resolution. """
class VoltageFine:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (0 <= self.Value <= 65000)

    Minimum = 0
    Maximum = 65000
    NominalMinimum = 0
    NominalMaximum = 65000
    Span = 65000
    Offset = 0
    Scale = 1000
    ScaleMul = 1000 
    ScaleDiv = 1

'''*****************POWER******************'''
""" Power from -32,768,000 W (-32,768 kW) to 32,767,000 W (32,767 kW) with 1000 W (1 kW) resolution.
Positive is power in to the battery, negative is power out.
The range isn't actually specified by Corvus, we infer it from the range of int16.
Note that Corvus specify this in kW, but we convert to W as is the AVX convention """
class Power:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32767)

    Minimum = -32768
    Maximum = 32767
    NominalMinimum = -32768
    NominalMaximum = 32767
    Span = 65535
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 1000

'''*****************POWER, LOW******************'''
""" Power from -3,276,800 W (-3,267.8 kW) to 3,276,700 W (3,276.7 kW) with 100 W (0.1 kW) resolution.
Positive is power in to the battery, Negative is power out.
The range isn't actually specified by Corvus, we infer it from the range of int16.
Note that Corvus specify this in kW, but we convert to W as is the AVX convention """
class PowerLow:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32767)

    Minimum = -32768
    Maximum = 32767
    NominalMinimum = -32768
    NominalMaximum = 32767
    Span = 65535
    Offset = 0
    ScaleMul = 1 
    ScaleDiv = 100

'''*****************CURRENT******************'''
""" Current from -32,768 A to 32,767 A with 1 A resolution.
Positive is current in to the battery, negative is current out.
The range isn't actually specified by Corvus, we infer it from the range of int16. """
class Current:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32767)

    Minimum = -32768
    Maximum = 32767
    NominalMinimum = -32768
    NominalMaximum = 32767
    Span = 65535
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************ENERGY******************'''
""" Energy from -32,768 kWh to 32,767 kWh with 1 kWh resolution.
The range isn't actually specified by Corvus, we infer it from the range of int16. """
class Energy:
    def __init__(self, value):
        self.Value = value
    
    def __str__(self):
        return str(self.Value)
    
    def __repr__(self):
        return str(self.Value)
    
    # PENDING: May wish to extend the coverage of overrides support in code gen (e.g. __eq__())
    
    def IsValid(self):
        return (-32768 <= self.Value <= 32767)

    Minimum = -32768
    Maximum = 32767
    NominalMinimum = -32768
    NominalMaximum = 32767
    Span = 65535
    Offset = 0
    Scale = 1
    ScaleMul = 1 
    ScaleDiv = 1

'''*****************TIME, FINE******************'''
""" Timestamp in seconds. When used as a Heartbeat, represents the number of seconds
since the last restart of the pack controller module (or the last wrap, every ~55 minutes). """
class TimeFine:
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
    Scale = 20
    ScaleMul = 20 
    ScaleDiv = 1

'''*****************TIME, LONG******************'''
""" Timestamp in seconds. When used as a Heartbeat, represents the number of seconds
since the last restart of the pack controller module.
The range isn't actually specified by Corvus, we infer it from the range of uint32. """
class TimeLong:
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

'''*****************GEN1 BATTERY SYSTEM CONTROLLER LAYOUT BINDING******************'''
class Gen1BatterySystemControllerLayoutBinding:
    def __init__(self, faults1offset, faults2offset, faults3offset, minstateofchargeconnectedstringsoffset, minstateofchargevisiblestringsoffset, stateofhealthoffset, averageconnectedstringvoltageoffset, totalpoweroffset, totalcurrentoffset, maximumcelltemperatureoffset, minimumcelltemperatureoffset, ambientbatterytemperature1offset, ambientbatterytemperature2offset, availablechargeenergyoffset, availabledischargeenergyoffset, availablechargepoweroffset, availabledischargepoweroffset, numberconnectedstringsoffset, busvoltageoffset, heartbeatoffset):
        self.Faults1Offset = faults1offset
        self.Faults2Offset = faults2offset
        self.Faults3Offset = faults3offset
        self.MinStateOfChargeConnectedStringsOffset = minstateofchargeconnectedstringsoffset
        self.MinStateOfChargeVisibleStringsOffset = minstateofchargevisiblestringsoffset
        self.StateOfHealthOffset = stateofhealthoffset
        self.AverageConnectedStringVoltageOffset = averageconnectedstringvoltageoffset
        self.TotalPowerOffset = totalpoweroffset
        self.TotalCurrentOffset = totalcurrentoffset
        self.MaximumCellTemperatureOffset = maximumcelltemperatureoffset
        self.MinimumCellTemperatureOffset = minimumcelltemperatureoffset
        self.AmbientBatteryTemperature1Offset = ambientbatterytemperature1offset
        self.AmbientBatteryTemperature2Offset = ambientbatterytemperature2offset
        self.AvailableChargeEnergyOffset = availablechargeenergyoffset
        self.AvailableDischargeEnergyOffset = availabledischargeenergyoffset
        self.AvailableChargePowerOffset = availablechargepoweroffset
        self.AvailableDischargePowerOffset = availabledischargepoweroffset
        self.NumberConnectedStringsOffset = numberconnectedstringsoffset
        self.BusVoltageOffset = busvoltageoffset
        self.HeartbeatOffset = heartbeatoffset
    
    def __str__(self):
        return ', '.join([str(self.Faults1Offset), str(self.Faults2Offset), str(self.Faults3Offset), str(self.MinStateOfChargeConnectedStringsOffset), str(self.MinStateOfChargeVisibleStringsOffset), str(self.StateOfHealthOffset), str(self.AverageConnectedStringVoltageOffset), str(self.TotalPowerOffset), str(self.TotalCurrentOffset), str(self.MaximumCellTemperatureOffset), str(self.MinimumCellTemperatureOffset), str(self.AmbientBatteryTemperature1Offset), str(self.AmbientBatteryTemperature2Offset), str(self.AvailableChargeEnergyOffset), str(self.AvailableDischargeEnergyOffset), str(self.AvailableChargePowerOffset), str(self.AvailableDischargePowerOffset), str(self.NumberConnectedStringsOffset), str(self.BusVoltageOffset), str(self.HeartbeatOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.Faults1Offset), str(self.Faults2Offset), str(self.Faults3Offset), str(self.MinStateOfChargeConnectedStringsOffset), str(self.MinStateOfChargeVisibleStringsOffset), str(self.StateOfHealthOffset), str(self.AverageConnectedStringVoltageOffset), str(self.TotalPowerOffset), str(self.TotalCurrentOffset), str(self.MaximumCellTemperatureOffset), str(self.MinimumCellTemperatureOffset), str(self.AmbientBatteryTemperature1Offset), str(self.AmbientBatteryTemperature2Offset), str(self.AvailableChargeEnergyOffset), str(self.AvailableDischargeEnergyOffset), str(self.AvailableChargePowerOffset), str(self.AvailableDischargePowerOffset), str(self.NumberConnectedStringsOffset), str(self.BusVoltageOffset), str(self.HeartbeatOffset)])
    
    def IsValid(self):
        return self.Faults1Offset.IsValid() and self.Faults2Offset.IsValid() and self.Faults3Offset.IsValid() and self.MinStateOfChargeConnectedStringsOffset.IsValid() and self.MinStateOfChargeVisibleStringsOffset.IsValid() and self.StateOfHealthOffset.IsValid() and self.AverageConnectedStringVoltageOffset.IsValid() and self.TotalPowerOffset.IsValid() and self.TotalCurrentOffset.IsValid() and self.MaximumCellTemperatureOffset.IsValid() and self.MinimumCellTemperatureOffset.IsValid() and self.AmbientBatteryTemperature1Offset.IsValid() and self.AmbientBatteryTemperature2Offset.IsValid() and self.AvailableChargeEnergyOffset.IsValid() and self.AvailableDischargeEnergyOffset.IsValid() and self.AvailableChargePowerOffset.IsValid() and self.AvailableDischargePowerOffset.IsValid() and self.NumberConnectedStringsOffset.IsValid() and self.BusVoltageOffset.IsValid() and self.HeartbeatOffset.IsValid()


'''*****************GEN4 BATTERY SYSTEM CONTROLLER LAYOUT BINDING******************'''
class Gen4BatterySystemControllerLayoutBinding:
    def __init__(self, numberconnectedstringsoffset, busvoltageoffset, buscurrentoffset, chargecurrentlimitoffset, dischargecurrentlimitoffset, availabledischargeenergyoffset, minstateofchargeconnectedstringsoffset, heartbeatoffset, packcontrollerstatusoffset):
        self.NumberConnectedStringsOffset = numberconnectedstringsoffset
        self.BusVoltageOffset = busvoltageoffset
        self.BusCurrentOffset = buscurrentoffset
        self.ChargeCurrentLimitOffset = chargecurrentlimitoffset
        self.DischargeCurrentLimitOffset = dischargecurrentlimitoffset
        self.AvailableDischargeEnergyOffset = availabledischargeenergyoffset
        self.MinStateOfChargeConnectedStringsOffset = minstateofchargeconnectedstringsoffset
        self.HeartbeatOffset = heartbeatoffset
        self.PackControllerStatusOffset = packcontrollerstatusoffset
    
    def __str__(self):
        return ', '.join([str(self.NumberConnectedStringsOffset), str(self.BusVoltageOffset), str(self.BusCurrentOffset), str(self.ChargeCurrentLimitOffset), str(self.DischargeCurrentLimitOffset), str(self.AvailableDischargeEnergyOffset), str(self.MinStateOfChargeConnectedStringsOffset), str(self.HeartbeatOffset), str(self.PackControllerStatusOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.NumberConnectedStringsOffset), str(self.BusVoltageOffset), str(self.BusCurrentOffset), str(self.ChargeCurrentLimitOffset), str(self.DischargeCurrentLimitOffset), str(self.AvailableDischargeEnergyOffset), str(self.MinStateOfChargeConnectedStringsOffset), str(self.HeartbeatOffset), str(self.PackControllerStatusOffset)])
    
    def IsValid(self):
        return self.NumberConnectedStringsOffset.IsValid() and self.BusVoltageOffset.IsValid() and self.BusCurrentOffset.IsValid() and self.ChargeCurrentLimitOffset.IsValid() and self.DischargeCurrentLimitOffset.IsValid() and self.AvailableDischargeEnergyOffset.IsValid() and self.MinStateOfChargeConnectedStringsOffset.IsValid() and self.HeartbeatOffset.IsValid() and self.PackControllerStatusOffset.IsValid()


'''*****************GEN4 BATTERY SYSTEM CONTROLLER FAULTS LAYOUT BINDING******************'''
class Gen4BatterySystemControllerFaultsLayoutBinding:
    def __init__(self, faultflagsoffset, warningflagsoffset):
        self.FaultFlagsOffset = faultflagsoffset
        self.WarningFlagsOffset = warningflagsoffset
    
    def __str__(self):
        return ', '.join([str(self.FaultFlagsOffset), str(self.WarningFlagsOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.FaultFlagsOffset), str(self.WarningFlagsOffset)])
    
    def IsValid(self):
        return self.FaultFlagsOffset.IsValid() and self.WarningFlagsOffset.IsValid()


'''*****************BATTERY SYSTEM CONTROLLER BINDING******************'''
class BatterySystemControllerBinding:
    def __init__(self, globalindex, baseaddress, faultsaddress):
        self.GlobalIndex = globalindex
        self.BaseAddress = baseaddress
        self.FaultsAddress = faultsaddress
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress), str(self.FaultsAddress)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress), str(self.FaultsAddress)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.BaseAddress.IsValid() and self.FaultsAddress.IsValid()


'''*****************GEN1 BATTERY STRING LAYOUT BINDING******************'''
class Gen1BatteryStringLayoutBinding:
    def __init__(self, statusoffset, stateofchargeoffset, averagestateofchargeoffset, stateofhealthoffset, totalvoltageoffset, currentoffset, cellminimumvoltageoffset, cellmaximumvoltageoffset, cellaveragevoltageoffset, cellminimumtemperatureoffset, cellmaximumtemperatureoffset, cellaveragetemperatureoffset, cellminimumbalanceoffset, cellmaximumbalanceoffset, cellaveragebalanceoffset):
        self.StatusOffset = statusoffset
        self.StateOfChargeOffset = stateofchargeoffset
        self.AverageStateOfChargeOffset = averagestateofchargeoffset
        self.StateOfHealthOffset = stateofhealthoffset
        self.TotalVoltageOffset = totalvoltageoffset
        self.CurrentOffset = currentoffset
        self.CellMinimumVoltageOffset = cellminimumvoltageoffset
        self.CellMaximumVoltageOffset = cellmaximumvoltageoffset
        self.CellAverageVoltageOffset = cellaveragevoltageoffset
        self.CellMinimumTemperatureOffset = cellminimumtemperatureoffset
        self.CellMaximumTemperatureOffset = cellmaximumtemperatureoffset
        self.CellAverageTemperatureOffset = cellaveragetemperatureoffset
        self.CellMinimumBalanceOffset = cellminimumbalanceoffset
        self.CellMaximumBalanceOffset = cellmaximumbalanceoffset
        self.CellAverageBalanceOffset = cellaveragebalanceoffset
    
    def __str__(self):
        return ', '.join([str(self.StatusOffset), str(self.StateOfChargeOffset), str(self.AverageStateOfChargeOffset), str(self.StateOfHealthOffset), str(self.TotalVoltageOffset), str(self.CurrentOffset), str(self.CellMinimumVoltageOffset), str(self.CellMaximumVoltageOffset), str(self.CellAverageVoltageOffset), str(self.CellMinimumTemperatureOffset), str(self.CellMaximumTemperatureOffset), str(self.CellAverageTemperatureOffset), str(self.CellMinimumBalanceOffset), str(self.CellMaximumBalanceOffset), str(self.CellAverageBalanceOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.StatusOffset), str(self.StateOfChargeOffset), str(self.AverageStateOfChargeOffset), str(self.StateOfHealthOffset), str(self.TotalVoltageOffset), str(self.CurrentOffset), str(self.CellMinimumVoltageOffset), str(self.CellMaximumVoltageOffset), str(self.CellAverageVoltageOffset), str(self.CellMinimumTemperatureOffset), str(self.CellMaximumTemperatureOffset), str(self.CellAverageTemperatureOffset), str(self.CellMinimumBalanceOffset), str(self.CellMaximumBalanceOffset), str(self.CellAverageBalanceOffset)])
    
    def IsValid(self):
        return self.StatusOffset.IsValid() and self.StateOfChargeOffset.IsValid() and self.AverageStateOfChargeOffset.IsValid() and self.StateOfHealthOffset.IsValid() and self.TotalVoltageOffset.IsValid() and self.CurrentOffset.IsValid() and self.CellMinimumVoltageOffset.IsValid() and self.CellMaximumVoltageOffset.IsValid() and self.CellAverageVoltageOffset.IsValid() and self.CellMinimumTemperatureOffset.IsValid() and self.CellMaximumTemperatureOffset.IsValid() and self.CellAverageTemperatureOffset.IsValid() and self.CellMinimumBalanceOffset.IsValid() and self.CellMaximumBalanceOffset.IsValid() and self.CellAverageBalanceOffset.IsValid()


'''*****************GEN4 BATTERY STRING LAYOUT BINDING******************'''
class Gen4BatteryStringLayoutBinding:
    def __init__(self, detailedstatusoffset, stringvoltageoffset, stringbusvoltageoffset, stateofchargeoffset, stateofhealthoffset, currentoffset, cellminimumvoltageoffset, cellmaximumvoltageoffset, cellaveragevoltageoffset, cellminimumtemperatureoffset, cellmaximumtemperatureoffset, cellaveragetemperatureoffset, redundancylostoffset, averagestateofchargeoffset):
        self.DetailedStatusOffset = detailedstatusoffset
        self.StringVoltageOffset = stringvoltageoffset
        self.StringBusVoltageOffset = stringbusvoltageoffset
        self.StateOfChargeOffset = stateofchargeoffset
        self.StateOfHealthOffset = stateofhealthoffset
        self.CurrentOffset = currentoffset
        self.CellMinimumVoltageOffset = cellminimumvoltageoffset
        self.CellMaximumVoltageOffset = cellmaximumvoltageoffset
        self.CellAverageVoltageOffset = cellaveragevoltageoffset
        self.CellMinimumTemperatureOffset = cellminimumtemperatureoffset
        self.CellMaximumTemperatureOffset = cellmaximumtemperatureoffset
        self.CellAverageTemperatureOffset = cellaveragetemperatureoffset
        self.RedundancyLostOffset = redundancylostoffset
        self.AverageStateOfChargeOffset = averagestateofchargeoffset
    
    def __str__(self):
        return ', '.join([str(self.DetailedStatusOffset), str(self.StringVoltageOffset), str(self.StringBusVoltageOffset), str(self.StateOfChargeOffset), str(self.StateOfHealthOffset), str(self.CurrentOffset), str(self.CellMinimumVoltageOffset), str(self.CellMaximumVoltageOffset), str(self.CellAverageVoltageOffset), str(self.CellMinimumTemperatureOffset), str(self.CellMaximumTemperatureOffset), str(self.CellAverageTemperatureOffset), str(self.RedundancyLostOffset), str(self.AverageStateOfChargeOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.DetailedStatusOffset), str(self.StringVoltageOffset), str(self.StringBusVoltageOffset), str(self.StateOfChargeOffset), str(self.StateOfHealthOffset), str(self.CurrentOffset), str(self.CellMinimumVoltageOffset), str(self.CellMaximumVoltageOffset), str(self.CellAverageVoltageOffset), str(self.CellMinimumTemperatureOffset), str(self.CellMaximumTemperatureOffset), str(self.CellAverageTemperatureOffset), str(self.RedundancyLostOffset), str(self.AverageStateOfChargeOffset)])
    
    def IsValid(self):
        return self.DetailedStatusOffset.IsValid() and self.StringVoltageOffset.IsValid() and self.StringBusVoltageOffset.IsValid() and self.StateOfChargeOffset.IsValid() and self.StateOfHealthOffset.IsValid() and self.CurrentOffset.IsValid() and self.CellMinimumVoltageOffset.IsValid() and self.CellMaximumVoltageOffset.IsValid() and self.CellAverageVoltageOffset.IsValid() and self.CellMinimumTemperatureOffset.IsValid() and self.CellMaximumTemperatureOffset.IsValid() and self.CellAverageTemperatureOffset.IsValid() and self.RedundancyLostOffset.IsValid() and self.AverageStateOfChargeOffset.IsValid()


'''*****************GEN4 BATTERY STRING FAULTS LAYOUT BINDING******************'''
class Gen4BatteryStringFaultsLayoutBinding:
    def __init__(self, stringfaultflagsoffset, stringwarningflagsoffset):
        self.StringFaultFlagsOffset = stringfaultflagsoffset
        self.StringWarningFlagsOffset = stringwarningflagsoffset
    
    def __str__(self):
        return ', '.join([str(self.StringFaultFlagsOffset), str(self.StringWarningFlagsOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.StringFaultFlagsOffset), str(self.StringWarningFlagsOffset)])
    
    def IsValid(self):
        return self.StringFaultFlagsOffset.IsValid() and self.StringWarningFlagsOffset.IsValid()


'''*****************GEN4 BATTERY STRING DETAILED STATUS******************'''
class Gen4BatteryStringDetailedStatus:
    def __init__(self, status, prechargestatus):
        self.Status = status
        self.PreChargeStatus = prechargestatus
    
    def __str__(self):
        return ', '.join([str(self.Status), str(self.PreChargeStatus)])
    
    def __repr__(self):
        return ', '.join([str(self.Status), str(self.PreChargeStatus)])
    
    def IsValid(self):
        return self.Status.IsValid() and self.PreChargeStatus.IsValid()


'''*****************BATTERY STRING BINDING******************'''
class BatteryStringBinding:
    def __init__(self, globalindex, stringgroup, baseaddress, faultsaddress):
        self.GlobalIndex = globalindex
        self.StringGroup = stringgroup
        self.BaseAddress = baseaddress
        self.FaultsAddress = faultsaddress
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.StringGroup), str(self.BaseAddress), str(self.FaultsAddress)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.StringGroup), str(self.BaseAddress), str(self.FaultsAddress)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.StringGroup.IsValid() and self.BaseAddress.IsValid() and self.FaultsAddress.IsValid()


'''*****************GEN4 BATTERY STACK LAYOUT BINDING******************'''
class Gen4BatteryStackLayoutBinding:
    def __init__(self, stackinlettemperatureoffset, stackoutlettemperatureoffset, stackstatusandminimumcoolantflowoffset):
        self.StackInletTemperatureOffset = stackinlettemperatureoffset
        self.StackOutletTemperatureOffset = stackoutlettemperatureoffset
        self.StackStatusAndMinimumCoolantFlowOffset = stackstatusandminimumcoolantflowoffset
    
    def __str__(self):
        return ', '.join([str(self.StackInletTemperatureOffset), str(self.StackOutletTemperatureOffset), str(self.StackStatusAndMinimumCoolantFlowOffset)])
    
    def __repr__(self):
        return ', '.join([str(self.StackInletTemperatureOffset), str(self.StackOutletTemperatureOffset), str(self.StackStatusAndMinimumCoolantFlowOffset)])
    
    def IsValid(self):
        return self.StackInletTemperatureOffset.IsValid() and self.StackOutletTemperatureOffset.IsValid() and self.StackStatusAndMinimumCoolantFlowOffset.IsValid()


'''*****************STACK STATUS AND MINIMUM COOLANT FLOW******************'''
class StackStatusAndMinimumCoolantFlow:
    def __init__(self, stackalarmstatus, minimumcoolantflow):
        self.StackAlarmStatus = stackalarmstatus
        self.MinimumCoolantFlow = minimumcoolantflow
    
    def __str__(self):
        return ', '.join([str(self.StackAlarmStatus), str(self.MinimumCoolantFlow)])
    
    def __repr__(self):
        return ', '.join([str(self.StackAlarmStatus), str(self.MinimumCoolantFlow)])
    
    def IsValid(self):
        return self.StackAlarmStatus.IsValid() and self.MinimumCoolantFlow.IsValid()


'''*****************BATTERY STACK BINDING******************'''
class BatteryStackBinding:
    def __init__(self, globalindex, baseaddress):
        self.GlobalIndex = globalindex
        self.BaseAddress = baseaddress
    
    def __str__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress)])
    
    def __repr__(self):
        return ', '.join([str(self.GlobalIndex), str(self.BaseAddress)])
    
    def IsValid(self):
        return self.GlobalIndex.IsValid() and self.BaseAddress.IsValid()


