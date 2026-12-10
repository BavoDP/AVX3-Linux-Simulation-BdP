/// Protocol level CorvusESSTypes formats definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cpp.tmpl -o ./Source/Generated/Types.cpp -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd -d ../../Platform/HJTypes/Definitions/Types.xml Definitions/Types.xml
///
/// $generated
///

// Includes

#include <string.h>
#include "CorvusESSTypes/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::CorvusESSTypes {

    // Enums

    const char* ToString(Faults1FlagID myFaults1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFaults1FlagID)
        {
        case Faults1FlagID::MaintChargeWarning:
            return "Maint Charge Warning";
        case Faults1FlagID::xRedFlagLowVoltageSys:
            return "x Red Flag Low Voltage Sys";
        case Faults1FlagID::xRedFlagHighTempSys:
            return "x Red Flag High Temp Sys";
        case Faults1FlagID::xRedFlagHighCurrentSys:
            return "x Red Flag High Current Sys";
        case Faults1FlagID::WarningDoorSwitchHVCabinet:
            return "Warning Door Switch HV Cabinet";
        case Faults1FlagID::WarningDoorSwitchBatterySpace:
            return "Warning Door Switch BatterySpace";
        case Faults1FlagID::AlarmGroundFaultSystem:
            return "Alarm Ground Fault System";
        case Faults1FlagID::AlarmEmergencyStopActivated:
            return "Alarm Emergency Stop Activated";
        case Faults1FlagID::xStringCurrentDeviation:
            return "x String Current Deviation";
        case Faults1FlagID::xProtFlagUndervoltageSys:
            return "x Prot Flag Undervoltage Sys";
        case Faults1FlagID::xProtFlagOvervoltageSys:
            return "x Prot Flag Overvoltage Sys";
        case Faults1FlagID::xProtFlagOverheatSys:
            return "x Prot Flag Overheat Sys";
        case Faults1FlagID::xProtFlagNoCommSys:
            return "x Prot Flag No Comm Sys";
        case Faults1FlagID::xProtFlagHVILSys:
            return "x Prot Flag HVIL Sys";
        case Faults1FlagID::xProtFlagDischrgOvercurrentSys:
            return "x Prot Flag Dischrg Overcurrent Sys";
        case Faults1FlagID::xProtFlagChrgOvercurrentSys:
            return "x Prot Flag Chrg Overcurrent Sys";
        default:
            return nullptr;
        }
    }

    Faults1FlagID StringTo(const char* pinput, Faults1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Maint Charge Warning" ) == 0)
           )
        {
            return Faults1FlagID::MaintChargeWarning;
        }
        if((strcmp(pinput, "x Red Flag Low Voltage Sys" ) == 0)
           )
        {
            return Faults1FlagID::xRedFlagLowVoltageSys;
        }
        if((strcmp(pinput, "x Red Flag High Temp Sys" ) == 0)
           )
        {
            return Faults1FlagID::xRedFlagHighTempSys;
        }
        if((strcmp(pinput, "x Red Flag High Current Sys" ) == 0)
           )
        {
            return Faults1FlagID::xRedFlagHighCurrentSys;
        }
        if((strcmp(pinput, "Warning Door Switch HV Cabinet" ) == 0)
           )
        {
            return Faults1FlagID::WarningDoorSwitchHVCabinet;
        }
        if((strcmp(pinput, "Warning Door Switch BatterySpace" ) == 0)
           )
        {
            return Faults1FlagID::WarningDoorSwitchBatterySpace;
        }
        if((strcmp(pinput, "Alarm Ground Fault System" ) == 0)
           )
        {
            return Faults1FlagID::AlarmGroundFaultSystem;
        }
        if((strcmp(pinput, "Alarm Emergency Stop Activated" ) == 0)
           )
        {
            return Faults1FlagID::AlarmEmergencyStopActivated;
        }
        if((strcmp(pinput, "x String Current Deviation" ) == 0)
           )
        {
            return Faults1FlagID::xStringCurrentDeviation;
        }
        if((strcmp(pinput, "x Prot Flag Undervoltage Sys" ) == 0)
           )
        {
            return Faults1FlagID::xProtFlagUndervoltageSys;
        }
        if((strcmp(pinput, "x Prot Flag Overvoltage Sys" ) == 0)
           )
        {
            return Faults1FlagID::xProtFlagOvervoltageSys;
        }
        if((strcmp(pinput, "x Prot Flag Overheat Sys" ) == 0)
           )
        {
            return Faults1FlagID::xProtFlagOverheatSys;
        }
        if((strcmp(pinput, "x Prot Flag No Comm Sys" ) == 0)
           )
        {
            return Faults1FlagID::xProtFlagNoCommSys;
        }
        if((strcmp(pinput, "x Prot Flag HVIL Sys" ) == 0)
           )
        {
            return Faults1FlagID::xProtFlagHVILSys;
        }
        if((strcmp(pinput, "x Prot Flag Dischrg Overcurrent Sys" ) == 0)
           )
        {
            return Faults1FlagID::xProtFlagDischrgOvercurrentSys;
        }
        if((strcmp(pinput, "x Prot Flag Chrg Overcurrent Sys" ) == 0)
           )
        {
            return Faults1FlagID::xProtFlagChrgOvercurrentSys;
        }
        return fallback;

    }

    const char* ToString(Faults2FlagID myFaults2FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFaults2FlagID)
        {
        case Faults2FlagID::AlarmDriveReadySystem:
            return "Alarm Drive Ready System";
        case Faults2FlagID::AlarmHVILSystemHVCabinet:
            return "Alarm HVIL System HV Cabinet";
        case Faults2FlagID::AlarmFireDetectionBatterySystem:
            return "Alarm Fire Detection Battery System";
        case Faults2FlagID::AlarmExtractorFanBatterySystem:
            return "Alarm Extractor Fan Battery System";
        case Faults2FlagID::AlarmHighAmbientTemperature:
            return "Alarm High Ambient Temperature";
        case Faults2FlagID::AlarmStringServiceSwitchSystem:
            return "Alarm String Service SwitchSystem";
        case Faults2FlagID::AlarmStringContactorFaultSystem:
            return "Alarm String Contactor Fault System";
        case Faults2FlagID::AlarmStringHVILConnectorSystem:
            return "Alarm String HVIL Connector System";
        case Faults2FlagID::AlarmChargeCurrentDeviation:
            return "Alarm Charge Current Deviation";
        case Faults2FlagID::xCanRxMonitorAlarm:
            return "x Can Rx Monitor Alarm";
        case Faults2FlagID::WarningCO2HighLimitBatteryRoom:
            return "Warning CO2 High Limit Battery Room";
        case Faults2FlagID::WarningHighCellVoltageSystem:
            return "Warning High Cell Voltage System";
        case Faults2FlagID::WarningLowCellTemperatureSystem:
            return "Warning Low Cell Temperature System";
        case Faults2FlagID::AlarmMissingCurrentSensorSystem:
            return "Alarm Missing Current Sensor System";
        case Faults2FlagID::GasAlarmBatteryRoom:
            return "Gas Alarm Battery Room";
        case Faults2FlagID::AlarmCellOverheat:
            return "Alarm Cell Overheat";
        default:
            return nullptr;
        }
    }

    Faults2FlagID StringTo(const char* pinput, Faults2FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Alarm Drive Ready System" ) == 0)
           )
        {
            return Faults2FlagID::AlarmDriveReadySystem;
        }
        if((strcmp(pinput, "Alarm HVIL System HV Cabinet" ) == 0)
           )
        {
            return Faults2FlagID::AlarmHVILSystemHVCabinet;
        }
        if((strcmp(pinput, "Alarm Fire Detection Battery System" ) == 0)
           )
        {
            return Faults2FlagID::AlarmFireDetectionBatterySystem;
        }
        if((strcmp(pinput, "Alarm Extractor Fan Battery System" ) == 0)
           )
        {
            return Faults2FlagID::AlarmExtractorFanBatterySystem;
        }
        if((strcmp(pinput, "Alarm High Ambient Temperature" ) == 0)
           )
        {
            return Faults2FlagID::AlarmHighAmbientTemperature;
        }
        if((strcmp(pinput, "Alarm String Service SwitchSystem" ) == 0)
           )
        {
            return Faults2FlagID::AlarmStringServiceSwitchSystem;
        }
        if((strcmp(pinput, "Alarm String Contactor Fault System" ) == 0)
           )
        {
            return Faults2FlagID::AlarmStringContactorFaultSystem;
        }
        if((strcmp(pinput, "Alarm String HVIL Connector System" ) == 0)
           )
        {
            return Faults2FlagID::AlarmStringHVILConnectorSystem;
        }
        if((strcmp(pinput, "Alarm Charge Current Deviation" ) == 0)
           )
        {
            return Faults2FlagID::AlarmChargeCurrentDeviation;
        }
        if((strcmp(pinput, "x Can Rx Monitor Alarm" ) == 0)
           )
        {
            return Faults2FlagID::xCanRxMonitorAlarm;
        }
        if((strcmp(pinput, "Warning CO2 High Limit Battery Room" ) == 0)
           )
        {
            return Faults2FlagID::WarningCO2HighLimitBatteryRoom;
        }
        if((strcmp(pinput, "Warning High Cell Voltage System" ) == 0)
           )
        {
            return Faults2FlagID::WarningHighCellVoltageSystem;
        }
        if((strcmp(pinput, "Warning Low Cell Temperature System" ) == 0)
           )
        {
            return Faults2FlagID::WarningLowCellTemperatureSystem;
        }
        if((strcmp(pinput, "Alarm Missing Current Sensor System" ) == 0)
           )
        {
            return Faults2FlagID::AlarmMissingCurrentSensorSystem;
        }
        if((strcmp(pinput, "Gas Alarm Battery Room" ) == 0)
           )
        {
            return Faults2FlagID::GasAlarmBatteryRoom;
        }
        if((strcmp(pinput, "Alarm Cell Overheat" ) == 0)
           )
        {
            return Faults2FlagID::AlarmCellOverheat;
        }
        return fallback;

    }

    const char* ToString(Faults3FlagID myFaults3FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFaults3FlagID)
        {
        case Faults3FlagID::AlarmModbusCommunicationLostWithIOUnitSystem:
            return "Alarm Modbus Communication Lost With IO Unit System";
        case Faults3FlagID::LocalControlBatterySystemActivated:
            return "Local Control Battery System Activated";
        case Faults3FlagID::WarningAllStringsNotActiveReasonUnbalancedVoltages:
            return "Warning All Strings Not Active Reason Unbalanced Voltages";
        case Faults3FlagID::WarningAllStringsNotConnected:
            return "Warning All Strings Not Connected";
        default:
            return nullptr;
        }
    }

    Faults3FlagID StringTo(const char* pinput, Faults3FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Alarm Modbus Communication Lost With IO Unit System" ) == 0)
           )
        {
            return Faults3FlagID::AlarmModbusCommunicationLostWithIOUnitSystem;
        }
        if((strcmp(pinput, "Local Control Battery System Activated" ) == 0)
           )
        {
            return Faults3FlagID::LocalControlBatterySystemActivated;
        }
        if((strcmp(pinput, "Warning All Strings Not Active Reason Unbalanced Voltages" ) == 0)
           )
        {
            return Faults3FlagID::WarningAllStringsNotActiveReasonUnbalancedVoltages;
        }
        if((strcmp(pinput, "Warning All Strings Not Connected" ) == 0)
           )
        {
            return Faults3FlagID::WarningAllStringsNotConnected;
        }
        return fallback;

    }

    const char* ToString(StringStatus myStringStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myStringStatus)
        {
        case StringStatus::Inactive:
            return "Inactive";
        case StringStatus::Active:
            return "Active";
        default:
            return nullptr;
        }
    }

    StringStatus StringTo(const char* pinput, StringStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Inactive" ) == 0)
           )
        {
            return StringStatus::Inactive;
        }
        if((strcmp(pinput, "Active" ) == 0)
           )
        {
            return StringStatus::Active;
        }
        return fallback;

    }

    // These fault flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev F)" Section 3.8 (Array Alarms Register Group).
    // These apply at the Array/String Group Level. Most (but not all) of these flags are identical in name, value, and meaning
    // compared to the Gen4 String Faults Flag ID, except aggregated over all Strings belonging to this Array.
    const char* ToString(Gen4FaultsFlagID myGen4FaultsFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGen4FaultsFlagID)
        {
        case Gen4FaultsFlagID::SEOverVoltageFault:
            return "SE Over Voltage Fault";
        case Gen4FaultsFlagID::SEUnderVoltageFault:
            return "SE Under Voltage Fault";
        case Gen4FaultsFlagID::CellOverTemperatureFault:
            return "Cell Over Temperature Fault";
        case Gen4FaultsFlagID::EstopActiveFault:
            return "E-stop Active Fault";
        case Gen4FaultsFlagID::StringSafetyShutdownFault:
            return "String Safety Shutdown Fault";
        case Gen4FaultsFlagID::StringGroundFault:
            return "String Ground Fault";
        case Gen4FaultsFlagID::StringContactorMalfunctionFault:
            return "String Contactor Malfunction Fault";
        case Gen4FaultsFlagID::StringLowTemperatureOvercurrentFault:
            return "String Low Temperature Overcurrent Fault";
        case Gen4FaultsFlagID::StringHighVoltageInterlockOpen:
            return "String High Voltage Interlock Open";
        default:
            return nullptr;
        }
    }

    Gen4FaultsFlagID StringTo(const char* pinput, Gen4FaultsFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "SE Over Voltage Fault" ) == 0)
           )
        {
            return Gen4FaultsFlagID::SEOverVoltageFault;
        }
        if((strcmp(pinput, "SE Under Voltage Fault" ) == 0)
           )
        {
            return Gen4FaultsFlagID::SEUnderVoltageFault;
        }
        if((strcmp(pinput, "Cell Over Temperature Fault" ) == 0)
           )
        {
            return Gen4FaultsFlagID::CellOverTemperatureFault;
        }
        if((strcmp(pinput, "E-stop Active Fault" ) == 0)
           )
        {
            return Gen4FaultsFlagID::EstopActiveFault;
        }
        if((strcmp(pinput, "String Safety Shutdown Fault" ) == 0)
           )
        {
            return Gen4FaultsFlagID::StringSafetyShutdownFault;
        }
        if((strcmp(pinput, "String Ground Fault" ) == 0)
           )
        {
            return Gen4FaultsFlagID::StringGroundFault;
        }
        if((strcmp(pinput, "String Contactor Malfunction Fault" ) == 0)
           )
        {
            return Gen4FaultsFlagID::StringContactorMalfunctionFault;
        }
        if((strcmp(pinput, "String Low Temperature Overcurrent Fault" ) == 0)
           )
        {
            return Gen4FaultsFlagID::StringLowTemperatureOvercurrentFault;
        }
        if((strcmp(pinput, "String High Voltage Interlock Open" ) == 0)
           )
        {
            return Gen4FaultsFlagID::StringHighVoltageInterlockOpen;
        }
        return fallback;

    }

    // These fault flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev A)" Section 2.8.1 (Alarm Details Register).
    const char* ToString(Gen4StringFaultsFlagID myGen4StringFaultsFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGen4StringFaultsFlagID)
        {
        case Gen4StringFaultsFlagID::SEOverVoltageFault:
            return "SE Over Voltage Fault";
        case Gen4StringFaultsFlagID::SEUnderVoltageFault:
            return "SE Under Voltage Fault";
        case Gen4StringFaultsFlagID::CellOverTemperatureFault:
            return "Cell Over Temperature Fault";
        case Gen4StringFaultsFlagID::EstopActiveFault:
            return "E-stop Active Fault";
        case Gen4StringFaultsFlagID::StringSafetyShutdownFault:
            return "String Safety Shutdown Fault";
        case Gen4StringFaultsFlagID::StringGroundFault:
            return "String Ground Fault";
        case Gen4StringFaultsFlagID::StringContactorMalfunctionFault:
            return "String Contactor Malfunction Fault";
        case Gen4StringFaultsFlagID::StringLowTemperatureOvercurrentFault:
            return "String Low Temperature Overcurrent Fault";
        case Gen4StringFaultsFlagID::StringHighVoltageInterlockOpen:
            return "String High Voltage Interlock Open";
        case Gen4StringFaultsFlagID::PowerPathOverTemperatureFault:
            return "Power Path Over Temperature Fault";
        default:
            return nullptr;
        }
    }

    Gen4StringFaultsFlagID StringTo(const char* pinput, Gen4StringFaultsFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "SE Over Voltage Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::SEOverVoltageFault;
        }
        if((strcmp(pinput, "SE Under Voltage Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::SEUnderVoltageFault;
        }
        if((strcmp(pinput, "Cell Over Temperature Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::CellOverTemperatureFault;
        }
        if((strcmp(pinput, "E-stop Active Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::EstopActiveFault;
        }
        if((strcmp(pinput, "String Safety Shutdown Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::StringSafetyShutdownFault;
        }
        if((strcmp(pinput, "String Ground Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::StringGroundFault;
        }
        if((strcmp(pinput, "String Contactor Malfunction Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::StringContactorMalfunctionFault;
        }
        if((strcmp(pinput, "String Low Temperature Overcurrent Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::StringLowTemperatureOvercurrentFault;
        }
        if((strcmp(pinput, "String High Voltage Interlock Open" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::StringHighVoltageInterlockOpen;
        }
        if((strcmp(pinput, "Power Path Over Temperature Fault" ) == 0)
           )
        {
            return Gen4StringFaultsFlagID::PowerPathOverTemperatureFault;
        }
        return fallback;

    }

    // These warning flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev F)" Section 3.8 (Array Alarms Register Group).
    // These apply at the Array/String Group Level. Most (but not all) of these flags are identical in name, value, and meaning
    // compared to the Gen4 String Warnings Flag ID, except aggregated over all Strings belonging to this Array.
    const char* ToString(Gen4WarningsFlagID myGen4WarningsFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGen4WarningsFlagID)
        {
        case Gen4WarningsFlagID::SEOverVoltageWarning:
            return "SE Over Voltage Warning";
        case Gen4WarningsFlagID::SEUnderVoltageWarning:
            return "SE Under Voltage Warning";
        case Gen4WarningsFlagID::CellOverTemperatureWarning:
            return "Cell Over Temperature Warning";
        case Gen4WarningsFlagID::InternalCommsWarning:
            return "Internal Comms Warning";
        case Gen4WarningsFlagID::OverCurrentWarning:
            return "Over Current Warning";
        default:
            return nullptr;
        }
    }

    Gen4WarningsFlagID StringTo(const char* pinput, Gen4WarningsFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "SE Over Voltage Warning" ) == 0)
           )
        {
            return Gen4WarningsFlagID::SEOverVoltageWarning;
        }
        if((strcmp(pinput, "SE Under Voltage Warning" ) == 0)
           )
        {
            return Gen4WarningsFlagID::SEUnderVoltageWarning;
        }
        if((strcmp(pinput, "Cell Over Temperature Warning" ) == 0)
           )
        {
            return Gen4WarningsFlagID::CellOverTemperatureWarning;
        }
        if((strcmp(pinput, "Internal Comms Warning" ) == 0)
           )
        {
            return Gen4WarningsFlagID::InternalCommsWarning;
        }
        if((strcmp(pinput, "Over Current Warning" ) == 0)
           )
        {
            return Gen4WarningsFlagID::OverCurrentWarning;
        }
        return fallback;

    }

    // These warning flags are defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev A)" Section 2.8.1 (Alarm Details Register).
    const char* ToString(Gen4StringWarningsFlagID myGen4StringWarningsFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGen4StringWarningsFlagID)
        {
        case Gen4StringWarningsFlagID::SEOverVoltageWarning:
            return "SE Over Voltage Warning";
        case Gen4StringWarningsFlagID::SEUnderVoltageWarning:
            return "SE Under Voltage Warning";
        case Gen4StringWarningsFlagID::CellOverTemperatureWarning:
            return "Cell Over Temperature Warning";
        case Gen4StringWarningsFlagID::InternalCommsWarning:
            return "Internal Comms Warning";
        case Gen4StringWarningsFlagID::OverCurrentWarning:
            return "Over Current Warning";
        case Gen4StringWarningsFlagID::PowerPathOverTemperatureWarning:
            return "Power Path Over Temperature Warning";
        default:
            return nullptr;
        }
    }

    Gen4StringWarningsFlagID StringTo(const char* pinput, Gen4StringWarningsFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "SE Over Voltage Warning" ) == 0)
           )
        {
            return Gen4StringWarningsFlagID::SEOverVoltageWarning;
        }
        if((strcmp(pinput, "SE Under Voltage Warning" ) == 0)
           )
        {
            return Gen4StringWarningsFlagID::SEUnderVoltageWarning;
        }
        if((strcmp(pinput, "Cell Over Temperature Warning" ) == 0)
           )
        {
            return Gen4StringWarningsFlagID::CellOverTemperatureWarning;
        }
        if((strcmp(pinput, "Internal Comms Warning" ) == 0)
           )
        {
            return Gen4StringWarningsFlagID::InternalCommsWarning;
        }
        if((strcmp(pinput, "Over Current Warning" ) == 0)
           )
        {
            return Gen4StringWarningsFlagID::OverCurrentWarning;
        }
        if((strcmp(pinput, "Power Path Over Temperature Warning" ) == 0)
           )
        {
            return Gen4StringWarningsFlagID::PowerPathOverTemperatureWarning;
        }
        return fallback;

    }

    const char* ToString(StringRedundancyStatusFlagID myStringRedundancyStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myStringRedundancyStatusFlagID)
        {
        case StringRedundancyStatusFlagID::LossOfRedundancyAtString:
            return "Loss Of Redundancy At String";
        default:
            return nullptr;
        }
    }

    StringRedundancyStatusFlagID StringTo(const char* pinput, StringRedundancyStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Loss Of Redundancy At String" ) == 0)
           )
        {
            return StringRedundancyStatusFlagID::LossOfRedundancyAtString;
        }
        return fallback;

    }

    // Byte 1 (0:7) is String Pre-charge status flag, defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev D)" Section 3.5.1 (Strings Detailed Status).
    const char* ToString(Gen4StringStatusFlagID myGen4StringStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGen4StringStatusFlagID)
        {
        case Gen4StringStatusFlagID::Fault:
            return "Fault";
        case Gen4StringStatusFlagID::Warning:
            return "Warning";
        case Gen4StringStatusFlagID::Connected:
            return "Connected";
        case Gen4StringStatusFlagID::Connecting:
            return "Connecting";
        case Gen4StringStatusFlagID::ServiceRequired:
            return "Service Required";
        case Gen4StringStatusFlagID::CellBalancingStatus:
            return "Cell Balancing Status";
        case Gen4StringStatusFlagID::CellsOutOfBalance:
            return "Cells Out Of Balance";
        default:
            return nullptr;
        }
    }

    Gen4StringStatusFlagID StringTo(const char* pinput, Gen4StringStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Fault" ) == 0)
           )
        {
            return Gen4StringStatusFlagID::Fault;
        }
        if((strcmp(pinput, "Warning" ) == 0)
           )
        {
            return Gen4StringStatusFlagID::Warning;
        }
        if((strcmp(pinput, "Connected" ) == 0)
           )
        {
            return Gen4StringStatusFlagID::Connected;
        }
        if((strcmp(pinput, "Connecting" ) == 0)
           )
        {
            return Gen4StringStatusFlagID::Connecting;
        }
        if((strcmp(pinput, "Service Required" ) == 0)
           )
        {
            return Gen4StringStatusFlagID::ServiceRequired;
        }
        if((strcmp(pinput, "Cell Balancing Status" ) == 0)
           )
        {
            return Gen4StringStatusFlagID::CellBalancingStatus;
        }
        if((strcmp(pinput, "Cells Out Of Balance" ) == 0)
           )
        {
            return Gen4StringStatusFlagID::CellsOutOfBalance;
        }
        return fallback;

    }

    const char* ToString(StringPreChargeStatusFlagID myStringPreChargeStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myStringPreChargeStatusFlagID)
        {
        case StringPreChargeStatusFlagID::NoData:
            return "No Data";
        case StringPreChargeStatusFlagID::Ready:
            return "Ready";
        case StringPreChargeStatusFlagID::PreCharging:
            return "Pre-Charging";
        case StringPreChargeStatusFlagID::Finished:
            return "Finished";
        case StringPreChargeStatusFlagID::TimedoutRetryReady:
            return "Timed-out Retry Ready";
        case StringPreChargeStatusFlagID::TimedoutOverEnergyLimitTriggered:
            return "Timed-out Over Energy Limit Triggered";
        case StringPreChargeStatusFlagID::OverTemperatureCoolingDown:
            return "Over Temperature Cooling Down";
        default:
            return nullptr;
        }
    }

    StringPreChargeStatusFlagID StringTo(const char* pinput, StringPreChargeStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Data" ) == 0)
           )
        {
            return StringPreChargeStatusFlagID::NoData;
        }
        if((strcmp(pinput, "Ready" ) == 0)
           )
        {
            return StringPreChargeStatusFlagID::Ready;
        }
        if((strcmp(pinput, "Pre-Charging" ) == 0)
           )
        {
            return StringPreChargeStatusFlagID::PreCharging;
        }
        if((strcmp(pinput, "Finished" ) == 0)
           )
        {
            return StringPreChargeStatusFlagID::Finished;
        }
        if((strcmp(pinput, "Timed-out Retry Ready" ) == 0)
           )
        {
            return StringPreChargeStatusFlagID::TimedoutRetryReady;
        }
        if((strcmp(pinput, "Timed-out Over Energy Limit Triggered" ) == 0)
           )
        {
            return StringPreChargeStatusFlagID::TimedoutOverEnergyLimitTriggered;
        }
        if((strcmp(pinput, "Over Temperature Cooling Down" ) == 0)
           )
        {
            return StringPreChargeStatusFlagID::OverTemperatureCoolingDown;
        }
        return fallback;

    }

    const char* ToString(PackControllerStatusFlagID myPackControllerStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPackControllerStatusFlagID)
        {
        case PackControllerStatusFlagID::PackControllerRedundancyLost:
            return "Pack Controller Redundancy Lost";
        default:
            return nullptr;
        }
    }

    PackControllerStatusFlagID StringTo(const char* pinput, PackControllerStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Pack Controller Redundancy Lost" ) == 0)
           )
        {
            return PackControllerStatusFlagID::PackControllerRedundancyLost;
        }
        return fallback;

    }

    // Byte 1 (0:7) is Minimum Coolant Flow, defined in the "Corvus Gen 4 BMS Modbus TCP Specification (Rev D)" Section 3.10.
    const char* ToString(StackAlarmStatusFlagID myStackAlarmStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myStackAlarmStatusFlagID)
        {
        case StackAlarmStatusFlagID::PotentialCoolingLeakDetected:
            return "Potential Cooling Leak Detected";
        case StackAlarmStatusFlagID::InletTemperatureHigh:
            return "Inlet Temperature High";
        case StackAlarmStatusFlagID::OutletTemperatureHigh:
            return "Outlet Temperature High";
        case StackAlarmStatusFlagID::CoolantSensorFailure:
            return "Coolant Sensor Failure";
        default:
            return nullptr;
        }
    }

    StackAlarmStatusFlagID StringTo(const char* pinput, StackAlarmStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Potential Cooling Leak Detected" ) == 0)
           )
        {
            return StackAlarmStatusFlagID::PotentialCoolingLeakDetected;
        }
        if((strcmp(pinput, "Inlet Temperature High" ) == 0)
           )
        {
            return StackAlarmStatusFlagID::InletTemperatureHigh;
        }
        if((strcmp(pinput, "Outlet Temperature High" ) == 0)
           )
        {
            return StackAlarmStatusFlagID::OutletTemperatureHigh;
        }
        if((strcmp(pinput, "Coolant Sensor Failure" ) == 0)
           )
        {
            return StackAlarmStatusFlagID::CoolantSensorFailure;
        }
        return fallback;

    }

    const char* ToString(ModbusInterfaceVersion myModbusInterfaceVersion, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myModbusInterfaceVersion)
        {
        case ModbusInterfaceVersion::Unknown:
            return "Unknown";
        case ModbusInterfaceVersion::Gen1:
            return "Gen1";
        case ModbusInterfaceVersion::Gen4:
            return "Gen4";
        default:
            return nullptr;
        }
    }

    ModbusInterfaceVersion StringTo(const char* pinput, ModbusInterfaceVersion fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ModbusInterfaceVersion::Unknown;
        }
        if((strcmp(pinput, "Gen1" ) == 0)
           )
        {
            return ModbusInterfaceVersion::Gen1;
        }
        if((strcmp(pinput, "Gen4" ) == 0)
           )
        {
            return ModbusInterfaceVersion::Gen4;
        }
        return fallback;

    }

    const char* ToString(BatterySystemControllerSubSections myBatterySystemControllerSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatterySystemControllerSubSections)
        {
        case BatterySystemControllerSubSections::Layout:
            return "Layout";
        case BatterySystemControllerSubSections::Faults:
            return "Faults";
        default:
            return nullptr;
        }
    }

    BatterySystemControllerSubSections StringTo(const char* pinput, BatterySystemControllerSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Layout" ) == 0)
           )
        {
            return BatterySystemControllerSubSections::Layout;
        }
        if((strcmp(pinput, "Faults" ) == 0)
           )
        {
            return BatterySystemControllerSubSections::Faults;
        }
        return fallback;

    }

    const char* ToString(BatteryStringSubSections myBatteryStringSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryStringSubSections)
        {
        case BatteryStringSubSections::Layout:
            return "Layout";
        case BatteryStringSubSections::Faults:
            return "Faults";
        default:
            return nullptr;
        }
    }

    BatteryStringSubSections StringTo(const char* pinput, BatteryStringSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Layout" ) == 0)
           )
        {
            return BatteryStringSubSections::Layout;
        }
        if((strcmp(pinput, "Faults" ) == 0)
           )
        {
            return BatteryStringSubSections::Faults;
        }
        return fallback;

    }

    const char* ToString(BatteryStackSubSections myBatteryStackSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryStackSubSections)
        {
        case BatteryStackSubSections::Binding:
            return "Binding";
        case BatteryStackSubSections::Layout:
            return "Layout";
        default:
            return nullptr;
        }
    }

    BatteryStackSubSections StringTo(const char* pinput, BatteryStackSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Binding" ) == 0)
           )
        {
            return BatteryStackSubSections::Binding;
        }
        if((strcmp(pinput, "Layout" ) == 0)
           )
        {
            return BatteryStackSubSections::Layout;
        }
        return fallback;

    }


    // Other stuff

    //****************NUMERIC VALUE, BIPOLAR******************

    // Place-holder type for Modbus registers where the scaling is not known
    const char* NumericValueBipolar::ToString(NumericValueBipolar myNumericValueBipolar)
    {
        // Numeric Value, Bipolar does not have any special values
        (void)myNumericValueBipolar;
        return nullptr;
    }

    //****************PERCENTAGE******************

    // Percentage from 0 to 100% with 1% resolution
    const char* Percentage::ToString(Percentage myPercentage)
    {
        // Percentage does not have any special values
        (void)myPercentage;
        return nullptr;
    }

    //****************PERCENTAGE, SHORT******************

    // Percentage from 0 to 100% with 1% resolution
    const char* PercentageShort::ToString(PercentageShort myPercentageShort)
    {
        // Percentage, Short does not have any special values
        (void)myPercentageShort;
        return nullptr;
    }

    //****************PERCENTAGE, FINE******************

    // Percentage from 0 to 100% with 0.1% resolution
    const char* PercentageFine::ToString(PercentageFine myPercentageFine)
    {
        // Percentage, Fine does not have any special values
        (void)myPercentageFine;
        return nullptr;
    }

    //****************TEMPERATURE******************

    // Temperature from -100 to 154 degC with 0.1 degC resolution
    const char* Temperature::ToString(Temperature myTemperature)
    {
        // Temperature does not have any special values
        (void)myTemperature;
        return nullptr;
    }

    //****************TEMPERATURE, COARSE******************

    // Temperature from -100 to 154 degC with 1 degC resolution
    const char* TemperatureCoarse::ToString(TemperatureCoarse myTemperatureCoarse)
    {
        // Temperature, Coarse does not have any special values
        (void)myTemperatureCoarse;
        return nullptr;
    }

    //****************VOLTAGE******************

    // Voltage from -32,768 to 32,767 V with 1 V resolution.
    // The range isn't actually specified by Corvus, we infer it from the range of int16
    const char* Voltage::ToString(Voltage myVoltage)
    {
        // Voltage does not have any special values
        (void)myVoltage;
        return nullptr;
    }

    //****************VOLTAGE, LOW******************

    // Voltage from 0 to 4.55 V with 0.01 V resolution.
    const char* VoltageLow::ToString(VoltageLow myVoltageLow)
    {
        // Voltage, Low does not have any special values
        (void)myVoltageLow;
        return nullptr;
    }

    //****************VOLTAGE, FINE******************

    // Voltage from 0 to 65.0 V with 0.001 V resolution.
    const char* VoltageFine::ToString(VoltageFine myVoltageFine)
    {
        // Voltage, Fine does not have any special values
        (void)myVoltageFine;
        return nullptr;
    }

    //****************POWER******************

    // Power from -32,768,000 W (-32,768 kW) to 32,767,000 W (32,767 kW) with 1000 W (1 kW) resolution.
    // Positive is power in to the battery, negative is power out.
    // The range isn't actually specified by Corvus, we infer it from the range of int16.
    // Note that Corvus specify this in kW, but we convert to W as is the AVX convention
    const char* Power::ToString(Power myPower)
    {
        // Power does not have any special values
        (void)myPower;
        return nullptr;
    }

    //****************POWER, LOW******************

    // Power from -3,276,800 W (-3,267.8 kW) to 3,276,700 W (3,276.7 kW) with 100 W (0.1 kW) resolution.
    // Positive is power in to the battery, Negative is power out.
    // The range isn't actually specified by Corvus, we infer it from the range of int16.
    // Note that Corvus specify this in kW, but we convert to W as is the AVX convention
    const char* PowerLow::ToString(PowerLow myPowerLow)
    {
        // Power, Low does not have any special values
        (void)myPowerLow;
        return nullptr;
    }

    //****************CURRENT******************

    // Current from -32,768 A to 32,767 A with 1 A resolution.
    // Positive is current in to the battery, negative is current out.
    // The range isn't actually specified by Corvus, we infer it from the range of int16.
    const char* Current::ToString(Current myCurrent)
    {
        // Current does not have any special values
        (void)myCurrent;
        return nullptr;
    }

    //****************ENERGY******************

    // Energy from -32,768 kWh to 32,767 kWh with 1 kWh resolution.
    // The range isn't actually specified by Corvus, we infer it from the range of int16.
    const char* Energy::ToString(Energy myEnergy)
    {
        // Energy does not have any special values
        (void)myEnergy;
        return nullptr;
    }

    //****************TIME, FINE******************

    // Timestamp in seconds. When used as a Heartbeat, represents the number of seconds
    // since the last restart of the pack controller module (or the last wrap, every ~55 minutes).
    const char* TimeFine::ToString(TimeFine myTimeFine)
    {
        // Time, Fine does not have any special values
        (void)myTimeFine;
        return nullptr;
    }

    //****************TIME, LONG******************

    // Timestamp in seconds. When used as a Heartbeat, represents the number of seconds
    // since the last restart of the pack controller module.
    // The range isn't actually specified by Corvus, we infer it from the range of uint32.
    const char* TimeLong::ToString(TimeLong myTimeLong)
    {
        // Time, Long does not have any special values
        (void)myTimeLong;
        return nullptr;
    }


    bool operator==(const Gen1BatterySystemControllerLayoutBinding& a, const Gen1BatterySystemControllerLayoutBinding& b)
    {
        return ( a.Faults1Offset == b.Faults1Offset ) && ( a.Faults2Offset == b.Faults2Offset ) && ( a.Faults3Offset == b.Faults3Offset ) && ( a.MinStateOfChargeConnectedStringsOffset == b.MinStateOfChargeConnectedStringsOffset ) && ( a.MinStateOfChargeVisibleStringsOffset == b.MinStateOfChargeVisibleStringsOffset ) && ( a.StateOfHealthOffset == b.StateOfHealthOffset ) && ( a.AverageConnectedStringVoltageOffset == b.AverageConnectedStringVoltageOffset ) && ( a.TotalPowerOffset == b.TotalPowerOffset ) && ( a.TotalCurrentOffset == b.TotalCurrentOffset ) && ( a.MaximumCellTemperatureOffset == b.MaximumCellTemperatureOffset ) && ( a.MinimumCellTemperatureOffset == b.MinimumCellTemperatureOffset ) && ( a.AmbientBatteryTemperature1Offset == b.AmbientBatteryTemperature1Offset ) && ( a.AmbientBatteryTemperature2Offset == b.AmbientBatteryTemperature2Offset ) && ( a.AvailableChargeEnergyOffset == b.AvailableChargeEnergyOffset ) && ( a.AvailableDischargeEnergyOffset == b.AvailableDischargeEnergyOffset ) && ( a.AvailableChargePowerOffset == b.AvailableChargePowerOffset ) && ( a.AvailableDischargePowerOffset == b.AvailableDischargePowerOffset ) && ( a.NumberConnectedStringsOffset == b.NumberConnectedStringsOffset ) && ( a.BusVoltageOffset == b.BusVoltageOffset ) && ( a.HeartbeatOffset == b.HeartbeatOffset );
    }
    bool operator!=(const Gen1BatterySystemControllerLayoutBinding& a, const Gen1BatterySystemControllerLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen1BatterySystemControllerLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::Faults1Offset:
                return &Faults1Offset;
            case Fields::Faults2Offset:
                return &Faults2Offset;
            case Fields::Faults3Offset:
                return &Faults3Offset;
            case Fields::MinStateOfChargeConnectedStringsOffset:
                return &MinStateOfChargeConnectedStringsOffset;
            case Fields::MinStateOfChargeVisibleStringsOffset:
                return &MinStateOfChargeVisibleStringsOffset;
            case Fields::StateOfHealthOffset:
                return &StateOfHealthOffset;
            case Fields::AverageConnectedStringVoltageOffset:
                return &AverageConnectedStringVoltageOffset;
            case Fields::TotalPowerOffset:
                return &TotalPowerOffset;
            case Fields::TotalCurrentOffset:
                return &TotalCurrentOffset;
            case Fields::MaximumCellTemperatureOffset:
                return &MaximumCellTemperatureOffset;
            case Fields::MinimumCellTemperatureOffset:
                return &MinimumCellTemperatureOffset;
            case Fields::AmbientBatteryTemperature1Offset:
                return &AmbientBatteryTemperature1Offset;
            case Fields::AmbientBatteryTemperature2Offset:
                return &AmbientBatteryTemperature2Offset;
            case Fields::AvailableChargeEnergyOffset:
                return &AvailableChargeEnergyOffset;
            case Fields::AvailableDischargeEnergyOffset:
                return &AvailableDischargeEnergyOffset;
            case Fields::AvailableChargePowerOffset:
                return &AvailableChargePowerOffset;
            case Fields::AvailableDischargePowerOffset:
                return &AvailableDischargePowerOffset;
            case Fields::NumberConnectedStringsOffset:
                return &NumberConnectedStringsOffset;
            case Fields::BusVoltageOffset:
                return &BusVoltageOffset;
            case Fields::HeartbeatOffset:
                return &HeartbeatOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const Gen4BatterySystemControllerLayoutBinding& a, const Gen4BatterySystemControllerLayoutBinding& b)
    {
        return ( a.NumberConnectedStringsOffset == b.NumberConnectedStringsOffset ) && ( a.BusVoltageOffset == b.BusVoltageOffset ) && ( a.BusCurrentOffset == b.BusCurrentOffset ) && ( a.ChargeCurrentLimitOffset == b.ChargeCurrentLimitOffset ) && ( a.DischargeCurrentLimitOffset == b.DischargeCurrentLimitOffset ) && ( a.AvailableDischargeEnergyOffset == b.AvailableDischargeEnergyOffset ) && ( a.MinStateOfChargeConnectedStringsOffset == b.MinStateOfChargeConnectedStringsOffset ) && ( a.HeartbeatOffset == b.HeartbeatOffset ) && ( a.PackControllerStatusOffset == b.PackControllerStatusOffset );
    }
    bool operator!=(const Gen4BatterySystemControllerLayoutBinding& a, const Gen4BatterySystemControllerLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatterySystemControllerLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::NumberConnectedStringsOffset:
                return &NumberConnectedStringsOffset;
            case Fields::BusVoltageOffset:
                return &BusVoltageOffset;
            case Fields::BusCurrentOffset:
                return &BusCurrentOffset;
            case Fields::ChargeCurrentLimitOffset:
                return &ChargeCurrentLimitOffset;
            case Fields::DischargeCurrentLimitOffset:
                return &DischargeCurrentLimitOffset;
            case Fields::AvailableDischargeEnergyOffset:
                return &AvailableDischargeEnergyOffset;
            case Fields::MinStateOfChargeConnectedStringsOffset:
                return &MinStateOfChargeConnectedStringsOffset;
            case Fields::HeartbeatOffset:
                return &HeartbeatOffset;
            case Fields::PackControllerStatusOffset:
                return &PackControllerStatusOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const Gen4BatterySystemControllerFaultsLayoutBinding& a, const Gen4BatterySystemControllerFaultsLayoutBinding& b)
    {
        return ( a.FaultFlagsOffset == b.FaultFlagsOffset ) && ( a.WarningFlagsOffset == b.WarningFlagsOffset );
    }
    bool operator!=(const Gen4BatterySystemControllerFaultsLayoutBinding& a, const Gen4BatterySystemControllerFaultsLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatterySystemControllerFaultsLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::FaultFlagsOffset:
                return &FaultFlagsOffset;
            case Fields::WarningFlagsOffset:
                return &WarningFlagsOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const BatterySystemControllerBinding& a, const BatterySystemControllerBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.BaseAddress == b.BaseAddress ) && ( a.FaultsAddress == b.FaultsAddress );
    }
    bool operator!=(const BatterySystemControllerBinding& a, const BatterySystemControllerBinding& b)
    {
        return !(a==b);
    }

    bool operator==(const Gen1BatteryStringLayoutBinding& a, const Gen1BatteryStringLayoutBinding& b)
    {
        return ( a.StatusOffset == b.StatusOffset ) && ( a.StateOfChargeOffset == b.StateOfChargeOffset ) && ( a.AverageStateOfChargeOffset == b.AverageStateOfChargeOffset ) && ( a.StateOfHealthOffset == b.StateOfHealthOffset ) && ( a.TotalVoltageOffset == b.TotalVoltageOffset ) && ( a.CurrentOffset == b.CurrentOffset ) && ( a.CellMinimumVoltageOffset == b.CellMinimumVoltageOffset ) && ( a.CellMaximumVoltageOffset == b.CellMaximumVoltageOffset ) && ( a.CellAverageVoltageOffset == b.CellAverageVoltageOffset ) && ( a.CellMinimumTemperatureOffset == b.CellMinimumTemperatureOffset ) && ( a.CellMaximumTemperatureOffset == b.CellMaximumTemperatureOffset ) && ( a.CellAverageTemperatureOffset == b.CellAverageTemperatureOffset ) && ( a.CellMinimumBalanceOffset == b.CellMinimumBalanceOffset ) && ( a.CellMaximumBalanceOffset == b.CellMaximumBalanceOffset ) && ( a.CellAverageBalanceOffset == b.CellAverageBalanceOffset );
    }
    bool operator!=(const Gen1BatteryStringLayoutBinding& a, const Gen1BatteryStringLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen1BatteryStringLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StatusOffset:
                return &StatusOffset;
            case Fields::StateOfChargeOffset:
                return &StateOfChargeOffset;
            case Fields::AverageStateOfChargeOffset:
                return &AverageStateOfChargeOffset;
            case Fields::StateOfHealthOffset:
                return &StateOfHealthOffset;
            case Fields::TotalVoltageOffset:
                return &TotalVoltageOffset;
            case Fields::CurrentOffset:
                return &CurrentOffset;
            case Fields::CellMinimumVoltageOffset:
                return &CellMinimumVoltageOffset;
            case Fields::CellMaximumVoltageOffset:
                return &CellMaximumVoltageOffset;
            case Fields::CellAverageVoltageOffset:
                return &CellAverageVoltageOffset;
            case Fields::CellMinimumTemperatureOffset:
                return &CellMinimumTemperatureOffset;
            case Fields::CellMaximumTemperatureOffset:
                return &CellMaximumTemperatureOffset;
            case Fields::CellAverageTemperatureOffset:
                return &CellAverageTemperatureOffset;
            case Fields::CellMinimumBalanceOffset:
                return &CellMinimumBalanceOffset;
            case Fields::CellMaximumBalanceOffset:
                return &CellMaximumBalanceOffset;
            case Fields::CellAverageBalanceOffset:
                return &CellAverageBalanceOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const Gen4BatteryStringLayoutBinding& a, const Gen4BatteryStringLayoutBinding& b)
    {
        return ( a.DetailedStatusOffset == b.DetailedStatusOffset ) && ( a.StringVoltageOffset == b.StringVoltageOffset ) && ( a.StringBusVoltageOffset == b.StringBusVoltageOffset ) && ( a.StateOfChargeOffset == b.StateOfChargeOffset ) && ( a.StateOfHealthOffset == b.StateOfHealthOffset ) && ( a.CurrentOffset == b.CurrentOffset ) && ( a.CellMinimumVoltageOffset == b.CellMinimumVoltageOffset ) && ( a.CellMaximumVoltageOffset == b.CellMaximumVoltageOffset ) && ( a.CellAverageVoltageOffset == b.CellAverageVoltageOffset ) && ( a.CellMinimumTemperatureOffset == b.CellMinimumTemperatureOffset ) && ( a.CellMaximumTemperatureOffset == b.CellMaximumTemperatureOffset ) && ( a.CellAverageTemperatureOffset == b.CellAverageTemperatureOffset ) && ( a.RedundancyLostOffset == b.RedundancyLostOffset ) && ( a.AverageStateOfChargeOffset == b.AverageStateOfChargeOffset );
    }
    bool operator!=(const Gen4BatteryStringLayoutBinding& a, const Gen4BatteryStringLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatteryStringLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::DetailedStatusOffset:
                return &DetailedStatusOffset;
            case Fields::StringVoltageOffset:
                return &StringVoltageOffset;
            case Fields::StringBusVoltageOffset:
                return &StringBusVoltageOffset;
            case Fields::StateOfChargeOffset:
                return &StateOfChargeOffset;
            case Fields::StateOfHealthOffset:
                return &StateOfHealthOffset;
            case Fields::CurrentOffset:
                return &CurrentOffset;
            case Fields::CellMinimumVoltageOffset:
                return &CellMinimumVoltageOffset;
            case Fields::CellMaximumVoltageOffset:
                return &CellMaximumVoltageOffset;
            case Fields::CellAverageVoltageOffset:
                return &CellAverageVoltageOffset;
            case Fields::CellMinimumTemperatureOffset:
                return &CellMinimumTemperatureOffset;
            case Fields::CellMaximumTemperatureOffset:
                return &CellMaximumTemperatureOffset;
            case Fields::CellAverageTemperatureOffset:
                return &CellAverageTemperatureOffset;
            case Fields::RedundancyLostOffset:
                return &RedundancyLostOffset;
            case Fields::AverageStateOfChargeOffset:
                return &AverageStateOfChargeOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const Gen4BatteryStringFaultsLayoutBinding& a, const Gen4BatteryStringFaultsLayoutBinding& b)
    {
        return ( a.StringFaultFlagsOffset == b.StringFaultFlagsOffset ) && ( a.StringWarningFlagsOffset == b.StringWarningFlagsOffset );
    }
    bool operator!=(const Gen4BatteryStringFaultsLayoutBinding& a, const Gen4BatteryStringFaultsLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatteryStringFaultsLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StringFaultFlagsOffset:
                return &StringFaultFlagsOffset;
            case Fields::StringWarningFlagsOffset:
                return &StringWarningFlagsOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const Gen4BatteryStringDetailedStatus& a, const Gen4BatteryStringDetailedStatus& b)
    {
        return ( a.Status == b.Status ) && ( a.PreChargeStatus == b.PreChargeStatus );
    }
    bool operator!=(const Gen4BatteryStringDetailedStatus& a, const Gen4BatteryStringDetailedStatus& b)
    {
        return !(a==b);
    }

    template<>
    const uint8_t* Gen4BatteryStringDetailedStatus::GetField<uint8_t>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::Status:
                return &Status;
            case Fields::PreChargeStatus:
                return &PreChargeStatus;
            default:
                return nullptr;
        }
    }

    bool operator==(const BatteryStringBinding& a, const BatteryStringBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.StringGroup == b.StringGroup ) && ( a.BaseAddress == b.BaseAddress ) && ( a.FaultsAddress == b.FaultsAddress );
    }
    bool operator!=(const BatteryStringBinding& a, const BatteryStringBinding& b)
    {
        return !(a==b);
    }

    bool operator==(const Gen4BatteryStackLayoutBinding& a, const Gen4BatteryStackLayoutBinding& b)
    {
        return ( a.StackInletTemperatureOffset == b.StackInletTemperatureOffset ) && ( a.StackOutletTemperatureOffset == b.StackOutletTemperatureOffset ) && ( a.StackStatusAndMinimumCoolantFlowOffset == b.StackStatusAndMinimumCoolantFlowOffset );
    }
    bool operator!=(const Gen4BatteryStackLayoutBinding& a, const Gen4BatteryStackLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* Gen4BatteryStackLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StackInletTemperatureOffset:
                return &StackInletTemperatureOffset;
            case Fields::StackOutletTemperatureOffset:
                return &StackOutletTemperatureOffset;
            case Fields::StackStatusAndMinimumCoolantFlowOffset:
                return &StackStatusAndMinimumCoolantFlowOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const StackStatusAndMinimumCoolantFlow& a, const StackStatusAndMinimumCoolantFlow& b)
    {
        return ( a.StackAlarmStatus == b.StackAlarmStatus ) && ( a.MinimumCoolantFlow == b.MinimumCoolantFlow );
    }
    bool operator!=(const StackStatusAndMinimumCoolantFlow& a, const StackStatusAndMinimumCoolantFlow& b)
    {
        return !(a==b);
    }

    template<>
    const uint8_t* StackStatusAndMinimumCoolantFlow::GetField<uint8_t>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StackAlarmStatus:
                return &StackAlarmStatus;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::CorvusESSTypes::PercentageShort* StackStatusAndMinimumCoolantFlow::GetField<HamJet::Types::CorvusESSTypes::PercentageShort>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::MinimumCoolantFlow:
                return &MinimumCoolantFlow;
            default:
                return nullptr;
        }
    }

    bool operator==(const BatteryStackBinding& a, const BatteryStackBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.BaseAddress == b.BaseAddress );
    }
    bool operator!=(const BatteryStackBinding& a, const BatteryStackBinding& b)
    {
        return !(a==b);
    }


}
