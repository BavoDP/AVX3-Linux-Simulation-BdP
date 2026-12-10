/// Protocol level XCTypes formats definition, version 1.0
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/TypesGen/Source/TypesGen.py
/// XML Model:
///     BuildTools/CodeGen/Common/TypesCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/TypesGen/Templates/Types.cpp.tmpl -o ./Source/Generated/Types.cpp -s ../../BuildTools/CodeGen/TypesGen//Schema/Types.xsd Definitions/Types.xml
///
/// $generated
///

// Includes

#include <string.h>
#include "XCTypes/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::XCTypes {

    // Enums

    // A discrete value. Discrete values are used to represent parameters that may
    // be in error or may not be installed, and to represent commands that may be omitted.
    const char* ToString(Discrete myDiscrete, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDiscrete)
        {
        case Discrete::Off:
            return "Off";
        case Discrete::On:
            return "On";
        case Discrete::Error:
            return "Error";
        case Discrete::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    Discrete StringTo(const char* pinput, Discrete fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return Discrete::Off;
        }
        if((strcmp(pinput, "On" ) == 0)
           )
        {
            return Discrete::On;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return Discrete::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return Discrete::NotFitted;
        }
        return fallback;

    }

    const char* ToString(MonitoredStatus myMonitoredStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myMonitoredStatus)
        {
        case MonitoredStatus::Warning:
            return "Warning";
        case MonitoredStatus::Alarm:
            return "Alarm";
        case MonitoredStatus::OK:
            return "OK";
        default:
            return nullptr;
        }
    }

    MonitoredStatus StringTo(const char* pinput, MonitoredStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Warning" ) == 0)
           )
        {
            return MonitoredStatus::Warning;
        }
        if((strcmp(pinput, "Alarm" ) == 0)
           )
        {
            return MonitoredStatus::Alarm;
        }
        if((strcmp(pinput, "OK" ) == 0)
           )
        {
            return MonitoredStatus::OK;
        }
        return fallback;

    }

    const char* ToString(OperationalStatus myOperationalStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myOperationalStatus)
        {
        case OperationalStatus::Offline:
            return "Offline";
        case OperationalStatus::PendingOnline:
            return "Pending Online";
        case OperationalStatus::Online:
            return "Online";
        case OperationalStatus::PendingOffline:
            return "Pending Offline";
        case OperationalStatus::Invalid:
            return "Invalid";
        case OperationalStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    OperationalStatus StringTo(const char* pinput, OperationalStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return OperationalStatus::Offline;
        }
        if((strcmp(pinput, "Pending Online" ) == 0)
           )
        {
            return OperationalStatus::PendingOnline;
        }
        if((strcmp(pinput, "Online" ) == 0)
           )
        {
            return OperationalStatus::Online;
        }
        if((strcmp(pinput, "Pending Offline" ) == 0)
           )
        {
            return OperationalStatus::PendingOffline;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return OperationalStatus::NotFitted;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return OperationalStatus::Invalid;
        }
        return fallback;

    }

    const char* ToString(GensetStatus myGensetStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGensetStatus)
        {
        case GensetStatus::Offline:
            return "Offline";
        case GensetStatus::StartingDiesel:
            return "Starting Diesel";
        case GensetStatus::Online:
            return "Online";
        case GensetStatus::StoppingDiesel:
            return "Stopping Diesel";
        case GensetStatus::ReadyToStart:
            return "Ready To Start";
        case GensetStatus::Tripped:
            return "Tripped";
        case GensetStatus::RampingDownDiesel:
            return "Ramping Down Diesel";
        case GensetStatus::StartingInverter:
            return "Starting Inverter";
        case GensetStatus::StoppingInverter:
            return "Stopping Inverter";
        case GensetStatus::Invalid:
            return "Invalid";
        case GensetStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    GensetStatus StringTo(const char* pinput, GensetStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return GensetStatus::Offline;
        }
        if((strcmp(pinput, "Starting Diesel" ) == 0)
           )
        {
            return GensetStatus::StartingDiesel;
        }
        if((strcmp(pinput, "Online" ) == 0)
           )
        {
            return GensetStatus::Online;
        }
        if((strcmp(pinput, "Stopping Diesel" ) == 0)
           )
        {
            return GensetStatus::StoppingDiesel;
        }
        if((strcmp(pinput, "Ready To Start" ) == 0)
           )
        {
            return GensetStatus::ReadyToStart;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return GensetStatus::Tripped;
        }
        if((strcmp(pinput, "Ramping Down Diesel" ) == 0)
           )
        {
            return GensetStatus::RampingDownDiesel;
        }
        if((strcmp(pinput, "Starting Inverter" ) == 0)
           )
        {
            return GensetStatus::StartingInverter;
        }
        if((strcmp(pinput, "Stopping Inverter" ) == 0)
           )
        {
            return GensetStatus::StoppingInverter;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return GensetStatus::NotFitted;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return GensetStatus::Invalid;
        }
        return fallback;

    }

    const char* ToString(ElectricPropulsionStatus myElectricPropulsionStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricPropulsionStatus)
        {
        case ElectricPropulsionStatus::Offline:
            return "Offline";
        case ElectricPropulsionStatus::PendingOnline:
            return "Pending Online";
        case ElectricPropulsionStatus::Running:
            return "Running";
        case ElectricPropulsionStatus::PendingOffline:
            return "Pending Offline";
        case ElectricPropulsionStatus::ReadyToStart:
            return "Ready To Start";
        case ElectricPropulsionStatus::Tripped:
            return "Tripped";
        case ElectricPropulsionStatus::Invalid:
            return "Invalid";
        case ElectricPropulsionStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ElectricPropulsionStatus StringTo(const char* pinput, ElectricPropulsionStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return ElectricPropulsionStatus::Offline;
        }
        if((strcmp(pinput, "Pending Online" ) == 0)
           )
        {
            return ElectricPropulsionStatus::PendingOnline;
        }
        if((strcmp(pinput, "Running" ) == 0)
           )
        {
            return ElectricPropulsionStatus::Running;
        }
        if((strcmp(pinput, "Pending Offline" ) == 0)
           )
        {
            return ElectricPropulsionStatus::PendingOffline;
        }
        if((strcmp(pinput, "Ready To Start" ) == 0)
           )
        {
            return ElectricPropulsionStatus::ReadyToStart;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return ElectricPropulsionStatus::Tripped;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ElectricPropulsionStatus::NotFitted;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ElectricPropulsionStatus::Invalid;
        }
        return fallback;

    }

    const char* ToString(HouseLoadStatus myHouseLoadStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHouseLoadStatus)
        {
        case HouseLoadStatus::Offline:
            return "Offline";
        case HouseLoadStatus::StartingInGridMode:
            return "Starting In Grid Mode";
        case HouseLoadStatus::OnlineInGridMode:
            return "Online In Grid Mode";
        case HouseLoadStatus::StoppingInGridMode:
            return "Stopping In Grid Mode";
        case HouseLoadStatus::ReadyToStart:
            return "Ready To Start";
        case HouseLoadStatus::Tripped:
            return "Tripped";
        case HouseLoadStatus::StartingInShoreMode:
            return "Starting In Shore Mode";
        case HouseLoadStatus::OnlineInShoreMode:
            return "Online In Shore Mode";
        case HouseLoadStatus::StoppingInShoreMode:
            return "Stopping In Shore Mode";
        case HouseLoadStatus::Invalid:
            return "Invalid";
        case HouseLoadStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    HouseLoadStatus StringTo(const char* pinput, HouseLoadStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return HouseLoadStatus::Offline;
        }
        if((strcmp(pinput, "Starting In Grid Mode" ) == 0)
           )
        {
            return HouseLoadStatus::StartingInGridMode;
        }
        if((strcmp(pinput, "Online In Grid Mode" ) == 0)
           )
        {
            return HouseLoadStatus::OnlineInGridMode;
        }
        if((strcmp(pinput, "Stopping In Grid Mode" ) == 0)
           )
        {
            return HouseLoadStatus::StoppingInGridMode;
        }
        if((strcmp(pinput, "Ready To Start" ) == 0)
           )
        {
            return HouseLoadStatus::ReadyToStart;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return HouseLoadStatus::Tripped;
        }
        if((strcmp(pinput, "Starting In Shore Mode" ) == 0)
           )
        {
            return HouseLoadStatus::StartingInShoreMode;
        }
        if((strcmp(pinput, "Online In Shore Mode" ) == 0)
           )
        {
            return HouseLoadStatus::OnlineInShoreMode;
        }
        if((strcmp(pinput, "Stopping In Shore Mode" ) == 0)
           )
        {
            return HouseLoadStatus::StoppingInShoreMode;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return HouseLoadStatus::NotFitted;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return HouseLoadStatus::Invalid;
        }
        return fallback;

    }

    const char* ToString(BatteryStringGroupStatus myBatteryStringGroupStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryStringGroupStatus)
        {
        case BatteryStringGroupStatus::Offline:
            return "Offline";
        case BatteryStringGroupStatus::ConverterStarting:
            return "Converter Starting";
        case BatteryStringGroupStatus::Online:
            return "Online";
        case BatteryStringGroupStatus::ConverterStopping:
            return "Converter Stopping";
        case BatteryStringGroupStatus::ReadyToStart:
            return "Ready To Start";
        case BatteryStringGroupStatus::Tripped:
            return "Tripped";
        case BatteryStringGroupStatus::ESSStarting:
            return "ESS Starting";
        case BatteryStringGroupStatus::ESSStopping:
            return "ESS Stopping";
        case BatteryStringGroupStatus::RampingDownCurrent:
            return "Ramping Down Current";
        case BatteryStringGroupStatus::Standby:
            return "Standby";
        case BatteryStringGroupStatus::Invalid:
            return "Invalid";
        case BatteryStringGroupStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    BatteryStringGroupStatus StringTo(const char* pinput, BatteryStringGroupStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return BatteryStringGroupStatus::Offline;
        }
        if((strcmp(pinput, "Converter Starting" ) == 0)
           )
        {
            return BatteryStringGroupStatus::ConverterStarting;
        }
        if((strcmp(pinput, "Online" ) == 0)
           )
        {
            return BatteryStringGroupStatus::Online;
        }
        if((strcmp(pinput, "Converter Stopping" ) == 0)
           )
        {
            return BatteryStringGroupStatus::ConverterStopping;
        }
        if((strcmp(pinput, "Ready To Start" ) == 0)
           )
        {
            return BatteryStringGroupStatus::ReadyToStart;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return BatteryStringGroupStatus::Tripped;
        }
        if((strcmp(pinput, "ESS Starting" ) == 0)
           )
        {
            return BatteryStringGroupStatus::ESSStarting;
        }
        if((strcmp(pinput, "ESS Stopping" ) == 0)
           )
        {
            return BatteryStringGroupStatus::ESSStopping;
        }
        if((strcmp(pinput, "Ramping Down Current" ) == 0)
           )
        {
            return BatteryStringGroupStatus::RampingDownCurrent;
        }
        if((strcmp(pinput, "Standby" ) == 0)
           )
        {
            return BatteryStringGroupStatus::Standby;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return BatteryStringGroupStatus::NotFitted;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return BatteryStringGroupStatus::Invalid;
        }
        return fallback;

    }

    // Function used in ISO11783 Names
    const char* ToString(Function myFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFunction)
        {
        case Function::Station:
            return "Station";
        case Function::WaterjetController:
            return "Waterjet Controller";
        case Function::EngineController:
            return "Engine Controller";
        case Function::ExternalControlInterface:
            return "External Control Interface";
        case Function::JETanchor:
            return "JETanchor";
        case Function::AdvancedControlInterface:
            return "Advanced Control Interface";
        case Function::ElectricalSystemInterface:
            return "Electrical System Interface";
        case Function::ElectricPowertrain:
            return "Electric Powertrain";
        case Function::HighVoltagePowerSystem:
            return "High Voltage Power System";
        case Function::ElectricalSystemAlarmController:
            return "Electrical System Alarm Controller";
        case Function::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    Function StringTo(const char* pinput, Function fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Station" ) == 0)
           )
        {
            return Function::Station;
        }
        if((strcmp(pinput, "Waterjet Controller" ) == 0)
           )
        {
            return Function::WaterjetController;
        }
        if((strcmp(pinput, "Engine Controller" ) == 0)
           )
        {
            return Function::EngineController;
        }
        if((strcmp(pinput, "External Control Interface" ) == 0)
           )
        {
            return Function::ExternalControlInterface;
        }
        if((strcmp(pinput, "JETanchor" ) == 0)
           )
        {
            return Function::JETanchor;
        }
        if((strcmp(pinput, "Advanced Control Interface" ) == 0)
           )
        {
            return Function::AdvancedControlInterface;
        }
        if((strcmp(pinput, "Electrical System Interface" ) == 0)
           )
        {
            return Function::ElectricalSystemInterface;
        }
        if((strcmp(pinput, "Electric Powertrain" ) == 0)
           )
        {
            return Function::ElectricPowertrain;
        }
        if((strcmp(pinput, "High Voltage Power System" ) == 0)
           )
        {
            return Function::HighVoltagePowerSystem;
        }
        if((strcmp(pinput, "Electrical System Alarm Controller" ) == 0)
           )
        {
            return Function::ElectricalSystemAlarmController;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return Function::Invalid;
        }
        return fallback;

    }

    // Represents the demanded gear and the current gear the transmission is
    // in.
    const char* ToString(TransmissionGear myTransmissionGear, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTransmissionGear)
        {
        case TransmissionGear::Unknown:
            return "Unknown";
        case TransmissionGear::Reverse:
            return "Reverse";
        case TransmissionGear::Reverse2:
            return "Reverse 2";
        case TransmissionGear::Neutral:
            return "Neutral";
        case TransmissionGear::Drive:
            return "Drive";
        case TransmissionGear::Drive2:
            return "Drive 2";
        case TransmissionGear::Error:
            return "Error";
        case TransmissionGear::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    TransmissionGear StringTo(const char* pinput, TransmissionGear fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return TransmissionGear::Unknown;
        }
        if((strcmp(pinput, "Reverse" ) == 0)
           )
        {
            return TransmissionGear::Reverse;
        }
        if((strcmp(pinput, "Reverse 2" ) == 0)
           )
        {
            return TransmissionGear::Reverse2;
        }
        if((strcmp(pinput, "Neutral" ) == 0)
           )
        {
            return TransmissionGear::Neutral;
        }
        if((strcmp(pinput, "Drive" ) == 0)
           )
        {
            return TransmissionGear::Drive;
        }
        if((strcmp(pinput, "Drive 2" ) == 0)
           )
        {
            return TransmissionGear::Drive2;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return TransmissionGear::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return TransmissionGear::NotFitted;
        }
        return fallback;

    }

    // Provides detail about the transmission interlocks currently present.
    const char* ToString(ShiftDetail myShiftDetail, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShiftDetail)
        {
        case ShiftDetail::Shifted:
            return "Shifted";
        case ShiftDetail::OK:
            return "OK";
        case ShiftDetail::NoGearbox:
            return "No Gearbox";
        case ShiftDetail::UnknownPosition:
            return "Unknown Position";
        case ShiftDetail::Inhibited:
            return "Inhibited";
        case ShiftDetail::LocalControl:
            return "Local Control";
        case ShiftDetail::InvalidDemands:
            return "Invalid Demands";
        case ShiftDetail::InvalidTransition:
            return "Invalid Transition";
        case ShiftDetail::ThrottleHigh:
            return "Throttle High";
        case ShiftDetail::InvalidGear:
            return "Invalid Gear";
        case ShiftDetail::NotInControl:
            return "Not In Control";
        case ShiftDetail::NotZero:
            return "Not Zero";
        case ShiftDetail::Local:
            return "Local";
        case ShiftDetail::ForcedLocal:
            return "Forced Local";
        case ShiftDetail::Test:
            return "Test";
        case ShiftDetail::OnDPI:
            return "On DPI";
        case ShiftDetail::OnACP:
            return "On ACP";
        case ShiftDetail::InBackup:
            return "In Backup";
        case ShiftDetail::Denied:
            return "Denied";
        case ShiftDetail::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    ShiftDetail StringTo(const char* pinput, ShiftDetail fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Shifted" ) == 0)
           )
        {
            return ShiftDetail::Shifted;
        }
        if((strcmp(pinput, "OK" ) == 0)
           )
        {
            return ShiftDetail::OK;
        }
        if((strcmp(pinput, "No Gearbox" ) == 0)
           )
        {
            return ShiftDetail::NoGearbox;
        }
        if((strcmp(pinput, "Unknown Position" ) == 0)
           )
        {
            return ShiftDetail::UnknownPosition;
        }
        if((strcmp(pinput, "Inhibited" ) == 0)
           )
        {
            return ShiftDetail::Inhibited;
        }
        if((strcmp(pinput, "Local Control" ) == 0)
           )
        {
            return ShiftDetail::LocalControl;
        }
        if((strcmp(pinput, "Invalid Demands" ) == 0)
           )
        {
            return ShiftDetail::InvalidDemands;
        }
        if((strcmp(pinput, "Invalid Transition" ) == 0)
           )
        {
            return ShiftDetail::InvalidTransition;
        }
        if((strcmp(pinput, "Throttle High" ) == 0)
           )
        {
            return ShiftDetail::ThrottleHigh;
        }
        if((strcmp(pinput, "Invalid Gear" ) == 0)
           )
        {
            return ShiftDetail::InvalidGear;
        }
        if((strcmp(pinput, "Not In Control" ) == 0)
           )
        {
            return ShiftDetail::NotInControl;
        }
        if((strcmp(pinput, "Not Zero" ) == 0)
           )
        {
            return ShiftDetail::NotZero;
        }
        if((strcmp(pinput, "Local" ) == 0)
           )
        {
            return ShiftDetail::Local;
        }
        if((strcmp(pinput, "Forced Local" ) == 0)
           )
        {
            return ShiftDetail::ForcedLocal;
        }
        if((strcmp(pinput, "Test" ) == 0)
           )
        {
            return ShiftDetail::Test;
        }
        if((strcmp(pinput, "On DPI" ) == 0)
           )
        {
            return ShiftDetail::OnDPI;
        }
        if((strcmp(pinput, "On ACP" ) == 0)
           )
        {
            return ShiftDetail::OnACP;
        }
        if((strcmp(pinput, "In Backup" ) == 0)
           )
        {
            return ShiftDetail::InBackup;
        }
        if((strcmp(pinput, "Denied" ) == 0)
           )
        {
            return ShiftDetail::Denied;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ShiftDetail::Unknown;
        }
        return fallback;

    }

    // Represents the direction of a shaft referenced to the waterjet. Coupled
    // with a shaft speed.
    const char* ToString(ShaftDirection myShaftDirection, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShaftDirection)
        {
        case ShaftDirection::Unknown:
            return "Unknown";
        case ShaftDirection::Reverse:
            return "Reverse";
        case ShaftDirection::Stopped:
            return "Stopped";
        case ShaftDirection::Forward:
            return "Forward";
        case ShaftDirection::Error:
            return "Error";
        case ShaftDirection::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ShaftDirection StringTo(const char* pinput, ShaftDirection fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ShaftDirection::Unknown;
        }
        if((strcmp(pinput, "Reverse" ) == 0)
           )
        {
            return ShaftDirection::Reverse;
        }
        if((strcmp(pinput, "Stopped" ) == 0)
           )
        {
            return ShaftDirection::Stopped;
        }
        if((strcmp(pinput, "Forward" ) == 0)
           )
        {
            return ShaftDirection::Forward;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ShaftDirection::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ShaftDirection::NotFitted;
        }
        return fallback;

    }

    // Represents the source of a power supply.
    const char* ToString(SupplySource mySupplySource, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySupplySource)
        {
        case SupplySource::Unknown:
            return "Unknown";
        case SupplySource::A:
            return "A";
        case SupplySource::B:
            return "B";
        case SupplySource::Feed:
            return "Feed";
        case SupplySource::Reserved1:
            return "Reserved 1";
        case SupplySource::Reserved2:
            return "Reserved 2";
        default:
            return nullptr;
        }
    }

    SupplySource StringTo(const char* pinput, SupplySource fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return SupplySource::Unknown;
        }
        if((strcmp(pinput, "A" ) == 0)
           )
        {
            return SupplySource::A;
        }
        if((strcmp(pinput, "B" ) == 0)
           )
        {
            return SupplySource::B;
        }
        if((strcmp(pinput, "Feed" ) == 0)
           )
        {
            return SupplySource::Feed;
        }
        if((strcmp(pinput, "Reserved 1" ) == 0)
           )
        {
            return SupplySource::Reserved1;
        }
        if((strcmp(pinput, "Reserved 2" ) == 0)
           )
        {
            return SupplySource::Reserved2;
        }
        return fallback;

    }

    // Provides further detail about the transfer state over and above
    // the `Transfer OK` field.
    const char* ToString(TransferDetail myTransferDetail, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTransferDetail)
        {
        case TransferDetail::InControl:
            return "In Control";
        case TransferDetail::Matched:
            return "Matched";
        case TransferDetail::AtZeroSpeed:
            return "At Zero Speed";
        case TransferDetail::MatchedHeadingAndVelocity:
            return "Matched Heading And Velocity";
        case TransferDetail::Prohibited:
            return "Prohibited";
        case TransferDetail::CurrentlyChanging:
            return "Currently Changing";
        case TransferDetail::CurrentlyInConflict:
            return "Currently In Conflict";
        case TransferDetail::InvalidDemands:
            return "Invalid Demands";
        case TransferDetail::InBackup:
            return "In Backup";
        case TransferDetail::OtherIsLocked:
            return "Other Is Locked";
        case TransferDetail::IncorrectDemands:
            return "Incorrect Demands";
        case TransferDetail::ReverseNonZero:
            return "Reverse Non-Zero";
        case TransferDetail::ThrottleHigh:
            return "Throttle High";
        case TransferDetail::AlarmPresent:
            return "Alarm Present";
        case TransferDetail::Denied:
            return "Denied";
        case TransferDetail::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    TransferDetail StringTo(const char* pinput, TransferDetail fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "In Control" ) == 0)
           )
        {
            return TransferDetail::InControl;
        }
        if((strcmp(pinput, "Matched" ) == 0)
           )
        {
            return TransferDetail::Matched;
        }
        if((strcmp(pinput, "At Zero Speed" ) == 0)
           )
        {
            return TransferDetail::AtZeroSpeed;
        }
        if((strcmp(pinput, "Matched Heading And Velocity" ) == 0)
           )
        {
            return TransferDetail::MatchedHeadingAndVelocity;
        }
        if((strcmp(pinput, "Prohibited" ) == 0)
           )
        {
            return TransferDetail::Prohibited;
        }
        if((strcmp(pinput, "Currently Changing" ) == 0)
           )
        {
            return TransferDetail::CurrentlyChanging;
        }
        if((strcmp(pinput, "Currently In Conflict" ) == 0)
           )
        {
            return TransferDetail::CurrentlyInConflict;
        }
        if((strcmp(pinput, "Invalid Demands" ) == 0)
           )
        {
            return TransferDetail::InvalidDemands;
        }
        if((strcmp(pinput, "In Backup" ) == 0)
           )
        {
            return TransferDetail::InBackup;
        }
        if((strcmp(pinput, "Other Is Locked" ) == 0)
           )
        {
            return TransferDetail::OtherIsLocked;
        }
        if((strcmp(pinput, "Incorrect Demands" ) == 0)
           )
        {
            return TransferDetail::IncorrectDemands;
        }
        if((strcmp(pinput, "Reverse Non-Zero" ) == 0)
           )
        {
            return TransferDetail::ReverseNonZero;
        }
        if((strcmp(pinput, "Throttle High" ) == 0)
           )
        {
            return TransferDetail::ThrottleHigh;
        }
        if((strcmp(pinput, "Alarm Present" ) == 0)
           )
        {
            return TransferDetail::AlarmPresent;
        }
        if((strcmp(pinput, "Denied" ) == 0)
           )
        {
            return TransferDetail::Denied;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return TransferDetail::Unknown;
        }
        return fallback;

    }

    // The severity of an alarm.
    const char* ToString(AlarmSeverity myAlarmSeverity, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAlarmSeverity)
        {
        case AlarmSeverity::Excursion:
            return "Excursion";
        case AlarmSeverity::Caution:
            return "Caution";
        case AlarmSeverity::Warning:
            return "Warning";
        case AlarmSeverity::Alarm:
            return "Alarm";
        default:
            return nullptr;
        }
    }

    AlarmSeverity StringTo(const char* pinput, AlarmSeverity fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Excursion" ) == 0)
           )
        {
            return AlarmSeverity::Excursion;
        }
        if((strcmp(pinput, "Caution" ) == 0)
           )
        {
            return AlarmSeverity::Caution;
        }
        if((strcmp(pinput, "Warning" ) == 0)
           )
        {
            return AlarmSeverity::Warning;
        }
        if((strcmp(pinput, "Alarm" ) == 0)
           )
        {
            return AlarmSeverity::Alarm;
        }
        return fallback;

    }

    // Provides detail on the Advanced Control mode.
    const char* ToString(AdvancedControlMode myAdvancedControlMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAdvancedControlMode)
        {
        case AdvancedControlMode::NotInControl:
            return "Not In Control";
        case AdvancedControlMode::VelocityMode:
            return "Velocity Mode";
        case AdvancedControlMode::StationKeeping:
            return "Station Keeping";
        case AdvancedControlMode::VirtualAnchor:
            return "Virtual Anchor";
        case AdvancedControlMode::VesselHeadingAndVelocity:
            return "Vessel Heading And Velocity";
        case AdvancedControlMode::VesselThrustLimbo:
            return "Vessel Thrust Limbo";
        case AdvancedControlMode::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    AdvancedControlMode StringTo(const char* pinput, AdvancedControlMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Not In Control" ) == 0)
           )
        {
            return AdvancedControlMode::NotInControl;
        }
        if((strcmp(pinput, "Velocity Mode" ) == 0)
           )
        {
            return AdvancedControlMode::VelocityMode;
        }
        if((strcmp(pinput, "Station Keeping" ) == 0)
           )
        {
            return AdvancedControlMode::StationKeeping;
        }
        if((strcmp(pinput, "Virtual Anchor" ) == 0)
           )
        {
            return AdvancedControlMode::VirtualAnchor;
        }
        if((strcmp(pinput, "Vessel Heading And Velocity" ) == 0)
           )
        {
            return AdvancedControlMode::VesselHeadingAndVelocity;
        }
        if((strcmp(pinput, "Vessel Thrust Limbo" ) == 0)
           )
        {
            return AdvancedControlMode::VesselThrustLimbo;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return AdvancedControlMode::Unknown;
        }
        return fallback;

    }

    // Provides detail on the Advanced Control sensors. This is a binary word which can contain any of the following bits.
    const char* ToString(SensorStatus mySensorStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySensorStatus)
        {
        case SensorStatus::None:
            return "None";
        case SensorStatus::SensorFault:
            return "Sensor Fault";
        case SensorStatus::SensorDegraded:
            return "Sensor Degraded";
        case SensorStatus::SensorAcquiringLock:
            return "Sensor Acquiring Lock";
        default:
            return nullptr;
        }
    }

    SensorStatus StringTo(const char* pinput, SensorStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return SensorStatus::None;
        }
        if((strcmp(pinput, "Sensor Fault" ) == 0)
           )
        {
            return SensorStatus::SensorFault;
        }
        if((strcmp(pinput, "Sensor Degraded" ) == 0)
           )
        {
            return SensorStatus::SensorDegraded;
        }
        if((strcmp(pinput, "Sensor Acquiring Lock" ) == 0)
           )
        {
            return SensorStatus::SensorAcquiringLock;
        }
        return fallback;

    }

    // Provides detail on the Advanced Control. This is a binary word which can contain any of the following bits.
    const char* ToString(ControlStatus myControlStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlStatus)
        {
        case ControlStatus::None:
            return "None";
        case ControlStatus::CantHoldWarning:
            return "Can't Hold Warning";
        case ControlStatus::CantHoldAlarm:
            return "Can't Hold Alarm";
        case ControlStatus::ControlFault:
            return "Control Fault";
        default:
            return nullptr;
        }
    }

    ControlStatus StringTo(const char* pinput, ControlStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ControlStatus::None;
        }
        if((strcmp(pinput, "Can't Hold Warning" ) == 0)
           )
        {
            return ControlStatus::CantHoldWarning;
        }
        if((strcmp(pinput, "Can't Hold Alarm" ) == 0)
           )
        {
            return ControlStatus::CantHoldAlarm;
        }
        if((strcmp(pinput, "Control Fault" ) == 0)
           )
        {
            return ControlStatus::ControlFault;
        }
        return fallback;

    }

    // Provides further detail about the Advanced Control availability
    // over above the `Advanced Control OK` field.
    const char* ToString(AdvancedControlDetail myAdvancedControlDetail, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAdvancedControlDetail)
        {
        case AdvancedControlDetail::AdvancedControlOK:
            return "Advanced Control OK";
        case AdvancedControlDetail::InsufficientPropulsionLinesAvailable:
            return "Insufficient Propulsion-Lines Available";
        case AdvancedControlDetail::ControlFault:
            return "Control Fault";
        case AdvancedControlDetail::SensorFault:
            return "Sensor Fault";
        case AdvancedControlDetail::DPIActive:
            return "DPI Active";
        case AdvancedControlDetail::APIActive:
            return "API Active";
        case AdvancedControlDetail::Denied:
            return "Denied";
        case AdvancedControlDetail::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    AdvancedControlDetail StringTo(const char* pinput, AdvancedControlDetail fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Advanced Control OK" ) == 0)
           )
        {
            return AdvancedControlDetail::AdvancedControlOK;
        }
        if((strcmp(pinput, "Insufficient Propulsion-Lines Available" ) == 0)
           )
        {
            return AdvancedControlDetail::InsufficientPropulsionLinesAvailable;
        }
        if((strcmp(pinput, "Control Fault" ) == 0)
           )
        {
            return AdvancedControlDetail::ControlFault;
        }
        if((strcmp(pinput, "Sensor Fault" ) == 0)
           )
        {
            return AdvancedControlDetail::SensorFault;
        }
        if((strcmp(pinput, "DPI Active" ) == 0)
           )
        {
            return AdvancedControlDetail::DPIActive;
        }
        if((strcmp(pinput, "API Active" ) == 0)
           )
        {
            return AdvancedControlDetail::APIActive;
        }
        if((strcmp(pinput, "Denied" ) == 0)
           )
        {
            return AdvancedControlDetail::Denied;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return AdvancedControlDetail::Unknown;
        }
        return fallback;

    }

    // Electric Machine operating mode.
    const char* ToString(ElectricMachineMode myElectricMachineMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricMachineMode)
        {
        case ElectricMachineMode::Unknown:
            return "Unknown";
        case ElectricMachineMode::Off:
            return "Off";
        case ElectricMachineMode::RPM:
            return "RPM";
        case ElectricMachineMode::Power:
            return "Power";
        case ElectricMachineMode::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ElectricMachineMode StringTo(const char* pinput, ElectricMachineMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ElectricMachineMode::Unknown;
        }
        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return ElectricMachineMode::Off;
        }
        if((strcmp(pinput, "RPM" ) == 0)
           )
        {
            return ElectricMachineMode::RPM;
        }
        if((strcmp(pinput, "Power" ) == 0)
           )
        {
            return ElectricMachineMode::Power;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ElectricMachineMode::NotFitted;
        }
        return fallback;

    }

    // Indicates what faults are currently present in the electrical system.
    const char* ToString(ElectricalSystemFaultFlagID myElectricalSystemFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricalSystemFaultFlagID)
        {
        case ElectricalSystemFaultFlagID::ElectricControlSystemFault:
            return "Electric Control System Fault";
        case ElectricalSystemFaultFlagID::BatteryConverterFault:
            return "Battery Converter Fault";
        case ElectricalSystemFaultFlagID::BatteryConverterCommunications:
            return "Battery Converter Communications";
        case ElectricalSystemFaultFlagID::BatteryConverterEmergencyStop:
            return "Battery Converter Emergency Stop";
        case ElectricalSystemFaultFlagID::BatteryConverterLocalControl:
            return "Battery Converter Local Control";
        case ElectricalSystemFaultFlagID::BatteryConverterHighCurrent:
            return "Battery Converter High Current";
        case ElectricalSystemFaultFlagID::BatteryConverterHighVoltage:
            return "Battery Converter High Voltage";
        case ElectricalSystemFaultFlagID::BatteryConverterHighTemperatureWarning:
            return "Battery Converter High Temperature Warning";
        case ElectricalSystemFaultFlagID::BatteryConverterHighTemperature:
            return "Battery Converter High Temperature";
        case ElectricalSystemFaultFlagID::BatteryConverterCooling:
            return "Battery Converter Cooling";
        case ElectricalSystemFaultFlagID::BatteryFault:
            return "Battery Fault";
        case ElectricalSystemFaultFlagID::BatteryControlSystemFault:
            return "Battery Control System Fault";
        case ElectricalSystemFaultFlagID::BatteryCommunication:
            return "Battery Communication";
        case ElectricalSystemFaultFlagID::BatteryLocalControl:
            return "Battery Local Control";
        case ElectricalSystemFaultFlagID::BatteryEmergencyStop:
            return "Battery Emergency Stop";
        case ElectricalSystemFaultFlagID::BatteryInterlocked:
            return "Battery Interlocked";
        case ElectricalSystemFaultFlagID::BatteryHighCurrentWarning:
            return "Battery High Current Warning";
        case ElectricalSystemFaultFlagID::BatteryHighCurrent:
            return "Battery High Current";
        case ElectricalSystemFaultFlagID::BatteryLowVoltage:
            return "Battery Low Voltage";
        case ElectricalSystemFaultFlagID::BatteryHighVoltage:
            return "Battery High Voltage";
        case ElectricalSystemFaultFlagID::BatteryHighTemperatureWarning:
            return "Battery High Temperature Warning";
        case ElectricalSystemFaultFlagID::BatteryHighTemperature:
            return "Battery High Temperature";
        case ElectricalSystemFaultFlagID::BatteryLowTemperature:
            return "Battery Low Temperature";
        case ElectricalSystemFaultFlagID::BatteryCooling:
            return "Battery Cooling";
        case ElectricalSystemFaultFlagID::BatteryFireDetectionFault:
            return "Battery Fire Detection Fault";
        case ElectricalSystemFaultFlagID::BatteryFireDetected:
            return "Battery Fire Detected";
        case ElectricalSystemFaultFlagID::BatteryGasDetectionFault:
            return "Battery Gas Detection Fault";
        case ElectricalSystemFaultFlagID::BatteryGasDetected:
            return "Battery Gas Detected";
        case ElectricalSystemFaultFlagID::BatteryRoomDoorOpen:
            return "Battery Room Door Open";
        case ElectricalSystemFaultFlagID::BatteryLowStateOfCharge:
            return "Battery Low State Of Charge";
        case ElectricalSystemFaultFlagID::BusFault:
            return "Bus Fault";
        case ElectricalSystemFaultFlagID::BusHighVoltage:
            return "Bus High Voltage";
        case ElectricalSystemFaultFlagID::BusLowVoltage:
            return "Bus Low Voltage";
        case ElectricalSystemFaultFlagID::Count:
            return "Count";
        default:
            return nullptr;
        }
    }

    ElectricalSystemFaultFlagID StringTo(const char* pinput, ElectricalSystemFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Electric Control System Fault" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::ElectricControlSystemFault;
        }
        if((strcmp(pinput, "Battery Converter Fault" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterFault;
        }
        if((strcmp(pinput, "Battery Converter Communications" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterCommunications;
        }
        if((strcmp(pinput, "Battery Converter Emergency Stop" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterEmergencyStop;
        }
        if((strcmp(pinput, "Battery Converter Local Control" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterLocalControl;
        }
        if((strcmp(pinput, "Battery Converter High Current" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterHighCurrent;
        }
        if((strcmp(pinput, "Battery Converter High Voltage" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterHighVoltage;
        }
        if((strcmp(pinput, "Battery Converter High Temperature Warning" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterHighTemperatureWarning;
        }
        if((strcmp(pinput, "Battery Converter High Temperature" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterHighTemperature;
        }
        if((strcmp(pinput, "Battery Converter Cooling" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryConverterCooling;
        }
        if((strcmp(pinput, "Battery Fault" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryFault;
        }
        if((strcmp(pinput, "Battery Control System Fault" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryControlSystemFault;
        }
        if((strcmp(pinput, "Battery Communication" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryCommunication;
        }
        if((strcmp(pinput, "Battery Local Control" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryLocalControl;
        }
        if((strcmp(pinput, "Battery Emergency Stop" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryEmergencyStop;
        }
        if((strcmp(pinput, "Battery Interlocked" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryInterlocked;
        }
        if((strcmp(pinput, "Battery High Current Warning" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryHighCurrentWarning;
        }
        if((strcmp(pinput, "Battery High Current" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryHighCurrent;
        }
        if((strcmp(pinput, "Battery Low Voltage" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryLowVoltage;
        }
        if((strcmp(pinput, "Battery High Voltage" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryHighVoltage;
        }
        if((strcmp(pinput, "Battery High Temperature Warning" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryHighTemperatureWarning;
        }
        if((strcmp(pinput, "Battery High Temperature" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryHighTemperature;
        }
        if((strcmp(pinput, "Battery Low Temperature" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryLowTemperature;
        }
        if((strcmp(pinput, "Battery Cooling" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryCooling;
        }
        if((strcmp(pinput, "Battery Fire Detection Fault" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryFireDetectionFault;
        }
        if((strcmp(pinput, "Battery Fire Detected" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryFireDetected;
        }
        if((strcmp(pinput, "Battery Gas Detection Fault" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryGasDetectionFault;
        }
        if((strcmp(pinput, "Battery Gas Detected" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryGasDetected;
        }
        if((strcmp(pinput, "Battery Room Door Open" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryRoomDoorOpen;
        }
        if((strcmp(pinput, "Battery Low State Of Charge" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BatteryLowStateOfCharge;
        }
        if((strcmp(pinput, "Bus Fault" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BusFault;
        }
        if((strcmp(pinput, "Bus High Voltage" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BusHighVoltage;
        }
        if((strcmp(pinput, "Bus Low Voltage" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::BusLowVoltage;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return ElectricalSystemFaultFlagID::Count;
        }
        return fallback;

    }

    // Indicates what faults are currently present in an electric propulsion-line (electric machine and propulsion inverter).
    const char* ToString(ElectricPropulsionFaultFlagID myElectricPropulsionFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricPropulsionFaultFlagID)
        {
        case ElectricPropulsionFaultFlagID::ElectricPropulsionCooling:
            return "Electric Propulsion Cooling";
        case ElectricPropulsionFaultFlagID::PropulsionInverterFault:
            return "Propulsion Inverter Fault";
        case ElectricPropulsionFaultFlagID::PropulsionInverterCommunications:
            return "Propulsion Inverter Communications";
        case ElectricPropulsionFaultFlagID::PropulsionInverterEmergencyStop:
            return "Propulsion Inverter Emergency Stop";
        case ElectricPropulsionFaultFlagID::PropulsionInverterLocalControl:
            return "Propulsion Inverter Local Control";
        case ElectricPropulsionFaultFlagID::PropulsionInverterHighCurrent:
            return "Propulsion Inverter High Current";
        case ElectricPropulsionFaultFlagID::PropulsionInverterHighVoltage:
            return "Propulsion Inverter High Voltage";
        case ElectricPropulsionFaultFlagID::PropulsionInverterLowInputVoltage:
            return "Propulsion Inverter Low Input Voltage";
        case ElectricPropulsionFaultFlagID::PropulsionInverterPowerLimit:
            return "Propulsion Inverter Power Limit";
        case ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperatureWarning:
            return "Propulsion Inverter High Temperature Warning";
        case ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperature:
            return "Propulsion Inverter High Temperature";
        case ElectricPropulsionFaultFlagID::ElectricMachineFault:
            return "Electric Machine Fault";
        case ElectricPropulsionFaultFlagID::ElectricMachineTemperatureWarning:
            return "Electric Machine Temperature Warning";
        case ElectricPropulsionFaultFlagID::ElectricMachineTemperature:
            return "Electric Machine Temperature";
        case ElectricPropulsionFaultFlagID::ElectricMachineACIsolatorOpen:
            return "Electric Machine AC Isolator Open";
        case ElectricPropulsionFaultFlagID::Count:
            return "Count";
        default:
            return nullptr;
        }
    }

    ElectricPropulsionFaultFlagID StringTo(const char* pinput, ElectricPropulsionFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Electric Propulsion Cooling" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::ElectricPropulsionCooling;
        }
        if((strcmp(pinput, "Propulsion Inverter Fault" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterFault;
        }
        if((strcmp(pinput, "Propulsion Inverter Communications" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterCommunications;
        }
        if((strcmp(pinput, "Propulsion Inverter Emergency Stop" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterEmergencyStop;
        }
        if((strcmp(pinput, "Propulsion Inverter Local Control" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterLocalControl;
        }
        if((strcmp(pinput, "Propulsion Inverter High Current" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterHighCurrent;
        }
        if((strcmp(pinput, "Propulsion Inverter High Voltage" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterHighVoltage;
        }
        if((strcmp(pinput, "Propulsion Inverter Low Input Voltage" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterLowInputVoltage;
        }
        if((strcmp(pinput, "Propulsion Inverter Power Limit" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterPowerLimit;
        }
        if((strcmp(pinput, "Propulsion Inverter High Temperature Warning" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperatureWarning;
        }
        if((strcmp(pinput, "Propulsion Inverter High Temperature" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::PropulsionInverterHighTemperature;
        }
        if((strcmp(pinput, "Electric Machine Fault" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::ElectricMachineFault;
        }
        if((strcmp(pinput, "Electric Machine Temperature Warning" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::ElectricMachineTemperatureWarning;
        }
        if((strcmp(pinput, "Electric Machine Temperature" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::ElectricMachineTemperature;
        }
        if((strcmp(pinput, "Electric Machine AC Isolator Open" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::ElectricMachineACIsolatorOpen;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return ElectricPropulsionFaultFlagID::Count;
        }
        return fallback;

    }

    // Charge / discharge status for an energy storage or battery system.
    const char* ToString(EnergyStorageSystemStatus myEnergyStorageSystemStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEnergyStorageSystemStatus)
        {
        case EnergyStorageSystemStatus::Unknown:
            return "Unknown";
        case EnergyStorageSystemStatus::Disconnected:
            return "Disconnected";
        case EnergyStorageSystemStatus::Discharging:
            return "Discharging";
        case EnergyStorageSystemStatus::VesselCharging:
            return "Vessel Charging";
        case EnergyStorageSystemStatus::ShoreCharging:
            return "Shore Charging";
        case EnergyStorageSystemStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    EnergyStorageSystemStatus StringTo(const char* pinput, EnergyStorageSystemStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return EnergyStorageSystemStatus::Unknown;
        }
        if((strcmp(pinput, "Disconnected" ) == 0)
           )
        {
            return EnergyStorageSystemStatus::Disconnected;
        }
        if((strcmp(pinput, "Discharging" ) == 0)
           )
        {
            return EnergyStorageSystemStatus::Discharging;
        }
        if((strcmp(pinput, "Vessel Charging" ) == 0)
           )
        {
            return EnergyStorageSystemStatus::VesselCharging;
        }
        if((strcmp(pinput, "Shore Charging" ) == 0)
           )
        {
            return EnergyStorageSystemStatus::ShoreCharging;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return EnergyStorageSystemStatus::NotFitted;
        }
        return fallback;

    }

    // The vessel's overall power mode. This is intended to cover modes for all vessel types: Parallel, Series,
    // Electric-only, and ICE-only.
    const char* ToString(VesselPowerMode myVesselPowerMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVesselPowerMode)
        {
        case VesselPowerMode::Diesel:
            return "Diesel";
        case VesselPowerMode::Electric:
            return "Electric";
        case VesselPowerMode::Generation:
            return "Generation";
        case VesselPowerMode::Boost:
            return "Boost";
        case VesselPowerMode::Automatic:
            return "Automatic";
        case VesselPowerMode::HybridGensetNominal:
            return "Hybrid Genset Nominal";
        case VesselPowerMode::HybridGensetMaximum:
            return "Hybrid Genset Maximum";
        case VesselPowerMode::Failsafe:
            return "Failsafe";
        case VesselPowerMode::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    VesselPowerMode StringTo(const char* pinput, VesselPowerMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Diesel" ) == 0)
           )
        {
            return VesselPowerMode::Diesel;
        }
        if((strcmp(pinput, "Electric" ) == 0)
           )
        {
            return VesselPowerMode::Electric;
        }
        if((strcmp(pinput, "Generation" ) == 0)
           )
        {
            return VesselPowerMode::Generation;
        }
        if((strcmp(pinput, "Boost" ) == 0)
           )
        {
            return VesselPowerMode::Boost;
        }
        if((strcmp(pinput, "Automatic" ) == 0)
           )
        {
            return VesselPowerMode::Automatic;
        }
        if((strcmp(pinput, "Hybrid Genset Nominal" ) == 0)
           )
        {
            return VesselPowerMode::HybridGensetNominal;
        }
        if((strcmp(pinput, "Hybrid Genset Maximum" ) == 0)
           )
        {
            return VesselPowerMode::HybridGensetMaximum;
        }
        if((strcmp(pinput, "Failsafe" ) == 0)
           )
        {
            return VesselPowerMode::Failsafe;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return VesselPowerMode::Invalid;
        }
        return fallback;

    }

    // The power mode of an individual propulsion line. Engaging modes indicate a transition is in progress.
    const char* ToString(PropulsionLinePowerMode myPropulsionLinePowerMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPropulsionLinePowerMode)
        {
        case PropulsionLinePowerMode::Diesel:
            return "Diesel";
        case PropulsionLinePowerMode::Electric:
            return "Electric";
        case PropulsionLinePowerMode::Generation:
            return "Generation";
        case PropulsionLinePowerMode::Boost:
            return "Boost";
        case PropulsionLinePowerMode::EngagingDiesel:
            return "Engaging Diesel";
        case PropulsionLinePowerMode::EngagingElectric:
            return "Engaging Electric";
        case PropulsionLinePowerMode::EngagingGeneration:
            return "Engaging Generation";
        case PropulsionLinePowerMode::EngagingBoost:
            return "Engaging Boost";
        case PropulsionLinePowerMode::EngagingFailsafe:
            return "Engaging Failsafe";
        case PropulsionLinePowerMode::Failsafe:
            return "Failsafe";
        case PropulsionLinePowerMode::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    PropulsionLinePowerMode StringTo(const char* pinput, PropulsionLinePowerMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Diesel" ) == 0)
           )
        {
            return PropulsionLinePowerMode::Diesel;
        }
        if((strcmp(pinput, "Electric" ) == 0)
           )
        {
            return PropulsionLinePowerMode::Electric;
        }
        if((strcmp(pinput, "Generation" ) == 0)
           )
        {
            return PropulsionLinePowerMode::Generation;
        }
        if((strcmp(pinput, "Boost" ) == 0)
           )
        {
            return PropulsionLinePowerMode::Boost;
        }
        if((strcmp(pinput, "Engaging Diesel" ) == 0)
           )
        {
            return PropulsionLinePowerMode::EngagingDiesel;
        }
        if((strcmp(pinput, "Engaging Electric" ) == 0)
           )
        {
            return PropulsionLinePowerMode::EngagingElectric;
        }
        if((strcmp(pinput, "Engaging Generation" ) == 0)
           )
        {
            return PropulsionLinePowerMode::EngagingGeneration;
        }
        if((strcmp(pinput, "Engaging Boost" ) == 0)
           )
        {
            return PropulsionLinePowerMode::EngagingBoost;
        }
        if((strcmp(pinput, "Engaging Failsafe" ) == 0)
           )
        {
            return PropulsionLinePowerMode::EngagingFailsafe;
        }
        if((strcmp(pinput, "Failsafe" ) == 0)
           )
        {
            return PropulsionLinePowerMode::Failsafe;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return PropulsionLinePowerMode::Error;
        }
        return fallback;

    }

    // The plug state of a shore charging inlet, also includes the plug's lock state.
    const char* ToString(ShoreChargingPlugState myShoreChargingPlugState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShoreChargingPlugState)
        {
        case ShoreChargingPlugState::PlugNotConnected:
            return "Plug Not Connected";
        case ShoreChargingPlugState::PlugConnected:
            return "Plug Connected";
        case ShoreChargingPlugState::PlugConnectedAndLockInProgress:
            return "Plug Connected And Lock In Progress";
        case ShoreChargingPlugState::PlugConnectedAndLocked:
            return "Plug Connected And Locked";
        case ShoreChargingPlugState::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    ShoreChargingPlugState StringTo(const char* pinput, ShoreChargingPlugState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Plug Not Connected" ) == 0)
           )
        {
            return ShoreChargingPlugState::PlugNotConnected;
        }
        if((strcmp(pinput, "Plug Connected" ) == 0)
           )
        {
            return ShoreChargingPlugState::PlugConnected;
        }
        if((strcmp(pinput, "Plug Connected And Lock In Progress" ) == 0)
           )
        {
            return ShoreChargingPlugState::PlugConnectedAndLockInProgress;
        }
        if((strcmp(pinput, "Plug Connected And Locked" ) == 0)
           )
        {
            return ShoreChargingPlugState::PlugConnectedAndLocked;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ShoreChargingPlugState::Invalid;
        }
        return fallback;

    }

    // Indicates the fault state of a shore charging inlet.
    const char* ToString(ShoreChargingFaultsFlagID myShoreChargingFaultsFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShoreChargingFaultsFlagID)
        {
        case ShoreChargingFaultsFlagID::PlugFault:
            return "Plug Fault";
        case ShoreChargingFaultsFlagID::LockFault:
            return "Lock Fault";
        case ShoreChargingFaultsFlagID::EVSEFault:
            return "EVSE Fault";
        case ShoreChargingFaultsFlagID::Count:
            return "Count";
        default:
            return nullptr;
        }
    }

    ShoreChargingFaultsFlagID StringTo(const char* pinput, ShoreChargingFaultsFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Plug Fault" ) == 0)
           )
        {
            return ShoreChargingFaultsFlagID::PlugFault;
        }
        if((strcmp(pinput, "Lock Fault" ) == 0)
           )
        {
            return ShoreChargingFaultsFlagID::LockFault;
        }
        if((strcmp(pinput, "EVSE Fault" ) == 0)
           )
        {
            return ShoreChargingFaultsFlagID::EVSEFault;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return ShoreChargingFaultsFlagID::Count;
        }
        return fallback;

    }

    // The charging state of a shore charging inlet.
    const char* ToString(ShoreChargingChargeState myShoreChargingChargeState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShoreChargingChargeState)
        {
        case ShoreChargingChargeState::Idle:
            return "Idle";
        case ShoreChargingChargeState::SignalToConnectPlug:
            return "Signal To Connect Plug";
        case ShoreChargingChargeState::ConnectedWithPermissionToCharge:
            return "Connected With Permission To Charge";
        case ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge:
            return "Connected Awaiting Permission To Charge";
        case ShoreChargingChargeState::LockedAndStartCharging:
            return "Locked And Start Charging";
        case ShoreChargingChargeState::LockedAndCharging:
            return "Locked And Charging";
        case ShoreChargingChargeState::LockedAndChargingComplete:
            return "Locked And Charging Complete";
        case ShoreChargingChargeState::LockedAndStopCharging:
            return "Locked And Stop Charging";
        case ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete:
            return "Signal To Remove Plug And Charging Complete";
        case ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped:
            return "Signal To Remove Plug And Charging Stopped";
        case ShoreChargingChargeState::ChargingFault:
            return "Charging Fault";
        case ShoreChargingChargeState::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    ShoreChargingChargeState StringTo(const char* pinput, ShoreChargingChargeState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Idle" ) == 0)
           )
        {
            return ShoreChargingChargeState::Idle;
        }
        if((strcmp(pinput, "Signal To Connect Plug" ) == 0)
           )
        {
            return ShoreChargingChargeState::SignalToConnectPlug;
        }
        if((strcmp(pinput, "Connected With Permission To Charge" ) == 0)
           )
        {
            return ShoreChargingChargeState::ConnectedWithPermissionToCharge;
        }
        if((strcmp(pinput, "Connected Awaiting Permission To Charge" ) == 0)
           )
        {
            return ShoreChargingChargeState::ConnectedAwaitingPermissionToCharge;
        }
        if((strcmp(pinput, "Locked And Start Charging" ) == 0)
           )
        {
            return ShoreChargingChargeState::LockedAndStartCharging;
        }
        if((strcmp(pinput, "Locked And Charging" ) == 0)
           )
        {
            return ShoreChargingChargeState::LockedAndCharging;
        }
        if((strcmp(pinput, "Locked And Charging Complete" ) == 0)
           )
        {
            return ShoreChargingChargeState::LockedAndChargingComplete;
        }
        if((strcmp(pinput, "Locked And Stop Charging" ) == 0)
           )
        {
            return ShoreChargingChargeState::LockedAndStopCharging;
        }
        if((strcmp(pinput, "Signal To Remove Plug And Charging Complete" ) == 0)
           )
        {
            return ShoreChargingChargeState::SignalToRemovePlugAndChargingComplete;
        }
        if((strcmp(pinput, "Signal To Remove Plug And Charging Stopped" ) == 0)
           )
        {
            return ShoreChargingChargeState::SignalToRemovePlugAndChargingStopped;
        }
        if((strcmp(pinput, "Charging Fault" ) == 0)
           )
        {
            return ShoreChargingChargeState::ChargingFault;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ShoreChargingChargeState::Invalid;
        }
        return fallback;

    }

    // Indicates the subsystem that the battery converter is attached to. As multiple subsystems can be
    // attached to each high voltage power system, the Subsystem field on the Electric Converter Parameter Group
    // should be used to identify the subsystem instance.
    const char* ToString(ElectricConverterFunction myElectricConverterFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricConverterFunction)
        {
        case ElectricConverterFunction::Propulsion:
            return "Propulsion";
        case ElectricConverterFunction::Battery:
            return "Battery";
        case ElectricConverterFunction::Genset:
            return "Genset";
        case ElectricConverterFunction::House:
            return "House";
        case ElectricConverterFunction::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    ElectricConverterFunction StringTo(const char* pinput, ElectricConverterFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Propulsion" ) == 0)
           )
        {
            return ElectricConverterFunction::Propulsion;
        }
        if((strcmp(pinput, "Battery" ) == 0)
           )
        {
            return ElectricConverterFunction::Battery;
        }
        if((strcmp(pinput, "Genset" ) == 0)
           )
        {
            return ElectricConverterFunction::Genset;
        }
        if((strcmp(pinput, "House" ) == 0)
           )
        {
            return ElectricConverterFunction::House;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ElectricConverterFunction::Error;
        }
        return fallback;

    }

    // Discrete battery charge levels, each correspond to a battery State of Charge range.
    const char* ToString(BatteryChargeLevel myBatteryChargeLevel, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryChargeLevel)
        {
        case BatteryChargeLevel::High:
            return "High";
        case BatteryChargeLevel::Medium:
            return "Medium";
        case BatteryChargeLevel::Low:
            return "Low";
        case BatteryChargeLevel::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    BatteryChargeLevel StringTo(const char* pinput, BatteryChargeLevel fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "High" ) == 0)
           )
        {
            return BatteryChargeLevel::High;
        }
        if((strcmp(pinput, "Medium" ) == 0)
           )
        {
            return BatteryChargeLevel::Medium;
        }
        if((strcmp(pinput, "Low" ) == 0)
           )
        {
            return BatteryChargeLevel::Low;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return BatteryChargeLevel::Invalid;
        }
        return fallback;

    }

    // Indicates the status of a propulsion-line's shaft brake.
    const char* ToString(ShaftBrakeStatus myShaftBrakeStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShaftBrakeStatus)
        {
        case ShaftBrakeStatus::Active:
            return "Active";
        case ShaftBrakeStatus::Inhibited:
            return "Inhibited";
        case ShaftBrakeStatus::Failed:
            return "Failed";
        case ShaftBrakeStatus::Inactive:
            return "Inactive";
        case ShaftBrakeStatus::Error:
            return "Error";
        case ShaftBrakeStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ShaftBrakeStatus StringTo(const char* pinput, ShaftBrakeStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Active" ) == 0)
           )
        {
            return ShaftBrakeStatus::Active;
        }
        if((strcmp(pinput, "Inhibited" ) == 0)
           )
        {
            return ShaftBrakeStatus::Inhibited;
        }
        if((strcmp(pinput, "Failed" ) == 0)
           )
        {
            return ShaftBrakeStatus::Failed;
        }
        if((strcmp(pinput, "Inactive" ) == 0)
           )
        {
            return ShaftBrakeStatus::Inactive;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ShaftBrakeStatus::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ShaftBrakeStatus::NotFitted;
        }
        return fallback;

    }

    const char* ToString(ElectricalSystemStartStopStatus myElectricalSystemStartStopStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricalSystemStartStopStatus)
        {
        case ElectricalSystemStartStopStatus::None:
            return "None";
        case ElectricalSystemStartStopStatus::SwitchboardStartInitiated:
            return "Switchboard Start: Initiated";
        case ElectricalSystemStartStopStatus::GensetStartInitiated:
            return "Genset Start: Initiated";
        case ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp:
            return "Genset Start: Genset Warming Up";
        case ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad:
            return "Genset Start: Genset Ready To Load";
        case ElectricalSystemStartStopStatus::GensetStartGensetOnline:
            return "Genset Start: Genset Online";
        case ElectricalSystemStartStopStatus::GensetStartHotelStarting:
            return "Genset Start: Hotel Starting";
        case ElectricalSystemStartStopStatus::GensetStartHotelOnline:
            return "Genset Start: Hotel Online";
        case ElectricalSystemStartStopStatus::StopInProgress:
            return "Stop In Progress";
        case ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline:
            return "Switchboard Start: Batteries Online";
        case ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting:
            return "Switchboard Start: Hotel Starting";
        case ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline:
            return "Switchboard Start: Hotel Online";
        case ElectricalSystemStartStopStatus::Error:
            return "Error";
        case ElectricalSystemStartStopStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ElectricalSystemStartStopStatus StringTo(const char* pinput, ElectricalSystemStartStopStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::None;
        }
        if((strcmp(pinput, "Switchboard Start: Initiated" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::SwitchboardStartInitiated;
        }
        if((strcmp(pinput, "Genset Start: Initiated" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::GensetStartInitiated;
        }
        if((strcmp(pinput, "Genset Start: Genset Warming Up" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::GensetStartGensetWarmingUp;
        }
        if((strcmp(pinput, "Genset Start: Genset Ready To Load" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::GensetStartGensetReadyToLoad;
        }
        if((strcmp(pinput, "Genset Start: Genset Online" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::GensetStartGensetOnline;
        }
        if((strcmp(pinput, "Genset Start: Hotel Starting" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::GensetStartHotelStarting;
        }
        if((strcmp(pinput, "Genset Start: Hotel Online" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::GensetStartHotelOnline;
        }
        if((strcmp(pinput, "Stop In Progress" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::StopInProgress;
        }
        if((strcmp(pinput, "Switchboard Start: Batteries Online" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::SwitchboardStartBatteriesOnline;
        }
        if((strcmp(pinput, "Switchboard Start: Hotel Starting" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::SwitchboardStartHotelStarting;
        }
        if((strcmp(pinput, "Switchboard Start: Hotel Online" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::SwitchboardStartHotelOnline;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ElectricalSystemStartStopStatus::NotFitted;
        }
        return fallback;

    }

    // Indicates the power source currently providing energy to an electrical system. Also indicates the mode that
    // the source is operating in, e.g, an electrical system sourced by gensets can be in "Nominal" or "Maximum"
    // mode, which determines the amount of power provided by the gensets.
    const char* ToString(ElectricalSystemPowerMode myElectricalSystemPowerMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricalSystemPowerMode)
        {
        case ElectricalSystemPowerMode::Off:
            return "Off";
        case ElectricalSystemPowerMode::Electric:
            return "Electric";
        case ElectricalSystemPowerMode::GensetNominal:
            return "Genset Nominal";
        case ElectricalSystemPowerMode::GensetMaximum:
            return "Genset Maximum";
        case ElectricalSystemPowerMode::DieselElectric:
            return "Diesel Electric";
        case ElectricalSystemPowerMode::EngagingOff:
            return "Engaging Off";
        case ElectricalSystemPowerMode::EngagingElectric:
            return "Engaging Electric";
        case ElectricalSystemPowerMode::EngagingGensetNominal:
            return "Engaging Genset Nominal";
        case ElectricalSystemPowerMode::EngagingGensetMaximum:
            return "Engaging Genset Maximum";
        case ElectricalSystemPowerMode::EngagingDieselElectric:
            return "Engaging Diesel Electric";
        case ElectricalSystemPowerMode::Invalid:
            return "Invalid";
        case ElectricalSystemPowerMode::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ElectricalSystemPowerMode StringTo(const char* pinput, ElectricalSystemPowerMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::Off;
        }
        if((strcmp(pinput, "Electric" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::Electric;
        }
        if((strcmp(pinput, "Genset Nominal" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::GensetNominal;
        }
        if((strcmp(pinput, "Genset Maximum" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::GensetMaximum;
        }
        if((strcmp(pinput, "Diesel Electric" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::DieselElectric;
        }
        if((strcmp(pinput, "Engaging Off" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::EngagingOff;
        }
        if((strcmp(pinput, "Engaging Electric" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::EngagingElectric;
        }
        if((strcmp(pinput, "Engaging Genset Nominal" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::EngagingGensetNominal;
        }
        if((strcmp(pinput, "Engaging Genset Maximum" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::EngagingGensetMaximum;
        }
        if((strcmp(pinput, "Engaging Diesel Electric" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::EngagingDieselElectric;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::Invalid;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ElectricalSystemPowerMode::NotFitted;
        }
        return fallback;

    }

    // Indicates the state of circuit breaker.
    const char* ToString(BreakerState myBreakerState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBreakerState)
        {
        case BreakerState::Open:
            return "Open";
        case BreakerState::Closed:
            return "Closed";
        case BreakerState::Tripped:
            return "Tripped";
        case BreakerState::Error:
            return "Error";
        case BreakerState::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    BreakerState StringTo(const char* pinput, BreakerState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Open" ) == 0)
           )
        {
            return BreakerState::Open;
        }
        if((strcmp(pinput, "Closed" ) == 0)
           )
        {
            return BreakerState::Closed;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return BreakerState::Tripped;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return BreakerState::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return BreakerState::NotFitted;
        }
        return fallback;

    }


    // Other stuff

    //****************ADDRESS******************

    const char* Address::ToString(Address myAddress)
    {
        switch(myAddress.BaseValue())
        {
        case Values::First:
            return "First";
        case Values::XCI1:
            return "XCI 1";
        case Values::XCI2:
            return "XCI 2";
        case Values::Station1:
            return "Station 1";
        case Values::Station2:
            return "Station 2";
        case Values::Waterjet1:
            return "Waterjet 1";
        case Values::Waterjet2:
            return "Waterjet 2";
        case Values::Engine1:
            return "Engine 1";
        case Values::Engine2:
            return "Engine 2";
        case Values::AdvancedController1:
            return "Advanced Controller 1";
        case Values::Station3:
            return "Station 3";
        case Values::Station4:
            return "Station 4";
        case Values::Station5:
            return "Station 5";
        case Values::Station6:
            return "Station 6";
        case Values::Waterjet3:
            return "Waterjet 3";
        case Values::Waterjet4:
            return "Waterjet 4";
        case Values::Waterjet5:
            return "Waterjet 5";
        case Values::Waterjet6:
            return "Waterjet 6";
        case Values::Engine3:
            return "Engine 3";
        case Values::Engine4:
            return "Engine 4";
        case Values::Engine5:
            return "Engine 5";
        case Values::Engine6:
            return "Engine 6";
        case Values::ElectricalSystemInterface1:
            return "Electrical System Interface 1";
        case Values::ElectricalSystemInterface2:
            return "Electrical System Interface 2";
        case Values::ElectricPowertrain1:
            return "Electric Powertrain 1";
        case Values::ElectricPowertrain2:
            return "Electric Powertrain 2";
        case Values::HighVoltagePowerSystem1:
            return "High Voltage Power System 1";
        case Values::ElectricalSystemAlarmController:
            return "Electrical System Alarm Controller";
        case Values::ElectricPowertrain3:
            return "Electric Powertrain 3";
        case Values::ElectricPowertrain4:
            return "Electric Powertrain 4";
        case Values::ElectricPowertrain5:
            return "Electric Powertrain 5";
        case Values::ElectricPowertrain6:
            return "Electric Powertrain 6";
        case Values::HighVoltagePowerSystem2:
            return "High Voltage Power System 2";
        case Values::LastAssigned:
            return "Last Assigned";
        case Values::Reserved:
            return "Reserved";
        case Values::OffBoardDiagnosticTool1:
            return "Off Board Diagnostic Tool 1";
        case Values::OffBoardDiagnosticTool2:
            return "Off Board Diagnostic Tool 2";
        case Values::OffBoardDataLogger:
            return "Off Board Data Logger";
        case Values::Experimental:
            return "Experimental";
        case Values::OEM:
            return "OEM";
        case Values::Null:
            return "Null";
        case Values::Global:
            return "Global";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE******************

    // Represents the percentage of an attribute.
    const char* Percentage::ToString(Percentage myPercentage)
    {
        switch(myPercentage.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SHORTISH******************

    // Represents the percentage (10 bit) of an attribute.
    const char* PercentageShortish::ToString(PercentageShortish myPercentageShortish)
    {
        switch(myPercentageShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SINGLE SIDED******************

    // Represents the percentage (single sided) of an attribute.
    const char* PercentageSingleSided::ToString(PercentageSingleSided myPercentageSingleSided)
    {
        switch(myPercentageSingleSided.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SHORT******************

    const char* PercentageShort::ToString(PercentageShort myPercentageShort)
    {
        switch(myPercentageShort.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE******************

    // Temperature with range -40 to 210
    const char* Temperature::ToString(Temperature myTemperature)
    {
        switch(myTemperature.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE, FINE******************

    // High resolution temperature with range -40.00 to 210.00°C
    const char* TemperatureFine::ToString(TemperatureFine myTemperatureFine)
    {
        switch(myTemperatureFine.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PRESSURE******************

    // An absolute pressure.
    const char* Pressure::ToString(Pressure myPressure)
    {
        switch(myPressure.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RPM******************

    // Rotational velocity in revolutions per minute. Ranges from 0 to 8031.875
    const char* RPM::ToString(RPM myRPM)
    {
        switch(myRPM.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RPM, BIPOLAR******************

    // Rotational velocity in revolutions per minute. Ranges from -8032 to 8032
    const char* RPMBipolar::ToString(RPMBipolar myRPMBipolar)
    {
        switch(myRPMBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE******************

    // DC voltage. Ranges from 0 to 3212.75 V with 50 mV resolution.
    const char* Voltage::ToString(Voltage myVoltage)
    {
        switch(myVoltage.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE, LOW******************

    // DC voltage. Ranges from 0 to 321.275 V with 5 mV resolution.
    const char* VoltageLow::ToString(VoltageLow myVoltageLow)
    {
        switch(myVoltageLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE, SHORTISH******************

    // DC voltage. Ranges from 0 to 4090 V with 1V resolution.
    const char* VoltageShortish::ToString(VoltageShortish myVoltageShortish)
    {
        switch(myVoltageShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************CURRENT, BIPOLAR******************

    // Current from -32.5 A to 32.5 A with 1 mA resolution.
    const char* CurrentBipolar::ToString(CurrentBipolar myCurrentBipolar)
    {
        switch(myCurrentBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************CURRENT, BIPOLAR, ULTRA HIGH******************

    // Current from -32500 to +32500 Amp (+/-32.5kA) with single-Amp resolution.
    // This is designed for high power applications like Electric charging.
    const char* CurrentBipolarUltraHigh::ToString(CurrentBipolarUltraHigh myCurrentBipolarUltraHigh)
    {
        switch(myCurrentBipolarUltraHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************CURRENT, BIPOLAR, VERY HIGH, SHORTISH******************

    // Current from -8184 to +8184 Amp (+/-8.184kA) with single-Amp resolution.
    // This is designed for high power applications like Electric charging.
    const char* CurrentBipolarVeryHighShortish::ToString(CurrentBipolarVeryHighShortish myCurrentBipolarVeryHighShortish)
    {
        switch(myCurrentBipolarVeryHighShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************FREQUENCY, SHORT******************

    const char* FrequencyShort::ToString(FrequencyShort myFrequencyShort)
    {
        switch(myFrequencyShort.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VELOCITY******************

    // Velocity. The number is signed and if value is unknown then the value will be set to 32768.
    const char* Velocity::ToString(Velocity myVelocity)
    {
        switch(myVelocity.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************HEADING******************

    // Heading.
    const char* Heading::ToString(Heading myHeading)
    {
        switch(myHeading.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************RATE OF TURN******************

    // Rate of turn in degrees per second.
    // The number is signed and if the rate of turn exceeds full scale then the value will saturate to +/-62.58005.
    const char* RateOfTurn::ToString(RateOfTurn myRateOfTurn)
    {
        switch(myRateOfTurn.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************MAXIMUM RATE OF TURN******************

    // Maximum Rate Of Turn in degrees per second.
    // The Maximum Rate Of Turn is limited between 0.25 deg/s and 63.5 deg/s. To have a Maximum Rate of Turn outside these limits use the value Unlimited.
    const char* MaximumRateOfTurn::ToString(MaximumRateOfTurn myMaximumRateOfTurn)
    {
        switch(myMaximumRateOfTurn.BaseValue())
        {
        case Values::Unlimited:
            return "Unlimited";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************MAXIMUM ACCELERATION******************

    // Maximum Acceleration in m/s2. The Maximum Acceleration applies to both acceleration and deceleration of the vessel.
    // The Maximum Acceleration is limited between 0.25 m/s2 and 12.5 m/s2. To have a Maximum Acceleration outside these limits use the value Unlimited.
    // 12.5 m/s2 gives a 0-100 kph time of 2.22 s. A Bugatti Veyron does this in 2.5 s.
    const char* MaximumAcceleration::ToString(MaximumAcceleration myMaximumAcceleration)
    {
        switch(myMaximumAcceleration.BaseValue())
        {
        case Values::Unlimited:
            return "Unlimited";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************LATITUDE DEGREES******************

    // Latitude degrees.
    const char* LatitudeDegrees::ToString(LatitudeDegrees myLatitudeDegrees)
    {
        switch(myLatitudeDegrees.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************LONGITUDE DEGREES******************

    // Longitude degrees.
    const char* LongitudeDegrees::ToString(LongitudeDegrees myLongitudeDegrees)
    {
        switch(myLongitudeDegrees.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************FRACTION OF A DEGREE******************

    // Fraction term for both latitude and longitude.
    const char* FractionOfADegree::ToString(FractionOfADegree myFractionOfADegree)
    {
        switch(myFractionOfADegree.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************LATITUDE******************

    // Latitude in standard J1939 format. From -210.0 deg (SOUTH) to 211.1008122 deg (NORTH).
    const char* Latitude::ToString(Latitude myLatitude)
    {
        switch(myLatitude.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************LONGITUDE******************

    // Longitude in standard J1939 format. From -210.0 deg (WEST) to 211.1008122 deg (EAST).
    const char* Longitude::ToString(Longitude myLongitude)
    {
        switch(myLongitude.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************SATELLITES******************

    // Number of satellites.
    const char* Satellites::ToString(Satellites mySatellites)
    {
        switch(mySatellites.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************HDOP******************

    // Horizontal dilution of precision.
    const char* HDOP::ToString(HDOP myHDOP)
    {
        switch(myHDOP.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************ERROR, DISTANCE******************

    // Represents the Advanced Control loop controller error for Surge and Sway (in mm): -32.767 - +32.767 m.
    // NOTE: Known as 'Error' in bA / MECS - renamed in AVX to avoid a name clash.
    const char* ErrorDistance::ToString(ErrorDistance myErrorDistance)
    {
        switch(myErrorDistance.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
        // case Values::NotFitted: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************ERROR, ANGULAR******************

    // Represents the Advanced Control loop controller error for Yaw (in 0.1 mrad): -3.2767 - +3.2767 rad.
    // NOTE: Known as 'Error' in bA / MECS - renamed in AVX to avoid a name clash.
    const char* ErrorAngular::ToString(ErrorAngular myErrorAngular)
    {
        switch(myErrorAngular.BaseValue())
        {
        case Values::Unknown:
        // case Values::Error: // Duplicate value - can not get the string
        // case Values::NotFitted: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************ALARM CODE******************

    // The unique code of an alarm.
    // This code is globally unique. Any module that sends an alarm of this code has the same type of internal fault.
    const char* AlarmCode::ToString(AlarmCode myAlarmCode)
    {
        // Alarm Code does not have any special values
        (void)myAlarmCode;
        return nullptr;
    }

    //****************ALARM SUBCODE******************

    // The alarm code specific sub code. Provides detail about the fault or alarm.
    const char* AlarmSubcode::ToString(AlarmSubcode myAlarmSubcode)
    {
        // Alarm Subcode does not have any special values
        (void)myAlarmSubcode;
        return nullptr;
    }

    //****************ALARM ORIGIN******************

    // The original source of this alarm.
    // In some situations a module may report a fault that originates from a different module. The alarm generating module may use this
    // field to distinguish between multiple original modules.
    // Note that this field may not correspond to a J1939 address.
    const char* AlarmOrigin::ToString(AlarmOrigin myAlarmOrigin)
    {
        switch(myAlarmOrigin.BaseValue())
        {
        case Values::NotApplicable:
            return "Not Applicable";
        default:
            return nullptr;
        }
    }

    //****************ERROR CODE******************

    // The unique code of the error; identifies the error or fault reason.
    // The encoding of the Error Code is defined by the implementation.
    const char* ErrorCode::ToString(ErrorCode myErrorCode)
    {
        // Error Code does not have any special values
        (void)myErrorCode;
        return nullptr;
    }

    //****************ERROR SUBCODE******************

    // The Error Subcode identifies the location, i.e., the specific component instance to which the error pertains.
    // The encoding of the Error Subcode is defined by the implementation.
    const char* ErrorSubcode::ToString(ErrorSubcode myErrorSubcode)
    {
        // Error Subcode does not have any special values
        (void)myErrorSubcode;
        return nullptr;
    }

    //****************POWER, BIPOLAR******************

    // Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution.
    const char* PowerBipolar::ToString(PowerBipolar myPowerBipolar)
    {
        switch(myPowerBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ENERGY******************

    // Energy from 0 to 65000 kWh with 1 kWh resolution.
    const char* Energy::ToString(Energy myEnergy)
    {
        switch(myEnergy.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ENERGY, SHORTISH******************

    // Energy from 0 to 8000 kWh with 0.5 kWh resolution.
    const char* EnergyShortish::ToString(EnergyShortish myEnergyShortish)
    {
        switch(myEnergyShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************CONTROL STATION******************

    // The control station location.
    const char* ControlStation::ToString(ControlStation myControlStation)
    {
        switch(myControlStation.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************OPERATOR POSITION******************

    // The operator position location within the control station.
    const char* OperatorPosition::ToString(OperatorPosition myOperatorPosition)
    {
        switch(myOperatorPosition.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************CONTROL SET******************

    // The control set instance within the operator position.
    const char* ControlSet::ToString(ControlSet myControlSet)
    {
        switch(myControlSet.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************PROPULSION INVERTER******************

    // The propulsion inverter instance within the electric propulsion line.
    const char* PropulsionInverter::ToString(PropulsionInverter myPropulsionInverter)
    {
        switch(myPropulsionInverter.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************GENSET******************

    // The genset instance within the high voltage power system.
    const char* Genset::ToString(Genset myGenset)
    {
        switch(myGenset.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************BATTERY STRING GROUP******************

    // The battery string group instance within the high voltage electrical system. A string group consists
    // of a DC/DC converter, plus one or more battery strings.
    const char* BatteryStringGroup::ToString(BatteryStringGroup myBatteryStringGroup)
    {
        switch(myBatteryStringGroup.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************BATTERY STRING******************

    // The battery string instance within the high voltage electrical system.
    const char* BatteryString::ToString(BatteryString myBatteryString)
    {
        switch(myBatteryString.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************BATTERY STACK******************

    // The battery stack instance within the battery system. A battery stack consists of one
    // or more modules physically stacked together.
    const char* BatteryStack::ToString(BatteryStack myBatteryStack)
    {
        switch(myBatteryStack.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************ELECTRIC CONVERTER******************

    // Each converter instance is identified by the combination of the Function + Subsystem + Converter fields.
    // Each converter instance within a subsystem is enumerated from 1 to N.
    const char* ElectricConverter::ToString(ElectricConverter myElectricConverter)
    {
        switch(myElectricConverter.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************SHORE CHARGING INLET******************

    // The shore charging inlet instance within the high voltage electrical system.
    const char* ShoreChargingInlet::ToString(ShoreChargingInlet myShoreChargingInlet)
    {
        switch(myShoreChargingInlet.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************HOUSE LOAD******************

    // The house load instance within the high voltage electrical system.
    const char* HouseLoad::ToString(HouseLoad myHouseLoad)
    {
        switch(myHouseLoad.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************COUNT******************

    // Generic count
    const char* Count::ToString(Count myCount)
    {
        switch(myCount.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************RANGE, DISTANCE******************

    // Distance from 0 to 6,550km with 100m resolution.
    const char* RangeDistance::ToString(RangeDistance myRangeDistance)
    {
        switch(myRangeDistance.BaseValue())
        {
        case Values::Unlimited:
            return "Unlimited";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RANGE, TIME******************

    // Time from 0 to 6,550 minutes (~4.5 days) with 6 second (0.1 minute) resolution.
    const char* RangeTime::ToString(RangeTime myRangeTime)
    {
        switch(myRangeTime.BaseValue())
        {
        case Values::Unlimited:
            return "Unlimited";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TORQUE, BIPOLAR******************

    // Power from -32500 to 32500 Newton-metres (+/-32.5kN m) with 1N m resolution.
    const char* TorqueBipolar::ToString(TorqueBipolar myTorqueBipolar)
    {
        switch(myTorqueBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, SHORT******************

    // Time interval from 0 to 250 s with second resolution. Values higher than 250 seconds can be represented by Out of Range High
    const char* TimeIntervalShort::ToString(TimeIntervalShort myTimeIntervalShort)
    {
        switch(myTimeIntervalShort.BaseValue())
        {
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, COARSE******************

    // Time interval from 0 to 7.5 days with 10 second resolution
    const char* TimeIntervalCoarse::ToString(TimeIntervalCoarse myTimeIntervalCoarse)
    {
        switch(myTimeIntervalCoarse.BaseValue())
        {
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }


    bool operator==(const MonitoredTemperature& a, const MonitoredTemperature& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredTemperature& a, const MonitoredTemperature& b)
    {
        return !(a==b);
    }

    bool operator==(const MonitoredTemperatureFine& a, const MonitoredTemperatureFine& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredTemperatureFine& a, const MonitoredTemperatureFine& b)
    {
        return !(a==b);
    }

    bool operator==(const MonitoredPercentageShort& a, const MonitoredPercentageShort& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredPercentageShort& a, const MonitoredPercentageShort& b)
    {
        return !(a==b);
    }

    bool operator==(const MonitoredVoltageShortish& a, const MonitoredVoltageShortish& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredVoltageShortish& a, const MonitoredVoltageShortish& b)
    {
        return !(a==b);
    }

    bool operator==(const MonitoredVoltageLow& a, const MonitoredVoltageLow& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredVoltageLow& a, const MonitoredVoltageLow& b)
    {
        return !(a==b);
    }

    bool operator==(const MonitoredCurrentBipolarVeryHighShortish& a, const MonitoredCurrentBipolarVeryHighShortish& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredCurrentBipolarVeryHighShortish& a, const MonitoredCurrentBipolarVeryHighShortish& b)
    {
        return !(a==b);
    }

    bool operator==(const MonitoredPowerBipolar& a, const MonitoredPowerBipolar& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredPowerBipolar& a, const MonitoredPowerBipolar& b)
    {
        return !(a==b);
    }

    bool operator==(const MonitoredFrequencyShort& a, const MonitoredFrequencyShort& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredFrequencyShort& a, const MonitoredFrequencyShort& b)
    {
        return !(a==b);
    }

    bool operator==(const MonitoredTorqueBipolar& a, const MonitoredTorqueBipolar& b)
    {
        return ( a.Value == b.Value ) && ( a.Status == b.Status );
    }
    bool operator!=(const MonitoredTorqueBipolar& a, const MonitoredTorqueBipolar& b)
    {
        return !(a==b);
    }


    const MonitoredTemperature MonitoredTemperature::NotFitted = { Temperature::Values::NotFitted, MonitoredStatus::OK };
    const MonitoredTemperatureFine MonitoredTemperatureFine::NotFitted = { TemperatureFine::Values::NotFitted, MonitoredStatus::OK };
    const MonitoredPercentageShort MonitoredPercentageShort::NotFitted = { PercentageShort::Values::NotFitted, MonitoredStatus::OK };
    const MonitoredVoltageShortish MonitoredVoltageShortish::NotFitted = { VoltageShortish::Values::NotFitted, MonitoredStatus::OK };
    const MonitoredVoltageLow MonitoredVoltageLow::NotFitted = { VoltageLow::Values::NotFitted, MonitoredStatus::OK };
    const MonitoredCurrentBipolarVeryHighShortish MonitoredCurrentBipolarVeryHighShortish::NotFitted = { CurrentBipolarVeryHighShortish::Values::NotFitted, MonitoredStatus::OK };
    const MonitoredPowerBipolar MonitoredPowerBipolar::NotFitted = { PowerBipolar::Values::NotFitted, MonitoredStatus::OK };
    const MonitoredFrequencyShort MonitoredFrequencyShort::NotFitted = { FrequencyShort::Values::NotFitted, MonitoredStatus::OK };
    const MonitoredTorqueBipolar MonitoredTorqueBipolar::NotFitted = { TorqueBipolar::Values::NotFitted, MonitoredStatus::OK };
}
