/// Protocol level DanfossECSTypes formats definition, version 1.0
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
#include "DanfossECSTypes/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::DanfossECSTypes {

    // Enums

    const char* ToString(V1ConverterStatusFlagID myV1ConverterStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV1ConverterStatusFlagID)
        {
        case V1ConverterStatusFlagID::Running:
            return "Running";
        case V1ConverterStatusFlagID::Tripped:
            return "Tripped";
        case V1ConverterStatusFlagID::LocalControl:
            return "Local Control";
        case V1ConverterStatusFlagID::CANFailure:
            return "CAN Failure";
        default:
            return nullptr;
        }
    }

    V1ConverterStatusFlagID StringTo(const char* pinput, V1ConverterStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Running" ) == 0)
           )
        {
            return V1ConverterStatusFlagID::Running;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return V1ConverterStatusFlagID::Tripped;
        }
        if((strcmp(pinput, "Local Control" ) == 0)
           )
        {
            return V1ConverterStatusFlagID::LocalControl;
        }
        if((strcmp(pinput, "CAN Failure" ) == 0)
           )
        {
            return V1ConverterStatusFlagID::CANFailure;
        }
        return fallback;

    }

    const char* ToString(V1ModuleState myV1ModuleState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV1ModuleState)
        {
        case V1ModuleState::Initializing:
            return "Initializing";
        case V1ModuleState::Offline:
            return "Offline";
        case V1ModuleState::PendingOnline:
            return "Pending Online";
        case V1ModuleState::Online:
            return "Online";
        case V1ModuleState::PendingOffline:
            return "Pending Offline";
        case V1ModuleState::Tripped:
            return "Tripped";
        case V1ModuleState::AppError:
            return "App Error";
        default:
            return nullptr;
        }
    }

    V1ModuleState StringTo(const char* pinput, V1ModuleState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Initializing" ) == 0)
           )
        {
            return V1ModuleState::Initializing;
        }
        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return V1ModuleState::Offline;
        }
        if((strcmp(pinput, "Pending Online" ) == 0)
           )
        {
            return V1ModuleState::PendingOnline;
        }
        if((strcmp(pinput, "Online" ) == 0)
           )
        {
            return V1ModuleState::Online;
        }
        if((strcmp(pinput, "Pending Offline" ) == 0)
           )
        {
            return V1ModuleState::PendingOffline;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return V1ModuleState::Tripped;
        }
        if((strcmp(pinput, "App Error" ) == 0)
           )
        {
            return V1ModuleState::AppError;
        }
        return fallback;

    }

    const char* ToString(InverterFault1FlagID myInverterFault1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myInverterFault1FlagID)
        {
        case InverterFault1FlagID::InverterFault:
            return "Inverter Fault";
        case InverterFault1FlagID::SubSystemInitializationFault:
            return "Sub-System Initialization Fault";
        case InverterFault1FlagID::SubSystemGoToOnlineTimeoutFault:
            return "Sub-System Go To Online Timeout Fault";
        case InverterFault1FlagID::InverterStartTimeoutFault:
            return "Inverter Start Timeout Fault";
        case InverterFault1FlagID::MotorDEndBearingOverTemperatureFault:
            return "Motor D-End Bearing Over-Temperature Fault";
        case InverterFault1FlagID::MotorNEndBearingOverTemperatureFault:
            return "Motor N-End Bearing Over-Temperature Fault";
        default:
            return nullptr;
        }
    }

    InverterFault1FlagID StringTo(const char* pinput, InverterFault1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Inverter Fault" ) == 0)
           )
        {
            return InverterFault1FlagID::InverterFault;
        }
        if((strcmp(pinput, "Sub-System Initialization Fault" ) == 0)
           )
        {
            return InverterFault1FlagID::SubSystemInitializationFault;
        }
        if((strcmp(pinput, "Sub-System Go To Online Timeout Fault" ) == 0)
           )
        {
            return InverterFault1FlagID::SubSystemGoToOnlineTimeoutFault;
        }
        if((strcmp(pinput, "Inverter Start Timeout Fault" ) == 0)
           )
        {
            return InverterFault1FlagID::InverterStartTimeoutFault;
        }
        if((strcmp(pinput, "Motor D-End Bearing Over-Temperature Fault" ) == 0)
           )
        {
            return InverterFault1FlagID::MotorDEndBearingOverTemperatureFault;
        }
        if((strcmp(pinput, "Motor N-End Bearing Over-Temperature Fault" ) == 0)
           )
        {
            return InverterFault1FlagID::MotorNEndBearingOverTemperatureFault;
        }
        return fallback;

    }

    const char* ToString(InverterFault2FlagID myInverterFault2FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myInverterFault2FlagID)
        {
        case InverterFault2FlagID::InverterOverCurrentFaultHW:
            return "Inverter Over-Current Fault HW";
        case InverterFault2FlagID::InverterOverVoltageFaultHW:
            return "Inverter Over-Voltage Fault HW";
        case InverterFault2FlagID::InverterShortCircuitFault:
            return "Inverter Short Circuit Fault";
        case InverterFault2FlagID::InverterIGBTFault:
            return "Inverter IGBT Fault";
        case InverterFault2FlagID::InverterOverTemperatureFault:
            return "Inverter Over-Temperature Fault";
        case InverterFault2FlagID::InverterOverCurrentFaultSW:
            return "Inverter Over-Current Fault SW";
        case InverterFault2FlagID::InverterOverVoltageFaultSW:
            return "Inverter Over-Voltage Fault SW";
        case InverterFault2FlagID::InverterOverSpeedFault:
            return "Inverter Over-Speed Fault";
        case InverterFault2FlagID::InverterOverFrequencyFault:
            return "Inverter Over-Frequency Fault";
        case InverterFault2FlagID::InverterEmergencyStop:
            return "Inverter Emergency Stop";
        case InverterFault2FlagID::InverterSoftwareFault:
            return "Inverter Software Fault";
        case InverterFault2FlagID::MotorWindingOverTemperatureFault:
            return "Motor Winding Over-Temperature Fault";
        case InverterFault2FlagID::InverterDCLinkUnderVoltageFault:
            return "Inverter DC-Link Under-Voltage Fault";
        default:
            return nullptr;
        }
    }

    InverterFault2FlagID StringTo(const char* pinput, InverterFault2FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Inverter Over-Current Fault HW" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterOverCurrentFaultHW;
        }
        if((strcmp(pinput, "Inverter Over-Voltage Fault HW" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterOverVoltageFaultHW;
        }
        if((strcmp(pinput, "Inverter Short Circuit Fault" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterShortCircuitFault;
        }
        if((strcmp(pinput, "Inverter IGBT Fault" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterIGBTFault;
        }
        if((strcmp(pinput, "Inverter Over-Temperature Fault" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterOverTemperatureFault;
        }
        if((strcmp(pinput, "Inverter Over-Current Fault SW" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterOverCurrentFaultSW;
        }
        if((strcmp(pinput, "Inverter Over-Voltage Fault SW" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterOverVoltageFaultSW;
        }
        if((strcmp(pinput, "Inverter Over-Speed Fault" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterOverSpeedFault;
        }
        if((strcmp(pinput, "Inverter Over-Frequency Fault" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterOverFrequencyFault;
        }
        if((strcmp(pinput, "Inverter Emergency Stop" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterEmergencyStop;
        }
        if((strcmp(pinput, "Inverter Software Fault" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterSoftwareFault;
        }
        if((strcmp(pinput, "Motor Winding Over-Temperature Fault" ) == 0)
           )
        {
            return InverterFault2FlagID::MotorWindingOverTemperatureFault;
        }
        if((strcmp(pinput, "Inverter DC-Link Under-Voltage Fault" ) == 0)
           )
        {
            return InverterFault2FlagID::InverterDCLinkUnderVoltageFault;
        }
        return fallback;

    }

    const char* ToString(V1InverterWarningFlagID myV1InverterWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV1InverterWarningFlagID)
        {
        case V1InverterWarningFlagID::MotorWindingOverTemperatureWarning:
            return "Motor Winding Over-Temperature Warning";
        case V1InverterWarningFlagID::InverterOverTemperatureWarning:
            return "Inverter Over-Temperature Warning";
        case V1InverterWarningFlagID::MotorDEndBearingOverTemperatureWarning:
            return "Motor D-End Bearing Over-Temperature Warning";
        case V1InverterWarningFlagID::MotorNEndBearingOverTemperatureWarning:
            return "Motor N-End Bearing Over-Temperature Warning";
        case V1InverterWarningFlagID::InverterCANCommunicationTimeoutWarning:
            return "Inverter CAN Communication Timeout Warning";
        case V1InverterWarningFlagID::InverterPowerLimitedWarning:
            return "Inverter Power Limited Warning";
        default:
            return nullptr;
        }
    }

    V1InverterWarningFlagID StringTo(const char* pinput, V1InverterWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Motor Winding Over-Temperature Warning" ) == 0)
           )
        {
            return V1InverterWarningFlagID::MotorWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "Inverter Over-Temperature Warning" ) == 0)
           )
        {
            return V1InverterWarningFlagID::InverterOverTemperatureWarning;
        }
        if((strcmp(pinput, "Motor D-End Bearing Over-Temperature Warning" ) == 0)
           )
        {
            return V1InverterWarningFlagID::MotorDEndBearingOverTemperatureWarning;
        }
        if((strcmp(pinput, "Motor N-End Bearing Over-Temperature Warning" ) == 0)
           )
        {
            return V1InverterWarningFlagID::MotorNEndBearingOverTemperatureWarning;
        }
        if((strcmp(pinput, "Inverter CAN Communication Timeout Warning" ) == 0)
           )
        {
            return V1InverterWarningFlagID::InverterCANCommunicationTimeoutWarning;
        }
        if((strcmp(pinput, "Inverter Power Limited Warning" ) == 0)
           )
        {
            return V1InverterWarningFlagID::InverterPowerLimitedWarning;
        }
        return fallback;

    }

    const char* ToString(EnergyStorageSystemFaultFlagID myEnergyStorageSystemFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEnergyStorageSystemFaultFlagID)
        {
        case EnergyStorageSystemFaultFlagID::BatteryConverterFault:
            return "Battery Converter Fault";
        case EnergyStorageSystemFaultFlagID::BatteryFault:
            return "Battery Fault";
        case EnergyStorageSystemFaultFlagID::BatterySubsystemInitializationFault:
            return "Battery Subsystem Initialization Fault";
        case EnergyStorageSystemFaultFlagID::BatteryGoToOnlineTimeoutFault:
            return "Battery Go To Online Timeout Fault";
        default:
            return nullptr;
        }
    }

    EnergyStorageSystemFaultFlagID StringTo(const char* pinput, EnergyStorageSystemFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Battery Converter Fault" ) == 0)
           )
        {
            return EnergyStorageSystemFaultFlagID::BatteryConverterFault;
        }
        if((strcmp(pinput, "Battery Fault" ) == 0)
           )
        {
            return EnergyStorageSystemFaultFlagID::BatteryFault;
        }
        if((strcmp(pinput, "Battery Subsystem Initialization Fault" ) == 0)
           )
        {
            return EnergyStorageSystemFaultFlagID::BatterySubsystemInitializationFault;
        }
        if((strcmp(pinput, "Battery Go To Online Timeout Fault" ) == 0)
           )
        {
            return EnergyStorageSystemFaultFlagID::BatteryGoToOnlineTimeoutFault;
        }
        return fallback;

    }

    const char* ToString(EnergyStorageSystemWarningFlagID myEnergyStorageSystemWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEnergyStorageSystemWarningFlagID)
        {
        case EnergyStorageSystemWarningFlagID::BatteryCommunicationTimeoutWarning:
            return "Battery Communication Timeout Warning";
        case EnergyStorageSystemWarningFlagID::BatteryConverterCANCommunicationTimeoutWarning:
            return "Battery Converter CAN Communication Timeout Warning";
        case EnergyStorageSystemWarningFlagID::BatteryFilterCoilPackOverTemperatureWarning:
            return "Battery Filter Coil Pack Over-Temperature Warning";
        case EnergyStorageSystemWarningFlagID::BatteryConverterOverTemperatureWarning:
            return "Battery Converter Over-Temperature Warning";
        case EnergyStorageSystemWarningFlagID::BatteryTemperatureWarning:
            return "Battery Temperature Warning";
        case EnergyStorageSystemWarningFlagID::BatteryOverCurrentWarning:
            return "Battery Over-Current Warning";
        case EnergyStorageSystemWarningFlagID::BatteryOverVoltageWarning:
            return "Battery Over-Voltage Warning";
        default:
            return nullptr;
        }
    }

    EnergyStorageSystemWarningFlagID StringTo(const char* pinput, EnergyStorageSystemWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Battery Communication Timeout Warning" ) == 0)
           )
        {
            return EnergyStorageSystemWarningFlagID::BatteryCommunicationTimeoutWarning;
        }
        if((strcmp(pinput, "Battery Converter CAN Communication Timeout Warning" ) == 0)
           )
        {
            return EnergyStorageSystemWarningFlagID::BatteryConverterCANCommunicationTimeoutWarning;
        }
        if((strcmp(pinput, "Battery Filter Coil Pack Over-Temperature Warning" ) == 0)
           )
        {
            return EnergyStorageSystemWarningFlagID::BatteryFilterCoilPackOverTemperatureWarning;
        }
        if((strcmp(pinput, "Battery Converter Over-Temperature Warning" ) == 0)
           )
        {
            return EnergyStorageSystemWarningFlagID::BatteryConverterOverTemperatureWarning;
        }
        if((strcmp(pinput, "Battery Temperature Warning" ) == 0)
           )
        {
            return EnergyStorageSystemWarningFlagID::BatteryTemperatureWarning;
        }
        if((strcmp(pinput, "Battery Over-Current Warning" ) == 0)
           )
        {
            return EnergyStorageSystemWarningFlagID::BatteryOverCurrentWarning;
        }
        if((strcmp(pinput, "Battery Over-Voltage Warning" ) == 0)
           )
        {
            return EnergyStorageSystemWarningFlagID::BatteryOverVoltageWarning;
        }
        return fallback;

    }

    const char* ToString(DCLinkStatusFlagID myDCLinkStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDCLinkStatusFlagID)
        {
        case DCLinkStatusFlagID::DCLinkUp:
            return "DC-Link Up";
        default:
            return nullptr;
        }
    }

    DCLinkStatusFlagID StringTo(const char* pinput, DCLinkStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "DC-Link Up" ) == 0)
           )
        {
            return DCLinkStatusFlagID::DCLinkUp;
        }
        return fallback;

    }

    const char* ToString(DCLinkWarningFlagID myDCLinkWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDCLinkWarningFlagID)
        {
        case DCLinkWarningFlagID::Warning:
            return "Warning";
        case DCLinkWarningFlagID::InsulationFault:
            return "Insulation Fault";
        default:
            return nullptr;
        }
    }

    DCLinkWarningFlagID StringTo(const char* pinput, DCLinkWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Warning" ) == 0)
           )
        {
            return DCLinkWarningFlagID::Warning;
        }
        if((strcmp(pinput, "Insulation Fault" ) == 0)
           )
        {
            return DCLinkWarningFlagID::InsulationFault;
        }
        return fallback;

    }

    const char* ToString(ModeStatusFlagID myModeStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myModeStatusFlagID)
        {
        case ModeStatusFlagID::Off:
            return "Off";
        case ModeStatusFlagID::DieselElectric:
            return "Diesel-Electric";
        case ModeStatusFlagID::Hybrid:
            return "Hybrid";
        case ModeStatusFlagID::Electric:
            return "Electric";
        case ModeStatusFlagID::ShoreCharging:
            return "Shore-Charging";
        default:
            return nullptr;
        }
    }

    ModeStatusFlagID StringTo(const char* pinput, ModeStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return ModeStatusFlagID::Off;
        }
        if((strcmp(pinput, "Diesel-Electric" ) == 0)
           )
        {
            return ModeStatusFlagID::DieselElectric;
        }
        if((strcmp(pinput, "Hybrid" ) == 0)
           )
        {
            return ModeStatusFlagID::Hybrid;
        }
        if((strcmp(pinput, "Electric" ) == 0)
           )
        {
            return ModeStatusFlagID::Electric;
        }
        if((strcmp(pinput, "Shore-Charging" ) == 0)
           )
        {
            return ModeStatusFlagID::ShoreCharging;
        }
        return fallback;

    }

    const char* ToString(VesselStatus1FlagID myVesselStatus1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVesselStatus1FlagID)
        {
        case VesselStatus1FlagID::ModeTimeout:
            return "Mode Timeout";
        default:
            return nullptr;
        }
    }

    VesselStatus1FlagID StringTo(const char* pinput, VesselStatus1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Mode Timeout" ) == 0)
           )
        {
            return VesselStatus1FlagID::ModeTimeout;
        }
        return fallback;

    }

    const char* ToString(V1ConverterFaultFlagID myV1ConverterFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV1ConverterFaultFlagID)
        {
        case V1ConverterFaultFlagID::ConverterOverCurrentFaultHW:
            return "Converter Over-Current Fault HW";
        case V1ConverterFaultFlagID::ConverterOverVoltageFaultHW:
            return "Converter Over-Voltage Fault HW";
        case V1ConverterFaultFlagID::ConverterShortCircuitFault:
            return "Converter Short Circuit Fault";
        case V1ConverterFaultFlagID::ConverterIGBTFault:
            return "Converter IGBT Fault";
        case V1ConverterFaultFlagID::ConverterOverTemperatureFault:
            return "Converter Over-Temperature Fault";
        case V1ConverterFaultFlagID::ConverterOverCurrentFaultSW:
            return "Converter Over-Current Fault SW";
        case V1ConverterFaultFlagID::ConverterOverVoltageFaultSW:
            return "Converter Over-Voltage Fault SW";
        case V1ConverterFaultFlagID::ConverterEmergencyStop:
            return "Converter Emergency Stop";
        case V1ConverterFaultFlagID::ConverterSoftwareFault:
            return "Converter Software Fault";
        case V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault:
            return "Filter Coil Pack Over-Temperature Fault";
        default:
            return nullptr;
        }
    }

    V1ConverterFaultFlagID StringTo(const char* pinput, V1ConverterFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Converter Over-Current Fault HW" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterOverCurrentFaultHW;
        }
        if((strcmp(pinput, "Converter Over-Voltage Fault HW" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterOverVoltageFaultHW;
        }
        if((strcmp(pinput, "Converter Short Circuit Fault" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterShortCircuitFault;
        }
        if((strcmp(pinput, "Converter IGBT Fault" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterIGBTFault;
        }
        if((strcmp(pinput, "Converter Over-Temperature Fault" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterOverTemperatureFault;
        }
        if((strcmp(pinput, "Converter Over-Current Fault SW" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterOverCurrentFaultSW;
        }
        if((strcmp(pinput, "Converter Over-Voltage Fault SW" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterOverVoltageFaultSW;
        }
        if((strcmp(pinput, "Converter Emergency Stop" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterEmergencyStop;
        }
        if((strcmp(pinput, "Converter Software Fault" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::ConverterSoftwareFault;
        }
        if((strcmp(pinput, "Filter Coil Pack Over-Temperature Fault" ) == 0)
           )
        {
            return V1ConverterFaultFlagID::FilterCoilPackOverTemperatureFault;
        }
        return fallback;

    }

    const char* ToString(PropulsionMode myPropulsionMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPropulsionMode)
        {
        case PropulsionMode::Unknown:
            return "Unknown";
        case PropulsionMode::PropOff:
            return "Prop Off";
        case PropulsionMode::PropPTI:
            return "Prop PTI";
        case PropulsionMode::PropPTO:
            return "Prop PTO";
        case PropulsionMode::PropPTIBoost:
            return "Prop PTI Boost";
        default:
            return nullptr;
        }
    }

    PropulsionMode StringTo(const char* pinput, PropulsionMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return PropulsionMode::Unknown;
        }
        if((strcmp(pinput, "Prop Off" ) == 0)
           )
        {
            return PropulsionMode::PropOff;
        }
        if((strcmp(pinput, "Prop PTI" ) == 0)
           )
        {
            return PropulsionMode::PropPTI;
        }
        if((strcmp(pinput, "Prop PTO" ) == 0)
           )
        {
            return PropulsionMode::PropPTO;
        }
        if((strcmp(pinput, "Prop PTI Boost" ) == 0)
           )
        {
            return PropulsionMode::PropPTIBoost;
        }
        return fallback;

    }

    const char* ToString(AllowedPropulsionModesFlagID myAllowedPropulsionModesFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAllowedPropulsionModesFlagID)
        {
        case AllowedPropulsionModesFlagID::PropOff:
            return "Prop Off";
        case AllowedPropulsionModesFlagID::PropPTI:
            return "Prop PTI";
        case AllowedPropulsionModesFlagID::PropPTO:
            return "Prop PTO";
        case AllowedPropulsionModesFlagID::PropPTIBoost:
            return "Prop PTI Boost";
        default:
            return nullptr;
        }
    }

    AllowedPropulsionModesFlagID StringTo(const char* pinput, AllowedPropulsionModesFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Prop Off" ) == 0)
           )
        {
            return AllowedPropulsionModesFlagID::PropOff;
        }
        if((strcmp(pinput, "Prop PTI" ) == 0)
           )
        {
            return AllowedPropulsionModesFlagID::PropPTI;
        }
        if((strcmp(pinput, "Prop PTO" ) == 0)
           )
        {
            return AllowedPropulsionModesFlagID::PropPTO;
        }
        if((strcmp(pinput, "Prop PTI Boost" ) == 0)
           )
        {
            return AllowedPropulsionModesFlagID::PropPTIBoost;
        }
        return fallback;

    }

    const char* ToString(VesselRequirementsFlagID myVesselRequirementsFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVesselRequirementsFlagID)
        {
        case VesselRequirementsFlagID::CoolingFlowNotOK:
            return "Cooling Flow Not OK";
        case VesselRequirementsFlagID::ReferenceNotAtZero:
            return "Reference Not At Zero";
        case VesselRequirementsFlagID::ACIsolatorsOpen:
            return "AC Isolators Open";
        case VesselRequirementsFlagID::FusesNotOK:
            return "Fuses Not OK";
        default:
            return nullptr;
        }
    }

    VesselRequirementsFlagID StringTo(const char* pinput, VesselRequirementsFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Cooling Flow Not OK" ) == 0)
           )
        {
            return VesselRequirementsFlagID::CoolingFlowNotOK;
        }
        if((strcmp(pinput, "Reference Not At Zero" ) == 0)
           )
        {
            return VesselRequirementsFlagID::ReferenceNotAtZero;
        }
        if((strcmp(pinput, "AC Isolators Open" ) == 0)
           )
        {
            return VesselRequirementsFlagID::ACIsolatorsOpen;
        }
        if((strcmp(pinput, "Fuses Not OK" ) == 0)
           )
        {
            return VesselRequirementsFlagID::FusesNotOK;
        }
        return fallback;

    }

    const char* ToString(PropulsionStateFlagID myPropulsionStateFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPropulsionStateFlagID)
        {
        case PropulsionStateFlagID::PropulsionOff:
            return "Propulsion Off";
        case PropulsionStateFlagID::PropulsionRunning:
            return "Propulsion Running";
        case PropulsionStateFlagID::PropulsionTransitioning:
            return "Propulsion Transitioning";
        case PropulsionStateFlagID::PropulsionFailed:
            return "Propulsion Failed";
        default:
            return nullptr;
        }
    }

    PropulsionStateFlagID StringTo(const char* pinput, PropulsionStateFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Propulsion Off" ) == 0)
           )
        {
            return PropulsionStateFlagID::PropulsionOff;
        }
        if((strcmp(pinput, "Propulsion Running" ) == 0)
           )
        {
            return PropulsionStateFlagID::PropulsionRunning;
        }
        if((strcmp(pinput, "Propulsion Transitioning" ) == 0)
           )
        {
            return PropulsionStateFlagID::PropulsionTransitioning;
        }
        if((strcmp(pinput, "Propulsion Failed" ) == 0)
           )
        {
            return PropulsionStateFlagID::PropulsionFailed;
        }
        return fallback;

    }

    const char* ToString(BatteryConnectionMode myBatteryConnectionMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryConnectionMode)
        {
        case BatteryConnectionMode::Unknown:
            return "Unknown";
        case BatteryConnectionMode::Discharge:
            return "Discharge";
        case BatteryConnectionMode::Charge:
            return "Charge";
        default:
            return nullptr;
        }
    }

    BatteryConnectionMode StringTo(const char* pinput, BatteryConnectionMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return BatteryConnectionMode::Unknown;
        }
        if((strcmp(pinput, "Discharge" ) == 0)
           )
        {
            return BatteryConnectionMode::Discharge;
        }
        if((strcmp(pinput, "Charge" ) == 0)
           )
        {
            return BatteryConnectionMode::Charge;
        }
        return fallback;

    }

    const char* ToString(PowerplantNotificationFlagID myPowerplantNotificationFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPowerplantNotificationFlagID)
        {
        case PowerplantNotificationFlagID::AutomaticGeneratorStartDeactivated:
            return "Automatic Generator Start Deactivated";
        case PowerplantNotificationFlagID::AutomaticGeneratorStartBecauseBatteryIsNotAvailable:
            return "Automatic Generator Start Because Battery Is Not Available";
        case PowerplantNotificationFlagID::AutomaticGeneratorStartBecauseLowBatterySOC:
            return "Automatic Generator Start Because Low Battery SOC";
        default:
            return nullptr;
        }
    }

    PowerplantNotificationFlagID StringTo(const char* pinput, PowerplantNotificationFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Automatic Generator Start Deactivated" ) == 0)
           )
        {
            return PowerplantNotificationFlagID::AutomaticGeneratorStartDeactivated;
        }
        if((strcmp(pinput, "Automatic Generator Start Because Battery Is Not Available" ) == 0)
           )
        {
            return PowerplantNotificationFlagID::AutomaticGeneratorStartBecauseBatteryIsNotAvailable;
        }
        if((strcmp(pinput, "Automatic Generator Start Because Low Battery SOC" ) == 0)
           )
        {
            return PowerplantNotificationFlagID::AutomaticGeneratorStartBecauseLowBatterySOC;
        }
        return fallback;

    }

    const char* ToString(ManualEnableFlagID myManualEnableFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myManualEnableFlagID)
        {
        case ManualEnableFlagID::EnablePowerplant:
            return "Enable Powerplant";
        default:
            return nullptr;
        }
    }

    ManualEnableFlagID StringTo(const char* pinput, ManualEnableFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Enable Powerplant" ) == 0)
           )
        {
            return ManualEnableFlagID::EnablePowerplant;
        }
        return fallback;

    }

    const char* ToString(ManualDisableFlagID myManualDisableFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myManualDisableFlagID)
        {
        case ManualDisableFlagID::DisablePowerplant:
            return "Disable Powerplant";
        default:
            return nullptr;
        }
    }

    ManualDisableFlagID StringTo(const char* pinput, ManualDisableFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Disable Powerplant" ) == 0)
           )
        {
            return ManualDisableFlagID::DisablePowerplant;
        }
        return fallback;

    }

    const char* ToString(FuseStatusFlagID myFuseStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFuseStatusFlagID)
        {
        case FuseStatusFlagID::SBPropInverterFuseStatus:
            return "SB Prop Inverter Fuse Status";
        case FuseStatusFlagID::PSPropInverterFuseStatus:
            return "PS Prop Inverter Fuse Status";
        case FuseStatusFlagID::CoolerFuseStatus:
            return "Cooler Fuse Status";
        case FuseStatusFlagID::BatteryFuseStatus:
            return "Battery Fuse Status";
        default:
            return nullptr;
        }
    }

    FuseStatusFlagID StringTo(const char* pinput, FuseStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "SB Prop Inverter Fuse Status" ) == 0)
           )
        {
            return FuseStatusFlagID::SBPropInverterFuseStatus;
        }
        if((strcmp(pinput, "PS Prop Inverter Fuse Status" ) == 0)
           )
        {
            return FuseStatusFlagID::PSPropInverterFuseStatus;
        }
        if((strcmp(pinput, "Cooler Fuse Status" ) == 0)
           )
        {
            return FuseStatusFlagID::CoolerFuseStatus;
        }
        if((strcmp(pinput, "Battery Fuse Status" ) == 0)
           )
        {
            return FuseStatusFlagID::BatteryFuseStatus;
        }
        return fallback;

    }

    const char* ToString(FuseWarningsFlagID myFuseWarningsFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFuseWarningsFlagID)
        {
        case FuseWarningsFlagID::SBOuterPropInverterFuseNotOK:
            return "SB Outer Prop Inverter Fuse Not OK";
        case FuseWarningsFlagID::PSOuterPropInverterFuseNotOK:
            return "PS Outer Prop Inverter Fuse Not OK";
        case FuseWarningsFlagID::CoolerFuseNotOK:
            return "Cooler Fuse Not OK";
        case FuseWarningsFlagID::BatteryFuseNotOK:
            return "Battery Fuse Not OK";
        default:
            return nullptr;
        }
    }

    FuseWarningsFlagID StringTo(const char* pinput, FuseWarningsFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "SB Outer Prop Inverter Fuse Not OK" ) == 0)
           )
        {
            return FuseWarningsFlagID::SBOuterPropInverterFuseNotOK;
        }
        if((strcmp(pinput, "PS Outer Prop Inverter Fuse Not OK" ) == 0)
           )
        {
            return FuseWarningsFlagID::PSOuterPropInverterFuseNotOK;
        }
        if((strcmp(pinput, "Cooler Fuse Not OK" ) == 0)
           )
        {
            return FuseWarningsFlagID::CoolerFuseNotOK;
        }
        if((strcmp(pinput, "Battery Fuse Not OK" ) == 0)
           )
        {
            return FuseWarningsFlagID::BatteryFuseNotOK;
        }
        return fallback;

    }

    const char* ToString(AlarmStatusFlagID myAlarmStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAlarmStatusFlagID)
        {
        case AlarmStatusFlagID::FaultActive:
            return "Fault Active";
        case AlarmStatusFlagID::NewFaultPulse:
            return "New Fault Pulse";
        case AlarmStatusFlagID::WarningActive:
            return "Warning Active";
        case AlarmStatusFlagID::NewWarningPulse:
            return "New Warning Pulse";
        default:
            return nullptr;
        }
    }

    AlarmStatusFlagID StringTo(const char* pinput, AlarmStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Fault Active" ) == 0)
           )
        {
            return AlarmStatusFlagID::FaultActive;
        }
        if((strcmp(pinput, "New Fault Pulse" ) == 0)
           )
        {
            return AlarmStatusFlagID::NewFaultPulse;
        }
        if((strcmp(pinput, "Warning Active" ) == 0)
           )
        {
            return AlarmStatusFlagID::WarningActive;
        }
        if((strcmp(pinput, "New Warning Pulse" ) == 0)
           )
        {
            return AlarmStatusFlagID::NewWarningPulse;
        }
        return fallback;

    }

    const char* ToString(IOWarningWord1FlagID myIOWarningWord1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myIOWarningWord1FlagID)
        {
        case IOWarningWord1FlagID::IOTerminalError:
            return "IO Terminal Error";
        case IOWarningWord1FlagID::BusBarVoltageSignalInvalid:
            return "Bus Bar Voltage Signal Invalid";
        case IOWarningWord1FlagID::GeneratorEngineRPMFeedbackSignalInvalid:
            return "Generator Engine RPM Feedback Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage0VoltageSignalInvalid:
            return "Energy Storage 0 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage1VoltageSignalInvalid:
            return "Energy Storage 1 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage2VoltageSignalInvalid:
            return "Energy Storage 2 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage3VoltageSignalInvalid:
            return "Energy Storage 3 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage4VoltageSignalInvalid:
            return "Energy Storage 4 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage5VoltageSignalInvalid:
            return "Energy Storage 5 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage6VoltageSignalInvalid:
            return "Energy Storage 6 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage7VoltageSignalInvalid:
            return "Energy Storage 7 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage8VoltageSignalInvalid:
            return "Energy Storage 8 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage9VoltageSignalInvalid:
            return "Energy Storage 9 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage10VoltageSignalInvalid:
            return "Energy Storage 10 Voltage Signal Invalid";
        case IOWarningWord1FlagID::EnergyStorage11VoltageSignalInvalid:
            return "Energy Storage 11 Voltage Signal Invalid";
        case IOWarningWord1FlagID::Diode0CoolingModuleSignalInvalid:
            return "Diode 0 Cooling Module Signal Invalid";
        default:
            return nullptr;
        }
    }

    IOWarningWord1FlagID StringTo(const char* pinput, IOWarningWord1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "IO Terminal Error" ) == 0)
           )
        {
            return IOWarningWord1FlagID::IOTerminalError;
        }
        if((strcmp(pinput, "Bus Bar Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::BusBarVoltageSignalInvalid;
        }
        if((strcmp(pinput, "Generator Engine RPM Feedback Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::GeneratorEngineRPMFeedbackSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 0 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage0VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 1 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage1VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 2 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage2VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 3 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage3VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 4 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage4VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 5 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage5VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 6 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage6VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 7 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage7VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 8 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage8VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 9 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage9VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 10 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage10VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Energy Storage 11 Voltage Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::EnergyStorage11VoltageSignalInvalid;
        }
        if((strcmp(pinput, "Diode 0 Cooling Module Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord1FlagID::Diode0CoolingModuleSignalInvalid;
        }
        return fallback;

    }

    const char* ToString(IOWarningWord2FlagID myIOWarningWord2FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myIOWarningWord2FlagID)
        {
        case IOWarningWord2FlagID::Diode1CoolingModuleSignalInvalid:
            return "Diode 1 Cooling Module Signal Invalid";
        case IOWarningWord2FlagID::Diode2CoolingModuleSignalInvalid:
            return "Diode 2 Cooling Module Signal Invalid";
        case IOWarningWord2FlagID::Diode3CoolingModuleSignalInvalid:
            return "Diode 3 Cooling Module Signal Invalid";
        case IOWarningWord2FlagID::GeneratorDCCurrentSignalInvalid:
            return "Generator DC Current Signal Invalid";
        default:
            return nullptr;
        }
    }

    IOWarningWord2FlagID StringTo(const char* pinput, IOWarningWord2FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Diode 1 Cooling Module Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord2FlagID::Diode1CoolingModuleSignalInvalid;
        }
        if((strcmp(pinput, "Diode 2 Cooling Module Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord2FlagID::Diode2CoolingModuleSignalInvalid;
        }
        if((strcmp(pinput, "Diode 3 Cooling Module Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord2FlagID::Diode3CoolingModuleSignalInvalid;
        }
        if((strcmp(pinput, "Generator DC Current Signal Invalid" ) == 0)
           )
        {
            return IOWarningWord2FlagID::GeneratorDCCurrentSignalInvalid;
        }
        return fallback;

    }

    const char* ToString(ConnectionLostWarningWordFlagID myConnectionLostWarningWordFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myConnectionLostWarningWordFlagID)
        {
        case ConnectionLostWarningWordFlagID::ConnectionToOtherECSLostWarning:
            return "Connection To Other ECS Lost Warning";
        default:
            return nullptr;
        }
    }

    ConnectionLostWarningWordFlagID StringTo(const char* pinput, ConnectionLostWarningWordFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Connection To Other ECS Lost Warning" ) == 0)
           )
        {
            return ConnectionLostWarningWordFlagID::ConnectionToOtherECSLostWarning;
        }
        return fallback;

    }

    const char* ToString(ECSStatusFlagID myECSStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myECSStatusFlagID)
        {
        case ECSStatusFlagID::ECSRedundantPowerSupplyOK:
            return "ECS Redundant Power Supply OK";
        case ECSStatusFlagID::EthernetRingOK:
            return "Ethernet Ring OK";
        case ECSStatusFlagID::HouseInverterBreakerClosed:
            return "House Inverter Breaker Closed";
        case ECSStatusFlagID::CorvusControlACPresent:
            return "Corvus Control AC Present";
        case ECSStatusFlagID::DCLinkBenderDeactivated:
            return "DC-Link Bender Deactivated";
        case ECSStatusFlagID::PropulsionPowerLimitActive:
            return "Propulsion Power Limit Active";
        default:
            return nullptr;
        }
    }

    ECSStatusFlagID StringTo(const char* pinput, ECSStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "ECS Redundant Power Supply OK" ) == 0)
           )
        {
            return ECSStatusFlagID::ECSRedundantPowerSupplyOK;
        }
        if((strcmp(pinput, "Ethernet Ring OK" ) == 0)
           )
        {
            return ECSStatusFlagID::EthernetRingOK;
        }
        if((strcmp(pinput, "House Inverter Breaker Closed" ) == 0)
           )
        {
            return ECSStatusFlagID::HouseInverterBreakerClosed;
        }
        if((strcmp(pinput, "Corvus Control AC Present" ) == 0)
           )
        {
            return ECSStatusFlagID::CorvusControlACPresent;
        }
        if((strcmp(pinput, "DC-Link Bender Deactivated" ) == 0)
           )
        {
            return ECSStatusFlagID::DCLinkBenderDeactivated;
        }
        if((strcmp(pinput, "Propulsion Power Limit Active" ) == 0)
           )
        {
            return ECSStatusFlagID::PropulsionPowerLimitActive;
        }
        return fallback;

    }

    const char* ToString(ECSWarningWord1FlagID myECSWarningWord1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myECSWarningWord1FlagID)
        {
        case ECSWarningWord1FlagID::ECSRedundantPowerSupplyFailure:
            return "ECS Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::ECSEthernetRingFailure:
            return "ECS Ethernet Ring Failure";
        case ECSWarningWord1FlagID::ECSShoreChargingRedundantPowerSupplyFailure:
            return "ECS Shore Charging Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::DCLinkRedundantPowerSupplyFailure:
            return "DC-Link Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::GeneratorInverterRedundantPowerSupplyFailure:
            return "Generator Inverter Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::BatteryConverterGroup0RedundantPowerSupplyFailure:
            return "Battery Converter Group 0 Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::BatteryConverterGroup1RedundantPowerSupplyFailure:
            return "Battery Converter Group 1 Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::HotelInverterRedundantPowerSupplyFailure:
            return "Hotel Inverter Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::Propulsion0InverterRedundantPowerSupplyFailure:
            return "Propulsion 0 Inverter Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::Propulsion1InverterRedundantPowerSupplyFailure:
            return "Propulsion 1 Inverter Redundant Power Supply Failure";
        case ECSWarningWord1FlagID::DCLinkInsulationMonitorAlarm:
            return "DC-Link Insulation Monitor Alarm";
        case ECSWarningWord1FlagID::DCLinkCapacitorPressureAlarm:
            return "DC-Link Capacitor Pressure Alarm";
        case ECSWarningWord1FlagID::DCLinkTemperatureHigh:
            return "DC-Link Temperature High";
        case ECSWarningWord1FlagID::DCLinkTemperatureHighHigh:
            return "DC-Link Temperature High High";
        case ECSWarningWord1FlagID::ECS24VBreakerTripped:
            return "ECS 24V Breaker Tripped";
        case ECSWarningWord1FlagID::DiodeOverTemperature:
            return "Diode Over-Temperature";
        default:
            return nullptr;
        }
    }

    ECSWarningWord1FlagID StringTo(const char* pinput, ECSWarningWord1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "ECS Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::ECSRedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "ECS Ethernet Ring Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::ECSEthernetRingFailure;
        }
        if((strcmp(pinput, "ECS Shore Charging Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::ECSShoreChargingRedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "DC-Link Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::DCLinkRedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "Generator Inverter Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::GeneratorInverterRedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "Battery Converter Group 0 Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::BatteryConverterGroup0RedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "Battery Converter Group 1 Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::BatteryConverterGroup1RedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "Hotel Inverter Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::HotelInverterRedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "Propulsion 0 Inverter Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::Propulsion0InverterRedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "Propulsion 1 Inverter Redundant Power Supply Failure" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::Propulsion1InverterRedundantPowerSupplyFailure;
        }
        if((strcmp(pinput, "DC-Link Insulation Monitor Alarm" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::DCLinkInsulationMonitorAlarm;
        }
        if((strcmp(pinput, "DC-Link Capacitor Pressure Alarm" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::DCLinkCapacitorPressureAlarm;
        }
        if((strcmp(pinput, "DC-Link Temperature High" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::DCLinkTemperatureHigh;
        }
        if((strcmp(pinput, "DC-Link Temperature High High" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::DCLinkTemperatureHighHigh;
        }
        if((strcmp(pinput, "ECS 24V Breaker Tripped" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::ECS24VBreakerTripped;
        }
        if((strcmp(pinput, "Diode Over-Temperature" ) == 0)
           )
        {
            return ECSWarningWord1FlagID::DiodeOverTemperature;
        }
        return fallback;

    }

    const char* ToString(ECSWarningWord2FlagID myECSWarningWord2FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myECSWarningWord2FlagID)
        {
        case ECSWarningWord2FlagID::Propulsion0InverterLocalControlEmergencyStopLineFault:
            return "Propulsion 0 Inverter Local Control Emergency Stop Line Fault";
        case ECSWarningWord2FlagID::Propulsion1InverterLocalControlEmergencyStopLineFault:
            return "Propulsion 1 Inverter Local Control Emergency Stop Line Fault";
        case ECSWarningWord2FlagID::AVXLiveCounter0Timeout:
            return "AVX Live Counter 0 Timeout";
        case ECSWarningWord2FlagID::AVXLiveCounter1Timeout:
            return "AVX Live Counter 1 Timeout";
        default:
            return nullptr;
        }
    }

    ECSWarningWord2FlagID StringTo(const char* pinput, ECSWarningWord2FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Propulsion 0 Inverter Local Control Emergency Stop Line Fault" ) == 0)
           )
        {
            return ECSWarningWord2FlagID::Propulsion0InverterLocalControlEmergencyStopLineFault;
        }
        if((strcmp(pinput, "Propulsion 1 Inverter Local Control Emergency Stop Line Fault" ) == 0)
           )
        {
            return ECSWarningWord2FlagID::Propulsion1InverterLocalControlEmergencyStopLineFault;
        }
        if((strcmp(pinput, "AVX Live Counter 0 Timeout" ) == 0)
           )
        {
            return ECSWarningWord2FlagID::AVXLiveCounter0Timeout;
        }
        if((strcmp(pinput, "AVX Live Counter 1 Timeout" ) == 0)
           )
        {
            return ECSWarningWord2FlagID::AVXLiveCounter1Timeout;
        }
        return fallback;

    }

    const char* ToString(ECSFaultFlagID myECSFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myECSFaultFlagID)
        {
        case ECSFaultFlagID::BatterySpaceGasDetected:
            return "Battery Space Gas Detected";
        case ECSFaultFlagID::DiodeOverTemperature:
            return "Diode Over-Temperature";
        default:
            return nullptr;
        }
    }

    ECSFaultFlagID StringTo(const char* pinput, ECSFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Battery Space Gas Detected" ) == 0)
           )
        {
            return ECSFaultFlagID::BatterySpaceGasDetected;
        }
        if((strcmp(pinput, "Diode Over-Temperature" ) == 0)
           )
        {
            return ECSFaultFlagID::DiodeOverTemperature;
        }
        return fallback;

    }

    const char* ToString(VesselWarningsFlagID myVesselWarningsFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVesselWarningsFlagID)
        {
        case VesselWarningsFlagID::ECSSBOuterMotorDBearingTempInvalid:
            return "ECS SB Outer Motor D-Bearing Temp Invalid";
        case VesselWarningsFlagID::ECSSBOuterMotorNBearingTempInvalid:
            return "ECS SB Outer Motor N-Bearing Temp Invalid";
        case VesselWarningsFlagID::ECSPSOuterMotorDBearingTempInvalid:
            return "ECS PS Outer Motor D-Bearing Temp Invalid";
        case VesselWarningsFlagID::ECSPSOuterMotorNBearingTempInvalid:
            return "ECS PS Outer Motor N-Bearing Temp Invalid";
        case VesselWarningsFlagID::ECS24VSupplyRedundancyFailure:
            return "ECS 24V Supply Redundancy Failure";
        case VesselWarningsFlagID::DCLink24VSupplyRedundancyFailure:
            return "DC-Link 24V Supply Redundancy Failure";
        case VesselWarningsFlagID::SBOuterPropInverter24VSupplyRedundancyFailure:
            return "SB Outer Prop Inverter 24V Supply Redundancy Failure";
        case VesselWarningsFlagID::PSOuterPropInverter24VSupplyRedundancyFailure:
            return "PS Outer Prop Inverter 24V Supply Redundancy Failure";
        case VesselWarningsFlagID::BatteryConverter24VSupplyRedundancyFailure:
            return "Battery Converter 24V Supply Redundancy Failure";
        case VesselWarningsFlagID::DCLinkInsulationAlarm:
            return "DC-Link Insulation Alarm";
        case VesselWarningsFlagID::DCLinkCapacitorOverPressureAlarm:
            return "DC-Link Capacitor Over-Pressure Alarm";
        case VesselWarningsFlagID::ECSDCVoltageMeasurementInvalid:
            return "ECS DC Voltage Measurement Invalid";
        case VesselWarningsFlagID::ECSBatteryVoltageMeasurementInvalid:
            return "ECS Battery Voltage Measurement Invalid";
        case VesselWarningsFlagID::ECSSBOuterPropulsionCoolingNotOK:
            return "ECS SB Outer Propulsion Cooling Not OK";
        case VesselWarningsFlagID::ECSPSOuterPropulsionCoolingNotOK:
            return "ECS PS Outer Propulsion Cooling Not OK";
        case VesselWarningsFlagID::ECSBatteryCoolingNotOK:
            return "ECS Battery Cooling Not OK";
        default:
            return nullptr;
        }
    }

    VesselWarningsFlagID StringTo(const char* pinput, VesselWarningsFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "ECS SB Outer Motor D-Bearing Temp Invalid" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSSBOuterMotorDBearingTempInvalid;
        }
        if((strcmp(pinput, "ECS SB Outer Motor N-Bearing Temp Invalid" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSSBOuterMotorNBearingTempInvalid;
        }
        if((strcmp(pinput, "ECS PS Outer Motor D-Bearing Temp Invalid" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSPSOuterMotorDBearingTempInvalid;
        }
        if((strcmp(pinput, "ECS PS Outer Motor N-Bearing Temp Invalid" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSPSOuterMotorNBearingTempInvalid;
        }
        if((strcmp(pinput, "ECS 24V Supply Redundancy Failure" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECS24VSupplyRedundancyFailure;
        }
        if((strcmp(pinput, "DC-Link 24V Supply Redundancy Failure" ) == 0)
           )
        {
            return VesselWarningsFlagID::DCLink24VSupplyRedundancyFailure;
        }
        if((strcmp(pinput, "SB Outer Prop Inverter 24V Supply Redundancy Failure" ) == 0)
           )
        {
            return VesselWarningsFlagID::SBOuterPropInverter24VSupplyRedundancyFailure;
        }
        if((strcmp(pinput, "PS Outer Prop Inverter 24V Supply Redundancy Failure" ) == 0)
           )
        {
            return VesselWarningsFlagID::PSOuterPropInverter24VSupplyRedundancyFailure;
        }
        if((strcmp(pinput, "Battery Converter 24V Supply Redundancy Failure" ) == 0)
           )
        {
            return VesselWarningsFlagID::BatteryConverter24VSupplyRedundancyFailure;
        }
        if((strcmp(pinput, "DC-Link Insulation Alarm" ) == 0)
           )
        {
            return VesselWarningsFlagID::DCLinkInsulationAlarm;
        }
        if((strcmp(pinput, "DC-Link Capacitor Over-Pressure Alarm" ) == 0)
           )
        {
            return VesselWarningsFlagID::DCLinkCapacitorOverPressureAlarm;
        }
        if((strcmp(pinput, "ECS DC Voltage Measurement Invalid" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSDCVoltageMeasurementInvalid;
        }
        if((strcmp(pinput, "ECS Battery Voltage Measurement Invalid" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSBatteryVoltageMeasurementInvalid;
        }
        if((strcmp(pinput, "ECS SB Outer Propulsion Cooling Not OK" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSSBOuterPropulsionCoolingNotOK;
        }
        if((strcmp(pinput, "ECS PS Outer Propulsion Cooling Not OK" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSPSOuterPropulsionCoolingNotOK;
        }
        if((strcmp(pinput, "ECS Battery Cooling Not OK" ) == 0)
           )
        {
            return VesselWarningsFlagID::ECSBatteryCoolingNotOK;
        }
        return fallback;

    }

    const char* ToString(ACIsolatorStatusFlagID myACIsolatorStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myACIsolatorStatusFlagID)
        {
        case ACIsolatorStatusFlagID::ECSSBOuterPropACIsolatorClosed:
            return "ECS SB Outer Prop AC Isolator Closed";
        case ACIsolatorStatusFlagID::ECSPSOuterPropACIsolatorClosed:
            return "ECS PS Outer Prop AC Isolator Closed";
        default:
            return nullptr;
        }
    }

    ACIsolatorStatusFlagID StringTo(const char* pinput, ACIsolatorStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "ECS SB Outer Prop AC Isolator Closed" ) == 0)
           )
        {
            return ACIsolatorStatusFlagID::ECSSBOuterPropACIsolatorClosed;
        }
        if((strcmp(pinput, "ECS PS Outer Prop AC Isolator Closed" ) == 0)
           )
        {
            return ACIsolatorStatusFlagID::ECSPSOuterPropACIsolatorClosed;
        }
        return fallback;

    }

    const char* ToString(RemoteControlStatus myRemoteControlStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myRemoteControlStatus)
        {
        case RemoteControlStatus::RemoteControlActive:
            return "Remote Control Active";
        case RemoteControlStatus::LocalControlActive:
            return "Local Control Active";
        case RemoteControlStatus::WaitingForRemoteControl:
            return "Waiting For Remote Control";
        case RemoteControlStatus::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    RemoteControlStatus StringTo(const char* pinput, RemoteControlStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Remote Control Active" ) == 0)
           )
        {
            return RemoteControlStatus::RemoteControlActive;
        }
        if((strcmp(pinput, "Local Control Active" ) == 0)
           )
        {
            return RemoteControlStatus::LocalControlActive;
        }
        if((strcmp(pinput, "Waiting For Remote Control" ) == 0)
           )
        {
            return RemoteControlStatus::WaitingForRemoteControl;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return RemoteControlStatus::Invalid;
        }
        return fallback;

    }

    const char* ToString(RCSControlStationStatusFlagID myRCSControlStationStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myRCSControlStationStatusFlagID)
        {
        case RCSControlStationStatusFlagID::ControlStationIsInControl:
            return "Control Station Is In Control";
        case RCSControlStationStatusFlagID::ControlStationIsRequestingControl:
            return "Control Station Is Requesting Control";
        default:
            return nullptr;
        }
    }

    RCSControlStationStatusFlagID StringTo(const char* pinput, RCSControlStationStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Control Station Is In Control" ) == 0)
           )
        {
            return RCSControlStationStatusFlagID::ControlStationIsInControl;
        }
        if((strcmp(pinput, "Control Station Is Requesting Control" ) == 0)
           )
        {
            return RCSControlStationStatusFlagID::ControlStationIsRequestingControl;
        }
        return fallback;

    }

    const char* ToString(StartInterlockedNotificationFlagID myStartInterlockedNotificationFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myStartInterlockedNotificationFlagID)
        {
        case StartInterlockedNotificationFlagID::RCSNotAtZero:
            return "RCS Not At Zero";
        case StartInterlockedNotificationFlagID::ManagerDoesNotAllowStart:
            return "Manager Does Not Allow Start";
        case StartInterlockedNotificationFlagID::SubsystemIsNotReady:
            return "Subsystem Is Not Ready";
        case StartInterlockedNotificationFlagID::SubsystemIsTripped:
            return "Subsystem Is Tripped";
        case StartInterlockedNotificationFlagID::SubsystemIsInLocalControl:
            return "Subsystem Is In Local Control";
        default:
            return nullptr;
        }
    }

    StartInterlockedNotificationFlagID StringTo(const char* pinput, StartInterlockedNotificationFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "RCS Not At Zero" ) == 0)
           )
        {
            return StartInterlockedNotificationFlagID::RCSNotAtZero;
        }
        if((strcmp(pinput, "Manager Does Not Allow Start" ) == 0)
           )
        {
            return StartInterlockedNotificationFlagID::ManagerDoesNotAllowStart;
        }
        if((strcmp(pinput, "Subsystem Is Not Ready" ) == 0)
           )
        {
            return StartInterlockedNotificationFlagID::SubsystemIsNotReady;
        }
        if((strcmp(pinput, "Subsystem Is Tripped" ) == 0)
           )
        {
            return StartInterlockedNotificationFlagID::SubsystemIsTripped;
        }
        if((strcmp(pinput, "Subsystem Is In Local Control" ) == 0)
           )
        {
            return StartInterlockedNotificationFlagID::SubsystemIsInLocalControl;
        }
        return fallback;

    }

    const char* ToString(RCSControlStationNotificationFlagID myRCSControlStationNotificationFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myRCSControlStationNotificationFlagID)
        {
        case RCSControlStationNotificationFlagID::ControlStationRecoveringFromInvalidReference:
            return "Control Station Recovering From Invalid Reference";
        case RCSControlStationNotificationFlagID::ControlStationControlChangeFailed:
            return "Control Station Control Change Failed";
        default:
            return nullptr;
        }
    }

    RCSControlStationNotificationFlagID StringTo(const char* pinput, RCSControlStationNotificationFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Control Station Recovering From Invalid Reference" ) == 0)
           )
        {
            return RCSControlStationNotificationFlagID::ControlStationRecoveringFromInvalidReference;
        }
        if((strcmp(pinput, "Control Station Control Change Failed" ) == 0)
           )
        {
            return RCSControlStationNotificationFlagID::ControlStationControlChangeFailed;
        }
        return fallback;

    }

    const char* ToString(SeriesMode mySeriesMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySeriesMode)
        {
        case SeriesMode::Off:
            return "Off";
        case SeriesMode::DieselElectric:
            return "Diesel-Electric";
        case SeriesMode::Hybrid:
            return "Hybrid";
        case SeriesMode::Electric:
            return "Electric";
        case SeriesMode::ShoreCharging:
            return "Shore-Charging";
        default:
            return nullptr;
        }
    }

    SeriesMode StringTo(const char* pinput, SeriesMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return SeriesMode::Off;
        }
        if((strcmp(pinput, "Diesel-Electric" ) == 0)
           )
        {
            return SeriesMode::DieselElectric;
        }
        if((strcmp(pinput, "Hybrid" ) == 0)
           )
        {
            return SeriesMode::Hybrid;
        }
        if((strcmp(pinput, "Electric" ) == 0)
           )
        {
            return SeriesMode::Electric;
        }
        if((strcmp(pinput, "Shore-Charging" ) == 0)
           )
        {
            return SeriesMode::ShoreCharging;
        }
        return fallback;

    }

    const char* ToString(ModuleManualStatusFlagID myModuleManualStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myModuleManualStatusFlagID)
        {
        case ModuleManualStatusFlagID::ManualControl:
            return "Manual Control";
        default:
            return nullptr;
        }
    }

    ModuleManualStatusFlagID StringTo(const char* pinput, ModuleManualStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Manual Control" ) == 0)
           )
        {
            return ModuleManualStatusFlagID::ManualControl;
        }
        return fallback;

    }

    const char* ToString(GensetModuleState myGensetModuleState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGensetModuleState)
        {
        case GensetModuleState::Offline:
            return "Offline";
        case GensetModuleState::ReadyToStart:
            return "ReadyToStart";
        case GensetModuleState::StartingDiesel:
            return "StartingDiesel";
        case GensetModuleState::StartingInverter:
            return "StartingInverter";
        case GensetModuleState::Online:
            return "Online";
        case GensetModuleState::RampingDownDiesel:
            return "RampingDownDiesel";
        case GensetModuleState::StoppingInverter:
            return "StoppingInverter";
        case GensetModuleState::StoppingDiesel:
            return "StoppingDiesel";
        case GensetModuleState::Tripped:
            return "Tripped";
        case GensetModuleState::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    GensetModuleState StringTo(const char* pinput, GensetModuleState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return GensetModuleState::Offline;
        }
        if((strcmp(pinput, "ReadyToStart" ) == 0)
           )
        {
            return GensetModuleState::ReadyToStart;
        }
        if((strcmp(pinput, "StartingDiesel" ) == 0)
           )
        {
            return GensetModuleState::StartingDiesel;
        }
        if((strcmp(pinput, "StartingInverter" ) == 0)
           )
        {
            return GensetModuleState::StartingInverter;
        }
        if((strcmp(pinput, "Online" ) == 0)
           )
        {
            return GensetModuleState::Online;
        }
        if((strcmp(pinput, "RampingDownDiesel" ) == 0)
           )
        {
            return GensetModuleState::RampingDownDiesel;
        }
        if((strcmp(pinput, "StoppingInverter" ) == 0)
           )
        {
            return GensetModuleState::StoppingInverter;
        }
        if((strcmp(pinput, "StoppingDiesel" ) == 0)
           )
        {
            return GensetModuleState::StoppingDiesel;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return GensetModuleState::Tripped;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return GensetModuleState::Unknown;
        }
        return fallback;

    }

    const char* ToString(PropulsionInverterStatusFlagID myPropulsionInverterStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPropulsionInverterStatusFlagID)
        {
        case PropulsionInverterStatusFlagID::Running:
            return "Running";
        case PropulsionInverterStatusFlagID::Tripped:
            return "Tripped";
        case PropulsionInverterStatusFlagID::DCUnderVoltageLimitActive:
            return "DC Under Voltage Limit Active";
        case PropulsionInverterStatusFlagID::CommunicationOK:
            return "Communication OK";
        case PropulsionInverterStatusFlagID::LocalControl:
            return "Local Control";
        case PropulsionInverterStatusFlagID::FuseOK:
            return "Fuse OK";
        case PropulsionInverterStatusFlagID::MotorStandbyHeaterOn:
            return "Motor Standby Heater On";
        case PropulsionInverterStatusFlagID::ThermalCurrentLimitActive:
            return "Thermal Current Limit Active";
        case PropulsionInverterStatusFlagID::RemoteControl:
            return "Remote Control";
        default:
            return nullptr;
        }
    }

    PropulsionInverterStatusFlagID StringTo(const char* pinput, PropulsionInverterStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Running" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::Running;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::Tripped;
        }
        if((strcmp(pinput, "DC Under Voltage Limit Active" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::DCUnderVoltageLimitActive;
        }
        if((strcmp(pinput, "Communication OK" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::CommunicationOK;
        }
        if((strcmp(pinput, "Local Control" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::LocalControl;
        }
        if((strcmp(pinput, "Fuse OK" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::FuseOK;
        }
        if((strcmp(pinput, "Motor Standby Heater On" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::MotorStandbyHeaterOn;
        }
        if((strcmp(pinput, "Thermal Current Limit Active" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::ThermalCurrentLimitActive;
        }
        if((strcmp(pinput, "Remote Control" ) == 0)
           )
        {
            return PropulsionInverterStatusFlagID::RemoteControl;
        }
        return fallback;

    }

    const char* ToString(GensetInverterStatusFlagID myGensetInverterStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGensetInverterStatusFlagID)
        {
        case GensetInverterStatusFlagID::Running:
            return "Running";
        case GensetInverterStatusFlagID::Tripped:
            return "Tripped";
        case GensetInverterStatusFlagID::CommunicationOK:
            return "Communication OK";
        case GensetInverterStatusFlagID::LocalControl:
            return "Local Control";
        case GensetInverterStatusFlagID::FuseOK:
            return "Fuse OK";
        case GensetInverterStatusFlagID::GeneratorStandbyHeaterOn:
            return "Generator Standby Heater On";
        case GensetInverterStatusFlagID::ThermalCurrentLimitActive:
            return "Thermal Current Limit Active";
        default:
            return nullptr;
        }
    }

    GensetInverterStatusFlagID StringTo(const char* pinput, GensetInverterStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Running" ) == 0)
           )
        {
            return GensetInverterStatusFlagID::Running;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return GensetInverterStatusFlagID::Tripped;
        }
        if((strcmp(pinput, "Communication OK" ) == 0)
           )
        {
            return GensetInverterStatusFlagID::CommunicationOK;
        }
        if((strcmp(pinput, "Local Control" ) == 0)
           )
        {
            return GensetInverterStatusFlagID::LocalControl;
        }
        if((strcmp(pinput, "Fuse OK" ) == 0)
           )
        {
            return GensetInverterStatusFlagID::FuseOK;
        }
        if((strcmp(pinput, "Generator Standby Heater On" ) == 0)
           )
        {
            return GensetInverterStatusFlagID::GeneratorStandbyHeaterOn;
        }
        if((strcmp(pinput, "Thermal Current Limit Active" ) == 0)
           )
        {
            return GensetInverterStatusFlagID::ThermalCurrentLimitActive;
        }
        return fallback;

    }

    const char* ToString(HouseInverterStatusFlagID myHouseInverterStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHouseInverterStatusFlagID)
        {
        case HouseInverterStatusFlagID::Running:
            return "Running";
        case HouseInverterStatusFlagID::Tripped:
            return "Tripped";
        case HouseInverterStatusFlagID::CommunicationOK:
            return "Communication OK";
        case HouseInverterStatusFlagID::LocalControl:
            return "Local Control";
        case HouseInverterStatusFlagID::FuseOK:
            return "Fuse OK";
        case HouseInverterStatusFlagID::TransformerStandbyHeaterOn:
            return "Transformer Standby Heater On";
        case HouseInverterStatusFlagID::DCVoltageAtRef:
            return "DC Voltage At Ref";
        default:
            return nullptr;
        }
    }

    HouseInverterStatusFlagID StringTo(const char* pinput, HouseInverterStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Running" ) == 0)
           )
        {
            return HouseInverterStatusFlagID::Running;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return HouseInverterStatusFlagID::Tripped;
        }
        if((strcmp(pinput, "Communication OK" ) == 0)
           )
        {
            return HouseInverterStatusFlagID::CommunicationOK;
        }
        if((strcmp(pinput, "Local Control" ) == 0)
           )
        {
            return HouseInverterStatusFlagID::LocalControl;
        }
        if((strcmp(pinput, "Fuse OK" ) == 0)
           )
        {
            return HouseInverterStatusFlagID::FuseOK;
        }
        if((strcmp(pinput, "Transformer Standby Heater On" ) == 0)
           )
        {
            return HouseInverterStatusFlagID::TransformerStandbyHeaterOn;
        }
        if((strcmp(pinput, "DC Voltage At Ref" ) == 0)
           )
        {
            return HouseInverterStatusFlagID::DCVoltageAtRef;
        }
        return fallback;

    }

    const char* ToString(V2InverterStatus1FlagID myV2InverterStatus1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2InverterStatus1FlagID)
        {
        case V2InverterStatus1FlagID::LocalPanelCommunicationOK:
            return "Local Panel Communication OK";
        default:
            return nullptr;
        }
    }

    V2InverterStatus1FlagID StringTo(const char* pinput, V2InverterStatus1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Local Panel Communication OK" ) == 0)
           )
        {
            return V2InverterStatus1FlagID::LocalPanelCommunicationOK;
        }
        return fallback;

    }

    const char* ToString(V2ElectricMachineInverterFaultFlagID myV2ElectricMachineInverterFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2ElectricMachineInverterFaultFlagID)
        {
        case V2ElectricMachineInverterFaultFlagID::ACOverCurrent:
            return "AC Over Current";
        case V2ElectricMachineInverterFaultFlagID::DCOverVoltage:
            return "DC Over Voltage";
        case V2ElectricMachineInverterFaultFlagID::DCUnderVoltage:
            return "DC Under Voltage";
        case V2ElectricMachineInverterFaultFlagID::OverTemperature:
            return "Over Temperature";
        case V2ElectricMachineInverterFaultFlagID::EmergencyStop:
            return "Emergency Stop";
        case V2ElectricMachineInverterFaultFlagID::OverSpeed:
            return "Over Speed";
        case V2ElectricMachineInverterFaultFlagID::OverFrequency:
            return "Over Frequency";
        case V2ElectricMachineInverterFaultFlagID::ShortCircuit:
            return "Short Circuit";
        case V2ElectricMachineInverterFaultFlagID::HardwareFault:
            return "Hardware Fault";
        case V2ElectricMachineInverterFaultFlagID::FirmwareFault:
            return "Firmware Fault";
        case V2ElectricMachineInverterFaultFlagID::ResolverError:
            return "Resolver Error";
        case V2ElectricMachineInverterFaultFlagID::EarthFault:
            return "Earth Fault";
        case V2ElectricMachineInverterFaultFlagID::PhaseLoss:
            return "Phase Loss";
        case V2ElectricMachineInverterFaultFlagID::StartTimeout:
            return "Start Timeout";
        case V2ElectricMachineInverterFaultFlagID::FuseNotOK:
            return "Fuse Not OK";
        default:
            return nullptr;
        }
    }

    V2ElectricMachineInverterFaultFlagID StringTo(const char* pinput, V2ElectricMachineInverterFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "AC Over Current" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::ACOverCurrent;
        }
        if((strcmp(pinput, "DC Over Voltage" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::DCOverVoltage;
        }
        if((strcmp(pinput, "DC Under Voltage" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::DCUnderVoltage;
        }
        if((strcmp(pinput, "Over Temperature" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::OverTemperature;
        }
        if((strcmp(pinput, "Emergency Stop" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::EmergencyStop;
        }
        if((strcmp(pinput, "Over Speed" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::OverSpeed;
        }
        if((strcmp(pinput, "Over Frequency" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::OverFrequency;
        }
        if((strcmp(pinput, "Short Circuit" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::ShortCircuit;
        }
        if((strcmp(pinput, "Hardware Fault" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::HardwareFault;
        }
        if((strcmp(pinput, "Firmware Fault" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::FirmwareFault;
        }
        if((strcmp(pinput, "Resolver Error" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::ResolverError;
        }
        if((strcmp(pinput, "Earth Fault" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::EarthFault;
        }
        if((strcmp(pinput, "Phase Loss" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::PhaseLoss;
        }
        if((strcmp(pinput, "Start Timeout" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::StartTimeout;
        }
        if((strcmp(pinput, "Fuse Not OK" ) == 0)
           )
        {
            return V2ElectricMachineInverterFaultFlagID::FuseNotOK;
        }
        return fallback;

    }

    const char* ToString(V2HouseLoadInverterFault1FlagID myV2HouseLoadInverterFault1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2HouseLoadInverterFault1FlagID)
        {
        case V2HouseLoadInverterFault1FlagID::ACOverCurrent:
            return "AC Over Current";
        case V2HouseLoadInverterFault1FlagID::DCOverVoltage:
            return "DC Over Voltage";
        case V2HouseLoadInverterFault1FlagID::DCUnderVoltage:
            return "DC Under Voltage";
        case V2HouseLoadInverterFault1FlagID::OverTemperature:
            return "Over Temperature";
        case V2HouseLoadInverterFault1FlagID::EmergencyStop:
            return "Emergency Stop";
        case V2HouseLoadInverterFault1FlagID::UnderFrequency:
            return "Under Frequency";
        case V2HouseLoadInverterFault1FlagID::OverFrequency:
            return "Over Frequency";
        case V2HouseLoadInverterFault1FlagID::ShortCircuit:
            return "Short Circuit";
        case V2HouseLoadInverterFault1FlagID::HardwareFault:
            return "Hardware Fault";
        case V2HouseLoadInverterFault1FlagID::FirmwareFault:
            return "Firmware Fault";
        case V2HouseLoadInverterFault1FlagID::IGBTFault:
            return "IGBT Fault";
        case V2HouseLoadInverterFault1FlagID::StartTimeout:
            return "Start Timeout";
        case V2HouseLoadInverterFault1FlagID::FuseNotOK:
            return "Fuse Not OK";
        default:
            return nullptr;
        }
    }

    V2HouseLoadInverterFault1FlagID StringTo(const char* pinput, V2HouseLoadInverterFault1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "AC Over Current" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::ACOverCurrent;
        }
        if((strcmp(pinput, "DC Over Voltage" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::DCOverVoltage;
        }
        if((strcmp(pinput, "DC Under Voltage" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::DCUnderVoltage;
        }
        if((strcmp(pinput, "Over Temperature" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::OverTemperature;
        }
        if((strcmp(pinput, "Emergency Stop" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::EmergencyStop;
        }
        if((strcmp(pinput, "Under Frequency" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::UnderFrequency;
        }
        if((strcmp(pinput, "Over Frequency" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::OverFrequency;
        }
        if((strcmp(pinput, "Short Circuit" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::ShortCircuit;
        }
        if((strcmp(pinput, "Hardware Fault" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::HardwareFault;
        }
        if((strcmp(pinput, "Firmware Fault" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::FirmwareFault;
        }
        if((strcmp(pinput, "IGBT Fault" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::IGBTFault;
        }
        if((strcmp(pinput, "Start Timeout" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::StartTimeout;
        }
        if((strcmp(pinput, "Fuse Not OK" ) == 0)
           )
        {
            return V2HouseLoadInverterFault1FlagID::FuseNotOK;
        }
        return fallback;

    }

    const char* ToString(V2HouseLoadInverterFault2FlagID myV2HouseLoadInverterFault2FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2HouseLoadInverterFault2FlagID)
        {
        case V2HouseLoadInverterFault2FlagID::SwitchTouGridControlFailed:
            return "Switch To uGrid Control Failed";
        default:
            return nullptr;
        }
    }

    V2HouseLoadInverterFault2FlagID StringTo(const char* pinput, V2HouseLoadInverterFault2FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Switch To uGrid Control Failed" ) == 0)
           )
        {
            return V2HouseLoadInverterFault2FlagID::SwitchTouGridControlFailed;
        }
        return fallback;

    }

    const char* ToString(V2InverterWarning1FlagID myV2InverterWarning1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2InverterWarning1FlagID)
        {
        case V2InverterWarning1FlagID::CommunicationTimeout:
            return "Communication Timeout";
        case V2InverterWarning1FlagID::JunctionOverTemperature:
            return "Junction Over Temperature";
        case V2InverterWarning1FlagID::BasePlateOverTemperature:
            return "Base Plate Over Temperature";
        case V2InverterWarning1FlagID::Derating:
            return "Derating";
        default:
            return nullptr;
        }
    }

    V2InverterWarning1FlagID StringTo(const char* pinput, V2InverterWarning1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Communication Timeout" ) == 0)
           )
        {
            return V2InverterWarning1FlagID::CommunicationTimeout;
        }
        if((strcmp(pinput, "Junction Over Temperature" ) == 0)
           )
        {
            return V2InverterWarning1FlagID::JunctionOverTemperature;
        }
        if((strcmp(pinput, "Base Plate Over Temperature" ) == 0)
           )
        {
            return V2InverterWarning1FlagID::BasePlateOverTemperature;
        }
        if((strcmp(pinput, "Derating" ) == 0)
           )
        {
            return V2InverterWarning1FlagID::Derating;
        }
        return fallback;

    }

    const char* ToString(V2InverterWarning2FlagID myV2InverterWarning2FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2InverterWarning2FlagID)
        {
        case V2InverterWarning2FlagID::LocalPanelCommunicationTimeout:
            return "Local Panel Communication Timeout";
        default:
            return nullptr;
        }
    }

    V2InverterWarning2FlagID StringTo(const char* pinput, V2InverterWarning2FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Local Panel Communication Timeout" ) == 0)
           )
        {
            return V2InverterWarning2FlagID::LocalPanelCommunicationTimeout;
        }
        return fallback;

    }

    const char* ToString(EngineStatusFlagID myEngineStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEngineStatusFlagID)
        {
        case EngineStatusFlagID::ReadyToLoad:
            return "Ready To Load";
        case EngineStatusFlagID::RemoteControl:
            return "Remote Control";
        case EngineStatusFlagID::EmergencyStop:
            return "Emergency Stop";
        default:
            return nullptr;
        }
    }

    EngineStatusFlagID StringTo(const char* pinput, EngineStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Ready To Load" ) == 0)
           )
        {
            return EngineStatusFlagID::ReadyToLoad;
        }
        if((strcmp(pinput, "Remote Control" ) == 0)
           )
        {
            return EngineStatusFlagID::RemoteControl;
        }
        if((strcmp(pinput, "Emergency Stop" ) == 0)
           )
        {
            return EngineStatusFlagID::EmergencyStop;
        }
        return fallback;

    }

    const char* ToString(EngineFaultFlagID myEngineFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEngineFaultFlagID)
        {
        case EngineFaultFlagID::ECUTripped:
            return "ECU Tripped";
        case EngineFaultFlagID::ReadyToLoadLost:
            return "Ready To Load Lost";
        case EngineFaultFlagID::StartTimeout:
            return "Start Timeout";
        case EngineFaultFlagID::EmergencyStop:
            return "Emergency Stop";
        case EngineFaultFlagID::NotFollowingReference:
            return "Not Following Reference";
        default:
            return nullptr;
        }
    }

    EngineFaultFlagID StringTo(const char* pinput, EngineFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "ECU Tripped" ) == 0)
           )
        {
            return EngineFaultFlagID::ECUTripped;
        }
        if((strcmp(pinput, "Ready To Load Lost" ) == 0)
           )
        {
            return EngineFaultFlagID::ReadyToLoadLost;
        }
        if((strcmp(pinput, "Start Timeout" ) == 0)
           )
        {
            return EngineFaultFlagID::StartTimeout;
        }
        if((strcmp(pinput, "Emergency Stop" ) == 0)
           )
        {
            return EngineFaultFlagID::EmergencyStop;
        }
        if((strcmp(pinput, "Not Following Reference" ) == 0)
           )
        {
            return EngineFaultFlagID::NotFollowingReference;
        }
        return fallback;

    }

    const char* ToString(EngineWarningFlagID myEngineWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEngineWarningFlagID)
        {
        case EngineWarningFlagID::NotFollowingReference:
            return "Not Following Reference";
        case EngineWarningFlagID::ReadyToLoadDropped:
            return "Ready To Load Dropped";
        default:
            return nullptr;
        }
    }

    EngineWarningFlagID StringTo(const char* pinput, EngineWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Not Following Reference" ) == 0)
           )
        {
            return EngineWarningFlagID::NotFollowingReference;
        }
        if((strcmp(pinput, "Ready To Load Dropped" ) == 0)
           )
        {
            return EngineWarningFlagID::ReadyToLoadDropped;
        }
        return fallback;

    }

    const char* ToString(GensetFaultFlagID myGensetFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGensetFaultFlagID)
        {
        case GensetFaultFlagID::UWindingOverTemperatureFault:
            return "U Winding Over Temperature Fault";
        case GensetFaultFlagID::VWindingOverTemperatureFault:
            return "V Winding Over Temperature Fault";
        case GensetFaultFlagID::WWindingOverTemperatureFault:
            return "W Winding Over Temperature Fault";
        default:
            return nullptr;
        }
    }

    GensetFaultFlagID StringTo(const char* pinput, GensetFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "U Winding Over Temperature Fault" ) == 0)
           )
        {
            return GensetFaultFlagID::UWindingOverTemperatureFault;
        }
        if((strcmp(pinput, "V Winding Over Temperature Fault" ) == 0)
           )
        {
            return GensetFaultFlagID::VWindingOverTemperatureFault;
        }
        if((strcmp(pinput, "W Winding Over Temperature Fault" ) == 0)
           )
        {
            return GensetFaultFlagID::WWindingOverTemperatureFault;
        }
        return fallback;

    }

    const char* ToString(MotorFaultFlagID myMotorFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myMotorFaultFlagID)
        {
        case MotorFaultFlagID::DEndBearingOverTemperatureFault:
            return "D-End Bearing Over Temperature Fault";
        case MotorFaultFlagID::NEndBearingOverTemperatureFault:
            return "N-End Bearing Over Temperature Fault";
        case MotorFaultFlagID::UWindingOverTemperatureFault:
            return "U Winding Over Temperature Fault";
        case MotorFaultFlagID::VWindingOverTemperatureFault:
            return "V Winding Over Temperature Fault";
        case MotorFaultFlagID::WWindingOverTemperatureFault:
            return "W Winding Over Temperature Fault";
        default:
            return nullptr;
        }
    }

    MotorFaultFlagID StringTo(const char* pinput, MotorFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "D-End Bearing Over Temperature Fault" ) == 0)
           )
        {
            return MotorFaultFlagID::DEndBearingOverTemperatureFault;
        }
        if((strcmp(pinput, "N-End Bearing Over Temperature Fault" ) == 0)
           )
        {
            return MotorFaultFlagID::NEndBearingOverTemperatureFault;
        }
        if((strcmp(pinput, "U Winding Over Temperature Fault" ) == 0)
           )
        {
            return MotorFaultFlagID::UWindingOverTemperatureFault;
        }
        if((strcmp(pinput, "V Winding Over Temperature Fault" ) == 0)
           )
        {
            return MotorFaultFlagID::VWindingOverTemperatureFault;
        }
        if((strcmp(pinput, "W Winding Over Temperature Fault" ) == 0)
           )
        {
            return MotorFaultFlagID::WWindingOverTemperatureFault;
        }
        return fallback;

    }

    const char* ToString(TransformerFaultFlagID myTransformerFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTransformerFaultFlagID)
        {
        case TransformerFaultFlagID::FilterOverTemperatureFault:
            return "Filter Over Temperature Fault";
        case TransformerFaultFlagID::UWindingOverTemperatureFault:
            return "U Winding Over Temperature Fault";
        case TransformerFaultFlagID::VWindingOverTemperatureFault:
            return "V Winding Over Temperature Fault";
        case TransformerFaultFlagID::WWindingOverTemperatureFault:
            return "W Winding Over Temperature Fault";
        default:
            return nullptr;
        }
    }

    TransformerFaultFlagID StringTo(const char* pinput, TransformerFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Filter Over Temperature Fault" ) == 0)
           )
        {
            return TransformerFaultFlagID::FilterOverTemperatureFault;
        }
        if((strcmp(pinput, "U Winding Over Temperature Fault" ) == 0)
           )
        {
            return TransformerFaultFlagID::UWindingOverTemperatureFault;
        }
        if((strcmp(pinput, "V Winding Over Temperature Fault" ) == 0)
           )
        {
            return TransformerFaultFlagID::VWindingOverTemperatureFault;
        }
        if((strcmp(pinput, "W Winding Over Temperature Fault" ) == 0)
           )
        {
            return TransformerFaultFlagID::WWindingOverTemperatureFault;
        }
        return fallback;

    }

    const char* ToString(MotorWarningFlagID myMotorWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myMotorWarningFlagID)
        {
        case MotorWarningFlagID::DEndBearingOverTemperatureWarning:
            return "D-End Bearing Over Temperature Warning";
        case MotorWarningFlagID::NEndBearingOverTemperatureWarning:
            return "N-End Bearing Over Temperature Warning";
        case MotorWarningFlagID::UWindingOverTemperatureWarning:
            return "U Winding Over Temperature Warning";
        case MotorWarningFlagID::VWindingOverTemperatureWarning:
            return "V Winding Over Temperature Warning";
        case MotorWarningFlagID::WWindingOverTemperatureWarning:
            return "W Winding Over Temperature Warning";
        case MotorWarningFlagID::DEndBearingPt100Invalid:
            return "D-End Bearing Pt100 Invalid";
        case MotorWarningFlagID::NEndBearingPt100Invalid:
            return "N-End Bearing Pt100 Invalid";
        case MotorWarningFlagID::UWindingPt100Invalid:
            return "U Winding Pt100 Invalid";
        case MotorWarningFlagID::VWindingPt100Invalid:
            return "V Winding Pt100 Invalid";
        case MotorWarningFlagID::WWindingPt100Invalid:
            return "W Winding Pt100 Invalid";
        default:
            return nullptr;
        }
    }

    MotorWarningFlagID StringTo(const char* pinput, MotorWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "D-End Bearing Over Temperature Warning" ) == 0)
           )
        {
            return MotorWarningFlagID::DEndBearingOverTemperatureWarning;
        }
        if((strcmp(pinput, "N-End Bearing Over Temperature Warning" ) == 0)
           )
        {
            return MotorWarningFlagID::NEndBearingOverTemperatureWarning;
        }
        if((strcmp(pinput, "U Winding Over Temperature Warning" ) == 0)
           )
        {
            return MotorWarningFlagID::UWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "V Winding Over Temperature Warning" ) == 0)
           )
        {
            return MotorWarningFlagID::VWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "W Winding Over Temperature Warning" ) == 0)
           )
        {
            return MotorWarningFlagID::WWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "D-End Bearing Pt100 Invalid" ) == 0)
           )
        {
            return MotorWarningFlagID::DEndBearingPt100Invalid;
        }
        if((strcmp(pinput, "N-End Bearing Pt100 Invalid" ) == 0)
           )
        {
            return MotorWarningFlagID::NEndBearingPt100Invalid;
        }
        if((strcmp(pinput, "U Winding Pt100 Invalid" ) == 0)
           )
        {
            return MotorWarningFlagID::UWindingPt100Invalid;
        }
        if((strcmp(pinput, "V Winding Pt100 Invalid" ) == 0)
           )
        {
            return MotorWarningFlagID::VWindingPt100Invalid;
        }
        if((strcmp(pinput, "W Winding Pt100 Invalid" ) == 0)
           )
        {
            return MotorWarningFlagID::WWindingPt100Invalid;
        }
        return fallback;

    }

    const char* ToString(GensetWarningFlagID myGensetWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGensetWarningFlagID)
        {
        case GensetWarningFlagID::UWindingOverTemperatureWarning:
            return "U Winding Over Temperature Warning";
        case GensetWarningFlagID::VWindingOverTemperatureWarning:
            return "V Winding Over Temperature Warning";
        case GensetWarningFlagID::WWindingOverTemperatureWarning:
            return "W Winding Over Temperature Warning";
        case GensetWarningFlagID::UWindingPt100Invalid:
            return "U Winding Pt100 Invalid";
        case GensetWarningFlagID::VWindingPt100Invalid:
            return "V Winding Pt100 Invalid";
        case GensetWarningFlagID::WWindingPt100Invalid:
            return "W Winding Pt100 Invalid";
        default:
            return nullptr;
        }
    }

    GensetWarningFlagID StringTo(const char* pinput, GensetWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "U Winding Over Temperature Warning" ) == 0)
           )
        {
            return GensetWarningFlagID::UWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "V Winding Over Temperature Warning" ) == 0)
           )
        {
            return GensetWarningFlagID::VWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "W Winding Over Temperature Warning" ) == 0)
           )
        {
            return GensetWarningFlagID::WWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "U Winding Pt100 Invalid" ) == 0)
           )
        {
            return GensetWarningFlagID::UWindingPt100Invalid;
        }
        if((strcmp(pinput, "V Winding Pt100 Invalid" ) == 0)
           )
        {
            return GensetWarningFlagID::VWindingPt100Invalid;
        }
        if((strcmp(pinput, "W Winding Pt100 Invalid" ) == 0)
           )
        {
            return GensetWarningFlagID::WWindingPt100Invalid;
        }
        return fallback;

    }

    const char* ToString(TransformerWarningFlagID myTransformerWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTransformerWarningFlagID)
        {
        case TransformerWarningFlagID::FilterOverTemperatureWarning:
            return "Filter Over Temperature Warning";
        case TransformerWarningFlagID::UWindingOverTemperatureWarning:
            return "U Winding Over Temperature Warning";
        case TransformerWarningFlagID::VWindingOverTemperatureWarning:
            return "V Winding Over Temperature Warning";
        case TransformerWarningFlagID::WWindingOverTemperatureWarning:
            return "W Winding Over Temperature Warning";
        case TransformerWarningFlagID::FilterPt100Invalid:
            return "Filter Pt100 Invalid";
        case TransformerWarningFlagID::UWindingPt100Invalid:
            return "U Winding Pt100 Invalid";
        case TransformerWarningFlagID::VWindingPt100Invalid:
            return "V Winding Pt100 Invalid";
        case TransformerWarningFlagID::WWindingPt100Invalid:
            return "W Winding Pt100 Invalid";
        default:
            return nullptr;
        }
    }

    TransformerWarningFlagID StringTo(const char* pinput, TransformerWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Filter Over Temperature Warning" ) == 0)
           )
        {
            return TransformerWarningFlagID::FilterOverTemperatureWarning;
        }
        if((strcmp(pinput, "U Winding Over Temperature Warning" ) == 0)
           )
        {
            return TransformerWarningFlagID::UWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "V Winding Over Temperature Warning" ) == 0)
           )
        {
            return TransformerWarningFlagID::VWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "W Winding Over Temperature Warning" ) == 0)
           )
        {
            return TransformerWarningFlagID::WWindingOverTemperatureWarning;
        }
        if((strcmp(pinput, "Filter Pt100 Invalid" ) == 0)
           )
        {
            return TransformerWarningFlagID::FilterPt100Invalid;
        }
        if((strcmp(pinput, "U Winding Pt100 Invalid" ) == 0)
           )
        {
            return TransformerWarningFlagID::UWindingPt100Invalid;
        }
        if((strcmp(pinput, "V Winding Pt100 Invalid" ) == 0)
           )
        {
            return TransformerWarningFlagID::VWindingPt100Invalid;
        }
        if((strcmp(pinput, "W Winding Pt100 Invalid" ) == 0)
           )
        {
            return TransformerWarningFlagID::WWindingPt100Invalid;
        }
        return fallback;

    }

    const char* ToString(V2ConverterState myV2ConverterState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2ConverterState)
        {
        case V2ConverterState::NotRunning:
            return "Not Running";
        case V2ConverterState::Running:
            return "Running";
        case V2ConverterState::Tripped:
            return "Tripped";
        case V2ConverterState::CommunicationLoss:
            return "Communication Loss";
        case V2ConverterState::CommunicationInitializing:
            return "Communication Initializing";
        case V2ConverterState::CommunicationError:
            return "Communication Error";
        default:
            return nullptr;
        }
    }

    V2ConverterState StringTo(const char* pinput, V2ConverterState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Not Running" ) == 0)
           )
        {
            return V2ConverterState::NotRunning;
        }
        if((strcmp(pinput, "Running" ) == 0)
           )
        {
            return V2ConverterState::Running;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return V2ConverterState::Tripped;
        }
        if((strcmp(pinput, "Communication Loss" ) == 0)
           )
        {
            return V2ConverterState::CommunicationLoss;
        }
        if((strcmp(pinput, "Communication Initializing" ) == 0)
           )
        {
            return V2ConverterState::CommunicationInitializing;
        }
        if((strcmp(pinput, "Communication Error" ) == 0)
           )
        {
            return V2ConverterState::CommunicationError;
        }
        return fallback;

    }

    const char* ToString(V2StoreModuleState myV2StoreModuleState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2StoreModuleState)
        {
        case V2StoreModuleState::ConverterStarting:
            return "Converter Starting";
        case V2StoreModuleState::ConverterStopping:
            return "Converter Stopping";
        case V2StoreModuleState::ESSStarting:
            return "ESS Starting";
        case V2StoreModuleState::ESSStopping:
            return "ESS Stopping";
        case V2StoreModuleState::Offline:
            return "Offline";
        case V2StoreModuleState::ReadyToStart:
            return "Ready To Start";
        case V2StoreModuleState::Online:
            return "Online";
        case V2StoreModuleState::LimitRampDownWait:
            return "Limit Ramp Down Wait";
        case V2StoreModuleState::Tripped:
            return "Tripped";
        case V2StoreModuleState::Standby:
            return "Standby";
        case V2StoreModuleState::LimitRampDownWaitForStandby:
            return "Limit Ramp Down Wait For Standby";
        case V2StoreModuleState::ConverterStoppingForStandby:
            return "Converter Stopping For Standby";
        case V2StoreModuleState::ConverterStartingFromStandby:
            return "Converter Starting From Standby";
        case V2StoreModuleState::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    V2StoreModuleState StringTo(const char* pinput, V2StoreModuleState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Converter Starting" ) == 0)
           )
        {
            return V2StoreModuleState::ConverterStarting;
        }
        if((strcmp(pinput, "Converter Stopping" ) == 0)
           )
        {
            return V2StoreModuleState::ConverterStopping;
        }
        if((strcmp(pinput, "ESS Starting" ) == 0)
           )
        {
            return V2StoreModuleState::ESSStarting;
        }
        if((strcmp(pinput, "ESS Stopping" ) == 0)
           )
        {
            return V2StoreModuleState::ESSStopping;
        }
        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return V2StoreModuleState::Offline;
        }
        if((strcmp(pinput, "Ready To Start" ) == 0)
           )
        {
            return V2StoreModuleState::ReadyToStart;
        }
        if((strcmp(pinput, "Online" ) == 0)
           )
        {
            return V2StoreModuleState::Online;
        }
        if((strcmp(pinput, "Limit Ramp Down Wait" ) == 0)
           )
        {
            return V2StoreModuleState::LimitRampDownWait;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return V2StoreModuleState::Tripped;
        }
        if((strcmp(pinput, "Standby" ) == 0)
           )
        {
            return V2StoreModuleState::Standby;
        }
        if((strcmp(pinput, "Limit Ramp Down Wait For Standby" ) == 0)
           )
        {
            return V2StoreModuleState::LimitRampDownWaitForStandby;
        }
        if((strcmp(pinput, "Converter Stopping For Standby" ) == 0)
           )
        {
            return V2StoreModuleState::ConverterStoppingForStandby;
        }
        if((strcmp(pinput, "Converter Starting From Standby" ) == 0)
           )
        {
            return V2StoreModuleState::ConverterStartingFromStandby;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return V2StoreModuleState::Unknown;
        }
        return fallback;

    }

    const char* ToString(V2DCDCConverterStatusFlagID myV2DCDCConverterStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2DCDCConverterStatusFlagID)
        {
        case V2DCDCConverterStatusFlagID::Running:
            return "Running";
        case V2DCDCConverterStatusFlagID::ReadyToRun:
            return "Ready To Run";
        case V2DCDCConverterStatusFlagID::Tripped:
            return "Tripped";
        case V2DCDCConverterStatusFlagID::CommunicationOK:
            return "Communication OK";
        case V2DCDCConverterStatusFlagID::FuseOK:
            return "Fuse OK";
        default:
            return nullptr;
        }
    }

    V2DCDCConverterStatusFlagID StringTo(const char* pinput, V2DCDCConverterStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Running" ) == 0)
           )
        {
            return V2DCDCConverterStatusFlagID::Running;
        }
        if((strcmp(pinput, "Ready To Run" ) == 0)
           )
        {
            return V2DCDCConverterStatusFlagID::ReadyToRun;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return V2DCDCConverterStatusFlagID::Tripped;
        }
        if((strcmp(pinput, "Communication OK" ) == 0)
           )
        {
            return V2DCDCConverterStatusFlagID::CommunicationOK;
        }
        if((strcmp(pinput, "Fuse OK" ) == 0)
           )
        {
            return V2DCDCConverterStatusFlagID::FuseOK;
        }
        return fallback;

    }

    const char* ToString(V2DCDCConverterFaultFlagID myV2DCDCConverterFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2DCDCConverterFaultFlagID)
        {
        case V2DCDCConverterFaultFlagID::ACOvercurrent:
            return "AC Overcurrent";
        case V2DCDCConverterFaultFlagID::DCOvervoltage:
            return "DC Overvoltage";
        case V2DCDCConverterFaultFlagID::DCUndervoltage:
            return "DC Undervoltage";
        case V2DCDCConverterFaultFlagID::OverTemperature:
            return "Over Temperature";
        case V2DCDCConverterFaultFlagID::EmergencyStop:
            return "Emergency Stop";
        case V2DCDCConverterFaultFlagID::ShortCircuit:
            return "Short Circuit";
        case V2DCDCConverterFaultFlagID::HardwareFault:
            return "Hardware Fault";
        case V2DCDCConverterFaultFlagID::FirmwareFault:
            return "Firmware Fault";
        case V2DCDCConverterFaultFlagID::InductorUTemperatureFault:
            return "Inductor U Temperature Fault";
        case V2DCDCConverterFaultFlagID::InductorVTemperatureFault:
            return "Inductor V Temperature Fault";
        case V2DCDCConverterFaultFlagID::InductorWTemperatureFault:
            return "Inductor W Temperature Fault";
        case V2DCDCConverterFaultFlagID::ConverterUnexpectedStop:
            return "Converter Unexpected Stop";
        case V2DCDCConverterFaultFlagID::FuseNotOK:
            return "Fuse Not OK";
        case V2DCDCConverterFaultFlagID::Tripped:
            return "Tripped";
        default:
            return nullptr;
        }
    }

    V2DCDCConverterFaultFlagID StringTo(const char* pinput, V2DCDCConverterFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "AC Overcurrent" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::ACOvercurrent;
        }
        if((strcmp(pinput, "DC Overvoltage" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::DCOvervoltage;
        }
        if((strcmp(pinput, "DC Undervoltage" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::DCUndervoltage;
        }
        if((strcmp(pinput, "Over Temperature" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::OverTemperature;
        }
        if((strcmp(pinput, "Emergency Stop" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::EmergencyStop;
        }
        if((strcmp(pinput, "Short Circuit" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::ShortCircuit;
        }
        if((strcmp(pinput, "Hardware Fault" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::HardwareFault;
        }
        if((strcmp(pinput, "Firmware Fault" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::FirmwareFault;
        }
        if((strcmp(pinput, "Inductor U Temperature Fault" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::InductorUTemperatureFault;
        }
        if((strcmp(pinput, "Inductor V Temperature Fault" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::InductorVTemperatureFault;
        }
        if((strcmp(pinput, "Inductor W Temperature Fault" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::InductorWTemperatureFault;
        }
        if((strcmp(pinput, "Converter Unexpected Stop" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::ConverterUnexpectedStop;
        }
        if((strcmp(pinput, "Fuse Not OK" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::FuseNotOK;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return V2DCDCConverterFaultFlagID::Tripped;
        }
        return fallback;

    }

    const char* ToString(V2DCDCConverterWarningFlagID myV2DCDCConverterWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myV2DCDCConverterWarningFlagID)
        {
        case V2DCDCConverterWarningFlagID::BaseplateTemperatureWarning:
            return "Baseplate Temperature Warning";
        case V2DCDCConverterWarningFlagID::CommunicationTimeout:
            return "Communication Timeout";
        case V2DCDCConverterWarningFlagID::InductorUOverTemperature:
            return "Inductor U Over Temperature";
        case V2DCDCConverterWarningFlagID::InductorVOverTemperature:
            return "Inductor V Over Temperature";
        case V2DCDCConverterWarningFlagID::InductorWOverTemperature:
            return "Inductor W Over Temperature";
        case V2DCDCConverterWarningFlagID::InductorUPt100Invalid:
            return "Inductor U Pt100 Invalid";
        case V2DCDCConverterWarningFlagID::InductorVPt100Invalid:
            return "Inductor V Pt100 Invalid";
        case V2DCDCConverterWarningFlagID::InductorWPt100Invalid:
            return "Inductor W Pt100 Invalid";
        case V2DCDCConverterWarningFlagID::JunctionTemperatureWarning:
            return "Junction Temperature Warning";
        default:
            return nullptr;
        }
    }

    V2DCDCConverterWarningFlagID StringTo(const char* pinput, V2DCDCConverterWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Baseplate Temperature Warning" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::BaseplateTemperatureWarning;
        }
        if((strcmp(pinput, "Communication Timeout" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::CommunicationTimeout;
        }
        if((strcmp(pinput, "Inductor U Over Temperature" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::InductorUOverTemperature;
        }
        if((strcmp(pinput, "Inductor V Over Temperature" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::InductorVOverTemperature;
        }
        if((strcmp(pinput, "Inductor W Over Temperature" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::InductorWOverTemperature;
        }
        if((strcmp(pinput, "Inductor U Pt100 Invalid" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::InductorUPt100Invalid;
        }
        if((strcmp(pinput, "Inductor V Pt100 Invalid" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::InductorVPt100Invalid;
        }
        if((strcmp(pinput, "Inductor W Pt100 Invalid" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::InductorWPt100Invalid;
        }
        if((strcmp(pinput, "Junction Temperature Warning" ) == 0)
           )
        {
            return V2DCDCConverterWarningFlagID::JunctionTemperatureWarning;
        }
        return fallback;

    }

    const char* ToString(BatteryStringGroupStatusFlagID myBatteryStringGroupStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryStringGroupStatusFlagID)
        {
        case BatteryStringGroupStatusFlagID::BatteryFuseOK:
            return "Battery Fuse OK";
        case BatteryStringGroupStatusFlagID::CircuitBreakerClosed:
            return "Circuit Breaker Closed";
        default:
            return nullptr;
        }
    }

    BatteryStringGroupStatusFlagID StringTo(const char* pinput, BatteryStringGroupStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Battery Fuse OK" ) == 0)
           )
        {
            return BatteryStringGroupStatusFlagID::BatteryFuseOK;
        }
        if((strcmp(pinput, "Circuit Breaker Closed" ) == 0)
           )
        {
            return BatteryStringGroupStatusFlagID::CircuitBreakerClosed;
        }
        return fallback;

    }

    const char* ToString(BatteryStringGroupWarningFlagID myBatteryStringGroupWarningFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryStringGroupWarningFlagID)
        {
        case BatteryStringGroupWarningFlagID::CommunicationTimeout:
            return "Communication Timeout";
        case BatteryStringGroupWarningFlagID::SOCLow:
            return "SOC Low";
        case BatteryStringGroupWarningFlagID::SOCLowLow:
            return "SOC Low Low";
        default:
            return nullptr;
        }
    }

    BatteryStringGroupWarningFlagID StringTo(const char* pinput, BatteryStringGroupWarningFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Communication Timeout" ) == 0)
           )
        {
            return BatteryStringGroupWarningFlagID::CommunicationTimeout;
        }
        if((strcmp(pinput, "SOC Low" ) == 0)
           )
        {
            return BatteryStringGroupWarningFlagID::SOCLow;
        }
        if((strcmp(pinput, "SOC Low Low" ) == 0)
           )
        {
            return BatteryStringGroupWarningFlagID::SOCLowLow;
        }
        return fallback;

    }

    const char* ToString(BatteryStringGroupFaultFlagID myBatteryStringGroupFaultFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryStringGroupFaultFlagID)
        {
        case BatteryStringGroupFaultFlagID::BatteryFuseNotOK:
            return "Battery Fuse Not OK";
        case BatteryStringGroupFaultFlagID::Tripped:
            return "Tripped";
        case BatteryStringGroupFaultFlagID::UnexpectedStop:
            return "Unexpected Stop";
        case BatteryStringGroupFaultFlagID::EmergencyStop:
            return "Emergency Stop";
        case BatteryStringGroupFaultFlagID::ConnectionBoxCircuitBreakerTripped:
            return "Connection Box Circuit Breaker Tripped";
        case BatteryStringGroupFaultFlagID::CircuitBreakerUnexpectedlyOpenedWhileRunning:
            return "Circuit Breaker Unexpectedly Opened While Running";
        default:
            return nullptr;
        }
    }

    BatteryStringGroupFaultFlagID StringTo(const char* pinput, BatteryStringGroupFaultFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Battery Fuse Not OK" ) == 0)
           )
        {
            return BatteryStringGroupFaultFlagID::BatteryFuseNotOK;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return BatteryStringGroupFaultFlagID::Tripped;
        }
        if((strcmp(pinput, "Unexpected Stop" ) == 0)
           )
        {
            return BatteryStringGroupFaultFlagID::UnexpectedStop;
        }
        if((strcmp(pinput, "Emergency Stop" ) == 0)
           )
        {
            return BatteryStringGroupFaultFlagID::EmergencyStop;
        }
        if((strcmp(pinput, "Connection Box Circuit Breaker Tripped" ) == 0)
           )
        {
            return BatteryStringGroupFaultFlagID::ConnectionBoxCircuitBreakerTripped;
        }
        if((strcmp(pinput, "Circuit Breaker Unexpectedly Opened While Running" ) == 0)
           )
        {
            return BatteryStringGroupFaultFlagID::CircuitBreakerUnexpectedlyOpenedWhileRunning;
        }
        return fallback;

    }

    const char* ToString(HotelModuleState myHotelModuleState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHotelModuleState)
        {
        case HotelModuleState::Offline:
            return "Offline";
        case HotelModuleState::ReadyToStart:
            return "Ready To Start";
        case HotelModuleState::StartingInGridMode:
            return "Starting In Grid Mode";
        case HotelModuleState::StartingInShoreMode:
            return "Starting In Shore Mode";
        case HotelModuleState::OnlineInGridMode:
            return "Online In Grid Mode";
        case HotelModuleState::OnlineInShoreMode:
            return "Online In Shore Mode";
        case HotelModuleState::StoppingInShoreMode:
            return "Stopping In Shore Mode";
        case HotelModuleState::StoppingInGridMode:
            return "Stopping In Grid Mode";
        case HotelModuleState::Tripped:
            return "Tripped";
        case HotelModuleState::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    HotelModuleState StringTo(const char* pinput, HotelModuleState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return HotelModuleState::Offline;
        }
        if((strcmp(pinput, "Ready To Start" ) == 0)
           )
        {
            return HotelModuleState::ReadyToStart;
        }
        if((strcmp(pinput, "Starting In Grid Mode" ) == 0)
           )
        {
            return HotelModuleState::StartingInGridMode;
        }
        if((strcmp(pinput, "Starting In Shore Mode" ) == 0)
           )
        {
            return HotelModuleState::StartingInShoreMode;
        }
        if((strcmp(pinput, "Online In Grid Mode" ) == 0)
           )
        {
            return HotelModuleState::OnlineInGridMode;
        }
        if((strcmp(pinput, "Online In Shore Mode" ) == 0)
           )
        {
            return HotelModuleState::OnlineInShoreMode;
        }
        if((strcmp(pinput, "Stopping In Shore Mode" ) == 0)
           )
        {
            return HotelModuleState::StoppingInShoreMode;
        }
        if((strcmp(pinput, "Stopping In Grid Mode" ) == 0)
           )
        {
            return HotelModuleState::StoppingInGridMode;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return HotelModuleState::Tripped;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return HotelModuleState::Unknown;
        }
        return fallback;

    }

    const char* ToString(PropulsionModuleState myPropulsionModuleState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPropulsionModuleState)
        {
        case PropulsionModuleState::Offline:
            return "Offline";
        case PropulsionModuleState::ReadyToStart:
            return "Ready To Start";
        case PropulsionModuleState::Running:
            return "Running";
        case PropulsionModuleState::Tripped:
            return "Tripped";
        case PropulsionModuleState::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    PropulsionModuleState StringTo(const char* pinput, PropulsionModuleState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return PropulsionModuleState::Offline;
        }
        if((strcmp(pinput, "Ready To Start" ) == 0)
           )
        {
            return PropulsionModuleState::ReadyToStart;
        }
        if((strcmp(pinput, "Running" ) == 0)
           )
        {
            return PropulsionModuleState::Running;
        }
        if((strcmp(pinput, "Tripped" ) == 0)
           )
        {
            return PropulsionModuleState::Tripped;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return PropulsionModuleState::Unknown;
        }
        return fallback;

    }

    const char* ToString(ModuleResetCommandFlagID myModuleResetCommandFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myModuleResetCommandFlagID)
        {
        case ModuleResetCommandFlagID::Reset:
            return "Reset";
        default:
            return nullptr;
        }
    }

    ModuleResetCommandFlagID StringTo(const char* pinput, ModuleResetCommandFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Reset" ) == 0)
           )
        {
            return ModuleResetCommandFlagID::Reset;
        }
        return fallback;

    }

    const char* ToString(ModeResetCommand myModeResetCommand, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myModeResetCommand)
        {
        case ModeResetCommand::NoAction:
            return "No Action";
        case ModeResetCommand::ModeReset:
            return "Mode Reset";
        default:
            return nullptr;
        }
    }

    ModeResetCommand StringTo(const char* pinput, ModeResetCommand fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Action" ) == 0)
           )
        {
            return ModeResetCommand::NoAction;
        }
        if((strcmp(pinput, "Mode Reset" ) == 0)
           )
        {
            return ModeResetCommand::ModeReset;
        }
        return fallback;

    }

    const char* ToString(ModuleManualCommandFlagID myModuleManualCommandFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myModuleManualCommandFlagID)
        {
        case ModuleManualCommandFlagID::ManualControl:
            return "Manual Control";
        case ModuleManualCommandFlagID::Start:
            return "Start";
        case ModuleManualCommandFlagID::Stop:
            return "Stop";
        default:
            return nullptr;
        }
    }

    ModuleManualCommandFlagID StringTo(const char* pinput, ModuleManualCommandFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Manual Control" ) == 0)
           )
        {
            return ModuleManualCommandFlagID::ManualControl;
        }
        if((strcmp(pinput, "Start" ) == 0)
           )
        {
            return ModuleManualCommandFlagID::Start;
        }
        if((strcmp(pinput, "Stop" ) == 0)
           )
        {
            return ModuleManualCommandFlagID::Stop;
        }
        return fallback;

    }

    const char* ToString(GensetInverterSubSections myGensetInverterSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGensetInverterSubSections)
        {
        case GensetInverterSubSections::Binding:
            return "Binding";
        case GensetInverterSubSections::InverterLayout1:
            return "Inverter Layout 1";
        case GensetInverterSubSections::InverterLayout2:
            return "Inverter Layout 2";
        default:
            return nullptr;
        }
    }

    GensetInverterSubSections StringTo(const char* pinput, GensetInverterSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Binding" ) == 0)
           )
        {
            return GensetInverterSubSections::Binding;
        }
        if((strcmp(pinput, "Inverter Layout 1" ) == 0)
           )
        {
            return GensetInverterSubSections::InverterLayout1;
        }
        if((strcmp(pinput, "Inverter Layout 2" ) == 0)
           )
        {
            return GensetInverterSubSections::InverterLayout2;
        }
        return fallback;

    }

    const char* ToString(PropulsionInverterSubSections myPropulsionInverterSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPropulsionInverterSubSections)
        {
        case PropulsionInverterSubSections::Binding:
            return "Binding";
        case PropulsionInverterSubSections::InverterLayout1:
            return "Inverter Layout 1";
        case PropulsionInverterSubSections::InverterLayout2:
            return "Inverter Layout 2";
        default:
            return nullptr;
        }
    }

    PropulsionInverterSubSections StringTo(const char* pinput, PropulsionInverterSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Binding" ) == 0)
           )
        {
            return PropulsionInverterSubSections::Binding;
        }
        if((strcmp(pinput, "Inverter Layout 1" ) == 0)
           )
        {
            return PropulsionInverterSubSections::InverterLayout1;
        }
        if((strcmp(pinput, "Inverter Layout 2" ) == 0)
           )
        {
            return PropulsionInverterSubSections::InverterLayout2;
        }
        return fallback;

    }

    const char* ToString(HouseInverterSubSections myHouseInverterSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHouseInverterSubSections)
        {
        case HouseInverterSubSections::Binding:
            return "Binding";
        case HouseInverterSubSections::InverterLayout1:
            return "Inverter Layout 1";
        case HouseInverterSubSections::InverterLayout2:
            return "Inverter Layout 2";
        default:
            return nullptr;
        }
    }

    HouseInverterSubSections StringTo(const char* pinput, HouseInverterSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Binding" ) == 0)
           )
        {
            return HouseInverterSubSections::Binding;
        }
        if((strcmp(pinput, "Inverter Layout 1" ) == 0)
           )
        {
            return HouseInverterSubSections::InverterLayout1;
        }
        if((strcmp(pinput, "Inverter Layout 2" ) == 0)
           )
        {
            return HouseInverterSubSections::InverterLayout2;
        }
        return fallback;

    }

    const char* ToString(FilterSubSections myFilterSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFilterSubSections)
        {
        case FilterSubSections::Binding:
            return "Binding";
        case FilterSubSections::Layout:
            return "Layout";
        default:
            return nullptr;
        }
    }

    FilterSubSections StringTo(const char* pinput, FilterSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Binding" ) == 0)
           )
        {
            return FilterSubSections::Binding;
        }
        if((strcmp(pinput, "Layout" ) == 0)
           )
        {
            return FilterSubSections::Layout;
        }
        return fallback;

    }

    const char* ToString(DCDCConverterSubSections myDCDCConverterSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDCDCConverterSubSections)
        {
        case DCDCConverterSubSections::Binding:
            return "Binding";
        case DCDCConverterSubSections::Layout:
            return "Layout";
        default:
            return nullptr;
        }
    }

    DCDCConverterSubSections StringTo(const char* pinput, DCDCConverterSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Binding" ) == 0)
           )
        {
            return DCDCConverterSubSections::Binding;
        }
        if((strcmp(pinput, "Layout" ) == 0)
           )
        {
            return DCDCConverterSubSections::Layout;
        }
        return fallback;

    }

    const char* ToString(BatteryStringGroupSubSections myBatteryStringGroupSubSections, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryStringGroupSubSections)
        {
        case BatteryStringGroupSubSections::Binding:
            return "Binding";
        case BatteryStringGroupSubSections::Layout:
            return "Layout";
        default:
            return nullptr;
        }
    }

    BatteryStringGroupSubSections StringTo(const char* pinput, BatteryStringGroupSubSections fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Binding" ) == 0)
           )
        {
            return BatteryStringGroupSubSections::Binding;
        }
        if((strcmp(pinput, "Layout" ) == 0)
           )
        {
            return BatteryStringGroupSubSections::Layout;
        }
        return fallback;

    }


    // Other stuff

    //****************POWER******************

    const char* Power::ToString(Power myPower)
    {
        switch(myPower.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************TORQUE******************

    const char* Torque::ToString(Torque myTorque)
    {
        switch(myTorque.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************RPM******************

    const char* RPM::ToString(RPM myRPM)
    {
        switch(myRPM.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE******************

    const char* Temperature::ToString(Temperature myTemperature)
    {
        switch(myTemperature.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE******************

    const char* Percentage::ToString(Percentage myPercentage)
    {
        switch(myPercentage.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE******************

    const char* Voltage::ToString(Voltage myVoltage)
    {
        switch(myVoltage.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************CURRENT******************

    const char* Current::ToString(Current myCurrent)
    {
        switch(myCurrent.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************TIME******************

    const char* Time::ToString(Time myTime)
    {
        switch(myTime.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************FREQUENCY******************

    const char* Frequency::ToString(Frequency myFrequency)
    {
        switch(myFrequency.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }


    bool operator==(const V1InverterLayoutBinding& a, const V1InverterLayoutBinding& b)
    {
        return ( a.StatusOffset == b.StatusOffset ) && ( a.HighestTemperatureOffset == b.HighestTemperatureOffset ) && ( a.Faults1Offset == b.Faults1Offset ) && ( a.Faults2Offset == b.Faults2Offset ) && ( a.WarningOffset == b.WarningOffset );
    }
    bool operator!=(const V1InverterLayoutBinding& a, const V1InverterLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V1InverterLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StatusOffset:
                return &StatusOffset;
            case Fields::HighestTemperatureOffset:
                return &HighestTemperatureOffset;
            case Fields::Faults1Offset:
                return &Faults1Offset;
            case Fields::Faults2Offset:
                return &Faults2Offset;
            case Fields::WarningOffset:
                return &WarningOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const V2InverterLayout1Binding& a, const V2InverterLayout1Binding& b)
    {
        return ( a.StatusOffset == b.StatusOffset ) && ( a.FaultsOffset == b.FaultsOffset ) && ( a.Warning1Offset == b.Warning1Offset ) && ( a.JunctionTemperatureOffset == b.JunctionTemperatureOffset ) && ( a.BasePlateTemperatureOffset == b.BasePlateTemperatureOffset );
    }
    bool operator!=(const V2InverterLayout1Binding& a, const V2InverterLayout1Binding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V2InverterLayout1Binding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StatusOffset:
                return &StatusOffset;
            case Fields::FaultsOffset:
                return &FaultsOffset;
            case Fields::Warning1Offset:
                return &Warning1Offset;
            case Fields::JunctionTemperatureOffset:
                return &JunctionTemperatureOffset;
            case Fields::BasePlateTemperatureOffset:
                return &BasePlateTemperatureOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const V2InverterLayout2Binding& a, const V2InverterLayout2Binding& b)
    {
        return ( a.StateOffset == b.StateOffset ) && ( a.Warning2Offset == b.Warning2Offset );
    }
    bool operator!=(const V2InverterLayout2Binding& a, const V2InverterLayout2Binding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V2InverterLayout2Binding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StateOffset:
                return &StateOffset;
            case Fields::Warning2Offset:
                return &Warning2Offset;
            default:
                return nullptr;
        }
    }

    bool operator==(const InverterBinding& a, const InverterBinding& b)
    {
        return ( a.BaseAddress1 == b.BaseAddress1 ) && ( a.BaseAddress2 == b.BaseAddress2 );
    }
    bool operator!=(const InverterBinding& a, const InverterBinding& b)
    {
        return !(a==b);
    }

    bool operator==(const PropulsionInverterBinding& a, const PropulsionInverterBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.Status == b.Status ) && ( a.Faults == b.Faults );
    }
    bool operator!=(const PropulsionInverterBinding& a, const PropulsionInverterBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* PropulsionInverterBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* PropulsionInverterBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::Status:
                return &Status;
            case Fields::Faults:
                return &Faults;
            default:
                return nullptr;
        }
    }

    bool operator==(const GensetInverterBinding& a, const GensetInverterBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.Status == b.Status ) && ( a.Faults == b.Faults );
    }
    bool operator!=(const GensetInverterBinding& a, const GensetInverterBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* GensetInverterBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* GensetInverterBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::Status:
                return &Status;
            case Fields::Faults:
                return &Faults;
            default:
                return nullptr;
        }
    }

    bool operator==(const HouseInverterBinding& a, const HouseInverterBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.Status == b.Status ) && ( a.Faults1 == b.Faults1 ) && ( a.Faults2 == b.Faults2 );
    }
    bool operator!=(const HouseInverterBinding& a, const HouseInverterBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* HouseInverterBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* HouseInverterBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::Status:
                return &Status;
            case Fields::Faults1:
                return &Faults1;
            case Fields::Faults2:
                return &Faults2;
            default:
                return nullptr;
        }
    }

    bool operator==(const EditronControlSystemBinding& a, const EditronControlSystemBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.LiveCounter == b.LiveCounter ) && ( a.VersionMajor == b.VersionMajor ) && ( a.VersionMinor == b.VersionMinor ) && ( a.VersionInternal == b.VersionInternal ) && ( a.IOWarningWord1 == b.IOWarningWord1 ) && ( a.ConnectionToOtherECSOK == b.ConnectionToOtherECSOK ) && ( a.ConnectionLostWarningWord1 == b.ConnectionLostWarningWord1 ) && ( a.ConnectionLostWarningWord2 == b.ConnectionLostWarningWord2 ) && ( a.ECSStatusWord == b.ECSStatusWord ) && ( a.ECSWarningWord == b.ECSWarningWord ) && ( a.ECSFaultWord == b.ECSFaultWord );
    }
    bool operator!=(const EditronControlSystemBinding& a, const EditronControlSystemBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* EditronControlSystemBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* EditronControlSystemBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::LiveCounter:
                return &LiveCounter;
            case Fields::VersionMajor:
                return &VersionMajor;
            case Fields::VersionMinor:
                return &VersionMinor;
            case Fields::VersionInternal:
                return &VersionInternal;
            case Fields::IOWarningWord1:
                return &IOWarningWord1;
            case Fields::ConnectionToOtherECSOK:
                return &ConnectionToOtherECSOK;
            case Fields::ConnectionLostWarningWord1:
                return &ConnectionLostWarningWord1;
            case Fields::ConnectionLostWarningWord2:
                return &ConnectionLostWarningWord2;
            case Fields::ECSStatusWord:
                return &ECSStatusWord;
            case Fields::ECSWarningWord:
                return &ECSWarningWord;
            case Fields::ECSFaultWord:
                return &ECSFaultWord;
            default:
                return nullptr;
        }
    }

    bool operator==(const EditronControlSystemBinding2& a, const EditronControlSystemBinding2& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.LiveCounter == b.LiveCounter ) && ( a.IOWarningWord1 == b.IOWarningWord1 ) && ( a.IOWarningWord2 == b.IOWarningWord2 ) && ( a.ECSStatusWord == b.ECSStatusWord ) && ( a.ECSWarningWord1 == b.ECSWarningWord1 ) && ( a.ECSWarningWord2 == b.ECSWarningWord2 ) && ( a.ECSFaultWord == b.ECSFaultWord );
    }
    bool operator!=(const EditronControlSystemBinding2& a, const EditronControlSystemBinding2& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* EditronControlSystemBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* EditronControlSystemBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::LiveCounter:
                return &LiveCounter;
            case Fields::IOWarningWord1:
                return &IOWarningWord1;
            case Fields::IOWarningWord2:
                return &IOWarningWord2;
            case Fields::ECSStatusWord:
                return &ECSStatusWord;
            case Fields::ECSWarningWord1:
                return &ECSWarningWord1;
            case Fields::ECSWarningWord2:
                return &ECSWarningWord2;
            case Fields::ECSFaultWord:
                return &ECSFaultWord;
            default:
                return nullptr;
        }
    }

    bool operator==(const ElectricPropulsionLineBinding& a, const ElectricPropulsionLineBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.ModuleState == b.ModuleState ) && ( a.PropulsionMode == b.PropulsionMode ) && ( a.AllowedPropulsionModes == b.AllowedPropulsionModes ) && ( a.VesselRequirements == b.VesselRequirements ) && ( a.PropulsionState == b.PropulsionState ) && ( a.RemoteControlStatus == b.RemoteControlStatus ) && ( a.RCSPropulsionReady == b.RCSPropulsionReady ) && ( a.RCSPropulsionRunning == b.RCSPropulsionRunning ) && ( a.RCSIsInControl == b.RCSIsInControl ) && ( a.RCSReferenceOut == b.RCSReferenceOut ) && ( a.RCSReferenceIn == b.RCSReferenceIn ) && ( a.RCSControlStationStatus == b.RCSControlStationStatus ) && ( a.RCSControlStationNotification == b.RCSControlStationNotification ) && ( a.PowerFeedback == b.PowerFeedback ) && ( a.TorqueFeedback == b.TorqueFeedback ) && ( a.RPMFeedback == b.RPMFeedback ) && ( a.DriveReference == b.DriveReference ) && ( a.TorquePercent == b.TorquePercent ) && ( a.MotorFault == b.MotorFault ) && ( a.MotorWarning == b.MotorWarning ) && ( a.Notification == b.Notification ) && ( a.ModuleManualStatus == b.ModuleManualStatus ) && ( a.PropulsionModuleState == b.PropulsionModuleState ) && ( a.RemoteControlRequest == b.RemoteControlRequest ) && ( a.RCSRequestControl == b.RCSRequestControl ) && ( a.PropulsionModeCommand == b.PropulsionModeCommand ) && ( a.RCSStart == b.RCSStart ) && ( a.RCSStop == b.RCSStop ) && ( a.PowerReference == b.PowerReference ) && ( a.TorqueReference == b.TorqueReference ) && ( a.RPMReference == b.RPMReference ) && ( a.LiveCounter == b.LiveCounter ) && ( a.ResetCommand == b.ResetCommand );
    }
    bool operator!=(const ElectricPropulsionLineBinding& a, const ElectricPropulsionLineBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ElectricPropulsionLineBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ElectricPropulsionLineBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::ModuleState:
                return &ModuleState;
            case Fields::PropulsionMode:
                return &PropulsionMode;
            case Fields::AllowedPropulsionModes:
                return &AllowedPropulsionModes;
            case Fields::VesselRequirements:
                return &VesselRequirements;
            case Fields::PropulsionState:
                return &PropulsionState;
            case Fields::RemoteControlStatus:
                return &RemoteControlStatus;
            case Fields::RCSPropulsionReady:
                return &RCSPropulsionReady;
            case Fields::RCSPropulsionRunning:
                return &RCSPropulsionRunning;
            case Fields::RCSIsInControl:
                return &RCSIsInControl;
            case Fields::RCSReferenceOut:
                return &RCSReferenceOut;
            case Fields::RCSReferenceIn:
                return &RCSReferenceIn;
            case Fields::RCSControlStationStatus:
                return &RCSControlStationStatus;
            case Fields::RCSControlStationNotification:
                return &RCSControlStationNotification;
            case Fields::PowerFeedback:
                return &PowerFeedback;
            case Fields::TorqueFeedback:
                return &TorqueFeedback;
            case Fields::RPMFeedback:
                return &RPMFeedback;
            case Fields::DriveReference:
                return &DriveReference;
            case Fields::TorquePercent:
                return &TorquePercent;
            case Fields::MotorFault:
                return &MotorFault;
            case Fields::MotorWarning:
                return &MotorWarning;
            case Fields::Notification:
                return &Notification;
            case Fields::ModuleManualStatus:
                return &ModuleManualStatus;
            case Fields::PropulsionModuleState:
                return &PropulsionModuleState;
            case Fields::RemoteControlRequest:
                return &RemoteControlRequest;
            case Fields::RCSRequestControl:
                return &RCSRequestControl;
            case Fields::PropulsionModeCommand:
                return &PropulsionModeCommand;
            case Fields::RCSStart:
                return &RCSStart;
            case Fields::RCSStop:
                return &RCSStop;
            case Fields::PowerReference:
                return &PowerReference;
            case Fields::TorqueReference:
                return &TorqueReference;
            case Fields::RPMReference:
                return &RPMReference;
            case Fields::LiveCounter:
                return &LiveCounter;
            case Fields::ResetCommand:
                return &ResetCommand;
            default:
                return nullptr;
        }
    }

    bool operator==(const ElectricPropulsionLineBinding2& a, const ElectricPropulsionLineBinding2& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.ModuleState == b.ModuleState ) && ( a.PropulsionMode == b.PropulsionMode ) && ( a.AllowedPropulsionModes == b.AllowedPropulsionModes ) && ( a.VesselRequirements == b.VesselRequirements ) && ( a.PropulsionState == b.PropulsionState ) && ( a.RemoteControlStatus == b.RemoteControlStatus ) && ( a.RCSPropulsionReady == b.RCSPropulsionReady ) && ( a.RCSPropulsionRunning == b.RCSPropulsionRunning ) && ( a.RCSIsInControl == b.RCSIsInControl ) && ( a.RCSReferenceOut == b.RCSReferenceOut ) && ( a.RCSReferenceIn == b.RCSReferenceIn ) && ( a.RCSControlStationStatus == b.RCSControlStationStatus ) && ( a.RCSControlStationNotification == b.RCSControlStationNotification ) && ( a.PowerFeedback == b.PowerFeedback ) && ( a.TorqueFeedback == b.TorqueFeedback ) && ( a.RPMFeedback == b.RPMFeedback ) && ( a.DriveReference == b.DriveReference ) && ( a.TorquePercent == b.TorquePercent ) && ( a.MotorFault == b.MotorFault ) && ( a.MotorWarning == b.MotorWarning ) && ( a.Notification == b.Notification ) && ( a.ModuleManualStatus == b.ModuleManualStatus ) && ( a.PropulsionModuleState == b.PropulsionModuleState ) && ( a.RemoteControlRequest == b.RemoteControlRequest ) && ( a.RCSRequestControl == b.RCSRequestControl ) && ( a.PropulsionModeCommand == b.PropulsionModeCommand ) && ( a.RCSStart == b.RCSStart ) && ( a.RCSStop == b.RCSStop ) && ( a.PowerReference == b.PowerReference ) && ( a.TorqueReference == b.TorqueReference ) && ( a.RPMReference == b.RPMReference ) && ( a.LiveCounter == b.LiveCounter ) && ( a.ModuleResetCommand == b.ModuleResetCommand ) && ( a.ModuleManualCommand == b.ModuleManualCommand );
    }
    bool operator!=(const ElectricPropulsionLineBinding2& a, const ElectricPropulsionLineBinding2& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ElectricPropulsionLineBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ElectricPropulsionLineBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::ModuleState:
                return &ModuleState;
            case Fields::PropulsionMode:
                return &PropulsionMode;
            case Fields::AllowedPropulsionModes:
                return &AllowedPropulsionModes;
            case Fields::VesselRequirements:
                return &VesselRequirements;
            case Fields::PropulsionState:
                return &PropulsionState;
            case Fields::RemoteControlStatus:
                return &RemoteControlStatus;
            case Fields::RCSPropulsionReady:
                return &RCSPropulsionReady;
            case Fields::RCSPropulsionRunning:
                return &RCSPropulsionRunning;
            case Fields::RCSIsInControl:
                return &RCSIsInControl;
            case Fields::RCSReferenceOut:
                return &RCSReferenceOut;
            case Fields::RCSReferenceIn:
                return &RCSReferenceIn;
            case Fields::RCSControlStationStatus:
                return &RCSControlStationStatus;
            case Fields::RCSControlStationNotification:
                return &RCSControlStationNotification;
            case Fields::PowerFeedback:
                return &PowerFeedback;
            case Fields::TorqueFeedback:
                return &TorqueFeedback;
            case Fields::RPMFeedback:
                return &RPMFeedback;
            case Fields::DriveReference:
                return &DriveReference;
            case Fields::TorquePercent:
                return &TorquePercent;
            case Fields::MotorFault:
                return &MotorFault;
            case Fields::MotorWarning:
                return &MotorWarning;
            case Fields::Notification:
                return &Notification;
            case Fields::ModuleManualStatus:
                return &ModuleManualStatus;
            case Fields::PropulsionModuleState:
                return &PropulsionModuleState;
            case Fields::RemoteControlRequest:
                return &RemoteControlRequest;
            case Fields::RCSRequestControl:
                return &RCSRequestControl;
            case Fields::PropulsionModeCommand:
                return &PropulsionModeCommand;
            case Fields::RCSStart:
                return &RCSStart;
            case Fields::RCSStop:
                return &RCSStop;
            case Fields::PowerReference:
                return &PowerReference;
            case Fields::TorqueReference:
                return &TorqueReference;
            case Fields::RPMReference:
                return &RPMReference;
            case Fields::LiveCounter:
                return &LiveCounter;
            case Fields::ModuleResetCommand:
                return &ModuleResetCommand;
            case Fields::ModuleManualCommand:
                return &ModuleManualCommand;
            default:
                return nullptr;
        }
    }

    bool operator==(const ElectricMachineBinding& a, const ElectricMachineBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.DEndBearingTemperature == b.DEndBearingTemperature ) && ( a.NEndBearingTemperature == b.NEndBearingTemperature ) && ( a.WindingTemperature == b.WindingTemperature ) && ( a.UWindingTemperature == b.UWindingTemperature ) && ( a.VWindingTemperature == b.VWindingTemperature ) && ( a.WWindingTemperature == b.WWindingTemperature );
    }
    bool operator!=(const ElectricMachineBinding& a, const ElectricMachineBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ElectricMachineBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ElectricMachineBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::DEndBearingTemperature:
                return &DEndBearingTemperature;
            case Fields::NEndBearingTemperature:
                return &NEndBearingTemperature;
            case Fields::WindingTemperature:
                return &WindingTemperature;
            case Fields::UWindingTemperature:
                return &UWindingTemperature;
            case Fields::VWindingTemperature:
                return &VWindingTemperature;
            case Fields::WWindingTemperature:
                return &WWindingTemperature;
            default:
                return nullptr;
        }
    }

    bool operator==(const EnergyStorageSystemBinding& a, const EnergyStorageSystemBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex );
    }
    bool operator!=(const EnergyStorageSystemBinding& a, const EnergyStorageSystemBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* EnergyStorageSystemBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    bool operator==(const V1BatteryStringGroupLayoutBinding& a, const V1BatteryStringGroupLayoutBinding& b)
    {
        return ( a.ModuleStateOffset == b.ModuleStateOffset ) && ( a.WarningsOffset == b.WarningsOffset ) && ( a.FaultsOffset == b.FaultsOffset ) && ( a.PowerOffset == b.PowerOffset ) && ( a.VoltageOffset == b.VoltageOffset ) && ( a.CoilPackTemperatureOffset == b.CoilPackTemperatureOffset ) && ( a.ConnectedStringCountOffset == b.ConnectedStringCountOffset ) && ( a.StateOfChargeOffset == b.StateOfChargeOffset );
    }
    bool operator!=(const V1BatteryStringGroupLayoutBinding& a, const V1BatteryStringGroupLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V1BatteryStringGroupLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::ModuleStateOffset:
                return &ModuleStateOffset;
            case Fields::WarningsOffset:
                return &WarningsOffset;
            case Fields::FaultsOffset:
                return &FaultsOffset;
            case Fields::PowerOffset:
                return &PowerOffset;
            case Fields::VoltageOffset:
                return &VoltageOffset;
            case Fields::CoilPackTemperatureOffset:
                return &CoilPackTemperatureOffset;
            case Fields::ConnectedStringCountOffset:
                return &ConnectedStringCountOffset;
            case Fields::StateOfChargeOffset:
                return &StateOfChargeOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const V2BatteryStringGroupLayoutBinding& a, const V2BatteryStringGroupLayoutBinding& b)
    {
        return ( a.StatusOffset == b.StatusOffset ) && ( a.ModuleStateOffset == b.ModuleStateOffset ) && ( a.ModuleManualStatusOffset == b.ModuleManualStatusOffset ) && ( a.WarningsOffset == b.WarningsOffset ) && ( a.FaultsOffset == b.FaultsOffset ) && ( a.PowerOffset == b.PowerOffset ) && ( a.VoltageOffset == b.VoltageOffset ) && ( a.BatteryBusVoltageOffset == b.BatteryBusVoltageOffset ) && ( a.InductorUTemperatureOffset == b.InductorUTemperatureOffset ) && ( a.InductorVTemperatureOffset == b.InductorVTemperatureOffset ) && ( a.InductorWTemperatureOffset == b.InductorWTemperatureOffset ) && ( a.ConnectedStringCountOffset == b.ConnectedStringCountOffset ) && ( a.StateOfChargeOffset == b.StateOfChargeOffset ) && ( a.EstimatedRemainingBatteryTimeOffset == b.EstimatedRemainingBatteryTimeOffset );
    }
    bool operator!=(const V2BatteryStringGroupLayoutBinding& a, const V2BatteryStringGroupLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V2BatteryStringGroupLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StatusOffset:
                return &StatusOffset;
            case Fields::ModuleStateOffset:
                return &ModuleStateOffset;
            case Fields::ModuleManualStatusOffset:
                return &ModuleManualStatusOffset;
            case Fields::WarningsOffset:
                return &WarningsOffset;
            case Fields::FaultsOffset:
                return &FaultsOffset;
            case Fields::PowerOffset:
                return &PowerOffset;
            case Fields::VoltageOffset:
                return &VoltageOffset;
            case Fields::BatteryBusVoltageOffset:
                return &BatteryBusVoltageOffset;
            case Fields::InductorUTemperatureOffset:
                return &InductorUTemperatureOffset;
            case Fields::InductorVTemperatureOffset:
                return &InductorVTemperatureOffset;
            case Fields::InductorWTemperatureOffset:
                return &InductorWTemperatureOffset;
            case Fields::ConnectedStringCountOffset:
                return &ConnectedStringCountOffset;
            case Fields::StateOfChargeOffset:
                return &StateOfChargeOffset;
            case Fields::EstimatedRemainingBatteryTimeOffset:
                return &EstimatedRemainingBatteryTimeOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const BatteryStringGroupBinding& a, const BatteryStringGroupBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.BaseAddress == b.BaseAddress ) && ( a.ResetCommand == b.ResetCommand );
    }
    bool operator!=(const BatteryStringGroupBinding& a, const BatteryStringGroupBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* BatteryStringGroupBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* BatteryStringGroupBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::BaseAddress:
                return &BaseAddress;
            case Fields::ResetCommand:
                return &ResetCommand;
            default:
                return nullptr;
        }
    }

    bool operator==(const BatteryStringGroupBinding2& a, const BatteryStringGroupBinding2& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.BaseAddress == b.BaseAddress ) && ( a.ModuleResetCommand == b.ModuleResetCommand ) && ( a.ModuleManualCommand == b.ModuleManualCommand );
    }
    bool operator!=(const BatteryStringGroupBinding2& a, const BatteryStringGroupBinding2& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* BatteryStringGroupBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* BatteryStringGroupBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::BaseAddress:
                return &BaseAddress;
            case Fields::ModuleResetCommand:
                return &ModuleResetCommand;
            case Fields::ModuleManualCommand:
                return &ModuleManualCommand;
            default:
                return nullptr;
        }
    }

    bool operator==(const V1DCDCConverterLayoutBinding& a, const V1DCDCConverterLayoutBinding& b)
    {
        return ( a.StatusOffset == b.StatusOffset ) && ( a.FaultsOffset == b.FaultsOffset ) && ( a.HighestTemperatureOffset == b.HighestTemperatureOffset );
    }
    bool operator!=(const V1DCDCConverterLayoutBinding& a, const V1DCDCConverterLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V1DCDCConverterLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StatusOffset:
                return &StatusOffset;
            case Fields::FaultsOffset:
                return &FaultsOffset;
            case Fields::HighestTemperatureOffset:
                return &HighestTemperatureOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const V2DCDCConverterLayoutBinding& a, const V2DCDCConverterLayoutBinding& b)
    {
        return ( a.StatusOffset == b.StatusOffset ) && ( a.StateOffset == b.StateOffset ) && ( a.WarningsOffset == b.WarningsOffset ) && ( a.FaultsOffset == b.FaultsOffset ) && ( a.JunctionTemperatureOffset == b.JunctionTemperatureOffset ) && ( a.BasePlateTemperatureOffset == b.BasePlateTemperatureOffset );
    }
    bool operator!=(const V2DCDCConverterLayoutBinding& a, const V2DCDCConverterLayoutBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* V2DCDCConverterLayoutBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::StatusOffset:
                return &StatusOffset;
            case Fields::StateOffset:
                return &StateOffset;
            case Fields::WarningsOffset:
                return &WarningsOffset;
            case Fields::FaultsOffset:
                return &FaultsOffset;
            case Fields::JunctionTemperatureOffset:
                return &JunctionTemperatureOffset;
            case Fields::BasePlateTemperatureOffset:
                return &BasePlateTemperatureOffset;
            default:
                return nullptr;
        }
    }

    bool operator==(const DCDCConverterBinding& a, const DCDCConverterBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.BaseAddress == b.BaseAddress );
    }
    bool operator!=(const DCDCConverterBinding& a, const DCDCConverterBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* DCDCConverterBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* DCDCConverterBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::BaseAddress:
                return &BaseAddress;
            default:
                return nullptr;
        }
    }

    bool operator==(const GensetBinding& a, const GensetBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.PowerFeedback == b.PowerFeedback ) && ( a.ModuleManualStatus == b.ModuleManualStatus ) && ( a.ModuleState == b.ModuleState ) && ( a.Torque == b.Torque ) && ( a.TorquePercent == b.TorquePercent ) && ( a.EngineStatus == b.EngineStatus ) && ( a.EngineFaults == b.EngineFaults ) && ( a.EngineWarnings == b.EngineWarnings ) && ( a.EngineSpeed == b.EngineSpeed ) && ( a.GeneratorFaults == b.GeneratorFaults ) && ( a.GeneratorWarnings == b.GeneratorWarnings ) && ( a.ResetCommand == b.ResetCommand );
    }
    bool operator!=(const GensetBinding& a, const GensetBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* GensetBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* GensetBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::PowerFeedback:
                return &PowerFeedback;
            case Fields::ModuleManualStatus:
                return &ModuleManualStatus;
            case Fields::ModuleState:
                return &ModuleState;
            case Fields::Torque:
                return &Torque;
            case Fields::TorquePercent:
                return &TorquePercent;
            case Fields::EngineStatus:
                return &EngineStatus;
            case Fields::EngineFaults:
                return &EngineFaults;
            case Fields::EngineWarnings:
                return &EngineWarnings;
            case Fields::EngineSpeed:
                return &EngineSpeed;
            case Fields::GeneratorFaults:
                return &GeneratorFaults;
            case Fields::GeneratorWarnings:
                return &GeneratorWarnings;
            case Fields::ResetCommand:
                return &ResetCommand;
            default:
                return nullptr;
        }
    }

    bool operator==(const GensetBinding2& a, const GensetBinding2& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.PowerFeedback == b.PowerFeedback ) && ( a.ModuleManualStatus == b.ModuleManualStatus ) && ( a.ModuleState == b.ModuleState ) && ( a.Torque == b.Torque ) && ( a.TorquePercent == b.TorquePercent ) && ( a.EngineStatus == b.EngineStatus ) && ( a.EngineFaults == b.EngineFaults ) && ( a.EngineWarnings == b.EngineWarnings ) && ( a.EngineSpeed == b.EngineSpeed ) && ( a.GeneratorFaults == b.GeneratorFaults ) && ( a.GeneratorWarnings == b.GeneratorWarnings ) && ( a.ModuleResetCommand == b.ModuleResetCommand ) && ( a.ModuleManualCommand == b.ModuleManualCommand );
    }
    bool operator!=(const GensetBinding2& a, const GensetBinding2& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* GensetBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* GensetBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::PowerFeedback:
                return &PowerFeedback;
            case Fields::ModuleManualStatus:
                return &ModuleManualStatus;
            case Fields::ModuleState:
                return &ModuleState;
            case Fields::Torque:
                return &Torque;
            case Fields::TorquePercent:
                return &TorquePercent;
            case Fields::EngineStatus:
                return &EngineStatus;
            case Fields::EngineFaults:
                return &EngineFaults;
            case Fields::EngineWarnings:
                return &EngineWarnings;
            case Fields::EngineSpeed:
                return &EngineSpeed;
            case Fields::GeneratorFaults:
                return &GeneratorFaults;
            case Fields::GeneratorWarnings:
                return &GeneratorWarnings;
            case Fields::ModuleResetCommand:
                return &ModuleResetCommand;
            case Fields::ModuleManualCommand:
                return &ModuleManualCommand;
            default:
                return nullptr;
        }
    }

    bool operator==(const DCLinkMonitorBinding& a, const DCLinkMonitorBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.Voltage == b.Voltage ) && ( a.Status == b.Status ) && ( a.Warnings == b.Warnings );
    }
    bool operator!=(const DCLinkMonitorBinding& a, const DCLinkMonitorBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* DCLinkMonitorBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* DCLinkMonitorBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::Voltage:
                return &Voltage;
            case Fields::Status:
                return &Status;
            case Fields::Warnings:
                return &Warnings;
            default:
                return nullptr;
        }
    }

    bool operator==(const SystemControllerBinding& a, const SystemControllerBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.SOCHighLimit == b.SOCHighLimit ) && ( a.SOCLowLimit == b.SOCLowLimit ) && ( a.SOCLowLowLimit == b.SOCLowLowLimit ) && ( a.BatteryConnectionMode == b.BatteryConnectionMode ) && ( a.CurrentVesselMode == b.CurrentVesselMode ) && ( a.VesselModeChangeNotCompleted == b.VesselModeChangeNotCompleted ) && ( a.ManualEnableStatus == b.ManualEnableStatus ) && ( a.ManualDisableStatus == b.ManualDisableStatus ) && ( a.ModuleManualEnableRequest == b.ModuleManualEnableRequest ) && ( a.ModuleManualDisableRequest == b.ModuleManualDisableRequest ) && ( a.AllowedVesselModes == b.AllowedVesselModes ) && ( a.FallbackMode == b.FallbackMode ) && ( a.VesselStatusWord1 == b.VesselStatusWord1 ) && ( a.SOCHighLimitCommand == b.SOCHighLimitCommand ) && ( a.SOCLowLimitCommand == b.SOCLowLimitCommand ) && ( a.SOCLowLowLimitCommand == b.SOCLowLowLimitCommand ) && ( a.BatteryConnectionModeCommand == b.BatteryConnectionModeCommand ) && ( a.IASLiveCounter == b.IASLiveCounter ) && ( a.SeriesModeCommand == b.SeriesModeCommand ) && ( a.GensetPowerLimitForConstantLoadMode == b.GensetPowerLimitForConstantLoadMode ) && ( a.AlarmStatusWord == b.AlarmStatusWord ) && ( a.FuseStatus == b.FuseStatus ) && ( a.ACIsolatorStatus == b.ACIsolatorStatus ) && ( a.VesselWarnings == b.VesselWarnings ) && ( a.FuseWarnings == b.FuseWarnings ) && ( a.IASStatusWord == b.IASStatusWord ) && ( a.VesselResetFaultsRequest == b.VesselResetFaultsRequest ) && ( a.ShoreModeRequest == b.ShoreModeRequest ) && ( a.ShoreModeStatus == b.ShoreModeStatus ) && ( a.StoreBMSCurrentLimitCharge == b.StoreBMSCurrentLimitCharge ) && ( a.StoreDCCurrentLimitBuck == b.StoreDCCurrentLimitBuck );
    }
    bool operator!=(const SystemControllerBinding& a, const SystemControllerBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* SystemControllerBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* SystemControllerBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::SOCHighLimit:
                return &SOCHighLimit;
            case Fields::SOCLowLimit:
                return &SOCLowLimit;
            case Fields::SOCLowLowLimit:
                return &SOCLowLowLimit;
            case Fields::BatteryConnectionMode:
                return &BatteryConnectionMode;
            case Fields::CurrentVesselMode:
                return &CurrentVesselMode;
            case Fields::VesselModeChangeNotCompleted:
                return &VesselModeChangeNotCompleted;
            case Fields::ManualEnableStatus:
                return &ManualEnableStatus;
            case Fields::ManualDisableStatus:
                return &ManualDisableStatus;
            case Fields::ModuleManualEnableRequest:
                return &ModuleManualEnableRequest;
            case Fields::ModuleManualDisableRequest:
                return &ModuleManualDisableRequest;
            case Fields::AllowedVesselModes:
                return &AllowedVesselModes;
            case Fields::FallbackMode:
                return &FallbackMode;
            case Fields::VesselStatusWord1:
                return &VesselStatusWord1;
            case Fields::SOCHighLimitCommand:
                return &SOCHighLimitCommand;
            case Fields::SOCLowLimitCommand:
                return &SOCLowLimitCommand;
            case Fields::SOCLowLowLimitCommand:
                return &SOCLowLowLimitCommand;
            case Fields::BatteryConnectionModeCommand:
                return &BatteryConnectionModeCommand;
            case Fields::IASLiveCounter:
                return &IASLiveCounter;
            case Fields::SeriesModeCommand:
                return &SeriesModeCommand;
            case Fields::GensetPowerLimitForConstantLoadMode:
                return &GensetPowerLimitForConstantLoadMode;
            case Fields::AlarmStatusWord:
                return &AlarmStatusWord;
            case Fields::FuseStatus:
                return &FuseStatus;
            case Fields::ACIsolatorStatus:
                return &ACIsolatorStatus;
            case Fields::VesselWarnings:
                return &VesselWarnings;
            case Fields::FuseWarnings:
                return &FuseWarnings;
            case Fields::IASStatusWord:
                return &IASStatusWord;
            case Fields::VesselResetFaultsRequest:
                return &VesselResetFaultsRequest;
            case Fields::ShoreModeRequest:
                return &ShoreModeRequest;
            case Fields::ShoreModeStatus:
                return &ShoreModeStatus;
            case Fields::StoreBMSCurrentLimitCharge:
                return &StoreBMSCurrentLimitCharge;
            case Fields::StoreDCCurrentLimitBuck:
                return &StoreDCCurrentLimitBuck;
            default:
                return nullptr;
        }
    }

    bool operator==(const SystemControllerBinding2& a, const SystemControllerBinding2& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.SOCHighLimit == b.SOCHighLimit ) && ( a.SOCLowLimit == b.SOCLowLimit ) && ( a.SOCLowLowLimit == b.SOCLowLowLimit ) && ( a.BatteryConnectionMode == b.BatteryConnectionMode ) && ( a.CurrentVesselMode == b.CurrentVesselMode ) && ( a.VesselModeChangeNotCompleted == b.VesselModeChangeNotCompleted ) && ( a.ManualEnableStatus == b.ManualEnableStatus ) && ( a.ManualDisableStatus == b.ManualDisableStatus ) && ( a.ModuleManualEnableRequest == b.ModuleManualEnableRequest ) && ( a.ModuleManualDisableRequest == b.ModuleManualDisableRequest ) && ( a.AllowedVesselModes == b.AllowedVesselModes ) && ( a.FallbackMode == b.FallbackMode ) && ( a.VesselStatusWord1 == b.VesselStatusWord1 ) && ( a.SOCHighLimitCommand == b.SOCHighLimitCommand ) && ( a.SOCLowLimitCommand == b.SOCLowLimitCommand ) && ( a.SOCLowLowLimitCommand == b.SOCLowLowLimitCommand ) && ( a.BatteryConnectionModeCommand == b.BatteryConnectionModeCommand ) && ( a.IASLiveCounter == b.IASLiveCounter ) && ( a.SeriesModeCommand == b.SeriesModeCommand ) && ( a.GensetPowerLimitForConstantLoadMode == b.GensetPowerLimitForConstantLoadMode ) && ( a.AlarmStatusWord == b.AlarmStatusWord ) && ( a.FuseStatus == b.FuseStatus ) && ( a.ACIsolatorStatus == b.ACIsolatorStatus ) && ( a.VesselWarnings == b.VesselWarnings ) && ( a.FuseWarnings == b.FuseWarnings ) && ( a.IASStatusWord == b.IASStatusWord ) && ( a.VesselResetFaultsRequest == b.VesselResetFaultsRequest ) && ( a.ShoreModeRequest == b.ShoreModeRequest ) && ( a.ShoreModeStatus == b.ShoreModeStatus ) && ( a.StoreBMSCurrentLimitCharge == b.StoreBMSCurrentLimitCharge ) && ( a.StoreDCCurrentLimitBuck == b.StoreDCCurrentLimitBuck ) && ( a.VesselModeFeedback == b.VesselModeFeedback ) && ( a.ModeReset == b.ModeReset ) && ( a.ModeResetFeedback == b.ModeResetFeedback ) && ( a.MinimumNumberOfGensetsCommand == b.MinimumNumberOfGensetsCommand ) && ( a.TotalESSChargePowerLimit == b.TotalESSChargePowerLimit );
    }
    bool operator!=(const SystemControllerBinding2& a, const SystemControllerBinding2& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* SystemControllerBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* SystemControllerBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::SOCHighLimit:
                return &SOCHighLimit;
            case Fields::SOCLowLimit:
                return &SOCLowLimit;
            case Fields::SOCLowLowLimit:
                return &SOCLowLowLimit;
            case Fields::BatteryConnectionMode:
                return &BatteryConnectionMode;
            case Fields::CurrentVesselMode:
                return &CurrentVesselMode;
            case Fields::VesselModeChangeNotCompleted:
                return &VesselModeChangeNotCompleted;
            case Fields::ManualEnableStatus:
                return &ManualEnableStatus;
            case Fields::ManualDisableStatus:
                return &ManualDisableStatus;
            case Fields::ModuleManualEnableRequest:
                return &ModuleManualEnableRequest;
            case Fields::ModuleManualDisableRequest:
                return &ModuleManualDisableRequest;
            case Fields::AllowedVesselModes:
                return &AllowedVesselModes;
            case Fields::FallbackMode:
                return &FallbackMode;
            case Fields::VesselStatusWord1:
                return &VesselStatusWord1;
            case Fields::SOCHighLimitCommand:
                return &SOCHighLimitCommand;
            case Fields::SOCLowLimitCommand:
                return &SOCLowLimitCommand;
            case Fields::SOCLowLowLimitCommand:
                return &SOCLowLowLimitCommand;
            case Fields::BatteryConnectionModeCommand:
                return &BatteryConnectionModeCommand;
            case Fields::IASLiveCounter:
                return &IASLiveCounter;
            case Fields::SeriesModeCommand:
                return &SeriesModeCommand;
            case Fields::GensetPowerLimitForConstantLoadMode:
                return &GensetPowerLimitForConstantLoadMode;
            case Fields::AlarmStatusWord:
                return &AlarmStatusWord;
            case Fields::FuseStatus:
                return &FuseStatus;
            case Fields::ACIsolatorStatus:
                return &ACIsolatorStatus;
            case Fields::VesselWarnings:
                return &VesselWarnings;
            case Fields::FuseWarnings:
                return &FuseWarnings;
            case Fields::IASStatusWord:
                return &IASStatusWord;
            case Fields::VesselResetFaultsRequest:
                return &VesselResetFaultsRequest;
            case Fields::ShoreModeRequest:
                return &ShoreModeRequest;
            case Fields::ShoreModeStatus:
                return &ShoreModeStatus;
            case Fields::StoreBMSCurrentLimitCharge:
                return &StoreBMSCurrentLimitCharge;
            case Fields::StoreDCCurrentLimitBuck:
                return &StoreDCCurrentLimitBuck;
            case Fields::VesselModeFeedback:
                return &VesselModeFeedback;
            case Fields::ModeReset:
                return &ModeReset;
            case Fields::ModeResetFeedback:
                return &ModeResetFeedback;
            case Fields::MinimumNumberOfGensetsCommand:
                return &MinimumNumberOfGensetsCommand;
            case Fields::TotalESSChargePowerLimit:
                return &TotalESSChargePowerLimit;
            default:
                return nullptr;
        }
    }

    bool operator==(const ACHouseLoadBinding& a, const ACHouseLoadBinding& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.ModuleState == b.ModuleState ) && ( a.ModuleManualStatus == b.ModuleManualStatus ) && ( a.TransformerWarnings == b.TransformerWarnings ) && ( a.TransformerFaults == b.TransformerFaults ) && ( a.Frequency == b.Frequency ) && ( a.ACVoltage == b.ACVoltage ) && ( a.DCVoltage == b.DCVoltage ) && ( a.Current == b.Current ) && ( a.Power == b.Power ) && ( a.TransformerUWindingTemperature == b.TransformerUWindingTemperature ) && ( a.TransformerVWindingTemperature == b.TransformerVWindingTemperature ) && ( a.TransformerWWindingTemperature == b.TransformerWWindingTemperature ) && ( a.FilterTemperature == b.FilterTemperature ) && ( a.ResetCommand == b.ResetCommand );
    }
    bool operator!=(const ACHouseLoadBinding& a, const ACHouseLoadBinding& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ACHouseLoadBinding::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ACHouseLoadBinding::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::ModuleState:
                return &ModuleState;
            case Fields::ModuleManualStatus:
                return &ModuleManualStatus;
            case Fields::TransformerWarnings:
                return &TransformerWarnings;
            case Fields::TransformerFaults:
                return &TransformerFaults;
            case Fields::Frequency:
                return &Frequency;
            case Fields::ACVoltage:
                return &ACVoltage;
            case Fields::DCVoltage:
                return &DCVoltage;
            case Fields::Current:
                return &Current;
            case Fields::Power:
                return &Power;
            case Fields::TransformerUWindingTemperature:
                return &TransformerUWindingTemperature;
            case Fields::TransformerVWindingTemperature:
                return &TransformerVWindingTemperature;
            case Fields::TransformerWWindingTemperature:
                return &TransformerWWindingTemperature;
            case Fields::FilterTemperature:
                return &FilterTemperature;
            case Fields::ResetCommand:
                return &ResetCommand;
            default:
                return nullptr;
        }
    }

    bool operator==(const ACHouseLoadBinding2& a, const ACHouseLoadBinding2& b)
    {
        return ( a.GlobalIndex == b.GlobalIndex ) && ( a.ModuleState == b.ModuleState ) && ( a.ModuleManualStatus == b.ModuleManualStatus ) && ( a.TransformerWarnings == b.TransformerWarnings ) && ( a.TransformerFaults == b.TransformerFaults ) && ( a.Frequency == b.Frequency ) && ( a.ACVoltage == b.ACVoltage ) && ( a.DCVoltage == b.DCVoltage ) && ( a.Current == b.Current ) && ( a.Power == b.Power ) && ( a.TransformerUWindingTemperature == b.TransformerUWindingTemperature ) && ( a.TransformerVWindingTemperature == b.TransformerVWindingTemperature ) && ( a.TransformerWWindingTemperature == b.TransformerWWindingTemperature ) && ( a.FilterTemperature == b.FilterTemperature ) && ( a.ModuleResetCommand == b.ModuleResetCommand ) && ( a.ModuleManualCommand == b.ModuleManualCommand );
    }
    bool operator!=(const ACHouseLoadBinding2& a, const ACHouseLoadBinding2& b)
    {
        return !(a==b);
    }

    template<>
    const HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex* ACHouseLoadBinding2::GetField<HamJet::Types::HJTypes::ExternalElectricalSystemFunctionIndex>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::GlobalIndex:
                return &GlobalIndex;
            default:
                return nullptr;
        }
    }

    template<>
    const HamJet::Types::HJTypes::HoldingRegisterAddress* ACHouseLoadBinding2::GetField<HamJet::Types::HJTypes::HoldingRegisterAddress>( Fields field ) const
    {
        switch ( field )
        {
            case Fields::ModuleState:
                return &ModuleState;
            case Fields::ModuleManualStatus:
                return &ModuleManualStatus;
            case Fields::TransformerWarnings:
                return &TransformerWarnings;
            case Fields::TransformerFaults:
                return &TransformerFaults;
            case Fields::Frequency:
                return &Frequency;
            case Fields::ACVoltage:
                return &ACVoltage;
            case Fields::DCVoltage:
                return &DCVoltage;
            case Fields::Current:
                return &Current;
            case Fields::Power:
                return &Power;
            case Fields::TransformerUWindingTemperature:
                return &TransformerUWindingTemperature;
            case Fields::TransformerVWindingTemperature:
                return &TransformerVWindingTemperature;
            case Fields::TransformerWWindingTemperature:
                return &TransformerWWindingTemperature;
            case Fields::FilterTemperature:
                return &FilterTemperature;
            case Fields::ModuleResetCommand:
                return &ModuleResetCommand;
            case Fields::ModuleManualCommand:
                return &ModuleManualCommand;
            default:
                return nullptr;
        }
    }


}
