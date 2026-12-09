/// Protocol level HJTypes formats definition, version 1.0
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
#include "HJTypes/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::HJTypes {

    // Enums

    // Boot message
    const char* ToString(BootMessageID myBootMessageID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBootMessageID)
        {
        case BootMessageID::DEPRECATEDCommandFindNodes:
            return "DEPRECATEDCommandFindNodes";
        case BootMessageID::DEPRECATEDResponseNode:
            return "DEPRECATEDResponseNode";
        case BootMessageID::CommandSelect:
            return "CommandSelect";
        case BootMessageID::ResponseSelected:
            return "ResponseSelected";
        case BootMessageID::CommandStartWrite:
            return "CommandStartWrite";
        case BootMessageID::ResponseStarted:
            return "ResponseStarted";
        case BootMessageID::CommandWrite:
            return "CommandWrite";
        case BootMessageID::ResponseWrittenUNUSED:
            return "ResponseWrittenUNUSED";
        case BootMessageID::CommandGetCRC:
            return "CommandGetCRC";
        case BootMessageID::ResponseCRC:
            return "ResponseCRC";
        case BootMessageID::CommandGo:
            return "CommandGo";
        case BootMessageID::ResponseDone:
            return "ResponseDone";
        case BootMessageID::CommandExit:
            return "CommandExit";
        case BootMessageID::ResponseExiting:
            return "ResponseExiting";
        case BootMessageID::CommandDeselect:
            return "CommandDeselect";
        case BootMessageID::ResponseDeselected:
            return "ResponseDeselected";
        case BootMessageID::CommandPingBoot:
            return "CommandPingBoot";
        case BootMessageID::ResponseBootPong:
            return "ResponseBootPong";
        case BootMessageID::CommandGetBootStatus:
            return "CommandGetBootStatus";
        case BootMessageID::ResponseBootStatus:
            return "ResponseBootStatus";
        case BootMessageID::CommandFindNodes:
            return "CommandFindNodes";
        case BootMessageID::ResponseNodeFound:
            return "ResponseNodeFound";
        case BootMessageID::CommandGetPackageVersion:
            return "CommandGetPackageVersion";
        case BootMessageID::ResponsePackageVersion:
            return "ResponsePackageVersion";
        case BootMessageID::CommandGetAppVersion:
            return "CommandGetAppVersion";
        case BootMessageID::ResponseAppVersion:
            return "ResponseAppVersion";
        case BootMessageID::CommandGetBootVersion:
            return "CommandGetBootVersion";
        case BootMessageID::ResponseBootVersion:
            return "ResponseBootVersion";
        case BootMessageID::CommandUnlockReset:
            return "CommandUnlockReset";
        case BootMessageID::ResponseUnlockedUNUSED:
            return "ResponseUnlockedUNUSED";
        case BootMessageID::CommandResetProcessor:
            return "CommandResetProcessor";
        case BootMessageID::ResponseResetUNUSED:
            return "ResponseResetUNUSED";
        default:
            return nullptr;
        }
    }

    BootMessageID StringTo(const char* pinput, BootMessageID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "DEPRECATEDCommandFindNodes" ) == 0)
           )
        {
            return BootMessageID::DEPRECATEDCommandFindNodes;
        }
        if((strcmp(pinput, "DEPRECATEDResponseNode" ) == 0)
           )
        {
            return BootMessageID::DEPRECATEDResponseNode;
        }
        if((strcmp(pinput, "CommandSelect" ) == 0)
           )
        {
            return BootMessageID::CommandSelect;
        }
        if((strcmp(pinput, "ResponseSelected" ) == 0)
           )
        {
            return BootMessageID::ResponseSelected;
        }
        if((strcmp(pinput, "CommandStartWrite" ) == 0)
           )
        {
            return BootMessageID::CommandStartWrite;
        }
        if((strcmp(pinput, "ResponseStarted" ) == 0)
           )
        {
            return BootMessageID::ResponseStarted;
        }
        if((strcmp(pinput, "CommandWrite" ) == 0)
           )
        {
            return BootMessageID::CommandWrite;
        }
        if((strcmp(pinput, "ResponseWrittenUNUSED" ) == 0)
           )
        {
            return BootMessageID::ResponseWrittenUNUSED;
        }
        if((strcmp(pinput, "CommandGetCRC" ) == 0)
           )
        {
            return BootMessageID::CommandGetCRC;
        }
        if((strcmp(pinput, "ResponseCRC" ) == 0)
           )
        {
            return BootMessageID::ResponseCRC;
        }
        if((strcmp(pinput, "CommandGo" ) == 0)
           )
        {
            return BootMessageID::CommandGo;
        }
        if((strcmp(pinput, "ResponseDone" ) == 0)
           )
        {
            return BootMessageID::ResponseDone;
        }
        if((strcmp(pinput, "CommandExit" ) == 0)
           )
        {
            return BootMessageID::CommandExit;
        }
        if((strcmp(pinput, "ResponseExiting" ) == 0)
           )
        {
            return BootMessageID::ResponseExiting;
        }
        if((strcmp(pinput, "CommandDeselect" ) == 0)
           )
        {
            return BootMessageID::CommandDeselect;
        }
        if((strcmp(pinput, "ResponseDeselected" ) == 0)
           )
        {
            return BootMessageID::ResponseDeselected;
        }
        if((strcmp(pinput, "CommandPingBoot" ) == 0)
           )
        {
            return BootMessageID::CommandPingBoot;
        }
        if((strcmp(pinput, "ResponseBootPong" ) == 0)
           )
        {
            return BootMessageID::ResponseBootPong;
        }
        if((strcmp(pinput, "CommandGetBootStatus" ) == 0)
           )
        {
            return BootMessageID::CommandGetBootStatus;
        }
        if((strcmp(pinput, "ResponseBootStatus" ) == 0)
           )
        {
            return BootMessageID::ResponseBootStatus;
        }
        if((strcmp(pinput, "CommandFindNodes" ) == 0)
           )
        {
            return BootMessageID::CommandFindNodes;
        }
        if((strcmp(pinput, "ResponseNodeFound" ) == 0)
           )
        {
            return BootMessageID::ResponseNodeFound;
        }
        if((strcmp(pinput, "CommandGetPackageVersion" ) == 0)
           )
        {
            return BootMessageID::CommandGetPackageVersion;
        }
        if((strcmp(pinput, "ResponsePackageVersion" ) == 0)
           )
        {
            return BootMessageID::ResponsePackageVersion;
        }
        if((strcmp(pinput, "CommandGetAppVersion" ) == 0)
           )
        {
            return BootMessageID::CommandGetAppVersion;
        }
        if((strcmp(pinput, "ResponseAppVersion" ) == 0)
           )
        {
            return BootMessageID::ResponseAppVersion;
        }
        if((strcmp(pinput, "CommandGetBootVersion" ) == 0)
           )
        {
            return BootMessageID::CommandGetBootVersion;
        }
        if((strcmp(pinput, "ResponseBootVersion" ) == 0)
           )
        {
            return BootMessageID::ResponseBootVersion;
        }
        if((strcmp(pinput, "CommandUnlockReset" ) == 0)
           )
        {
            return BootMessageID::CommandUnlockReset;
        }
        if((strcmp(pinput, "ResponseUnlockedUNUSED" ) == 0)
           )
        {
            return BootMessageID::ResponseUnlockedUNUSED;
        }
        if((strcmp(pinput, "CommandResetProcessor" ) == 0)
           )
        {
            return BootMessageID::CommandResetProcessor;
        }
        if((strcmp(pinput, "ResponseResetUNUSED" ) == 0)
           )
        {
            return BootMessageID::ResponseResetUNUSED;
        }
        return fallback;

    }

    // Codes for special warm-reset instructions from App => Boot-Loader.
    // Format is effectively IIII~IIII
    // Where IIII = Instruction Code.
    // The NOT-check-nybble limits the number of these to a maximum of 16.
    const char* ToString(BootInstructionCode myBootInstructionCode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBootInstructionCode)
        {
        case BootInstructionCode::NoOp:
            return "No-Op";
        case BootInstructionCode::WritePin:
            return "Write Pin";
        default:
            return nullptr;
        }
    }

    BootInstructionCode StringTo(const char* pinput, BootInstructionCode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No-Op" ) == 0)
           )
        {
            return BootInstructionCode::NoOp;
        }
        if((strcmp(pinput, "Write Pin" ) == 0)
           )
        {
            return BootInstructionCode::WritePin;
        }
        return fallback;

    }

    // Specifies a Node F/W type AND its current H/W-S/W interface for the
    // HJ-Generic Product Family.
    // Whenever a H/W change is made that is incompatible with existing S/W a new
    // number is allocated.
    // There is no partitioning of this number space into Node types - you just
    // allocate the next available number.
    const char* ToString(EnvironmentDescriptor myEnvironmentDescriptor, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEnvironmentDescriptor)
        {
        case EnvironmentDescriptor::Invalid:
            return "Invalid";
        case EnvironmentDescriptor::E1_F3DiscoveryF303:
            return "E1_F3DiscoveryF303";
        case EnvironmentDescriptor::E2_F4DiscoveryF407:
            return "E2_F4DiscoveryF407";
        case EnvironmentDescriptor::E3_PLEmainF303:
            return "E3_PLEmainF303";
        case EnvironmentDescriptor::E4_PLEmainF303_v1:
            return "E4_PLEmainF303_v1";
        case EnvironmentDescriptor::E5_DMIUmainF405:
            return "E5_DMIUmainF405";
        case EnvironmentDescriptor::E6_DMIUmainF405_v1:
            return "E6_DMIUmainF405_v1";
        case EnvironmentDescriptor::E7_DMIUsecF303:
            return "E7_DMIUsecF303";
        case EnvironmentDescriptor::E8_DMIUsecF303_v1:
            return "E8_DMIUsecF303_v1";
        case EnvironmentDescriptor::E9_PLEmainF405:
            return "E9_PLEmainF405";
        case EnvironmentDescriptor::E10_PLEmainF405_v2:
            return "E10_PLEmainF405_v2";
        case EnvironmentDescriptor::E11_PLEethF469:
            return "E11_PLEethF469";
        case EnvironmentDescriptor::E12_PLEethF469_v2:
            return "E12_PLEethF469_v2";
        case EnvironmentDescriptor::E13_ESCUmainF303:
            return "E13_ESCUmainF303";
        case EnvironmentDescriptor::E14_ESCUethF469:
            return "E14_ESCUethF469";
        case EnvironmentDescriptor::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    EnvironmentDescriptor StringTo(const char* pinput, EnvironmentDescriptor fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return EnvironmentDescriptor::Invalid;
        }
        if((strcmp(pinput, "E1_F3DiscoveryF303" ) == 0)
           )
        {
            return EnvironmentDescriptor::E1_F3DiscoveryF303;
        }
        if((strcmp(pinput, "E2_F4DiscoveryF407" ) == 0)
           )
        {
            return EnvironmentDescriptor::E2_F4DiscoveryF407;
        }
        if((strcmp(pinput, "E3_PLEmainF303" ) == 0)
           )
        {
            return EnvironmentDescriptor::E3_PLEmainF303;
        }
        if((strcmp(pinput, "E4_PLEmainF303_v1" ) == 0)
           )
        {
            return EnvironmentDescriptor::E4_PLEmainF303_v1;
        }
        if((strcmp(pinput, "E5_DMIUmainF405" ) == 0)
           )
        {
            return EnvironmentDescriptor::E5_DMIUmainF405;
        }
        if((strcmp(pinput, "E6_DMIUmainF405_v1" ) == 0)
           )
        {
            return EnvironmentDescriptor::E6_DMIUmainF405_v1;
        }
        if((strcmp(pinput, "E7_DMIUsecF303" ) == 0)
           )
        {
            return EnvironmentDescriptor::E7_DMIUsecF303;
        }
        if((strcmp(pinput, "E8_DMIUsecF303_v1" ) == 0)
           )
        {
            return EnvironmentDescriptor::E8_DMIUsecF303_v1;
        }
        if((strcmp(pinput, "E9_PLEmainF405" ) == 0)
           )
        {
            return EnvironmentDescriptor::E9_PLEmainF405;
        }
        if((strcmp(pinput, "E10_PLEmainF405_v2" ) == 0)
           )
        {
            return EnvironmentDescriptor::E10_PLEmainF405_v2;
        }
        if((strcmp(pinput, "E11_PLEethF469" ) == 0)
           )
        {
            return EnvironmentDescriptor::E11_PLEethF469;
        }
        if((strcmp(pinput, "E12_PLEethF469_v2" ) == 0)
           )
        {
            return EnvironmentDescriptor::E12_PLEethF469_v2;
        }
        if((strcmp(pinput, "E13_ESCUmainF303" ) == 0)
           )
        {
            return EnvironmentDescriptor::E13_ESCUmainF303;
        }
        if((strcmp(pinput, "E14_ESCUethF469" ) == 0)
           )
        {
            return EnvironmentDescriptor::E14_ESCUethF469;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return EnvironmentDescriptor::Unknown;
        }
        return fallback;

    }

    // Associates an application name with an ID for the HJ-Generic Product Family.
    // Applications are specific to a Unit Micro but can support multiple
    // EnvironmentDescriptors.
    const char* ToString(AppType myAppType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAppType)
        {
        case AppType::Invalid:
            return "Invalid";
        case AppType::F3DiscoveryBootloader:
            return "F3DiscoveryBootloader";
        case AppType::F4DiscoveryBootloader:
            return "F4DiscoveryBootloader";
        case AppType::PLEmainBootloader:
            return "PLEmain Bootloader";
        case AppType::PLEmainHWV:
            return "PLEmain HWV";
        case AppType::PropulsionLineEmulator:
            return "Propulsion Line Emulator";
        case AppType::DMIUmainBootloader:
            return "DMIUmain Bootloader";
        case AppType::DMIUsecBootloader:
            return "DMIUsec Bootloader";
        case AppType::DMIUApplicationFirmware:
            return "DMIU Application Firmware";
        case AppType::PLEethBootloader:
            return "PLEeth Bootloader";
        case AppType::PLEethHWV:
            return "PLEeth HWV";
        case AppType::PLEEthernetExtension:
            return "PLE Ethernet Extension";
        case AppType::DMIUmainHWV:
            return "DMIUmain HWV";
        case AppType::DMIUsecHWV:
            return "DMIUsec HWV";
        case AppType::ESCUControlNode:
            return "ESCUControlNode";
        case AppType::ESCUBusGuardianNode:
            return "ESCUBusGuardianNode";
        case AppType::ESCUmainHWV:
            return "ESCUmain HWV";
        case AppType::ESCUethHWV:
            return "ESCUeth HWV";
        case AppType::Experiment:
            return "Experiment";
        case AppType::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    AppType StringTo(const char* pinput, AppType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return AppType::Invalid;
        }
        if((strcmp(pinput, "F3DiscoveryBootloader" ) == 0)
           )
        {
            return AppType::F3DiscoveryBootloader;
        }
        if((strcmp(pinput, "F4DiscoveryBootloader" ) == 0)
           )
        {
            return AppType::F4DiscoveryBootloader;
        }
        if((strcmp(pinput, "PLEmain Bootloader" ) == 0)
           )
        {
            return AppType::PLEmainBootloader;
        }
        if((strcmp(pinput, "PLEmain HWV" ) == 0)
           )
        {
            return AppType::PLEmainHWV;
        }
        if((strcmp(pinput, "Propulsion Line Emulator" ) == 0)
           )
        {
            return AppType::PropulsionLineEmulator;
        }
        if((strcmp(pinput, "DMIUmain Bootloader" ) == 0)
           )
        {
            return AppType::DMIUmainBootloader;
        }
        if((strcmp(pinput, "DMIUsec Bootloader" ) == 0)
           )
        {
            return AppType::DMIUsecBootloader;
        }
        if((strcmp(pinput, "DMIU Application Firmware" ) == 0)
           )
        {
            return AppType::DMIUApplicationFirmware;
        }
        if((strcmp(pinput, "PLEeth Bootloader" ) == 0)
           )
        {
            return AppType::PLEethBootloader;
        }
        if((strcmp(pinput, "PLEeth HWV" ) == 0)
           )
        {
            return AppType::PLEethHWV;
        }
        if((strcmp(pinput, "PLE Ethernet Extension" ) == 0)
           )
        {
            return AppType::PLEEthernetExtension;
        }
        if((strcmp(pinput, "DMIUmain HWV" ) == 0)
           )
        {
            return AppType::DMIUmainHWV;
        }
        if((strcmp(pinput, "DMIUsec HWV" ) == 0)
           )
        {
            return AppType::DMIUsecHWV;
        }
        if((strcmp(pinput, "ESCUControlNode" ) == 0)
           )
        {
            return AppType::ESCUControlNode;
        }
        if((strcmp(pinput, "ESCUBusGuardianNode" ) == 0)
           )
        {
            return AppType::ESCUBusGuardianNode;
        }
        if((strcmp(pinput, "ESCUmain HWV" ) == 0)
           )
        {
            return AppType::ESCUmainHWV;
        }
        if((strcmp(pinput, "ESCUeth HWV" ) == 0)
           )
        {
            return AppType::ESCUethHWV;
        }
        if((strcmp(pinput, "Experiment" ) == 0)
           )
        {
            return AppType::Experiment;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return AppType::Unknown;
        }
        return fallback;

    }

    // Associates a Unit Type name with an ID for the HJ-Generic Product Family.
    const char* ToString(UnitType myUnitType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myUnitType)
        {
        case UnitType::Invalid:
            return "Invalid";
        case UnitType::PLE:
            return "PLE";
        case UnitType::DMIU:
            return "DMIU";
        case UnitType::ESCU:
            return "ESCU";
        case UnitType::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    UnitType StringTo(const char* pinput, UnitType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return UnitType::Invalid;
        }
        if((strcmp(pinput, "PLE" ) == 0)
           )
        {
            return UnitType::PLE;
        }
        if((strcmp(pinput, "DMIU" ) == 0)
           )
        {
            return UnitType::DMIU;
        }
        if((strcmp(pinput, "ESCU" ) == 0)
           )
        {
            return UnitType::ESCU;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return UnitType::Unknown;
        }
        return fallback;

    }

    // Version Stages.
    const char* ToString(VersionStage myVersionStage, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVersionStage)
        {
        case VersionStage::Release:
            return "Release";
        case VersionStage::ReleaseCandidate:
            return abbreviated ? "-RC" : "ReleaseCandidate";
        case VersionStage::Beta:
            return abbreviated ? "-BETA" : "Beta";
        case VersionStage::InDevelopment:
            return abbreviated ? "-DEV" : "InDevelopment";
        default:
            return nullptr;
        }
    }

    VersionStage StringTo(const char* pinput, VersionStage fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Release" ) == 0)
           )
        {
            return VersionStage::Release;
        }
        if((strcmp(pinput, "ReleaseCandidate" ) == 0)
           || (strcmp(pinput, "-RC") == 0))
        {
            return VersionStage::ReleaseCandidate;
        }
        if((strcmp(pinput, "Beta" ) == 0)
           || (strcmp(pinput, "-BETA") == 0))
        {
            return VersionStage::Beta;
        }
        if((strcmp(pinput, "InDevelopment" ) == 0)
           || (strcmp(pinput, "-DEV") == 0))
        {
            return VersionStage::InDevelopment;
        }
        return fallback;

    }

    // Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect
    // Parameter Number) in SAE-J1939.
    const char* ToString(DiagnosticCode myDiagnosticCode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDiagnosticCode)
        {
        case DiagnosticCode::None:
            return "None";
        case DiagnosticCode::HJFirstSPN:
            return "HJ First SPN";
        case DiagnosticCode::FirstElectricalSystemDiagnosticCode:
            return "First Electrical System Diagnostic Code";
        case DiagnosticCode::LastElectricalSystemDiagnosticCode:
            return "Last Electrical System Diagnostic Code";
        case DiagnosticCode::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    DiagnosticCode StringTo(const char* pinput, DiagnosticCode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return DiagnosticCode::None;
        }
        if((strcmp(pinput, "HJ First SPN" ) == 0)
           )
        {
            return DiagnosticCode::HJFirstSPN;
        }
        if((strcmp(pinput, "First Electrical System Diagnostic Code" ) == 0)
           )
        {
            return DiagnosticCode::FirstElectricalSystemDiagnosticCode;
        }
        if((strcmp(pinput, "Last Electrical System Diagnostic Code" ) == 0)
           )
        {
            return DiagnosticCode::LastElectricalSystemDiagnosticCode;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return DiagnosticCode::Invalid;
        }
        return fallback;

    }

    // Error Code - Identifies the status of a diagnostic entry. Analogous to FMI
    // (Failure Mode Indicator) in SAE-J1939.
    const char* ToString(FailureCode myFailureCode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myFailureCode)
        {
        case FailureCode::NoFailure:
            return "No Failure";
        case FailureCode::Failure:
            return "Failure";
        case FailureCode::AboveHighThresholdFailure:
            return "Above High Threshold Failure";
        case FailureCode::BelowLowThresholdFailure:
            return "Below Low Threshold Failure";
        case FailureCode::LostFunctionalityFailure:
            return "Lost Functionality Failure";
        case FailureCode::LostRedundancyFailure:
            return "Lost Redundancy Failure";
        case FailureCode::NeverRedundantFailure:
            return "Never Redundant Failure";
        case FailureCode::NeverFunctionalFailure:
            return "Never Functional Failure";
        case FailureCode::NotAvailable:
            return "Not Available";
        default:
            return nullptr;
        }
    }

    FailureCode StringTo(const char* pinput, FailureCode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Failure" ) == 0)
           )
        {
            return FailureCode::NoFailure;
        }
        if((strcmp(pinput, "Failure" ) == 0)
           )
        {
            return FailureCode::Failure;
        }
        if((strcmp(pinput, "Above High Threshold Failure" ) == 0)
           )
        {
            return FailureCode::AboveHighThresholdFailure;
        }
        if((strcmp(pinput, "Below Low Threshold Failure" ) == 0)
           )
        {
            return FailureCode::BelowLowThresholdFailure;
        }
        if((strcmp(pinput, "Lost Functionality Failure" ) == 0)
           )
        {
            return FailureCode::LostFunctionalityFailure;
        }
        if((strcmp(pinput, "Lost Redundancy Failure" ) == 0)
           )
        {
            return FailureCode::LostRedundancyFailure;
        }
        if((strcmp(pinput, "Never Redundant Failure" ) == 0)
           )
        {
            return FailureCode::NeverRedundantFailure;
        }
        if((strcmp(pinput, "Never Functional Failure" ) == 0)
           )
        {
            return FailureCode::NeverFunctionalFailure;
        }
        if((strcmp(pinput, "Not Available" ) == 0)
           )
        {
            return FailureCode::NotAvailable;
        }
        return fallback;

    }

    // Non-volatile file-system directory names. This is the base type that all specific
    // systems should emulate to define their specific list of directories.
    const char* ToString(DirectoryID myDirectoryID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDirectoryID)
        {
        case DirectoryID::Root:
            return "Root";
        case DirectoryID::Last:
            return "Last";
        default:
            return nullptr;
        }
    }

    DirectoryID StringTo(const char* pinput, DirectoryID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Root" ) == 0)
           )
        {
            return DirectoryID::Root;
        }
        if((strcmp(pinput, "Last" ) == 0)
           )
        {
            return DirectoryID::Last;
        }
        return fallback;

    }

    // Types of processor resets that can occur.
    const char* ToString(ResetType myResetType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myResetType)
        {
        case ResetType::Unknown:
            return "Unknown";
        case ResetType::Normal:
            return "Normal";
        case ResetType::Watchdog:
            return "Watchdog";
        case ResetType::Brownout:
            return "Brownout";
        case ResetType::SoftwareReset:
            return "SoftwareReset";
        case ResetType::LowPowerManagement:
            return "LowPowerManagement";
        case ResetType::ResetPin:
            return "ResetPin";
        case ResetType::OverTemperature:
            return "OverTemperature";
        case ResetType::ToBoot:
            return "ToBoot";
        case ResetType::HardFault:
            return "HardFault";
        case ResetType::MemManageFault:
            return "MemManageFault";
        case ResetType::BusFault:
            return "BusFault";
        case ResetType::UsageFault:
            return "UsageFault";
        case ResetType::SoftwareInterrupt:
            return "SoftwareInterrupt";
        case ResetType::NonMaskableInterrupt:
            return "NonMaskableInterrupt";
        case ResetType::ProgramAbort:
            return "ProgramAbort";
        case ResetType::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    ResetType StringTo(const char* pinput, ResetType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ResetType::Unknown;
        }
        if((strcmp(pinput, "Normal" ) == 0)
           )
        {
            return ResetType::Normal;
        }
        if((strcmp(pinput, "Watchdog" ) == 0)
           )
        {
            return ResetType::Watchdog;
        }
        if((strcmp(pinput, "Brownout" ) == 0)
           )
        {
            return ResetType::Brownout;
        }
        if((strcmp(pinput, "SoftwareReset" ) == 0)
           )
        {
            return ResetType::SoftwareReset;
        }
        if((strcmp(pinput, "LowPowerManagement" ) == 0)
           )
        {
            return ResetType::LowPowerManagement;
        }
        if((strcmp(pinput, "ResetPin" ) == 0)
           )
        {
            return ResetType::ResetPin;
        }
        if((strcmp(pinput, "OverTemperature" ) == 0)
           )
        {
            return ResetType::OverTemperature;
        }
        if((strcmp(pinput, "ToBoot" ) == 0)
           )
        {
            return ResetType::ToBoot;
        }
        if((strcmp(pinput, "HardFault" ) == 0)
           )
        {
            return ResetType::HardFault;
        }
        if((strcmp(pinput, "MemManageFault" ) == 0)
           )
        {
            return ResetType::MemManageFault;
        }
        if((strcmp(pinput, "BusFault" ) == 0)
           )
        {
            return ResetType::BusFault;
        }
        if((strcmp(pinput, "UsageFault" ) == 0)
           )
        {
            return ResetType::UsageFault;
        }
        if((strcmp(pinput, "SoftwareInterrupt" ) == 0)
           )
        {
            return ResetType::SoftwareInterrupt;
        }
        if((strcmp(pinput, "NonMaskableInterrupt" ) == 0)
           )
        {
            return ResetType::NonMaskableInterrupt;
        }
        if((strcmp(pinput, "ProgramAbort" ) == 0)
           )
        {
            return ResetType::ProgramAbort;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ResetType::Invalid;
        }
        return fallback;

    }

    // Defines a group of products such as a Control System.
    // Used to indicate how to interpret other Identity elements (such as
    // HWDescriptor and ApplicationID).
    const char* ToString(ProductFamily myProductFamily, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myProductFamily)
        {
        case ProductFamily::Invalid:
            return "Invalid";
        case ProductFamily::blueArrow:
            return "blueArrow";
        case ProductFamily::bA2:
            return "bA2";
        case ProductFamily::AVX3:
            return "AVX3";
        case ProductFamily::HJGeneric:
            return "HJGeneric";
        case ProductFamily::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    ProductFamily StringTo(const char* pinput, ProductFamily fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ProductFamily::Invalid;
        }
        if((strcmp(pinput, "blueArrow" ) == 0)
           )
        {
            return ProductFamily::blueArrow;
        }
        if((strcmp(pinput, "bA2" ) == 0)
           )
        {
            return ProductFamily::bA2;
        }
        if((strcmp(pinput, "AVX3" ) == 0)
           )
        {
            return ProductFamily::AVX3;
        }
        if((strcmp(pinput, "HJGeneric" ) == 0)
           )
        {
            return ProductFamily::HJGeneric;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ProductFamily::Unknown;
        }
        return fallback;

    }

    // Describes the type of target processor.
    // Used to check software compatibility with the actual platform.
    const char* ToString(uPType myuPType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myuPType)
        {
        case uPType::Invalid:
            return "Invalid";
        case uPType::STM32F10x:
            return "STM32F10x";
        case uPType::STM32F2xx:
            return "STM32F2xx";
        case uPType::OMAP3:
            return "OMAP3";
        case uPType::imx6:
            return "imx6";
        case uPType::STM32F3xx:
            return "STM32F3xx";
        case uPType::STM32F4xx:
            return "STM32F4xx";
        case uPType::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    uPType StringTo(const char* pinput, uPType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return uPType::Invalid;
        }
        if((strcmp(pinput, "STM32F10x" ) == 0)
           )
        {
            return uPType::STM32F10x;
        }
        if((strcmp(pinput, "STM32F2xx" ) == 0)
           )
        {
            return uPType::STM32F2xx;
        }
        if((strcmp(pinput, "OMAP3" ) == 0)
           )
        {
            return uPType::OMAP3;
        }
        if((strcmp(pinput, "imx6" ) == 0)
           )
        {
            return uPType::imx6;
        }
        if((strcmp(pinput, "STM32F3xx" ) == 0)
           )
        {
            return uPType::STM32F3xx;
        }
        if((strcmp(pinput, "STM32F4xx" ) == 0)
           )
        {
            return uPType::STM32F4xx;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return uPType::Unknown;
        }
        return fallback;

    }

    const char* ToString(LabelType myLabelType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myLabelType)
        {
        case LabelType::Invalid:
            return "Invalid";
        case LabelType::IdentityUnitPartNumber:
            return "Identity Unit Part Number";
        case LabelType::IdentityUnitSerialNumber:
            return "Identity Unit Serial Number";
        case LabelType::IdentityUnitRevision:
            return "Identity Unit Revision";
        case LabelType::IdentitySubAssemblyPartNumber:
            return "Identity Sub-Assembly Part Number";
        case LabelType::IdentitySubAssemblySerialNumber:
            return "Identity Sub-Assembly Serial Number";
        case LabelType::IdentitySubAssemblyRevision:
            return "Identity Sub-Assembly Revision";
        default:
            return nullptr;
        }
    }

    LabelType StringTo(const char* pinput, LabelType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return LabelType::Invalid;
        }
        if((strcmp(pinput, "Identity Unit Part Number" ) == 0)
           )
        {
            return LabelType::IdentityUnitPartNumber;
        }
        if((strcmp(pinput, "Identity Unit Serial Number" ) == 0)
           )
        {
            return LabelType::IdentityUnitSerialNumber;
        }
        if((strcmp(pinput, "Identity Unit Revision" ) == 0)
           )
        {
            return LabelType::IdentityUnitRevision;
        }
        if((strcmp(pinput, "Identity Sub-Assembly Part Number" ) == 0)
           )
        {
            return LabelType::IdentitySubAssemblyPartNumber;
        }
        if((strcmp(pinput, "Identity Sub-Assembly Serial Number" ) == 0)
           )
        {
            return LabelType::IdentitySubAssemblySerialNumber;
        }
        if((strcmp(pinput, "Identity Sub-Assembly Revision" ) == 0)
           )
        {
            return LabelType::IdentitySubAssemblyRevision;
        }
        return fallback;

    }

    // Defines the 'maturity' of a produced Unit.
    // Used to indicate if a Unit is OK to go on a real live vessel and actively
    // participate in vessel control.
    // Values were chosen so that 'OK' is around mid-range, and are designed as [nybble][~nybble].
    // This may or may not prove to be a useful convention to continue with. Feel free to abandon it if it becomes a pain.
    const char* ToString(UnitMaturity myUnitMaturity, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myUnitMaturity)
        {
        case UnitMaturity::Invalid:
            return "Invalid";
        case UnitMaturity::Virgin:
            return "Virgin";
        case UnitMaturity::ReturnedFromField:
            return "ReturnedFromField";
        case UnitMaturity::FieldReady:
            return "FieldReady";
        case UnitMaturity::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    UnitMaturity StringTo(const char* pinput, UnitMaturity fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return UnitMaturity::Invalid;
        }
        if((strcmp(pinput, "Virgin" ) == 0)
           )
        {
            return UnitMaturity::Virgin;
        }
        if((strcmp(pinput, "ReturnedFromField" ) == 0)
           )
        {
            return UnitMaturity::ReturnedFromField;
        }
        if((strcmp(pinput, "FieldReady" ) == 0)
           )
        {
            return UnitMaturity::FieldReady;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return UnitMaturity::Unknown;
        }
        return fallback;

    }

    // State of a button
    const char* ToString(ButtonState myButtonState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myButtonState)
        {
        case ButtonState::IsUnknown:
            return "Is Unknown";
        case ButtonState::IsUp:
            return "Is Up";
        case ButtonState::IsPressed:
            return "Is Pressed";
        case ButtonState::IsHeld:
            return "Is Held";
        case ButtonState::IsStuck:
            return "Is Stuck";
        case ButtonState::IsNotFitted:
            return "Is Not Fitted";
        default:
            return nullptr;
        }
    }

    ButtonState StringTo(const char* pinput, ButtonState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Is Unknown" ) == 0)
           )
        {
            return ButtonState::IsUnknown;
        }
        if((strcmp(pinput, "Is Up" ) == 0)
           )
        {
            return ButtonState::IsUp;
        }
        if((strcmp(pinput, "Is Pressed" ) == 0)
           )
        {
            return ButtonState::IsPressed;
        }
        if((strcmp(pinput, "Is Held" ) == 0)
           )
        {
            return ButtonState::IsHeld;
        }
        if((strcmp(pinput, "Is Stuck" ) == 0)
           )
        {
            return ButtonState::IsStuck;
        }
        if((strcmp(pinput, "Is Not Fitted" ) == 0)
           )
        {
            return ButtonState::IsNotFitted;
        }
        return fallback;

    }

    // Event caused by interpretation of received ButtonStates
    const char* ToString(ButtonEvent myButtonEvent, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myButtonEvent)
        {
        case ButtonEvent::None:
            return "None";
        case ButtonEvent::Pressed:
            return "Pressed";
        case ButtonEvent::Held:
            return "Held";
        case ButtonEvent::Stuck:
            return "Stuck";
        case ButtonEvent::ShortPress:
            return "Short Press";
        case ButtonEvent::LongPress:
            return "Long Press";
        case ButtonEvent::Unstuck:
            return "Unstuck";
        case ButtonEvent::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    ButtonEvent StringTo(const char* pinput, ButtonEvent fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ButtonEvent::None;
        }
        if((strcmp(pinput, "Pressed" ) == 0)
           )
        {
            return ButtonEvent::Pressed;
        }
        if((strcmp(pinput, "Held" ) == 0)
           )
        {
            return ButtonEvent::Held;
        }
        if((strcmp(pinput, "Stuck" ) == 0)
           )
        {
            return ButtonEvent::Stuck;
        }
        if((strcmp(pinput, "Short Press" ) == 0)
           )
        {
            return ButtonEvent::ShortPress;
        }
        if((strcmp(pinput, "Long Press" ) == 0)
           )
        {
            return ButtonEvent::LongPress;
        }
        if((strcmp(pinput, "Unstuck" ) == 0)
           )
        {
            return ButtonEvent::Unstuck;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ButtonEvent::Invalid;
        }
        return fallback;

    }

    // The language used when displaying information to the user.
    const char* ToString(LanguageCode myLanguageCode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myLanguageCode)
        {
        case LanguageCode::English:
            return "English";
        default:
            return nullptr;
        }
    }

    LanguageCode StringTo(const char* pinput, LanguageCode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "English" ) == 0)
           )
        {
            return LanguageCode::English;
        }
        return fallback;

    }

    const char* ToString(VesselImage myVesselImage, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVesselImage)
        {
        case VesselImage::GenericFlatBow:
            return abbreviated ? " Flat Bow" : "Generic Flat Bow";
        case VesselImage::GenericPointyBow:
            return abbreviated ? "Pointy Bow" : "Generic Pointy Bow";
        case VesselImage::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    VesselImage StringTo(const char* pinput, VesselImage fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Generic Flat Bow" ) == 0)
           || (strcmp(pinput, " Flat Bow") == 0))
        {
            return VesselImage::GenericFlatBow;
        }
        if((strcmp(pinput, "Generic Pointy Bow" ) == 0)
           || (strcmp(pinput, "Pointy Bow") == 0))
        {
            return VesselImage::GenericPointyBow;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return VesselImage::Unknown;
        }
        return fallback;

    }

    // State of an LED
    const char* ToString(LEDState myLEDState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myLEDState)
        {
        case LEDState::Off:
            return "Off";
        case LEDState::On:
            return "On";
        default:
            return nullptr;
        }
    }

    LEDState StringTo(const char* pinput, LEDState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return LEDState::Off;
        }
        if((strcmp(pinput, "On" ) == 0)
           )
        {
            return LEDState::On;
        }
        return fallback;

    }

    // State of a basic switch
    const char* ToString(SwitchState mySwitchState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySwitchState)
        {
        case SwitchState::Invalid:
            return "Invalid";
        case SwitchState::Open:
            return "Open";
        case SwitchState::Closed:
            return "Closed";
        case SwitchState::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    SwitchState StringTo(const char* pinput, SwitchState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return SwitchState::Invalid;
        }
        if((strcmp(pinput, "Open" ) == 0)
           )
        {
            return SwitchState::Open;
        }
        if((strcmp(pinput, "Closed" ) == 0)
           )
        {
            return SwitchState::Closed;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return SwitchState::NotFitted;
        }
        return fallback;

    }

    // The PCU system shall allow each Aux. relay and Throttle Idle Switch to enable different functions.
    const char* ToString(RelayFunction myRelayFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myRelayFunction)
        {
        case RelayFunction::Output24V:
            return "Output 24V";
        case RelayFunction::TrimTabPark:
            return "Trim Tab Park";
        case RelayFunction::EngineIgnition:
            return "Engine Ignition";
        case RelayFunction::EngineStart:
            return "Engine Start";
        case RelayFunction::PropulsionLineFault:
            return "Propulsion Line Fault";
        case RelayFunction::SystemFault:
            return "System Fault";
        case RelayFunction::JetFault:
            return "Jet Fault";
        case RelayFunction::RunLubricationPump:
            return "Run Lubrication Pump";
        case RelayFunction::LocalControl:
            return "Local Control";
        case RelayFunction::StartInterlock:
            return "Start Interlock";
        case RelayFunction::IdleSwitch:
            return "Idle Switch";
        case RelayFunction::HighThrottleSwitch:
            return "High Throttle Switch";
        case RelayFunction::BowThrusterEnable:
            return "Bow Thruster Enable";
        case RelayFunction::NotFitted:
            return "Not Fitted";
        case RelayFunction::BackupOrLocalControl:
            return "Backup Or Local Control";
        default:
            return nullptr;
        }
    }

    RelayFunction StringTo(const char* pinput, RelayFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Output 24V" ) == 0)
           )
        {
            return RelayFunction::Output24V;
        }
        if((strcmp(pinput, "Trim Tab Park" ) == 0)
           )
        {
            return RelayFunction::TrimTabPark;
        }
        if((strcmp(pinput, "Engine Ignition" ) == 0)
           )
        {
            return RelayFunction::EngineIgnition;
        }
        if((strcmp(pinput, "Engine Start" ) == 0)
           )
        {
            return RelayFunction::EngineStart;
        }
        if((strcmp(pinput, "Propulsion Line Fault" ) == 0)
           )
        {
            return RelayFunction::PropulsionLineFault;
        }
        if((strcmp(pinput, "System Fault" ) == 0)
           )
        {
            return RelayFunction::SystemFault;
        }
        if((strcmp(pinput, "Jet Fault" ) == 0)
           )
        {
            return RelayFunction::JetFault;
        }
        if((strcmp(pinput, "Run Lubrication Pump" ) == 0)
           )
        {
            return RelayFunction::RunLubricationPump;
        }
        if((strcmp(pinput, "Local Control" ) == 0)
           )
        {
            return RelayFunction::LocalControl;
        }
        if((strcmp(pinput, "Start Interlock" ) == 0)
           )
        {
            return RelayFunction::StartInterlock;
        }
        if((strcmp(pinput, "Idle Switch" ) == 0)
           )
        {
            return RelayFunction::IdleSwitch;
        }
        if((strcmp(pinput, "High Throttle Switch" ) == 0)
           )
        {
            return RelayFunction::HighThrottleSwitch;
        }
        if((strcmp(pinput, "Bow Thruster Enable" ) == 0)
           )
        {
            return RelayFunction::BowThrusterEnable;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return RelayFunction::NotFitted;
        }
        if((strcmp(pinput, "Backup Or Local Control" ) == 0)
           )
        {
            return RelayFunction::BackupOrLocalControl;
        }
        return fallback;

    }

    // Generalised Output Functions. Each Function may be assigned to none, one, or multiple Output(s).
    // Which Outputs and Functions are available depends on the Node App and the Hardware it is running on.
    const char* ToString(OutputFunction myOutputFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myOutputFunction)
        {
        case OutputFunction::AlwaysActive:
            return "Always Active";
        case OutputFunction::TrimTabPark:
            return "Trim Tab Park";
        case OutputFunction::EngineIgnition:
            return "Engine Ignition";
        case OutputFunction::EngineStart:
            return "Engine Start";
        case OutputFunction::PropulsionLineFault:
            return "Propulsion-Line Fault";
        case OutputFunction::SystemFault:
            return "System Fault";
        case OutputFunction::JetFault:
            return "Jet Fault";
        case OutputFunction::RunLubricationPump:
            return "Run Lubrication Pump";
        case OutputFunction::PropulsionLineInLocalControl:
            return "Propulsion-Line In Local Control";
        case OutputFunction::EngineStartInterlock:
            return "Engine Start Interlock";
        case OutputFunction::IdleSwitch:
            return "Idle Switch";
        case OutputFunction::HighThrottleSwitch:
            return "High Throttle Switch";
        case OutputFunction::BowThrusterEnable:
            return "Bow Thruster Enable";
        case OutputFunction::DriveGearboxSolenoid:
            return "Drive Gearbox Solenoid";
        case OutputFunction::NeutralGearboxSolenoid:
            return "Neutral Gearbox Solenoid";
        case OutputFunction::BackflushGearboxSolenoid:
            return "Backflush Gearbox Solenoid";
        case OutputFunction::IncrementThrottle:
            return "Increment Throttle";
        case OutputFunction::DecrementThrottle:
            return "Decrement Throttle";
        case OutputFunction::ThrottleSelect:
            return "Throttle Select";
        case OutputFunction::PropulsionLineInBackupControl:
            return "Propulsion-Line In Backup Control";
        case OutputFunction::PropulsionLineInBackupOrLocalControl:
            return "Propulsion-Line In Backup Or Local Control";
        case OutputFunction::EngineRunning:
            return "Engine Running";
        case OutputFunction::AuxiliaryClutchEngage:
            return "Auxiliary Clutch Engage";
        case OutputFunction::AuxiliaryClutchDisengage:
            return "Auxiliary Clutch Disengage";
        case OutputFunction::FiFiAvailable:
            return "FiFi Available";
        case OutputFunction::FiFiActive:
            return "FiFi Active";
        case OutputFunction::FiFiPumpStationActive:
            return "FiFi Pump Station Active";
        case OutputFunction::FiFiPriming:
            return "FiFi Priming";
        case OutputFunction::FFSPumpClutchInterlock:
            return "FFS Pump Clutch Interlock";
        case OutputFunction::HighRatioGearbox:
            return "High Ratio Gearbox";
        case OutputFunction::LowRatioGearbox:
            return "Low Ratio Gearbox";
        case OutputFunction::HighRatioGearboxFeedbackMirror:
            return "High Ratio Gearbox Feedback Mirror";
        case OutputFunction::DriveShaftBrake:
            return "Drive Shaft Brake";
        case OutputFunction::FiFiActivated:
            return "FiFi Activated";
        case OutputFunction::FFSPumpClutchAlarm:
            return "FFS Pump Clutch Alarm";
        case OutputFunction::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    OutputFunction StringTo(const char* pinput, OutputFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Always Active" ) == 0)
           )
        {
            return OutputFunction::AlwaysActive;
        }
        if((strcmp(pinput, "Trim Tab Park" ) == 0)
           )
        {
            return OutputFunction::TrimTabPark;
        }
        if((strcmp(pinput, "Engine Ignition" ) == 0)
           )
        {
            return OutputFunction::EngineIgnition;
        }
        if((strcmp(pinput, "Engine Start" ) == 0)
           )
        {
            return OutputFunction::EngineStart;
        }
        if((strcmp(pinput, "Propulsion-Line Fault" ) == 0)
           )
        {
            return OutputFunction::PropulsionLineFault;
        }
        if((strcmp(pinput, "System Fault" ) == 0)
           )
        {
            return OutputFunction::SystemFault;
        }
        if((strcmp(pinput, "Jet Fault" ) == 0)
           )
        {
            return OutputFunction::JetFault;
        }
        if((strcmp(pinput, "Run Lubrication Pump" ) == 0)
           )
        {
            return OutputFunction::RunLubricationPump;
        }
        if((strcmp(pinput, "Propulsion-Line In Local Control" ) == 0)
           )
        {
            return OutputFunction::PropulsionLineInLocalControl;
        }
        if((strcmp(pinput, "Engine Start Interlock" ) == 0)
           )
        {
            return OutputFunction::EngineStartInterlock;
        }
        if((strcmp(pinput, "Idle Switch" ) == 0)
           )
        {
            return OutputFunction::IdleSwitch;
        }
        if((strcmp(pinput, "High Throttle Switch" ) == 0)
           )
        {
            return OutputFunction::HighThrottleSwitch;
        }
        if((strcmp(pinput, "Bow Thruster Enable" ) == 0)
           )
        {
            return OutputFunction::BowThrusterEnable;
        }
        if((strcmp(pinput, "Drive Gearbox Solenoid" ) == 0)
           )
        {
            return OutputFunction::DriveGearboxSolenoid;
        }
        if((strcmp(pinput, "Neutral Gearbox Solenoid" ) == 0)
           )
        {
            return OutputFunction::NeutralGearboxSolenoid;
        }
        if((strcmp(pinput, "Backflush Gearbox Solenoid" ) == 0)
           )
        {
            return OutputFunction::BackflushGearboxSolenoid;
        }
        if((strcmp(pinput, "Increment Throttle" ) == 0)
           )
        {
            return OutputFunction::IncrementThrottle;
        }
        if((strcmp(pinput, "Decrement Throttle" ) == 0)
           )
        {
            return OutputFunction::DecrementThrottle;
        }
        if((strcmp(pinput, "Throttle Select" ) == 0)
           )
        {
            return OutputFunction::ThrottleSelect;
        }
        if((strcmp(pinput, "Propulsion-Line In Backup Control" ) == 0)
           )
        {
            return OutputFunction::PropulsionLineInBackupControl;
        }
        if((strcmp(pinput, "Propulsion-Line In Backup Or Local Control" ) == 0)
           )
        {
            return OutputFunction::PropulsionLineInBackupOrLocalControl;
        }
        if((strcmp(pinput, "Engine Running" ) == 0)
           )
        {
            return OutputFunction::EngineRunning;
        }
        if((strcmp(pinput, "Auxiliary Clutch Engage" ) == 0)
           )
        {
            return OutputFunction::AuxiliaryClutchEngage;
        }
        if((strcmp(pinput, "Auxiliary Clutch Disengage" ) == 0)
           )
        {
            return OutputFunction::AuxiliaryClutchDisengage;
        }
        if((strcmp(pinput, "FiFi Available" ) == 0)
           )
        {
            return OutputFunction::FiFiAvailable;
        }
        if((strcmp(pinput, "FiFi Active" ) == 0)
           )
        {
            return OutputFunction::FiFiActive;
        }
        if((strcmp(pinput, "FiFi Pump Station Active" ) == 0)
           )
        {
            return OutputFunction::FiFiPumpStationActive;
        }
        if((strcmp(pinput, "FiFi Priming" ) == 0)
           )
        {
            return OutputFunction::FiFiPriming;
        }
        if((strcmp(pinput, "FFS Pump Clutch Interlock" ) == 0)
           )
        {
            return OutputFunction::FFSPumpClutchInterlock;
        }
        if((strcmp(pinput, "High Ratio Gearbox" ) == 0)
           )
        {
            return OutputFunction::HighRatioGearbox;
        }
        if((strcmp(pinput, "Low Ratio Gearbox" ) == 0)
           )
        {
            return OutputFunction::LowRatioGearbox;
        }
        if((strcmp(pinput, "High Ratio Gearbox Feedback Mirror" ) == 0)
           )
        {
            return OutputFunction::HighRatioGearboxFeedbackMirror;
        }
        if((strcmp(pinput, "Drive Shaft Brake" ) == 0)
           )
        {
            return OutputFunction::DriveShaftBrake;
        }
        if((strcmp(pinput, "FiFi Activated" ) == 0)
           )
        {
            return OutputFunction::FiFiActivated;
        }
        if((strcmp(pinput, "FFS Pump Clutch Alarm" ) == 0)
           )
        {
            return OutputFunction::FFSPumpClutchAlarm;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return OutputFunction::NotFitted;
        }
        return fallback;

    }

    // Generalised Input Functions. Each Function is assignable to a single Input, or none.
    // Which Inputs and Functions are available depends on the Node App and the Hardware it is running on.
    const char* ToString(InputFunction myInputFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myInputFunction)
        {
        case InputFunction::GearboxShiftInhibit1:
            return "Gearbox Shift Inhibit 1";
        case InputFunction::GearboxShiftInhibit2:
            return "Gearbox Shift Inhibit 2";
        case InputFunction::DriveGearboxFeedback:
            return "Drive Gearbox Feedback";
        case InputFunction::NeutralGearboxFeedback:
            return "Neutral Gearbox Feedback";
        case InputFunction::BackflushGearboxFeedback:
            return "Backflush Gearbox Feedback";
        case InputFunction::AuxiliaryClutchFeedback:
            return "Auxiliary Clutch Feedback";
        case InputFunction::AuxiliaryClutchEngageInhibit:
            return "Auxiliary Clutch Engage Inhibit";
        case InputFunction::FFSSystemReady:
            return "FFS System Ready";
        case InputFunction::FFSPumpClutchEngaged:
            return "FFS Pump Clutch Engaged";
        case InputFunction::FiFiPumpStationRequest:
            return "FiFi Pump Station Request";
        case InputFunction::FiFiRequest:
            return "FiFi Request";
        case InputFunction::FFSSystemFault:
            return "FFS System Fault";
        case InputFunction::HighRatioGearboxFeedback:
            return "High Ratio Gearbox Feedback";
        case InputFunction::ShaftBrakeEngaged:
            return "Shaft Brake Engaged";
        case InputFunction::ShaftBrakeFailed:
            return "Shaft Brake Failed";
        case InputFunction::ShaftBrakeInhibit:
            return "Shaft Brake Inhibit";
        case InputFunction::FFSSystemAllowed:
            return "FFS System Allowed";
        case InputFunction::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    InputFunction StringTo(const char* pinput, InputFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Gearbox Shift Inhibit 1" ) == 0)
           )
        {
            return InputFunction::GearboxShiftInhibit1;
        }
        if((strcmp(pinput, "Gearbox Shift Inhibit 2" ) == 0)
           )
        {
            return InputFunction::GearboxShiftInhibit2;
        }
        if((strcmp(pinput, "Drive Gearbox Feedback" ) == 0)
           )
        {
            return InputFunction::DriveGearboxFeedback;
        }
        if((strcmp(pinput, "Neutral Gearbox Feedback" ) == 0)
           )
        {
            return InputFunction::NeutralGearboxFeedback;
        }
        if((strcmp(pinput, "Backflush Gearbox Feedback" ) == 0)
           )
        {
            return InputFunction::BackflushGearboxFeedback;
        }
        if((strcmp(pinput, "Auxiliary Clutch Feedback" ) == 0)
           )
        {
            return InputFunction::AuxiliaryClutchFeedback;
        }
        if((strcmp(pinput, "Auxiliary Clutch Engage Inhibit" ) == 0)
           )
        {
            return InputFunction::AuxiliaryClutchEngageInhibit;
        }
        if((strcmp(pinput, "FFS System Ready" ) == 0)
           )
        {
            return InputFunction::FFSSystemReady;
        }
        if((strcmp(pinput, "FFS Pump Clutch Engaged" ) == 0)
           )
        {
            return InputFunction::FFSPumpClutchEngaged;
        }
        if((strcmp(pinput, "FiFi Pump Station Request" ) == 0)
           )
        {
            return InputFunction::FiFiPumpStationRequest;
        }
        if((strcmp(pinput, "FiFi Request" ) == 0)
           )
        {
            return InputFunction::FiFiRequest;
        }
        if((strcmp(pinput, "FFS System Fault" ) == 0)
           )
        {
            return InputFunction::FFSSystemFault;
        }
        if((strcmp(pinput, "High Ratio Gearbox Feedback" ) == 0)
           )
        {
            return InputFunction::HighRatioGearboxFeedback;
        }
        if((strcmp(pinput, "Shaft Brake Engaged" ) == 0)
           )
        {
            return InputFunction::ShaftBrakeEngaged;
        }
        if((strcmp(pinput, "Shaft Brake Failed" ) == 0)
           )
        {
            return InputFunction::ShaftBrakeFailed;
        }
        if((strcmp(pinput, "Shaft Brake Inhibit" ) == 0)
           )
        {
            return InputFunction::ShaftBrakeInhibit;
        }
        if((strcmp(pinput, "FFS System Allowed" ) == 0)
           )
        {
            return InputFunction::FFSSystemAllowed;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return InputFunction::NotFitted;
        }
        return fallback;

    }

    // Generalised Analog Output Functions. Each Function may be assigned to none, one, or multiple Analog Output(s).
    // Which Outputs and Functions are available depends on the Node App and the Hardware it is running on.
    const char* ToString(AnalogOutputFunction myAnalogOutputFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAnalogOutputFunction)
        {
        case AnalogOutputFunction::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    AnalogOutputFunction StringTo(const char* pinput, AnalogOutputFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return AnalogOutputFunction::NotFitted;
        }
        return fallback;

    }

    // Generalised Analog Input Functions. Each Function is assignable to a single Analog Input, or none.
    // Which Inputs and Functions are available depends on the Node App and the Hardware it is running on.
    const char* ToString(AnalogInputFunction myAnalogInputFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAnalogInputFunction)
        {
        case AnalogInputFunction::PumpStationThrottleDemand:
            return "Pump Station Throttle Demand";
        case AnalogInputFunction::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    AnalogInputFunction StringTo(const char* pinput, AnalogInputFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Pump Station Throttle Demand" ) == 0)
           )
        {
            return AnalogInputFunction::PumpStationThrottleDemand;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return AnalogInputFunction::NotFitted;
        }
        return fallback;

    }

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

    const char* ToString(ThrottleSurface myThrottleSurface, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myThrottleSurface)
        {
        case ThrottleSurface::Invalid:
            return "Invalid";
        case ThrottleSurface::Primary:
            return "Primary";
        case ThrottleSurface::Secondary:
            return "Secondary";
        case ThrottleSurface::IncrementDecrement:
            return "Increment Decrement";
        default:
            return nullptr;
        }
    }

    ThrottleSurface StringTo(const char* pinput, ThrottleSurface fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ThrottleSurface::Invalid;
        }
        if((strcmp(pinput, "Primary" ) == 0)
           )
        {
            return ThrottleSurface::Primary;
        }
        if((strcmp(pinput, "Secondary" ) == 0)
           )
        {
            return ThrottleSurface::Secondary;
        }
        if((strcmp(pinput, "Increment Decrement" ) == 0)
           )
        {
            return ThrottleSurface::IncrementDecrement;
        }
        return fallback;

    }

    const char* ToString(ThrottleType myThrottleType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myThrottleType)
        {
        case ThrottleType::Invalid:
            return "Invalid";
        case ThrottleType::Unset:
            return "Unset";
        case ThrottleType::Voltage:
            return "Voltage";
        case ThrottleType::Current:
            return "Current";
        case ThrottleType::Frequency:
            return "Frequency";
        case ThrottleType::PWM:
            return "PWM";
        case ThrottleType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ThrottleType StringTo(const char* pinput, ThrottleType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ThrottleType::Invalid;
        }
        if((strcmp(pinput, "Unset" ) == 0)
           )
        {
            return ThrottleType::Unset;
        }
        if((strcmp(pinput, "Voltage" ) == 0)
           )
        {
            return ThrottleType::Voltage;
        }
        if((strcmp(pinput, "Current" ) == 0)
           )
        {
            return ThrottleType::Current;
        }
        if((strcmp(pinput, "Frequency" ) == 0)
           )
        {
            return ThrottleType::Frequency;
        }
        if((strcmp(pinput, "PWM" ) == 0)
           )
        {
            return ThrottleType::PWM;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ThrottleType::NotFitted;
        }
        return fallback;

    }

    const char* ToString(AnalogIOType myAnalogIOType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAnalogIOType)
        {
        case AnalogIOType::Voltage:
            return "Voltage";
        case AnalogIOType::Current:
            return "Current";
        case AnalogIOType::Frequency:
            return "Frequency";
        case AnalogIOType::PWM:
            return "PWM";
        case AnalogIOType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    AnalogIOType StringTo(const char* pinput, AnalogIOType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Voltage" ) == 0)
           )
        {
            return AnalogIOType::Voltage;
        }
        if((strcmp(pinput, "Current" ) == 0)
           )
        {
            return AnalogIOType::Current;
        }
        if((strcmp(pinput, "Frequency" ) == 0)
           )
        {
            return AnalogIOType::Frequency;
        }
        if((strcmp(pinput, "PWM" ) == 0)
           )
        {
            return AnalogIOType::PWM;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return AnalogIOType::NotFitted;
        }
        return fallback;

    }

    // The method used to detect whether the propulsion-line has hydraulic power.
    const char* ToString(HydraulicPowerDetectionMethod myHydraulicPowerDetectionMethod, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHydraulicPowerDetectionMethod)
        {
        case HydraulicPowerDetectionMethod::Invalid:
            return "Invalid";
        case HydraulicPowerDetectionMethod::GearboxFeedback:
            return "Gearbox Feedback";
        case HydraulicPowerDetectionMethod::JetShaftRPMInput:
            return "Jet Shaft RPM Input";
        case HydraulicPowerDetectionMethod::EngineRunningInput:
            return "Engine Running Input";
        case HydraulicPowerDetectionMethod::EngineRPMInput:
            return "Engine RPM Input";
        case HydraulicPowerDetectionMethod::HydraulicPressureInput:
            return "Hydraulic Pressure Input";
        case HydraulicPowerDetectionMethod::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    HydraulicPowerDetectionMethod StringTo(const char* pinput, HydraulicPowerDetectionMethod fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return HydraulicPowerDetectionMethod::Invalid;
        }
        if((strcmp(pinput, "Gearbox Feedback" ) == 0)
           )
        {
            return HydraulicPowerDetectionMethod::GearboxFeedback;
        }
        if((strcmp(pinput, "Jet Shaft RPM Input" ) == 0)
           )
        {
            return HydraulicPowerDetectionMethod::JetShaftRPMInput;
        }
        if((strcmp(pinput, "Engine Running Input" ) == 0)
           )
        {
            return HydraulicPowerDetectionMethod::EngineRunningInput;
        }
        if((strcmp(pinput, "Engine RPM Input" ) == 0)
           )
        {
            return HydraulicPowerDetectionMethod::EngineRPMInput;
        }
        if((strcmp(pinput, "Hydraulic Pressure Input" ) == 0)
           )
        {
            return HydraulicPowerDetectionMethod::HydraulicPressureInput;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return HydraulicPowerDetectionMethod::NotFitted;
        }
        return fallback;

    }

    // The method used to detect whether the propulsion-line has thrust.
    const char* ToString(ThrustDetectionMethod myThrustDetectionMethod, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myThrustDetectionMethod)
        {
        case ThrustDetectionMethod::Invalid:
            return "Invalid";
        case ThrustDetectionMethod::GearboxFeedback:
            return "Gearbox Feedback";
        case ThrustDetectionMethod::JetShaftRPMInput:
            return "Jet Shaft RPM Input";
        case ThrustDetectionMethod::EngineRunningInput:
            return "Engine Running Input";
        case ThrustDetectionMethod::EngineRPMInput:
            return "Engine RPM Input";
        case ThrustDetectionMethod::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ThrustDetectionMethod StringTo(const char* pinput, ThrustDetectionMethod fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ThrustDetectionMethod::Invalid;
        }
        if((strcmp(pinput, "Gearbox Feedback" ) == 0)
           )
        {
            return ThrustDetectionMethod::GearboxFeedback;
        }
        if((strcmp(pinput, "Jet Shaft RPM Input" ) == 0)
           )
        {
            return ThrustDetectionMethod::JetShaftRPMInput;
        }
        if((strcmp(pinput, "Engine Running Input" ) == 0)
           )
        {
            return ThrustDetectionMethod::EngineRunningInput;
        }
        if((strcmp(pinput, "Engine RPM Input" ) == 0)
           )
        {
            return ThrustDetectionMethod::EngineRPMInput;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ThrustDetectionMethod::NotFitted;
        }
        return fallback;

    }

    // Types of protocol used to communicate with external systems such
    // as Integrated Bridge Systems.
    const char* ToString(ExternalProtocolType myExternalProtocolType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myExternalProtocolType)
        {
        case ExternalProtocolType::Invalid:
            return "Invalid";
        case ExternalProtocolType::HJXCP:
            return "HJXCP";
        default:
            return nullptr;
        }
    }

    ExternalProtocolType StringTo(const char* pinput, ExternalProtocolType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ExternalProtocolType::Invalid;
        }
        if((strcmp(pinput, "HJXCP" ) == 0)
           )
        {
            return ExternalProtocolType::HJXCP;
        }
        return fallback;

    }

    const char* ToString(AutopilotInputType myAutopilotInputType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAutopilotInputType)
        {
        case AutopilotInputType::Invalid:
            return "Invalid";
        case AutopilotInputType::BangBang:
            return "BangBang";
        case AutopilotInputType::Analog:
            return "Analog";
        case AutopilotInputType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    AutopilotInputType StringTo(const char* pinput, AutopilotInputType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return AutopilotInputType::Invalid;
        }
        if((strcmp(pinput, "BangBang" ) == 0)
           )
        {
            return AutopilotInputType::BangBang;
        }
        if((strcmp(pinput, "Analog" ) == 0)
           )
        {
            return AutopilotInputType::Analog;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return AutopilotInputType::NotFitted;
        }
        return fallback;

    }

    const char* ToString(DEPRECATEDAutopilotFeedbackType myDEPRECATEDAutopilotFeedbackType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDEPRECATEDAutopilotFeedbackType)
        {
        case DEPRECATEDAutopilotFeedbackType::Invalid:
            return "Invalid";
        case DEPRECATEDAutopilotFeedbackType::Voltage:
            return "Voltage";
        case DEPRECATEDAutopilotFeedbackType::Frequency:
            return "Frequency";
        case DEPRECATEDAutopilotFeedbackType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    DEPRECATEDAutopilotFeedbackType StringTo(const char* pinput, DEPRECATEDAutopilotFeedbackType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return DEPRECATEDAutopilotFeedbackType::Invalid;
        }
        if((strcmp(pinput, "Voltage" ) == 0)
           )
        {
            return DEPRECATEDAutopilotFeedbackType::Voltage;
        }
        if((strcmp(pinput, "Frequency" ) == 0)
           )
        {
            return DEPRECATEDAutopilotFeedbackType::Frequency;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return DEPRECATEDAutopilotFeedbackType::NotFitted;
        }
        return fallback;

    }

    const char* ToString(AutopilotFeedbackType myAutopilotFeedbackType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAutopilotFeedbackType)
        {
        case AutopilotFeedbackType::Invalid:
            return "Invalid";
        case AutopilotFeedbackType::Voltage:
            return "Voltage";
        case AutopilotFeedbackType::Frequency:
            return "Frequency";
        case AutopilotFeedbackType::PWM:
            return "PWM";
        case AutopilotFeedbackType::Current:
            return "Current";
        case AutopilotFeedbackType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    AutopilotFeedbackType StringTo(const char* pinput, AutopilotFeedbackType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return AutopilotFeedbackType::Invalid;
        }
        if((strcmp(pinput, "Voltage" ) == 0)
           )
        {
            return AutopilotFeedbackType::Voltage;
        }
        if((strcmp(pinput, "Frequency" ) == 0)
           )
        {
            return AutopilotFeedbackType::Frequency;
        }
        if((strcmp(pinput, "PWM" ) == 0)
           )
        {
            return AutopilotFeedbackType::PWM;
        }
        if((strcmp(pinput, "Current" ) == 0)
           )
        {
            return AutopilotFeedbackType::Current;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return AutopilotFeedbackType::NotFitted;
        }
        return fallback;

    }

    const char* ToString(AnalogOutputSource myAnalogOutputSource, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAnalogOutputSource)
        {
        case AnalogOutputSource::Invalid:
            return "Invalid";
        case AnalogOutputSource::SteeringFeedback:
            return "Steering Feedback";
        case AnalogOutputSource::RemoteSteeringInput:
            return "Remote Steering Input";
        case AnalogOutputSource::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    AnalogOutputSource StringTo(const char* pinput, AnalogOutputSource fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return AnalogOutputSource::Invalid;
        }
        if((strcmp(pinput, "Steering Feedback" ) == 0)
           )
        {
            return AnalogOutputSource::SteeringFeedback;
        }
        if((strcmp(pinput, "Remote Steering Input" ) == 0)
           )
        {
            return AnalogOutputSource::RemoteSteeringInput;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return AnalogOutputSource::NotFitted;
        }
        return fallback;

    }

    const char* ToString(AutopilotState myAutopilotState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myAutopilotState)
        {
        case AutopilotState::NoRequest:
            return "No Request";
        case AutopilotState::Error:
            return "Error";
        case AutopilotState::Engaged:
            return "Engaged";
        case AutopilotState::Disengaged:
            return "Disengaged";
        default:
            return nullptr;
        }
    }

    AutopilotState StringTo(const char* pinput, AutopilotState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Request" ) == 0)
           )
        {
            return AutopilotState::NoRequest;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return AutopilotState::Error;
        }
        if((strcmp(pinput, "Engaged" ) == 0)
           )
        {
            return AutopilotState::Engaged;
        }
        if((strcmp(pinput, "Disengaged" ) == 0)
           )
        {
            return AutopilotState::Disengaged;
        }
        return fallback;

    }

    // State of a Gearbox. Abbreviations should be one character only.
    const char* ToString(GearboxState myGearboxState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGearboxState)
        {
        case GearboxState::Unknown:
            return abbreviated ? "U" : "Unknown";
        case GearboxState::Backflush:
            return abbreviated ? "B" : "Backflush";
        case GearboxState::Neutral:
            return abbreviated ? "N" : "Neutral";
        case GearboxState::Drive:
            return abbreviated ? "D" : "Drive";
        case GearboxState::AutoNeutral:
            return abbreviated ? "Nauto" : "Auto-Neutral";
        case GearboxState::AutoDrive:
            return abbreviated ? "Dauto" : "Auto-Drive";
        case GearboxState::NotFitted:
            return abbreviated ? "-" : "Not Fitted";
        default:
            return nullptr;
        }
    }

    GearboxState StringTo(const char* pinput, GearboxState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           || (strcmp(pinput, "U") == 0))
        {
            return GearboxState::Unknown;
        }
        if((strcmp(pinput, "Backflush" ) == 0)
           || (strcmp(pinput, "B") == 0))
        {
            return GearboxState::Backflush;
        }
        if((strcmp(pinput, "Neutral" ) == 0)
           || (strcmp(pinput, "N") == 0))
        {
            return GearboxState::Neutral;
        }
        if((strcmp(pinput, "Drive" ) == 0)
           || (strcmp(pinput, "D") == 0))
        {
            return GearboxState::Drive;
        }
        if((strcmp(pinput, "Auto-Neutral" ) == 0)
           || (strcmp(pinput, "Nauto") == 0))
        {
            return GearboxState::AutoNeutral;
        }
        if((strcmp(pinput, "Auto-Drive" ) == 0)
           || (strcmp(pinput, "Dauto") == 0))
        {
            return GearboxState::AutoDrive;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           || (strcmp(pinput, "-") == 0))
        {
            return GearboxState::NotFitted;
        }
        return fallback;

    }

    // The method for controlling the connected gearbox.
    const char* ToString(GearboxOutputType myGearboxOutputType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGearboxOutputType)
        {
        case GearboxOutputType::OneSolenoid:
            return "One Solenoid";
        case GearboxOutputType::TwoSolenoid:
            return "Two Solenoid";
        case GearboxOutputType::ThreeSolenoid:
            return "Three Solenoid";
        case GearboxOutputType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    GearboxOutputType StringTo(const char* pinput, GearboxOutputType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "One Solenoid" ) == 0)
           )
        {
            return GearboxOutputType::OneSolenoid;
        }
        if((strcmp(pinput, "Two Solenoid" ) == 0)
           )
        {
            return GearboxOutputType::TwoSolenoid;
        }
        if((strcmp(pinput, "Three Solenoid" ) == 0)
           )
        {
            return GearboxOutputType::ThreeSolenoid;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return GearboxOutputType::NotFitted;
        }
        return fallback;

    }

    // Describes the feedback wired from the gearbox to PCU.
    const char* ToString(GearboxFeedbackType myGearboxFeedbackType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGearboxFeedbackType)
        {
        case GearboxFeedbackType::Simulated:
            return "Simulated";
        case GearboxFeedbackType::OneSignal:
            return "One Signal";
        case GearboxFeedbackType::TwoSignal:
            return "Two Signal";
        case GearboxFeedbackType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    GearboxFeedbackType StringTo(const char* pinput, GearboxFeedbackType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Simulated" ) == 0)
           )
        {
            return GearboxFeedbackType::Simulated;
        }
        if((strcmp(pinput, "One Signal" ) == 0)
           )
        {
            return GearboxFeedbackType::OneSignal;
        }
        if((strcmp(pinput, "Two Signal" ) == 0)
           )
        {
            return GearboxFeedbackType::TwoSignal;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return GearboxFeedbackType::NotFitted;
        }
        return fallback;

    }

    // Shaft Direction. Represents the direction of a shaft referenced to the waterjet.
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

    // A demand/output to (or feedback from) an Increment/Decrement controller.
    const char* ToString(IncDec myIncDec, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myIncDec)
        {
        case IncDec::None:
            return "None";
        case IncDec::Increment:
            return "Increment";
        case IncDec::Decrement:
            return "Decrement";
        case IncDec::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    IncDec StringTo(const char* pinput, IncDec fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return IncDec::None;
        }
        if((strcmp(pinput, "Increment" ) == 0)
           )
        {
            return IncDec::Increment;
        }
        if((strcmp(pinput, "Decrement" ) == 0)
           )
        {
            return IncDec::Decrement;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return IncDec::Invalid;
        }
        return fallback;

    }

    // The location of the propulsion-line on the vessel. The maximum length for abbreviated Propulsion-Line Locations is 8 chars.
    // Caution: some code assumes that the valid Propulsion-Line Locations are contiguous from 0 to (Count-1)
    // in order to loop over all possible Propulsion-Lines.
    const char* ToString(PropulsionLineLocation myPropulsionLineLocation, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPropulsionLineLocation)
        {
        case PropulsionLineLocation::PortOuter:
            return abbreviated ? "Port Out" : "Port Outer";
        case PropulsionLineLocation::StarboardOuter:
            return abbreviated ? "Stbd Out" : "Starboard Outer";
        case PropulsionLineLocation::PortInner:
            return abbreviated ? "Port In" : "Port Inner";
        case PropulsionLineLocation::StarboardInner:
            return abbreviated ? "Stbd In" : "Starboard Inner";
        case PropulsionLineLocation::Centre:
            return "Centre";
        case PropulsionLineLocation::CentrePort:
            return abbreviated ? "Ctr Port" : "Centre Port";
        case PropulsionLineLocation::CentreStarboard:
            return abbreviated ? "Ctr Stbd" : "Centre Starboard";
        case PropulsionLineLocation::Unknown:
        // case PropulsionLineLocation::Count: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    PropulsionLineLocation StringTo(const char* pinput, PropulsionLineLocation fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Port Outer" ) == 0)
           || (strcmp(pinput, "Port Out") == 0))
        {
            return PropulsionLineLocation::PortOuter;
        }
        if((strcmp(pinput, "Starboard Outer" ) == 0)
           || (strcmp(pinput, "Stbd Out") == 0))
        {
            return PropulsionLineLocation::StarboardOuter;
        }
        if((strcmp(pinput, "Port Inner" ) == 0)
           || (strcmp(pinput, "Port In") == 0))
        {
            return PropulsionLineLocation::PortInner;
        }
        if((strcmp(pinput, "Starboard Inner" ) == 0)
           || (strcmp(pinput, "Stbd In") == 0))
        {
            return PropulsionLineLocation::StarboardInner;
        }
        if((strcmp(pinput, "Centre" ) == 0)
           )
        {
            return PropulsionLineLocation::Centre;
        }
        if((strcmp(pinput, "Centre Port" ) == 0)
           || (strcmp(pinput, "Ctr Port") == 0))
        {
            return PropulsionLineLocation::CentrePort;
        }
        if((strcmp(pinput, "Centre Starboard" ) == 0)
           || (strcmp(pinput, "Ctr Stbd") == 0))
        {
            return PropulsionLineLocation::CentreStarboard;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return PropulsionLineLocation::Unknown;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return PropulsionLineLocation::Count;
        }
        return fallback;

    }

    // Role of the waterjet. Also defines its physical configuration.
    const char* ToString(JetRole myJetRole, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myJetRole)
        {
        case JetRole::Normal:
            return "Normal";
        case JetRole::SteeringBoost:
            return "Steering Boost";
        case JetRole::Boost:
            return "Boost";
        case JetRole::Unknown:
        // case JetRole::Count: // Duplicate value - can not get the string
            return "Unknown";
        default:
            return nullptr;
        }
    }

    JetRole StringTo(const char* pinput, JetRole fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Normal" ) == 0)
           )
        {
            return JetRole::Normal;
        }
        if((strcmp(pinput, "Steering Boost" ) == 0)
           )
        {
            return JetRole::SteeringBoost;
        }
        if((strcmp(pinput, "Boost" ) == 0)
           )
        {
            return JetRole::Boost;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return JetRole::Unknown;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return JetRole::Count;
        }
        return fallback;

    }

    // Location of the control set.
    const char* ToString(ControlSetLocation myControlSetLocation, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlSetLocation)
        {
        case ControlSetLocation::Console:
            return "Console";
        case ControlSetLocation::Seat:
            return "Seat";
        default:
            return nullptr;
        }
    }

    ControlSetLocation StringTo(const char* pinput, ControlSetLocation fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Console" ) == 0)
           )
        {
            return ControlSetLocation::Console;
        }
        if((strcmp(pinput, "Seat" ) == 0)
           )
        {
            return ControlSetLocation::Seat;
        }
        return fallback;

    }

    // DEPRECATED - Not to be used for new messages.
    // Type of control set.
    const char* ToString(DEPRECATEDControlSetType myDEPRECATEDControlSetType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDEPRECATEDControlSetType)
        {
        case DEPRECATEDControlSetType::Standard:
            return "Standard";
        case DEPRECATEDControlSetType::ThreeAxis:
            return "Three Axis";
        case DEPRECATEDControlSetType::Targeted:
            return "Targeted";
        case DEPRECATEDControlSetType::None:
            return "None";
        default:
            return nullptr;
        }
    }

    DEPRECATEDControlSetType StringTo(const char* pinput, DEPRECATEDControlSetType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Standard" ) == 0)
           )
        {
            return DEPRECATEDControlSetType::Standard;
        }
        if((strcmp(pinput, "Three Axis" ) == 0)
           )
        {
            return DEPRECATEDControlSetType::ThreeAxis;
        }
        if((strcmp(pinput, "Targeted" ) == 0)
           )
        {
            return DEPRECATEDControlSetType::Targeted;
        }
        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return DEPRECATEDControlSetType::None;
        }
        return fallback;

    }

    // Type of control set.
    const char* ToString(ControlSetType myControlSetType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlSetType)
        {
        case ControlSetType::Standard:
            return "Standard";
        case ControlSetType::ThreeAxis:
            return "Three Axis";
        case ControlSetType::Targeted:
            return "Targeted";
        case ControlSetType::Navigation:
            return "Navigation";
        case ControlSetType::Throttle:
            return "Throttle";
        case ControlSetType::None:
            return "None";
        default:
            return nullptr;
        }
    }

    ControlSetType StringTo(const char* pinput, ControlSetType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Standard" ) == 0)
           )
        {
            return ControlSetType::Standard;
        }
        if((strcmp(pinput, "Three Axis" ) == 0)
           )
        {
            return ControlSetType::ThreeAxis;
        }
        if((strcmp(pinput, "Targeted" ) == 0)
           )
        {
            return ControlSetType::Targeted;
        }
        if((strcmp(pinput, "Navigation" ) == 0)
           )
        {
            return ControlSetType::Navigation;
        }
        if((strcmp(pinput, "Throttle" ) == 0)
           )
        {
            return ControlSetType::Throttle;
        }
        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ControlSetType::None;
        }
        return fallback;

    }

    // Type of control mode. The maximum length for abbreviated Control Mode is 8 chars
    const char* ToString(ControlMode myControlMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlMode)
        {
        case ControlMode::Thrust:
            return "Thrust";
        case ControlMode::Velocity:
            return "Velocity";
        case ControlMode::VirtualAnchor:
            return abbreviated ? "V Anchor" : "Virtual Anchor";
        case ControlMode::StationKeeping:
            return abbreviated ? "Stn Keep" : "Station Keeping";
        case ControlMode::AdvancedControlExternal:
            return abbreviated ? "Adv Ext" : "Advanced Control External";
        case ControlMode::ThreeAxisExternal:
            return abbreviated ? "Thr Ext" : "Three Axis External";
        case ControlMode::StabilisedHelm:
            return abbreviated ? "Stbl Hlm" : "Stabilised Helm";
        case ControlMode::HeadingAndVelocity:
            return abbreviated ? "Hdg Vel" : "Heading And Velocity";
        case ControlMode::HeadingAndSurgeThrust:
            return abbreviated ? "Hdg Srge" : "Heading And Surge Thrust";
        case ControlMode::YawThrustAndVelocity:
            return abbreviated ? "Yaw Vel" : "Yaw Thrust And Velocity";
        case ControlMode::Number:
            return "Number";
        case ControlMode::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    ControlMode StringTo(const char* pinput, ControlMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Thrust" ) == 0)
           )
        {
            return ControlMode::Thrust;
        }
        if((strcmp(pinput, "Velocity" ) == 0)
           )
        {
            return ControlMode::Velocity;
        }
        if((strcmp(pinput, "Virtual Anchor" ) == 0)
           || (strcmp(pinput, "V Anchor") == 0))
        {
            return ControlMode::VirtualAnchor;
        }
        if((strcmp(pinput, "Station Keeping" ) == 0)
           || (strcmp(pinput, "Stn Keep") == 0))
        {
            return ControlMode::StationKeeping;
        }
        if((strcmp(pinput, "Advanced Control External" ) == 0)
           || (strcmp(pinput, "Adv Ext") == 0))
        {
            return ControlMode::AdvancedControlExternal;
        }
        if((strcmp(pinput, "Three Axis External" ) == 0)
           || (strcmp(pinput, "Thr Ext") == 0))
        {
            return ControlMode::ThreeAxisExternal;
        }
        if((strcmp(pinput, "Stabilised Helm" ) == 0)
           || (strcmp(pinput, "Stbl Hlm") == 0))
        {
            return ControlMode::StabilisedHelm;
        }
        if((strcmp(pinput, "Heading And Velocity" ) == 0)
           || (strcmp(pinput, "Hdg Vel") == 0))
        {
            return ControlMode::HeadingAndVelocity;
        }
        if((strcmp(pinput, "Heading And Surge Thrust" ) == 0)
           || (strcmp(pinput, "Hdg Srge") == 0))
        {
            return ControlMode::HeadingAndSurgeThrust;
        }
        if((strcmp(pinput, "Yaw Thrust And Velocity" ) == 0)
           || (strcmp(pinput, "Yaw Vel") == 0))
        {
            return ControlMode::YawThrustAndVelocity;
        }
        if((strcmp(pinput, "Number" ) == 0)
           )
        {
            return ControlMode::Number;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ControlMode::Invalid;
        }
        return fallback;

    }

    // Type of Control Action in each control mode
    const char* ToString(ControlAction myControlAction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlAction)
        {
        case ControlAction::Manoeuvring:
            return "Manoeuvring";
        case ControlAction::Holding:
            return "Holding";
        case ControlAction::Transiting:
            return "Transiting";
        case ControlAction::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    ControlAction StringTo(const char* pinput, ControlAction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Manoeuvring" ) == 0)
           )
        {
            return ControlAction::Manoeuvring;
        }
        if((strcmp(pinput, "Holding" ) == 0)
           )
        {
            return ControlAction::Holding;
        }
        if((strcmp(pinput, "Transiting" ) == 0)
           )
        {
            return ControlAction::Transiting;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ControlAction::Invalid;
        }
        return fallback;

    }

    // Specifies if demands and feedback are represented as Vectored X/Y ('Thrust Vector'), or Steering, Reverse and Throttle ('Direct Surface')
    const char* ToString(ControlMethod myControlMethod, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlMethod)
        {
        case ControlMethod::DirectSurface:
            return "Direct Surface";
        case ControlMethod::ThrustVector:
            return "Thrust Vector";
        default:
            return nullptr;
        }
    }

    ControlMethod StringTo(const char* pinput, ControlMethod fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Direct Surface" ) == 0)
           )
        {
            return ControlMethod::DirectSurface;
        }
        if((strcmp(pinput, "Thrust Vector" ) == 0)
           )
        {
            return ControlMethod::ThrustVector;
        }
        return fallback;

    }

    // Type of set-point.
    const char* ToString(SetpointType mySetpointType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySetpointType)
        {
        case SetpointType::Tracking:
            return "Tracking";
        case SetpointType::PositionAndHeading:
            return "Position And Heading";
        case SetpointType::Mooring:
            return "Mooring";
        case SetpointType::HeadingOnly:
            return "Heading Only";
        case SetpointType::None:
            return "None";
        default:
            return nullptr;
        }
    }

    SetpointType StringTo(const char* pinput, SetpointType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Tracking" ) == 0)
           )
        {
            return SetpointType::Tracking;
        }
        if((strcmp(pinput, "Position And Heading" ) == 0)
           )
        {
            return SetpointType::PositionAndHeading;
        }
        if((strcmp(pinput, "Mooring" ) == 0)
           )
        {
            return SetpointType::Mooring;
        }
        if((strcmp(pinput, "Heading Only" ) == 0)
           )
        {
            return SetpointType::HeadingOnly;
        }
        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return SetpointType::None;
        }
        return fallback;

    }

    // PropulsionLine target for a control input
    const char* ToString(InputTarget myInputTarget, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myInputTarget)
        {
        case InputTarget::Centre:
            return "Centre";
        case InputTarget::Port:
            return "Port";
        case InputTarget::Starboard:
            return "Starboard";
        case InputTarget::All:
            return "All";
        case InputTarget::None:
            return "None";
        default:
            return nullptr;
        }
    }

    InputTarget StringTo(const char* pinput, InputTarget fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Centre" ) == 0)
           )
        {
            return InputTarget::Centre;
        }
        if((strcmp(pinput, "Port" ) == 0)
           )
        {
            return InputTarget::Port;
        }
        if((strcmp(pinput, "Starboard" ) == 0)
           )
        {
            return InputTarget::Starboard;
        }
        if((strcmp(pinput, "All" ) == 0)
           )
        {
            return InputTarget::All;
        }
        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return InputTarget::None;
        }
        return fallback;

    }

    // PropulsionLine target for a control input
    const char* ToString(MixedLeverOrientation myMixedLeverOrientation, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myMixedLeverOrientation)
        {
        case MixedLeverOrientation::ThrottleRight:
            return "Throttle Right";
        case MixedLeverOrientation::ThrottleLeft:
            return "Throttle Left";
        case MixedLeverOrientation::ThrottleOuter:
            return "Throttle Outer";
        case MixedLeverOrientation::ThrottleInner:
            return "Throttle Inner";
        case MixedLeverOrientation::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    MixedLeverOrientation StringTo(const char* pinput, MixedLeverOrientation fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Throttle Right" ) == 0)
           )
        {
            return MixedLeverOrientation::ThrottleRight;
        }
        if((strcmp(pinput, "Throttle Left" ) == 0)
           )
        {
            return MixedLeverOrientation::ThrottleLeft;
        }
        if((strcmp(pinput, "Throttle Outer" ) == 0)
           )
        {
            return MixedLeverOrientation::ThrottleOuter;
        }
        if((strcmp(pinput, "Throttle Inner" ) == 0)
           )
        {
            return MixedLeverOrientation::ThrottleInner;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return MixedLeverOrientation::NotFitted;
        }
        return fallback;

    }

    // The Type of a Helm control input.
    // Deprecated as it is unused in favour of inferring from the Unit Type in System Code.
    // In Field Support and Project Designer, an extended version is used to properly support
    // the extended set of Helm Types, such as Tiller and SteeringJoystick.
    const char* ToString(DEPRECATEDHelmType myDEPRECATEDHelmType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDEPRECATEDHelmType)
        {
        case DEPRECATEDHelmType::Wheel:
            return "Wheel";
        case DEPRECATEDHelmType::Joystick:
            return "Joystick";
        default:
            return nullptr;
        }
    }

    DEPRECATEDHelmType StringTo(const char* pinput, DEPRECATEDHelmType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Wheel" ) == 0)
           )
        {
            return DEPRECATEDHelmType::Wheel;
        }
        if((strcmp(pinput, "Joystick" ) == 0)
           )
        {
            return DEPRECATEDHelmType::Joystick;
        }
        return fallback;

    }

    // The Type of a Helm control input.
    // Has a 1:1 mapping to a Helm Unit Type.
    const char* ToString(HelmType myHelmType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHelmType)
        {
        case HelmType::Wheel:
            return "Wheel";
        case HelmType::Joystick:
            return "Joystick";
        case HelmType::Tiller:
            return "Tiller";
        case HelmType::SteeringJoystick:
            return "SteeringJoystick";
        default:
            return nullptr;
        }
    }

    HelmType StringTo(const char* pinput, HelmType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Wheel" ) == 0)
           )
        {
            return HelmType::Wheel;
        }
        if((strcmp(pinput, "Joystick" ) == 0)
           )
        {
            return HelmType::Joystick;
        }
        if((strcmp(pinput, "Tiller" ) == 0)
           )
        {
            return HelmType::Tiller;
        }
        if((strcmp(pinput, "SteeringJoystick" ) == 0)
           )
        {
            return HelmType::SteeringJoystick;
        }
        return fallback;

    }

    // Approved names for Control Stations for AVX3
    // Station naming rules:
    // 1) Maximum length, including spaces, is 17 characters
    // 2) Maximum length of single word is 8 characters
    // 3) Minimum length is 1 character
    // 4) Each station must have a different name
    // 
    // Abbreviation naming rules:
    // 1) Maximum length, including spaces, is 8 characters
    // 3) Minimum length is 1 character
    // 4) Each station must have a different name
    const char* ToString(ControlStationName myControlStationName, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlStationName)
        {
        case ControlStationName::Unknown:
            return "Unknown";
        case ControlStationName::Aft:
            return "Aft";
        case ControlStationName::AftBridge:
            return abbreviated ? "Aft Brdg" : "Aft Bridge";
        case ControlStationName::AftCabin:
            return abbreviated ? "Aft Cabn" : "Aft Cabin";
        case ControlStationName::AftDeck:
            return "Aft Deck";
        case ControlStationName::AftFacing:
            return abbreviated ? "Aft Face" : "Aft Facing";
        case ControlStationName::AftFly:
            return "Aft Fly";
        case ControlStationName::AftMain:
            return "Aft Main";
        case ControlStationName::AftPosition:
            return abbreviated ? "Aft Pos" : "Aft Position";
        case ControlStationName::AftSteering:
            return abbreviated ? "Aft Str" : "Aft Steering";
        case ControlStationName::AftStrPos:
            return abbreviated ? "Aft SP" : "Aft Str Pos";
        case ControlStationName::Bow:
            return "Bow";
        case ControlStationName::BowCabin:
            return abbreviated ? "Bow Cabn" : "Bow Cabin";
        case ControlStationName::BowDeck:
            return "Bow Deck";
        case ControlStationName::BowPosition:
            return abbreviated ? "Bow Pos" : "Bow Position";
        case ControlStationName::BowSteering:
            return abbreviated ? "Bow Str" : "Bow Steering";
        case ControlStationName::BowStrPos:
            return abbreviated ? "Bow SP" : "Bow Str Pos";
        case ControlStationName::Bridge:
            return "Bridge";
        case ControlStationName::Cabin:
            return "Cabin";
        case ControlStationName::Deck:
            return "Deck";
        case ControlStationName::Fly:
            return "Fly";
        case ControlStationName::FlyBridge:
            return abbreviated ? "Fly Brdg" : "Fly Bridge";
        case ControlStationName::FlyWing:
            return "Fly Wing";
        case ControlStationName::Fore:
            return "Fore";
        case ControlStationName::ForeCabin:
            return abbreviated ? "Fore Cbn" : "Fore Cabin";
        case ControlStationName::ForeDeck:
            return abbreviated ? "Fore Dck" : "Fore Deck";
        case ControlStationName::ForeFly:
            return "Fore Fly";
        case ControlStationName::ForeStrPos:
            return abbreviated ? "Fore SP" : "Fore Str Pos";
        case ControlStationName::LowerBridge:
            return abbreviated ? "Low Brdg" : "Lower Bridge";
        case ControlStationName::LowerCabin:
            return abbreviated ? "Low Cabn" : "Lower Cabin";
        case ControlStationName::LowerDeck:
            return abbreviated ? "Low Deck" : "Lower Deck";
        case ControlStationName::LowerMain:
            return abbreviated ? "Low Main" : "Lower Main";
        case ControlStationName::LowerStrPos:
            return abbreviated ? "Low SP" : "Lower Str Pos";
        case ControlStationName::Main:
            return "Main";
        case ControlStationName::MainCabin:
            return abbreviated ? "Main Cbn" : "Main Cabin";
        case ControlStationName::MOBPos:
            return "MOB Pos";
        case ControlStationName::PilotHouse:
            return abbreviated ? "Pilot" : "Pilot House";
        case ControlStationName::Port:
            return "Port";
        case ControlStationName::PortBridge:
            return abbreviated ? "Prt Brdg" : "Port Bridge";
        case ControlStationName::PortCabin:
            return abbreviated ? "Prt Cabn" : "Port Cabin";
        case ControlStationName::PortDeck:
            return abbreviated ? "Prt Deck" : "Port Deck";
        case ControlStationName::PortFly:
            return "Port Fly";
        case ControlStationName::PortMain:
            return abbreviated ? "Prt Main" : "Port Main";
        case ControlStationName::PortStrPos:
            return abbreviated ? "Port SP" : "Port Str Pos";
        case ControlStationName::Stbd:
            return "Stbd";
        case ControlStationName::StbdBridge:
            return abbreviated ? "Stb Brdg" : "Stbd Bridge";
        case ControlStationName::StbdCabin:
            return abbreviated ? "Stb Cabn" : "Stbd Cabin";
        case ControlStationName::StbdDeck:
            return abbreviated ? "Stb Deck" : "Stbd Deck";
        case ControlStationName::StbdFly:
            return "Stbd Fly";
        case ControlStationName::StbdMain:
            return abbreviated ? "Stb Main" : "Stbd Main";
        case ControlStationName::StbdStrPos:
            return abbreviated ? "Stbd SP" : "Stbd Str Pos";
        case ControlStationName::Stern:
            return "Stern";
        case ControlStationName::SternCabin:
            return abbreviated ? "Stn Cabn" : "Stern Cabin";
        case ControlStationName::SternDeck:
            return abbreviated ? "Stn Deck" : "Stern Deck";
        case ControlStationName::UpperBridge:
            return abbreviated ? "Upr Brdg" : "Upper Bridge";
        case ControlStationName::UpperCabin:
            return abbreviated ? "Upr Cabn" : "Upper Cabin";
        case ControlStationName::UpperDeck:
            return abbreviated ? "Upr Deck" : "Upper Deck";
        case ControlStationName::UpperMain:
            return abbreviated ? "Upr Main" : "Upper Main";
        case ControlStationName::UpperStrPos:
            return abbreviated ? "Upr SP" : "Upper Str Pos";
        case ControlStationName::WheelHouse:
            return abbreviated ? "Whl Hous" : "Wheel House";
        case ControlStationName::Wing:
            return "Wing";
        case ControlStationName::JETlink:
            return "JETlink";
        case ControlStationName::JETlink1:
            return "JETlink1";
        case ControlStationName::JETlink2:
            return "JETlink2";
        case ControlStationName::JETsense:
            return "JETsense";
        case ControlStationName::TFLever:
            return "TF Lever";
        case ControlStationName::Multiple:
            return "Multiple";
        default:
            return nullptr;
        }
    }

    ControlStationName StringTo(const char* pinput, ControlStationName fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ControlStationName::Unknown;
        }
        if((strcmp(pinput, "Aft" ) == 0)
           )
        {
            return ControlStationName::Aft;
        }
        if((strcmp(pinput, "Aft Bridge" ) == 0)
           || (strcmp(pinput, "Aft Brdg") == 0))
        {
            return ControlStationName::AftBridge;
        }
        if((strcmp(pinput, "Aft Cabin" ) == 0)
           || (strcmp(pinput, "Aft Cabn") == 0))
        {
            return ControlStationName::AftCabin;
        }
        if((strcmp(pinput, "Aft Deck" ) == 0)
           )
        {
            return ControlStationName::AftDeck;
        }
        if((strcmp(pinput, "Aft Facing" ) == 0)
           || (strcmp(pinput, "Aft Face") == 0))
        {
            return ControlStationName::AftFacing;
        }
        if((strcmp(pinput, "Aft Fly" ) == 0)
           )
        {
            return ControlStationName::AftFly;
        }
        if((strcmp(pinput, "Aft Main" ) == 0)
           )
        {
            return ControlStationName::AftMain;
        }
        if((strcmp(pinput, "Aft Position" ) == 0)
           || (strcmp(pinput, "Aft Pos") == 0))
        {
            return ControlStationName::AftPosition;
        }
        if((strcmp(pinput, "Aft Steering" ) == 0)
           || (strcmp(pinput, "Aft Str") == 0))
        {
            return ControlStationName::AftSteering;
        }
        if((strcmp(pinput, "Aft Str Pos" ) == 0)
           || (strcmp(pinput, "Aft SP") == 0))
        {
            return ControlStationName::AftStrPos;
        }
        if((strcmp(pinput, "Bow" ) == 0)
           )
        {
            return ControlStationName::Bow;
        }
        if((strcmp(pinput, "Bow Cabin" ) == 0)
           || (strcmp(pinput, "Bow Cabn") == 0))
        {
            return ControlStationName::BowCabin;
        }
        if((strcmp(pinput, "Bow Deck" ) == 0)
           )
        {
            return ControlStationName::BowDeck;
        }
        if((strcmp(pinput, "Bow Position" ) == 0)
           || (strcmp(pinput, "Bow Pos") == 0))
        {
            return ControlStationName::BowPosition;
        }
        if((strcmp(pinput, "Bow Steering" ) == 0)
           || (strcmp(pinput, "Bow Str") == 0))
        {
            return ControlStationName::BowSteering;
        }
        if((strcmp(pinput, "Bow Str Pos" ) == 0)
           || (strcmp(pinput, "Bow SP") == 0))
        {
            return ControlStationName::BowStrPos;
        }
        if((strcmp(pinput, "Bridge" ) == 0)
           )
        {
            return ControlStationName::Bridge;
        }
        if((strcmp(pinput, "Cabin" ) == 0)
           )
        {
            return ControlStationName::Cabin;
        }
        if((strcmp(pinput, "Deck" ) == 0)
           )
        {
            return ControlStationName::Deck;
        }
        if((strcmp(pinput, "Fly" ) == 0)
           )
        {
            return ControlStationName::Fly;
        }
        if((strcmp(pinput, "Fly Bridge" ) == 0)
           || (strcmp(pinput, "Fly Brdg") == 0))
        {
            return ControlStationName::FlyBridge;
        }
        if((strcmp(pinput, "Fly Wing" ) == 0)
           )
        {
            return ControlStationName::FlyWing;
        }
        if((strcmp(pinput, "Fore" ) == 0)
           )
        {
            return ControlStationName::Fore;
        }
        if((strcmp(pinput, "Fore Cabin" ) == 0)
           || (strcmp(pinput, "Fore Cbn") == 0))
        {
            return ControlStationName::ForeCabin;
        }
        if((strcmp(pinput, "Fore Deck" ) == 0)
           || (strcmp(pinput, "Fore Dck") == 0))
        {
            return ControlStationName::ForeDeck;
        }
        if((strcmp(pinput, "Fore Fly" ) == 0)
           )
        {
            return ControlStationName::ForeFly;
        }
        if((strcmp(pinput, "Fore Str Pos" ) == 0)
           || (strcmp(pinput, "Fore SP") == 0))
        {
            return ControlStationName::ForeStrPos;
        }
        if((strcmp(pinput, "Lower Bridge" ) == 0)
           || (strcmp(pinput, "Low Brdg") == 0))
        {
            return ControlStationName::LowerBridge;
        }
        if((strcmp(pinput, "Lower Cabin" ) == 0)
           || (strcmp(pinput, "Low Cabn") == 0))
        {
            return ControlStationName::LowerCabin;
        }
        if((strcmp(pinput, "Lower Deck" ) == 0)
           || (strcmp(pinput, "Low Deck") == 0))
        {
            return ControlStationName::LowerDeck;
        }
        if((strcmp(pinput, "Lower Main" ) == 0)
           || (strcmp(pinput, "Low Main") == 0))
        {
            return ControlStationName::LowerMain;
        }
        if((strcmp(pinput, "Lower Str Pos" ) == 0)
           || (strcmp(pinput, "Low SP") == 0))
        {
            return ControlStationName::LowerStrPos;
        }
        if((strcmp(pinput, "Main" ) == 0)
           )
        {
            return ControlStationName::Main;
        }
        if((strcmp(pinput, "Main Cabin" ) == 0)
           || (strcmp(pinput, "Main Cbn") == 0))
        {
            return ControlStationName::MainCabin;
        }
        if((strcmp(pinput, "MOB Pos" ) == 0)
           )
        {
            return ControlStationName::MOBPos;
        }
        if((strcmp(pinput, "Pilot House" ) == 0)
           || (strcmp(pinput, "Pilot") == 0))
        {
            return ControlStationName::PilotHouse;
        }
        if((strcmp(pinput, "Port" ) == 0)
           )
        {
            return ControlStationName::Port;
        }
        if((strcmp(pinput, "Port Bridge" ) == 0)
           || (strcmp(pinput, "Prt Brdg") == 0))
        {
            return ControlStationName::PortBridge;
        }
        if((strcmp(pinput, "Port Cabin" ) == 0)
           || (strcmp(pinput, "Prt Cabn") == 0))
        {
            return ControlStationName::PortCabin;
        }
        if((strcmp(pinput, "Port Deck" ) == 0)
           || (strcmp(pinput, "Prt Deck") == 0))
        {
            return ControlStationName::PortDeck;
        }
        if((strcmp(pinput, "Port Fly" ) == 0)
           )
        {
            return ControlStationName::PortFly;
        }
        if((strcmp(pinput, "Port Main" ) == 0)
           || (strcmp(pinput, "Prt Main") == 0))
        {
            return ControlStationName::PortMain;
        }
        if((strcmp(pinput, "Port Str Pos" ) == 0)
           || (strcmp(pinput, "Port SP") == 0))
        {
            return ControlStationName::PortStrPos;
        }
        if((strcmp(pinput, "Stbd" ) == 0)
           )
        {
            return ControlStationName::Stbd;
        }
        if((strcmp(pinput, "Stbd Bridge" ) == 0)
           || (strcmp(pinput, "Stb Brdg") == 0))
        {
            return ControlStationName::StbdBridge;
        }
        if((strcmp(pinput, "Stbd Cabin" ) == 0)
           || (strcmp(pinput, "Stb Cabn") == 0))
        {
            return ControlStationName::StbdCabin;
        }
        if((strcmp(pinput, "Stbd Deck" ) == 0)
           || (strcmp(pinput, "Stb Deck") == 0))
        {
            return ControlStationName::StbdDeck;
        }
        if((strcmp(pinput, "Stbd Fly" ) == 0)
           )
        {
            return ControlStationName::StbdFly;
        }
        if((strcmp(pinput, "Stbd Main" ) == 0)
           || (strcmp(pinput, "Stb Main") == 0))
        {
            return ControlStationName::StbdMain;
        }
        if((strcmp(pinput, "Stbd Str Pos" ) == 0)
           || (strcmp(pinput, "Stbd SP") == 0))
        {
            return ControlStationName::StbdStrPos;
        }
        if((strcmp(pinput, "Stern" ) == 0)
           )
        {
            return ControlStationName::Stern;
        }
        if((strcmp(pinput, "Stern Cabin" ) == 0)
           || (strcmp(pinput, "Stn Cabn") == 0))
        {
            return ControlStationName::SternCabin;
        }
        if((strcmp(pinput, "Stern Deck" ) == 0)
           || (strcmp(pinput, "Stn Deck") == 0))
        {
            return ControlStationName::SternDeck;
        }
        if((strcmp(pinput, "Upper Bridge" ) == 0)
           || (strcmp(pinput, "Upr Brdg") == 0))
        {
            return ControlStationName::UpperBridge;
        }
        if((strcmp(pinput, "Upper Cabin" ) == 0)
           || (strcmp(pinput, "Upr Cabn") == 0))
        {
            return ControlStationName::UpperCabin;
        }
        if((strcmp(pinput, "Upper Deck" ) == 0)
           || (strcmp(pinput, "Upr Deck") == 0))
        {
            return ControlStationName::UpperDeck;
        }
        if((strcmp(pinput, "Upper Main" ) == 0)
           || (strcmp(pinput, "Upr Main") == 0))
        {
            return ControlStationName::UpperMain;
        }
        if((strcmp(pinput, "Upper Str Pos" ) == 0)
           || (strcmp(pinput, "Upr SP") == 0))
        {
            return ControlStationName::UpperStrPos;
        }
        if((strcmp(pinput, "Wheel House" ) == 0)
           || (strcmp(pinput, "Whl Hous") == 0))
        {
            return ControlStationName::WheelHouse;
        }
        if((strcmp(pinput, "Wing" ) == 0)
           )
        {
            return ControlStationName::Wing;
        }
        if((strcmp(pinput, "JETlink" ) == 0)
           )
        {
            return ControlStationName::JETlink;
        }
        if((strcmp(pinput, "JETlink1" ) == 0)
           )
        {
            return ControlStationName::JETlink1;
        }
        if((strcmp(pinput, "JETlink2" ) == 0)
           )
        {
            return ControlStationName::JETlink2;
        }
        if((strcmp(pinput, "JETsense" ) == 0)
           )
        {
            return ControlStationName::JETsense;
        }
        if((strcmp(pinput, "TF Lever" ) == 0)
           )
        {
            return ControlStationName::TFLever;
        }
        if((strcmp(pinput, "Multiple" ) == 0)
           )
        {
            return ControlStationName::Multiple;
        }
        return fallback;

    }

    // Approved roles for Engineering Stations for AVX3
    // There can be 1 per Propulsion-Line Engineering space, plus one of each of the other Roles.
    // There are 9 roles but a maximum of 8 as it's not possible to have both Centre (1, 3, 5 jets) and Centre Port/Starboard (6 jets).
    // Follows the Control Station naming rules:
    // 1) Maximum length, including spaces, is 17 characters
    // 2) Maximum length of single word is 8 characters
    // 3) Minimum length is 1 character
    // 4) Each station must have a different name
    // 
    // Abbreviation naming rules:
    // 1) Maximum length, including spaces, is 8 characters
    // 3) Minimum length is 1 character
    // 4) Each station must have a different name
    const char* ToString(EngineeringStationRole myEngineeringStationRole, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEngineeringStationRole)
        {
        case EngineeringStationRole::Unknown:
            return "Unknown";
        case EngineeringStationRole::PortOuter:
            return abbreviated ? "Port Out" : "Port Outer";
        case EngineeringStationRole::StarboardOuter:
            return abbreviated ? "Stbd Out" : "Starboard Outer";
        case EngineeringStationRole::PortInner:
            return abbreviated ? "Port In" : "Port Inner";
        case EngineeringStationRole::StarboardInner:
            return abbreviated ? "Stbd In" : "Starboard Inner";
        case EngineeringStationRole::Centre:
            return "Centre";
        case EngineeringStationRole::CentrePort:
            return abbreviated ? "Ctr Port" : "Centre Port";
        case EngineeringStationRole::CentreStarboard:
            return abbreviated ? "Ctr Stbd" : "Centre Starboard";
        case EngineeringStationRole::Vessel:
            return "Vessel";
        default:
            return nullptr;
        }
    }

    EngineeringStationRole StringTo(const char* pinput, EngineeringStationRole fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return EngineeringStationRole::Unknown;
        }
        if((strcmp(pinput, "Port Outer" ) == 0)
           || (strcmp(pinput, "Port Out") == 0))
        {
            return EngineeringStationRole::PortOuter;
        }
        if((strcmp(pinput, "Starboard Outer" ) == 0)
           || (strcmp(pinput, "Stbd Out") == 0))
        {
            return EngineeringStationRole::StarboardOuter;
        }
        if((strcmp(pinput, "Port Inner" ) == 0)
           || (strcmp(pinput, "Port In") == 0))
        {
            return EngineeringStationRole::PortInner;
        }
        if((strcmp(pinput, "Starboard Inner" ) == 0)
           || (strcmp(pinput, "Stbd In") == 0))
        {
            return EngineeringStationRole::StarboardInner;
        }
        if((strcmp(pinput, "Centre" ) == 0)
           )
        {
            return EngineeringStationRole::Centre;
        }
        if((strcmp(pinput, "Centre Port" ) == 0)
           || (strcmp(pinput, "Ctr Port") == 0))
        {
            return EngineeringStationRole::CentrePort;
        }
        if((strcmp(pinput, "Centre Starboard" ) == 0)
           || (strcmp(pinput, "Ctr Stbd") == 0))
        {
            return EngineeringStationRole::CentreStarboard;
        }
        if((strcmp(pinput, "Vessel" ) == 0)
           )
        {
            return EngineeringStationRole::Vessel;
        }
        return fallback;

    }

    const char* ToString(JetAxis myJetAxis, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myJetAxis)
        {
        case JetAxis::Steering:
            return "Steering";
        case JetAxis::Reverse:
            return "Reverse";
        default:
            return nullptr;
        }
    }

    JetAxis StringTo(const char* pinput, JetAxis fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Steering" ) == 0)
           )
        {
            return JetAxis::Steering;
        }
        if((strcmp(pinput, "Reverse" ) == 0)
           )
        {
            return JetAxis::Reverse;
        }
        return fallback;

    }

    const char* ToString(ControlSurface myControlSurface, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlSurface)
        {
        case ControlSurface::Steering:
            return "Steering";
        case ControlSurface::Reverse:
            return "Reverse";
        case ControlSurface::Throttle:
            return "Throttle";
        case ControlSurface::Combined:
            return "Combined";
        default:
            return nullptr;
        }
    }

    ControlSurface StringTo(const char* pinput, ControlSurface fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Steering" ) == 0)
           )
        {
            return ControlSurface::Steering;
        }
        if((strcmp(pinput, "Reverse" ) == 0)
           )
        {
            return ControlSurface::Reverse;
        }
        if((strcmp(pinput, "Throttle" ) == 0)
           )
        {
            return ControlSurface::Throttle;
        }
        if((strcmp(pinput, "Combined" ) == 0)
           )
        {
            return ControlSurface::Combined;
        }
        return fallback;

    }

    const char* ToString(ControlAllocationMethod myControlAllocationMethod, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlAllocationMethod)
        {
        case ControlAllocationMethod::Reverse:
            return "Reverse";
        case ControlAllocationMethod::Steering:
            return "Steering";
        case ControlAllocationMethod::Both:
            return "Both";
        case ControlAllocationMethod::Invalid:
        // case ControlAllocationMethod::Count: // Duplicate value - can not get the string
            return "Invalid";
        default:
            return nullptr;
        }
    }

    ControlAllocationMethod StringTo(const char* pinput, ControlAllocationMethod fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Reverse" ) == 0)
           )
        {
            return ControlAllocationMethod::Reverse;
        }
        if((strcmp(pinput, "Steering" ) == 0)
           )
        {
            return ControlAllocationMethod::Steering;
        }
        if((strcmp(pinput, "Both" ) == 0)
           )
        {
            return ControlAllocationMethod::Both;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ControlAllocationMethod::Invalid;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return ControlAllocationMethod::Count;
        }
        return fallback;

    }

    const char* ToString(SwayAllocationMethod mySwayAllocationMethod, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySwayAllocationMethod)
        {
        case SwayAllocationMethod::JetOnly:
            return "Jet Only";
        case SwayAllocationMethod::JetAndBowThruster:
            return "Jet And Bow Thruster";
        case SwayAllocationMethod::Invalid:
        // case SwayAllocationMethod::Count: // Duplicate value - can not get the string
            return "Invalid";
        case SwayAllocationMethod::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    SwayAllocationMethod StringTo(const char* pinput, SwayAllocationMethod fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Jet Only" ) == 0)
           )
        {
            return SwayAllocationMethod::JetOnly;
        }
        if((strcmp(pinput, "Jet And Bow Thruster" ) == 0)
           )
        {
            return SwayAllocationMethod::JetAndBowThruster;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return SwayAllocationMethod::Invalid;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return SwayAllocationMethod::Count;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return SwayAllocationMethod::NotFitted;
        }
        return fallback;

    }

    const char* ToString(GPSType myGPSType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGPSType)
        {
        case GPSType::Invalid:
            return "Invalid";
        case GPSType::VectorV104:
            return "VectorV104";
        case GPSType::VShip:
            return "VShip";
        case GPSType::VectorV200:
            return "VectorV200";
        case GPSType::VectorV123:
            return "VectorV123";
        case GPSType::Generic:
            return "Generic";
        default:
            return nullptr;
        }
    }

    GPSType StringTo(const char* pinput, GPSType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return GPSType::Invalid;
        }
        if((strcmp(pinput, "VectorV104" ) == 0)
           )
        {
            return GPSType::VectorV104;
        }
        if((strcmp(pinput, "VShip" ) == 0)
           )
        {
            return GPSType::VShip;
        }
        if((strcmp(pinput, "VectorV200" ) == 0)
           )
        {
            return GPSType::VectorV200;
        }
        if((strcmp(pinput, "VectorV123" ) == 0)
           )
        {
            return GPSType::VectorV123;
        }
        if((strcmp(pinput, "Generic" ) == 0)
           )
        {
            return GPSType::Generic;
        }
        return fallback;

    }

    // Defines the fix that the GNSS System has obtained.
    // Note that Unknown is valid here: with a missing or poorly configured GPS
    // the Fix Status really can be Unknown through no fault of our System,
    // therefore we do not wish to raise Source Faults on it.
    const char* ToString(PositionFixStatus myPositionFixStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPositionFixStatus)
        {
        case PositionFixStatus::NoFix:
            return "No Fix";
        case PositionFixStatus::Fix2D:
            return "Fix 2D";
        case PositionFixStatus::Fix2DDifferential:
            return "Fix 2D Differential";
        case PositionFixStatus::Fix3D:
            return "Fix 3D";
        case PositionFixStatus::Fix3DDifferential:
            return "Fix 3D Differential";
        case PositionFixStatus::Unknown:
            return "Unknown";
        case PositionFixStatus::Error:
            return "Error";
        case PositionFixStatus::NotFitted:
            return "NotFitted";
        default:
            return nullptr;
        }
    }

    PositionFixStatus StringTo(const char* pinput, PositionFixStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Fix" ) == 0)
           )
        {
            return PositionFixStatus::NoFix;
        }
        if((strcmp(pinput, "Fix 2D" ) == 0)
           )
        {
            return PositionFixStatus::Fix2D;
        }
        if((strcmp(pinput, "Fix 2D Differential" ) == 0)
           )
        {
            return PositionFixStatus::Fix2DDifferential;
        }
        if((strcmp(pinput, "Fix 3D" ) == 0)
           )
        {
            return PositionFixStatus::Fix3D;
        }
        if((strcmp(pinput, "Fix 3D Differential" ) == 0)
           )
        {
            return PositionFixStatus::Fix3DDifferential;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return PositionFixStatus::Unknown;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return PositionFixStatus::Error;
        }
        if((strcmp(pinput, "NotFitted" ) == 0)
           )
        {
            return PositionFixStatus::NotFitted;
        }
        return fallback;

    }

    const char* ToString(HeadingMode myHeadingMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHeadingMode)
        {
        case HeadingMode::Gyro:
            return "Gyro";
        case HeadingMode::GPS:
            return "GPS";
        case HeadingMode::Unknown:
            return "Unknown";
        case HeadingMode::Error:
            return "Error";
        case HeadingMode::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    HeadingMode StringTo(const char* pinput, HeadingMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Gyro" ) == 0)
           )
        {
            return HeadingMode::Gyro;
        }
        if((strcmp(pinput, "GPS" ) == 0)
           )
        {
            return HeadingMode::GPS;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return HeadingMode::Unknown;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return HeadingMode::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return HeadingMode::NotFitted;
        }
        return fallback;

    }

    // Defines movements around or along three perpendicular axes of the Vessel according
    // to the "Ship Motions", which are defined by the "Six degrees of freedom (6DoF)" -
    // which refer to the freedom of movement of a rigid body in three-dimensional space.
    // Specifically, the body is free to change position as forward/backward translation
    // along the longitudinal axis (surge), left/right translation along the lateral axis
    // (sway), and up/down translation along the vertical axis (heave); combined with
    // changes in orientation through rotation about the longitudinal axis
    // (roll), rotation about the lateral axis (pitch), and rotation about the vertical
    // axis (yaw).
    const char* ToString(VesselAxis myVesselAxis, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVesselAxis)
        {
        case VesselAxis::Surge:
            return "Surge";
        case VesselAxis::Sway:
            return "Sway";
        case VesselAxis::Heave:
            return "Heave";
        case VesselAxis::Roll:
            return "Roll";
        case VesselAxis::Pitch:
            return "Pitch";
        case VesselAxis::Yaw:
            return "Yaw";
        case VesselAxis::Count:
        // case VesselAxis::Invalid: // Duplicate value - can not get the string
            return "Count";
        default:
            return nullptr;
        }
    }

    VesselAxis StringTo(const char* pinput, VesselAxis fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Surge" ) == 0)
           )
        {
            return VesselAxis::Surge;
        }
        if((strcmp(pinput, "Sway" ) == 0)
           )
        {
            return VesselAxis::Sway;
        }
        if((strcmp(pinput, "Heave" ) == 0)
           )
        {
            return VesselAxis::Heave;
        }
        if((strcmp(pinput, "Roll" ) == 0)
           )
        {
            return VesselAxis::Roll;
        }
        if((strcmp(pinput, "Pitch" ) == 0)
           )
        {
            return VesselAxis::Pitch;
        }
        if((strcmp(pinput, "Yaw" ) == 0)
           )
        {
            return VesselAxis::Yaw;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return VesselAxis::Count;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return VesselAxis::Invalid;
        }
        return fallback;

    }

    const char* ToString(ThreeAxisInput myThreeAxisInput, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myThreeAxisInput)
        {
        case ThreeAxisInput::Surge:
            return "Surge";
        case ThreeAxisInput::Sway:
            return "Sway";
        case ThreeAxisInput::Yaw:
            return "Yaw";
        default:
            return nullptr;
        }
    }

    ThreeAxisInput StringTo(const char* pinput, ThreeAxisInput fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Surge" ) == 0)
           )
        {
            return ThreeAxisInput::Surge;
        }
        if((strcmp(pinput, "Sway" ) == 0)
           )
        {
            return ThreeAxisInput::Sway;
        }
        if((strcmp(pinput, "Yaw" ) == 0)
           )
        {
            return ThreeAxisInput::Yaw;
        }
        return fallback;

    }

    // See specification BA2-0058 "AVX Jet Sensor Requirements Spec.xls".
    const char* ToString(SignalType mySignalType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySignalType)
        {
        case SignalType::ResistanceHigh:
            return "Resistance, High";
        case SignalType::ResistanceVeryLow:
            return "Resistance, Very Low";
        case SignalType::Ratio:
            return "Ratio";
        case SignalType::Voltage:
            return "Voltage";
        case SignalType::Current:
            return "Current";
        case SignalType::SwitchNormallyOpen:
            return "Switch, Normally Open";
        case SignalType::SwitchNormallyClosed:
            return "Switch, Normally Closed";
        case SignalType::HJ3PoleShaftEncoder:
            return "HJ 3-Pole Shaft Encoder";
        case SignalType::Invalid:
            return "Invalid";
        case SignalType::NotFitted:
            return "NotFitted";
        case SignalType::TTLSwitchNormallyHigh:
            return "TTL Switch, Normally High";
        case SignalType::TTLSwitchNormallyLow:
            return "TTL Switch, Normally Low";
        default:
            return nullptr;
        }
    }

    SignalType StringTo(const char* pinput, SignalType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Resistance, High" ) == 0)
           )
        {
            return SignalType::ResistanceHigh;
        }
        if((strcmp(pinput, "Resistance, Very Low" ) == 0)
           )
        {
            return SignalType::ResistanceVeryLow;
        }
        if((strcmp(pinput, "Ratio" ) == 0)
           )
        {
            return SignalType::Ratio;
        }
        if((strcmp(pinput, "Voltage" ) == 0)
           )
        {
            return SignalType::Voltage;
        }
        if((strcmp(pinput, "Current" ) == 0)
           )
        {
            return SignalType::Current;
        }
        if((strcmp(pinput, "Switch, Normally Open" ) == 0)
           )
        {
            return SignalType::SwitchNormallyOpen;
        }
        if((strcmp(pinput, "Switch, Normally Closed" ) == 0)
           )
        {
            return SignalType::SwitchNormallyClosed;
        }
        if((strcmp(pinput, "HJ 3-Pole Shaft Encoder" ) == 0)
           )
        {
            return SignalType::HJ3PoleShaftEncoder;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return SignalType::Invalid;
        }
        if((strcmp(pinput, "NotFitted" ) == 0)
           )
        {
            return SignalType::NotFitted;
        }
        if((strcmp(pinput, "TTL Switch, Normally High" ) == 0)
           )
        {
            return SignalType::TTLSwitchNormallyHigh;
        }
        if((strcmp(pinput, "TTL Switch, Normally Low" ) == 0)
           )
        {
            return SignalType::TTLSwitchNormallyLow;
        }
        return fallback;

    }

    const char* ToString(IlluminationStep myIlluminationStep, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myIlluminationStep)
        {
        case IlluminationStep::Off:
            return "Off";
        case IlluminationStep::Minimum:
            return "Minimum";
        case IlluminationStep::Dark:
            return "Dark";
        case IlluminationStep::Dim:
            return "Dim";
        case IlluminationStep::Normal:
            return "Normal";
        case IlluminationStep::Bright:
            return "Bright";
        case IlluminationStep::Maximum:
            return "Maximum";
        case IlluminationStep::Unbalanced:
            return "Unbalanced";
        case IlluminationStep::Count:
            return "Count";
        case IlluminationStep::Invalid:
            return "Invalid";
        case IlluminationStep::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    IlluminationStep StringTo(const char* pinput, IlluminationStep fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return IlluminationStep::Off;
        }
        if((strcmp(pinput, "Minimum" ) == 0)
           )
        {
            return IlluminationStep::Minimum;
        }
        if((strcmp(pinput, "Dark" ) == 0)
           )
        {
            return IlluminationStep::Dark;
        }
        if((strcmp(pinput, "Dim" ) == 0)
           )
        {
            return IlluminationStep::Dim;
        }
        if((strcmp(pinput, "Normal" ) == 0)
           )
        {
            return IlluminationStep::Normal;
        }
        if((strcmp(pinput, "Bright" ) == 0)
           )
        {
            return IlluminationStep::Bright;
        }
        if((strcmp(pinput, "Maximum" ) == 0)
           )
        {
            return IlluminationStep::Maximum;
        }
        if((strcmp(pinput, "Unbalanced" ) == 0)
           )
        {
            return IlluminationStep::Unbalanced;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return IlluminationStep::Count;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return IlluminationStep::Invalid;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return IlluminationStep::NotFitted;
        }
        return fallback;

    }

    const char* ToString(DuplexMode myDuplexMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDuplexMode)
        {
        case DuplexMode::Half:
            return "Half";
        case DuplexMode::Full:
            return "Full";
        case DuplexMode::Invalid:
            return "Invalid";
        case DuplexMode::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    DuplexMode StringTo(const char* pinput, DuplexMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Half" ) == 0)
           )
        {
            return DuplexMode::Half;
        }
        if((strcmp(pinput, "Full" ) == 0)
           )
        {
            return DuplexMode::Full;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return DuplexMode::Invalid;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return DuplexMode::NotFitted;
        }
        return fallback;

    }

    const char* ToString(EthernetSpeed myEthernetSpeed, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEthernetSpeed)
        {
        case EthernetSpeed::Speed10M:
            return "Speed 10M";
        case EthernetSpeed::Speed100M:
            return "Speed 100M";
        case EthernetSpeed::Invalid:
            return "Invalid";
        case EthernetSpeed::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    EthernetSpeed StringTo(const char* pinput, EthernetSpeed fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Speed 10M" ) == 0)
           )
        {
            return EthernetSpeed::Speed10M;
        }
        if((strcmp(pinput, "Speed 100M" ) == 0)
           )
        {
            return EthernetSpeed::Speed100M;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return EthernetSpeed::Invalid;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return EthernetSpeed::NotFitted;
        }
        return fallback;

    }

    const char* ToString(GearboxFeedbackSource myGearboxFeedbackSource, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGearboxFeedbackSource)
        {
        case GearboxFeedbackSource::Drive:
            return "Drive";
        case GearboxFeedbackSource::Neutral:
            return "Neutral";
        case GearboxFeedbackSource::Backflush:
            return "Backflush";
        case GearboxFeedbackSource::Invalid:
            return "Invalid";
        case GearboxFeedbackSource::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    GearboxFeedbackSource StringTo(const char* pinput, GearboxFeedbackSource fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Drive" ) == 0)
           )
        {
            return GearboxFeedbackSource::Drive;
        }
        if((strcmp(pinput, "Neutral" ) == 0)
           )
        {
            return GearboxFeedbackSource::Neutral;
        }
        if((strcmp(pinput, "Backflush" ) == 0)
           )
        {
            return GearboxFeedbackSource::Backflush;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return GearboxFeedbackSource::Invalid;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return GearboxFeedbackSource::NotFitted;
        }
        return fallback;

    }

    const char* ToString(GenericStatus myGenericStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGenericStatus)
        {
        case GenericStatus::Offline:
            return "Offline";
        case GenericStatus::PendingOnline:
            return "Pending Online";
        case GenericStatus::Online:
            return "Online";
        case GenericStatus::PendingOffline:
            return "Pending Offline";
        case GenericStatus::Fault:
            return "Fault";
        case GenericStatus::InLocal:
            return "In Local";
        case GenericStatus::Invalid:
            return "Invalid";
        case GenericStatus::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    GenericStatus StringTo(const char* pinput, GenericStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Offline" ) == 0)
           )
        {
            return GenericStatus::Offline;
        }
        if((strcmp(pinput, "Pending Online" ) == 0)
           )
        {
            return GenericStatus::PendingOnline;
        }
        if((strcmp(pinput, "Online" ) == 0)
           )
        {
            return GenericStatus::Online;
        }
        if((strcmp(pinput, "Pending Offline" ) == 0)
           )
        {
            return GenericStatus::PendingOffline;
        }
        if((strcmp(pinput, "Fault" ) == 0)
           )
        {
            return GenericStatus::Fault;
        }
        if((strcmp(pinput, "In Local" ) == 0)
           )
        {
            return GenericStatus::InLocal;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return GenericStatus::Invalid;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return GenericStatus::NotFitted;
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
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return OperationalStatus::Invalid;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return OperationalStatus::NotFitted;
        }
        return fallback;

    }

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
        case ElectricMachineMode::Torque:
            return "Torque";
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
        if((strcmp(pinput, "Torque" ) == 0)
           )
        {
            return ElectricMachineMode::Torque;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ElectricMachineMode::NotFitted;
        }
        return fallback;

    }

    const char* ToString(VesselPropulsionType myVesselPropulsionType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myVesselPropulsionType)
        {
        case VesselPropulsionType::InternalCombustion:
            return "Internal Combustion";
        case VesselPropulsionType::ParallelHybrid:
            return "Parallel Hybrid";
        case VesselPropulsionType::SeriesHybrid:
            return "Series Hybrid";
        case VesselPropulsionType::Electric:
            return "Electric";
        case VesselPropulsionType::ExternalHybrid:
            return "External Hybrid";
        case VesselPropulsionType::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    VesselPropulsionType StringTo(const char* pinput, VesselPropulsionType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Internal Combustion" ) == 0)
           )
        {
            return VesselPropulsionType::InternalCombustion;
        }
        if((strcmp(pinput, "Parallel Hybrid" ) == 0)
           )
        {
            return VesselPropulsionType::ParallelHybrid;
        }
        if((strcmp(pinput, "Series Hybrid" ) == 0)
           )
        {
            return VesselPropulsionType::SeriesHybrid;
        }
        if((strcmp(pinput, "Electric" ) == 0)
           )
        {
            return VesselPropulsionType::Electric;
        }
        if((strcmp(pinput, "External Hybrid" ) == 0)
           )
        {
            return VesselPropulsionType::ExternalHybrid;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return VesselPropulsionType::Invalid;
        }
        return fallback;

    }

    const char* ToString(ElectricalSystemInterfaceType myElectricalSystemInterfaceType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricalSystemInterfaceType)
        {
        case ElectricalSystemInterfaceType::DanfossEditronControlSystem:
            return "Danfoss Editron Control System";
        case ElectricalSystemInterfaceType::XCP:
            return "XCP";
        case ElectricalSystemInterfaceType::XCPFlagBased:
            return "XCP Flag Based";
        case ElectricalSystemInterfaceType::HJECS:
            return "HJ ECS";
        case ElectricalSystemInterfaceType::Error:
            return "Error";
        case ElectricalSystemInterfaceType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ElectricalSystemInterfaceType StringTo(const char* pinput, ElectricalSystemInterfaceType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Danfoss Editron Control System" ) == 0)
           )
        {
            return ElectricalSystemInterfaceType::DanfossEditronControlSystem;
        }
        if((strcmp(pinput, "XCP" ) == 0)
           )
        {
            return ElectricalSystemInterfaceType::XCP;
        }
        if((strcmp(pinput, "XCP Flag Based" ) == 0)
           )
        {
            return ElectricalSystemInterfaceType::XCPFlagBased;
        }
        if((strcmp(pinput, "HJ ECS" ) == 0)
           )
        {
            return ElectricalSystemInterfaceType::HJECS;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ElectricalSystemInterfaceType::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ElectricalSystemInterfaceType::NotFitted;
        }
        return fallback;

    }

    const char* ToString(EnergyStorageSystemInterfaceType myEnergyStorageSystemInterfaceType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEnergyStorageSystemInterfaceType)
        {
        case EnergyStorageSystemInterfaceType::Corvus:
            return "Corvus";
        case EnergyStorageSystemInterfaceType::XCP:
            return "XCP";
        case EnergyStorageSystemInterfaceType::Error:
            return "Error";
        case EnergyStorageSystemInterfaceType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    EnergyStorageSystemInterfaceType StringTo(const char* pinput, EnergyStorageSystemInterfaceType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Corvus" ) == 0)
           )
        {
            return EnergyStorageSystemInterfaceType::Corvus;
        }
        if((strcmp(pinput, "XCP" ) == 0)
           )
        {
            return EnergyStorageSystemInterfaceType::XCP;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return EnergyStorageSystemInterfaceType::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return EnergyStorageSystemInterfaceType::NotFitted;
        }
        return fallback;

    }

    // Model type for Diagnostic retrieval purposes. XCP not included as that uses a different model for diagnostics.
    const char* ToString(ElectricalSystemModelType myElectricalSystemModelType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricalSystemModelType)
        {
        case ElectricalSystemModelType::DanfossECS:
            return "Danfoss ECS";
        case ElectricalSystemModelType::CorvusESS:
            return "Corvus ESS";
        case ElectricalSystemModelType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ElectricalSystemModelType StringTo(const char* pinput, ElectricalSystemModelType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Danfoss ECS" ) == 0)
           )
        {
            return ElectricalSystemModelType::DanfossECS;
        }
        if((strcmp(pinput, "Corvus ESS" ) == 0)
           )
        {
            return ElectricalSystemModelType::CorvusESS;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ElectricalSystemModelType::NotFitted;
        }
        return fallback;

    }

    const char* ToString(ChargeControllerInterfaceType myChargeControllerInterfaceType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myChargeControllerInterfaceType)
        {
        case ChargeControllerInterfaceType::InTechCCL:
            return "In-Tech CCL";
        case ChargeControllerInterfaceType::Error:
            return "Error";
        case ChargeControllerInterfaceType::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ChargeControllerInterfaceType StringTo(const char* pinput, ChargeControllerInterfaceType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "In-Tech CCL" ) == 0)
           )
        {
            return ChargeControllerInterfaceType::InTechCCL;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ChargeControllerInterfaceType::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ChargeControllerInterfaceType::NotFitted;
        }
        return fallback;

    }

    // A top level system function in an Electrical System Model
    const char* ToString(ElectricalSystemFunction myElectricalSystemFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricalSystemFunction)
        {
        case ElectricalSystemFunction::Invalid:
            return "Invalid";
        case ElectricalSystemFunction::ElectricPropulsionLine:
            return "Electric Propulsion-Line";
        case ElectricalSystemFunction::BatteryStringGroup:
            return "Battery String Group";
        case ElectricalSystemFunction::DCHouseLoad:
            return "DC House Load";
        case ElectricalSystemFunction::ACHouseLoad:
            return "AC House Load";
        case ElectricalSystemFunction::Genset:
            return "Genset";
        case ElectricalSystemFunction::None:
            return "None";
        default:
            return nullptr;
        }
    }

    ElectricalSystemFunction StringTo(const char* pinput, ElectricalSystemFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ElectricalSystemFunction::Invalid;
        }
        if((strcmp(pinput, "Electric Propulsion-Line" ) == 0)
           )
        {
            return ElectricalSystemFunction::ElectricPropulsionLine;
        }
        if((strcmp(pinput, "Battery String Group" ) == 0)
           )
        {
            return ElectricalSystemFunction::BatteryStringGroup;
        }
        if((strcmp(pinput, "DC House Load" ) == 0)
           )
        {
            return ElectricalSystemFunction::DCHouseLoad;
        }
        if((strcmp(pinput, "AC House Load" ) == 0)
           )
        {
            return ElectricalSystemFunction::ACHouseLoad;
        }
        if((strcmp(pinput, "Genset" ) == 0)
           )
        {
            return ElectricalSystemFunction::Genset;
        }
        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ElectricalSystemFunction::None;
        }
        return fallback;

    }

    // A component of an Electrical System. Note that some components are supersets of other components
    const char* ToString(ElectricalSystemComponent myElectricalSystemComponent, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricalSystemComponent)
        {
        case ElectricalSystemComponent::Invalid:
            return "Invalid";
        case ElectricalSystemComponent::ElectricalSystem:
            return "Electrical System";
        case ElectricalSystemComponent::ElectricalSystemInterface:
            return "Electrical System Interface";
        case ElectricalSystemComponent::ElectricalControlSystem:
            return "Electrical Control System";
        case ElectricalSystemComponent::ElectricPropulsionLine:
            return "Electric Propulsion-Line";
        case ElectricalSystemComponent::PropulsionInverter:
            return "Propulsion Inverter";
        case ElectricalSystemComponent::EnergyStorageSystem:
            return "Energy Storage System";
        case ElectricalSystemComponent::BatteryStringGroup:
            return "Battery String Group";
        case ElectricalSystemComponent::BatteryConverter:
            return "Battery Converter";
        case ElectricalSystemComponent::BatteryStringArray:
            return "Battery String Array";
        case ElectricalSystemComponent::BatteryString:
            return "Battery String";
        case ElectricalSystemComponent::DCHouseLoad:
            return "DC House Load";
        case ElectricalSystemComponent::DCHouseLoadConverter:
            return "DC House Load Converter";
        case ElectricalSystemComponent::ACHouseLoad:
            return "AC House Load";
        case ElectricalSystemComponent::ACHouseLoadInverter:
            return "AC House Load Inverter";
        case ElectricalSystemComponent::Genset:
            return "Genset";
        case ElectricalSystemComponent::GensetInverter:
            return "Genset Inverter";
        case ElectricalSystemComponent::BatteryStack:
            return "Battery Stack";
        case ElectricalSystemComponent::ShoreChargingSystem:
            return "Shore Charging System";
        case ElectricalSystemComponent::ShoreChargingInlet:
            return "Shore Charging Inlet";
        case ElectricalSystemComponent::ElectricMachine:
            return "Electric Machine";
        case ElectricalSystemComponent::None:
            return "None";
        default:
            return nullptr;
        }
    }

    ElectricalSystemComponent StringTo(const char* pinput, ElectricalSystemComponent fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return ElectricalSystemComponent::Invalid;
        }
        if((strcmp(pinput, "Electrical System" ) == 0)
           )
        {
            return ElectricalSystemComponent::ElectricalSystem;
        }
        if((strcmp(pinput, "Electrical System Interface" ) == 0)
           )
        {
            return ElectricalSystemComponent::ElectricalSystemInterface;
        }
        if((strcmp(pinput, "Electrical Control System" ) == 0)
           )
        {
            return ElectricalSystemComponent::ElectricalControlSystem;
        }
        if((strcmp(pinput, "Electric Propulsion-Line" ) == 0)
           )
        {
            return ElectricalSystemComponent::ElectricPropulsionLine;
        }
        if((strcmp(pinput, "Propulsion Inverter" ) == 0)
           )
        {
            return ElectricalSystemComponent::PropulsionInverter;
        }
        if((strcmp(pinput, "Energy Storage System" ) == 0)
           )
        {
            return ElectricalSystemComponent::EnergyStorageSystem;
        }
        if((strcmp(pinput, "Battery String Group" ) == 0)
           )
        {
            return ElectricalSystemComponent::BatteryStringGroup;
        }
        if((strcmp(pinput, "Battery Converter" ) == 0)
           )
        {
            return ElectricalSystemComponent::BatteryConverter;
        }
        if((strcmp(pinput, "Battery String Array" ) == 0)
           )
        {
            return ElectricalSystemComponent::BatteryStringArray;
        }
        if((strcmp(pinput, "Battery String" ) == 0)
           )
        {
            return ElectricalSystemComponent::BatteryString;
        }
        if((strcmp(pinput, "DC House Load" ) == 0)
           )
        {
            return ElectricalSystemComponent::DCHouseLoad;
        }
        if((strcmp(pinput, "DC House Load Converter" ) == 0)
           )
        {
            return ElectricalSystemComponent::DCHouseLoadConverter;
        }
        if((strcmp(pinput, "AC House Load" ) == 0)
           )
        {
            return ElectricalSystemComponent::ACHouseLoad;
        }
        if((strcmp(pinput, "AC House Load Inverter" ) == 0)
           )
        {
            return ElectricalSystemComponent::ACHouseLoadInverter;
        }
        if((strcmp(pinput, "Genset" ) == 0)
           )
        {
            return ElectricalSystemComponent::Genset;
        }
        if((strcmp(pinput, "Genset Inverter" ) == 0)
           )
        {
            return ElectricalSystemComponent::GensetInverter;
        }
        if((strcmp(pinput, "Battery Stack" ) == 0)
           )
        {
            return ElectricalSystemComponent::BatteryStack;
        }
        if((strcmp(pinput, "Shore Charging System" ) == 0)
           )
        {
            return ElectricalSystemComponent::ShoreChargingSystem;
        }
        if((strcmp(pinput, "Shore Charging Inlet" ) == 0)
           )
        {
            return ElectricalSystemComponent::ShoreChargingInlet;
        }
        if((strcmp(pinput, "Electric Machine" ) == 0)
           )
        {
            return ElectricalSystemComponent::ElectricMachine;
        }
        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ElectricalSystemComponent::None;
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
        case BatteryConnectionMode::NotFitted:
            return "Not Fitted";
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
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return BatteryConnectionMode::NotFitted;
        }
        return fallback;

    }

    const char* ToString(ParameterInstance myParameterInstance, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myParameterInstance)
        {
        case ParameterInstance::None:
            return "None";
        case ParameterInstance::Steering:
            return "Steering";
        case ParameterInstance::Reverse:
            return "Reverse";
        case ParameterInstance::YawUsingSteeringSwayUsingJetOnly:
            return "YawUsingSteeringSwayUsingJetOnly";
        case ParameterInstance::YawUsingDifferentialSwayUsingJetOnly:
            return "YawUsingDifferentialSwayUsingJetOnly";
        case ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetOnly:
            return "YawUsingDifferentialAndSteeringSwayUsingJetOnly";
        case ParameterInstance::YawUsingSteeringSwayUsingJetAndBowThruster:
            return "YawUsingSteeringSwayUsingJetAndBowThruster";
        case ParameterInstance::YawUsingDifferentialSwayUsingJetAndBowThruster:
            return "YawUsingDifferentialSwayUsingJetAndBowThruster";
        case ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster:
            return "YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster";
        case ParameterInstance::Surge:
            return "Surge";
        case ParameterInstance::Sway:
            return "Sway";
        case ParameterInstance::Yaw:
            return "Yaw";
        case ParameterInstance::Primary:
            return "Primary";
        case ParameterInstance::Secondary:
            return "Secondary";
        case ParameterInstance::Generation:
            return "Generation";
        case ParameterInstance::AllSpeedBoost:
            return "All-Speed Boost";
        case ParameterInstance::HighSpeedBoost:
            return "High-Speed Boost";
        default:
            return nullptr;
        }
    }

    ParameterInstance StringTo(const char* pinput, ParameterInstance fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ParameterInstance::None;
        }
        if((strcmp(pinput, "Steering" ) == 0)
           )
        {
            return ParameterInstance::Steering;
        }
        if((strcmp(pinput, "Reverse" ) == 0)
           )
        {
            return ParameterInstance::Reverse;
        }
        if((strcmp(pinput, "YawUsingSteeringSwayUsingJetOnly" ) == 0)
           )
        {
            return ParameterInstance::YawUsingSteeringSwayUsingJetOnly;
        }
        if((strcmp(pinput, "YawUsingDifferentialSwayUsingJetOnly" ) == 0)
           )
        {
            return ParameterInstance::YawUsingDifferentialSwayUsingJetOnly;
        }
        if((strcmp(pinput, "YawUsingDifferentialAndSteeringSwayUsingJetOnly" ) == 0)
           )
        {
            return ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetOnly;
        }
        if((strcmp(pinput, "YawUsingSteeringSwayUsingJetAndBowThruster" ) == 0)
           )
        {
            return ParameterInstance::YawUsingSteeringSwayUsingJetAndBowThruster;
        }
        if((strcmp(pinput, "YawUsingDifferentialSwayUsingJetAndBowThruster" ) == 0)
           )
        {
            return ParameterInstance::YawUsingDifferentialSwayUsingJetAndBowThruster;
        }
        if((strcmp(pinput, "YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster" ) == 0)
           )
        {
            return ParameterInstance::YawUsingDifferentialAndSteeringSwayUsingJetAndBowThruster;
        }
        if((strcmp(pinput, "Surge" ) == 0)
           )
        {
            return ParameterInstance::Surge;
        }
        if((strcmp(pinput, "Sway" ) == 0)
           )
        {
            return ParameterInstance::Sway;
        }
        if((strcmp(pinput, "Yaw" ) == 0)
           )
        {
            return ParameterInstance::Yaw;
        }
        if((strcmp(pinput, "Primary" ) == 0)
           )
        {
            return ParameterInstance::Primary;
        }
        if((strcmp(pinput, "Secondary" ) == 0)
           )
        {
            return ParameterInstance::Secondary;
        }
        if((strcmp(pinput, "Generation" ) == 0)
           )
        {
            return ParameterInstance::Generation;
        }
        if((strcmp(pinput, "All-Speed Boost" ) == 0)
           )
        {
            return ParameterInstance::AllSpeedBoost;
        }
        if((strcmp(pinput, "High-Speed Boost" ) == 0)
           )
        {
            return ParameterInstance::HighSpeedBoost;
        }
        return fallback;

    }

    const char* ToString(ElectricalSystemScope myElectricalSystemScope, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricalSystemScope)
        {
        case ElectricalSystemScope::Vessel:
            return "Vessel";
        case ElectricalSystemScope::Port:
            return "Port";
        case ElectricalSystemScope::Starboard:
            return abbreviated ? "Stbd" : "Starboard";
        case ElectricalSystemScope::PortOuter:
            return abbreviated ? "Port Out" : "Port Outer";
        case ElectricalSystemScope::StarboardOuter:
            return abbreviated ? "Stbd Out" : "Starboard Outer";
        case ElectricalSystemScope::PortInner:
            return abbreviated ? "Port In" : "Port Inner";
        case ElectricalSystemScope::StarboardInner:
            return abbreviated ? "Stbd In" : "Starboard Inner";
        case ElectricalSystemScope::Centre:
            return "Centre";
        case ElectricalSystemScope::CentrePort:
            return abbreviated ? "Ctr Port" : "Centre Port";
        case ElectricalSystemScope::CentreStarboard:
            return abbreviated ? "Ctr Stbd" : "Centre Starboard";
        case ElectricalSystemScope::Count:
            return "Count";
        case ElectricalSystemScope::None:
            return "None";
        case ElectricalSystemScope::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    ElectricalSystemScope StringTo(const char* pinput, ElectricalSystemScope fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Vessel" ) == 0)
           )
        {
            return ElectricalSystemScope::Vessel;
        }
        if((strcmp(pinput, "Port" ) == 0)
           )
        {
            return ElectricalSystemScope::Port;
        }
        if((strcmp(pinput, "Starboard" ) == 0)
           || (strcmp(pinput, "Stbd") == 0))
        {
            return ElectricalSystemScope::Starboard;
        }
        if((strcmp(pinput, "Port Outer" ) == 0)
           || (strcmp(pinput, "Port Out") == 0))
        {
            return ElectricalSystemScope::PortOuter;
        }
        if((strcmp(pinput, "Starboard Outer" ) == 0)
           || (strcmp(pinput, "Stbd Out") == 0))
        {
            return ElectricalSystemScope::StarboardOuter;
        }
        if((strcmp(pinput, "Port Inner" ) == 0)
           || (strcmp(pinput, "Port In") == 0))
        {
            return ElectricalSystemScope::PortInner;
        }
        if((strcmp(pinput, "Starboard Inner" ) == 0)
           || (strcmp(pinput, "Stbd In") == 0))
        {
            return ElectricalSystemScope::StarboardInner;
        }
        if((strcmp(pinput, "Centre" ) == 0)
           )
        {
            return ElectricalSystemScope::Centre;
        }
        if((strcmp(pinput, "Centre Port" ) == 0)
           || (strcmp(pinput, "Ctr Port") == 0))
        {
            return ElectricalSystemScope::CentrePort;
        }
        if((strcmp(pinput, "Centre Starboard" ) == 0)
           || (strcmp(pinput, "Ctr Stbd") == 0))
        {
            return ElectricalSystemScope::CentreStarboard;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return ElectricalSystemScope::Count;
        }
        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return ElectricalSystemScope::None;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ElectricalSystemScope::Unknown;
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

    const char* ToString(ElectricMachineCoupling myElectricMachineCoupling, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myElectricMachineCoupling)
        {
        case ElectricMachineCoupling::Direct:
            return "Direct";
        case ElectricMachineCoupling::AuxiliaryClutch:
            return "Auxiliary Clutch";
        case ElectricMachineCoupling::Gearbox:
            return "Gearbox";
        case ElectricMachineCoupling::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ElectricMachineCoupling StringTo(const char* pinput, ElectricMachineCoupling fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Direct" ) == 0)
           )
        {
            return ElectricMachineCoupling::Direct;
        }
        if((strcmp(pinput, "Auxiliary Clutch" ) == 0)
           )
        {
            return ElectricMachineCoupling::AuxiliaryClutch;
        }
        if((strcmp(pinput, "Gearbox" ) == 0)
           )
        {
            return ElectricMachineCoupling::Gearbox;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ElectricMachineCoupling::NotFitted;
        }
        return fallback;

    }

    // Status flags representing the status of a shore charging inlet Plug and Lock.
    // The actual Charging State is reflected in the Shore Charging Charge State enum.
    // Each entry corresponds to a bit position in a 12-bit Flags collection (determined by the type of the field in AVX3Protocol).
    // No bits being set at all represents NotFitted.
    // These flags are selected so that they can be sensibly aggregated by a simple bit-field union across multiple inlets,
    // so Plug Not Present and Plug Locked may both be true simultaneously, despite it not being possible for a single inlet
    // to have both flags set at the same time.
    const char* ToString(ShoreChargingInletStatusFlagID myShoreChargingInletStatusFlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShoreChargingInletStatusFlagID)
        {
        case ShoreChargingInletStatusFlagID::PlugNotPresent:
            return "Plug Not Present";
        case ShoreChargingInletStatusFlagID::PlugConnected:
            return "Plug Connected";
        case ShoreChargingInletStatusFlagID::PlugLockInProgress:
            return "Plug Lock In Progress";
        case ShoreChargingInletStatusFlagID::PlugLocked:
            return "Plug Locked";
        case ShoreChargingInletStatusFlagID::CommsFault:
            return "Comms Fault";
        case ShoreChargingInletStatusFlagID::PlugFault:
            return "Plug Fault";
        case ShoreChargingInletStatusFlagID::LockFault:
            return "Lock Fault";
        case ShoreChargingInletStatusFlagID::PlugUnknown:
            return "Plug Unknown";
        case ShoreChargingInletStatusFlagID::LockUnknown:
            return "Lock Unknown";
        default:
            return nullptr;
        }
    }

    ShoreChargingInletStatusFlagID StringTo(const char* pinput, ShoreChargingInletStatusFlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Plug Not Present" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::PlugNotPresent;
        }
        if((strcmp(pinput, "Plug Connected" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::PlugConnected;
        }
        if((strcmp(pinput, "Plug Lock In Progress" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::PlugLockInProgress;
        }
        if((strcmp(pinput, "Plug Locked" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::PlugLocked;
        }
        if((strcmp(pinput, "Comms Fault" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::CommsFault;
        }
        if((strcmp(pinput, "Plug Fault" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::PlugFault;
        }
        if((strcmp(pinput, "Lock Fault" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::LockFault;
        }
        if((strcmp(pinput, "Plug Unknown" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::PlugUnknown;
        }
        if((strcmp(pinput, "Lock Unknown" ) == 0)
           )
        {
            return ShoreChargingInletStatusFlagID::LockUnknown;
        }
        return fallback;

    }

    // The charging state of a shore charging inlet.
    // Designed to be convertible to the XCTypes enum of the same name, most values are numerically identical,
    // although there are some extensions that aren't currently present in XCTypes.
    const char* ToString(ShoreChargingChargeState myShoreChargingChargeState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShoreChargingChargeState)
        {
        case ShoreChargingChargeState::IdlePreCharge:
            return "Idle Pre-Charge";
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
        case ShoreChargingChargeState::IdlePostCharge:
            return "Idle Post-Charge";
        case ShoreChargingChargeState::Error:
            return "Error";
        case ShoreChargingChargeState::NotFitted:
            return "Not Fitted";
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

        if((strcmp(pinput, "Idle Pre-Charge" ) == 0)
           )
        {
            return ShoreChargingChargeState::IdlePreCharge;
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
        if((strcmp(pinput, "Idle Post-Charge" ) == 0)
           )
        {
            return ShoreChargingChargeState::IdlePostCharge;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ShoreChargingChargeState::Error;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ShoreChargingChargeState::NotFitted;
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

    const char* ToString(BatteryChargeLevel myBatteryChargeLevel, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBatteryChargeLevel)
        {
        case BatteryChargeLevel::Full:
            return "Full";
        case BatteryChargeLevel::High:
            return "High";
        case BatteryChargeLevel::Medium:
            return "Medium";
        case BatteryChargeLevel::Low:
            return "Low";
        case BatteryChargeLevel::Flat:
            return "Flat";
        case BatteryChargeLevel::Unknown:
            return "Unknown";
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

        if((strcmp(pinput, "Full" ) == 0)
           )
        {
            return BatteryChargeLevel::Full;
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
        if((strcmp(pinput, "Flat" ) == 0)
           )
        {
            return BatteryChargeLevel::Flat;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return BatteryChargeLevel::Unknown;
        }
        return fallback;

    }

    // State of a single Bow Thruster.
    const char* ToString(BowThrusterState myBowThrusterState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myBowThrusterState)
        {
        case BowThrusterState::Unknown:
            return "Unknown";
        case BowThrusterState::Fault:
            return "Fault";
        case BowThrusterState::Available:
            return "Available";
        case BowThrusterState::Deploying:
            return "Deploying";
        case BowThrusterState::Active:
            return "Active";
        case BowThrusterState::Recovering:
            return "Recovering";
        case BowThrusterState::ContinuousUseRecovery:
            return "Continuous-Use Recovery";
        case BowThrusterState::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    BowThrusterState StringTo(const char* pinput, BowThrusterState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return BowThrusterState::Unknown;
        }
        if((strcmp(pinput, "Fault" ) == 0)
           )
        {
            return BowThrusterState::Fault;
        }
        if((strcmp(pinput, "Available" ) == 0)
           )
        {
            return BowThrusterState::Available;
        }
        if((strcmp(pinput, "Deploying" ) == 0)
           )
        {
            return BowThrusterState::Deploying;
        }
        if((strcmp(pinput, "Active" ) == 0)
           )
        {
            return BowThrusterState::Active;
        }
        if((strcmp(pinput, "Recovering" ) == 0)
           )
        {
            return BowThrusterState::Recovering;
        }
        if((strcmp(pinput, "Continuous-Use Recovery" ) == 0)
           )
        {
            return BowThrusterState::ContinuousUseRecovery;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return BowThrusterState::NotFitted;
        }
        return fallback;

    }

    // State of the FFS Interface for a single Propulsion-Line.
    const char* ToString(JETfighterState myJETfighterState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myJETfighterState)
        {
        case JETfighterState::Unknown:
            return "Unknown";
        case JETfighterState::Unavailable:
            return "Unavailable";
        case JETfighterState::Available:
            return "Available";
        case JETfighterState::Priming:
            return "Priming";
        case JETfighterState::Active:
            return "Active";
        case JETfighterState::PumpStationMode:
            return "Pump Station Mode";
        case JETfighterState::ThrottleShutdown:
            return "Throttle Shutdown";
        case JETfighterState::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    JETfighterState StringTo(const char* pinput, JETfighterState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return JETfighterState::Unknown;
        }
        if((strcmp(pinput, "Unavailable" ) == 0)
           )
        {
            return JETfighterState::Unavailable;
        }
        if((strcmp(pinput, "Available" ) == 0)
           )
        {
            return JETfighterState::Available;
        }
        if((strcmp(pinput, "Priming" ) == 0)
           )
        {
            return JETfighterState::Priming;
        }
        if((strcmp(pinput, "Active" ) == 0)
           )
        {
            return JETfighterState::Active;
        }
        if((strcmp(pinput, "Pump Station Mode" ) == 0)
           )
        {
            return JETfighterState::PumpStationMode;
        }
        if((strcmp(pinput, "Throttle Shutdown" ) == 0)
           )
        {
            return JETfighterState::ThrottleShutdown;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return JETfighterState::NotFitted;
        }
        return fallback;

    }

    // Enum of reasons that request to enter JETfighter is denied.
    const char* ToString(JETfighterRequestDeniedReason myJETfighterRequestDeniedReason, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myJETfighterRequestDeniedReason)
        {
        case JETfighterRequestDeniedReason::None:
            return "None";
        case JETfighterRequestDeniedReason::NotSupportedOperatingPosition:
            return "Not Supported Operating Position";
        case JETfighterRequestDeniedReason::ThrottleTooHigh:
            return "Throttle Too High";
        case JETfighterRequestDeniedReason::GearboxEngaged:
            return "Gearbox Engaged";
        case JETfighterRequestDeniedReason::ThreeAxisInControl:
            return "Three Axis In Control";
        case JETfighterRequestDeniedReason::OtherCriteriaNotMet:
            return "Other Criteria Not Met";
        case JETfighterRequestDeniedReason::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    JETfighterRequestDeniedReason StringTo(const char* pinput, JETfighterRequestDeniedReason fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return JETfighterRequestDeniedReason::None;
        }
        if((strcmp(pinput, "Not Supported Operating Position" ) == 0)
           )
        {
            return JETfighterRequestDeniedReason::NotSupportedOperatingPosition;
        }
        if((strcmp(pinput, "Throttle Too High" ) == 0)
           )
        {
            return JETfighterRequestDeniedReason::ThrottleTooHigh;
        }
        if((strcmp(pinput, "Gearbox Engaged" ) == 0)
           )
        {
            return JETfighterRequestDeniedReason::GearboxEngaged;
        }
        if((strcmp(pinput, "Three Axis In Control" ) == 0)
           )
        {
            return JETfighterRequestDeniedReason::ThreeAxisInControl;
        }
        if((strcmp(pinput, "Other Criteria Not Met" ) == 0)
           )
        {
            return JETfighterRequestDeniedReason::OtherCriteriaNotMet;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return JETfighterRequestDeniedReason::Error;
        }
        return fallback;

    }

    // Value used for defining the Priority level for Direct Propulsion Control.
    // Designed for easy use with Flags.
    const char* ToString(DirectPropulsionControlPriority myDirectPropulsionControlPriority, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDirectPropulsionControlPriority)
        {
        case DirectPropulsionControlPriority::One:
            return "One";
        case DirectPropulsionControlPriority::Two:
            return "Two";
        case DirectPropulsionControlPriority::Three:
            return "Three";
        case DirectPropulsionControlPriority::None:
            return "None";
        default:
            return nullptr;
        }
    }

    DirectPropulsionControlPriority StringTo(const char* pinput, DirectPropulsionControlPriority fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "One" ) == 0)
           )
        {
            return DirectPropulsionControlPriority::One;
        }
        if((strcmp(pinput, "Two" ) == 0)
           )
        {
            return DirectPropulsionControlPriority::Two;
        }
        if((strcmp(pinput, "Three" ) == 0)
           )
        {
            return DirectPropulsionControlPriority::Three;
        }
        if((strcmp(pinput, "None" ) == 0)
           )
        {
            return DirectPropulsionControlPriority::None;
        }
        return fallback;

    }

    const char* ToString(TriggeringType myTriggeringType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTriggeringType)
        {
        case TriggeringType::EdgeTriggered:
            return "Edge Triggered";
        case TriggeringType::LevelTriggered:
            return "Level Triggered";
        case TriggeringType::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    TriggeringType StringTo(const char* pinput, TriggeringType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Edge Triggered" ) == 0)
           )
        {
            return TriggeringType::EdgeTriggered;
        }
        if((strcmp(pinput, "Level Triggered" ) == 0)
           )
        {
            return TriggeringType::LevelTriggered;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return TriggeringType::Invalid;
        }
        return fallback;

    }

    const char* ToString(ShaftBrakeConfiguration myShaftBrakeConfiguration, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShaftBrakeConfiguration)
        {
        case ShaftBrakeConfiguration::Manual:
            return "Manual";
        case ShaftBrakeConfiguration::Auto:
            return "Auto";
        case ShaftBrakeConfiguration::EmergencyDisengage:
            return "Emergency Disengage";
        case ShaftBrakeConfiguration::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    ShaftBrakeConfiguration StringTo(const char* pinput, ShaftBrakeConfiguration fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Manual" ) == 0)
           )
        {
            return ShaftBrakeConfiguration::Manual;
        }
        if((strcmp(pinput, "Auto" ) == 0)
           )
        {
            return ShaftBrakeConfiguration::Auto;
        }
        if((strcmp(pinput, "Emergency Disengage" ) == 0)
           )
        {
            return ShaftBrakeConfiguration::EmergencyDisengage;
        }
        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ShaftBrakeConfiguration::NotFitted;
        }
        return fallback;

    }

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

    const char* ToString(PreChargingState myPreChargingState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPreChargingState)
        {
        case PreChargingState::Off:
            return "Off";
        case PreChargingState::InProgress:
            return "In Progress";
        case PreChargingState::Done:
            return "Done";
        default:
            return nullptr;
        }
    }

    PreChargingState StringTo(const char* pinput, PreChargingState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return PreChargingState::Off;
        }
        if((strcmp(pinput, "In Progress" ) == 0)
           )
        {
            return PreChargingState::InProgress;
        }
        if((strcmp(pinput, "Done" ) == 0)
           )
        {
            return PreChargingState::Done;
        }
        return fallback;

    }


    // Other stuff

    //****************GUID32******************

    const char* GUID32::ToString(GUID32 myGUID32)
    {
        switch(myGUID32.BaseValue())
        {
        case Values::None:
            return "None";
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************GUID28******************

    const char* GUID28::ToString(GUID28 myGUID28)
    {
        switch(myGUID28.BaseValue())
        {
        case Values::None:
            return "None";
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************KEY32******************

    const char* Key32::ToString(Key32 myKey32)
    {
        switch(myKey32.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************NODE NUMBER******************

    const char* NodeNumber::ToString(NodeNumber myNodeNumber)
    {
        switch(myNodeNumber.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************FIELD VALUE******************

    // Field Value from 0 to 65535 with single resolution
    const char* FieldValue::ToString(FieldValue myFieldValue)
    {
        switch(myFieldValue.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RPM******************

    // Revolutions Per Minute from 0 to 8100 with single resolution
    const char* RPM::ToString(RPM myRPM)
    {
        switch(myRPM.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Running:
            return "Running";
        case Values::Stopped:
            return "Stopped";
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RPM, BIPOLAR******************

    // Revolutions Per Minute from -8100 to 8100 with single resolution
    const char* RPMBipolar::ToString(RPMBipolar myRPMBipolar)
    {
        switch(myRPMBipolar.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Running:
            return "Running";
        case Values::Stopped:
            return "Stopped";
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RPM, UNIPOLAR, COARSE******************

    // Revolutions Per Minute from 0 to 8100 with 2 RPM resolution
    const char* RPMUnipolarCoarse::ToString(RPMUnipolarCoarse myRPMUnipolarCoarse)
    {
        switch(myRPMUnipolarCoarse.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RPM, BIPOLAR, COARSE******************

    // Revolutions Per Minute from -8100 to 8100 with 2 RPM resolution
    const char* RPMBipolarCoarse::ToString(RPMBipolarCoarse myRPMBipolarCoarse)
    {
        switch(myRPMBipolarCoarse.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE, BIPOLAR******************

    // Temperature from -327.0 to 327.0 degrees-Celsius with centi-degrees resolution.
    const char* TemperatureBipolar::ToString(TemperatureBipolar myTemperatureBipolar)
    {
        switch(myTemperatureBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE, BIPOLAR, SHORTISH******************

    // Temperature from -256 to 250 degrees-Celsius with single degree-Celsius resolution
    const char* TemperatureBipolarShortish::ToString(TemperatureBipolarShortish myTemperatureBipolarShortish)
    {
        switch(myTemperatureBipolarShortish.BaseValue())
        {
        case Values::OutOfLimit:
            return "Out Of Limit";
        case Values::OK:
            return "OK";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE, BIPOLAR, SHORT******************

    // Temperature from -128 to 120 degrees-Celsius with single degree-Celsius resolution
    const char* TemperatureBipolarShort::ToString(TemperatureBipolarShort myTemperatureBipolarShort)
    {
        switch(myTemperatureBipolarShort.BaseValue())
        {
        case Values::OutOfLimit:
            return "Out Of Limit";
        case Values::OK:
            return "OK";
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

    //****************TORQUE, TREMENDOUSLY HIGH, LONGER******************

    // Torque from 0 to 280,000,000,000  Newton-metres with 1 mN m resolution.
    const char* TorqueTremendouslyHighLonger::ToString(TorqueTremendouslyHighLonger myTorqueTremendouslyHighLonger)
    {
        switch(myTorqueTremendouslyHighLonger.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE, LOW, SHORTISH******************

    // Voltage from 0 to 5 V with deci-V resolution
    const char* VoltageLowShortish::ToString(VoltageLowShortish myVoltageLowShortish)
    {
        switch(myVoltageLowShortish.BaseValue())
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

    // Voltage from 0 to 65.5 V with milli-V resolution
    const char* Voltage::ToString(Voltage myVoltage)
    {
        switch(myVoltage.BaseValue())
        {
        case Values::MidRange:
            return "Mid Range";
        case Values::Floating:
            return "Floating";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE, BIPOLAR******************

    // Bipolar voltage from -32.7 V to 32.7 V with milli-V resolution
    const char* VoltageBipolar::ToString(VoltageBipolar myVoltageBipolar)
    {
        switch(myVoltageBipolar.BaseValue())
        {
        case Values::MidRange:
            return "Mid Range";
        case Values::Floating:
            return "Floating";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE, BIPOLAR, LONG******************

    // Bipolar voltage from -2000.0 V to 2000 V with micro-V resolution.
    // Generally intended for internal use more than on-the-wire and designed to span all potential uses of Voltage.
    const char* VoltageBipolarLong::ToString(VoltageBipolarLong myVoltageBipolarLong)
    {
        switch(myVoltageBipolarLong.BaseValue())
        {
        case Values::Floating:
            return "Floating";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE, VERY HIGH******************

    // Voltage from 0 to 6,550 V with 0.1 V resolution
    const char* VoltageVeryHigh::ToString(VoltageVeryHigh myVoltageVeryHigh)
    {
        switch(myVoltageVeryHigh.BaseValue())
        {
        case Values::Floating:
            return "Floating";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE SLEW RATE, VERY HIGH, SHORT******************

    // Voltage Slew Rate from 1 to 250 V/s with 1 V/s resolution.
    // Designed to interoperate nicely with Voltage, Very High at a 100ms tick rate.
    const char* VoltageSlewRateVeryHighShort::ToString(VoltageSlewRateVeryHighShort myVoltageSlewRateVeryHighShort)
    {
        switch(myVoltageSlewRateVeryHighShort.BaseValue())
        {
        case Values::None:
            return "None";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, UNIPOLAR******************

    // Percentage from 0 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand type.
    const char* PercentageUnipolar::ToString(PercentageUnipolar myPercentageUnipolar)
    {
        switch(myPercentageUnipolar.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, BIPOLAR******************

    // Percentage from -100 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand, Bipolar type.
    const char* PercentageBipolar::ToString(PercentageBipolar myPercentageBipolar)
    {
        switch(myPercentageBipolar.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, LOW, SHORT******************

    // Percentage from 0 to 25.0 percent with centi-percent resolution
    const char* PercentageLowShort::ToString(PercentageLowShort myPercentageLowShort)
    {
        switch(myPercentageLowShort.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, LOW, SHORTER******************

    // Percentage from 0 to 60 percent with single percent resolution
    const char* PercentageLowShorter::ToString(PercentageLowShorter myPercentageLowShorter)
    {
        switch(myPercentageLowShorter.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SHORTER******************

    // Percentage from 0 to 100 percent with single percent resolution
    const char* PercentageShorter::ToString(PercentageShorter myPercentageShorter)
    {
        switch(myPercentageShorter.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SHORT******************

    // Percentage from 0 to 100 percent with single percent resolution
    const char* PercentageShort::ToString(PercentageShort myPercentageShort)
    {
        switch(myPercentageShort.BaseValue())
        {
        case Values::OutOfLimit:
            return "Out Of Limit";
        case Values::OK:
            return "OK";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SHORT, BIPOLAR******************

    // Percentage from -100 to 100 percent with single percent resolution
    const char* PercentageShortBipolar::ToString(PercentageShortBipolar myPercentageShortBipolar)
    {
        switch(myPercentageShortBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SHORT, FINE******************

    // Percentage from 0 to 100 % with 0.5% resolution.
    const char* PercentageShortFine::ToString(PercentageShortFine myPercentageShortFine)
    {
        switch(myPercentageShortFine.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SHORTISH******************

    // Percentage from 0 to 100 percent with 1/10th of a percent resolution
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

    //****************PERCENTAGE, SHORTISHISHER******************

    // Percentage from 0 to 100 percent with 0.05% resolution
    const char* PercentageShortishisher::ToString(PercentageShortishisher myPercentageShortishisher)
    {
        switch(myPercentageShortishisher.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, SHORTISHISH******************

    // Percentage from 0 to 100 percent with 25-milli-% (1/40th) resolution
    const char* PercentageShortishish::ToString(PercentageShortishish myPercentageShortishish)
    {
        switch(myPercentageShortishish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PERCENTAGE, BIPOLAR, SHORTISH******************

    // Percentage from -100 to 100 percent with 0.05 percent resolution
    const char* PercentageBipolarShortish::ToString(PercentageBipolarShortish myPercentageBipolarShortish)
    {
        switch(myPercentageBipolarShortish.BaseValue())
        {
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RATIO******************

    // Ratio from 0 to 1 with 20-micro resolution
    const char* Ratio::ToString(Ratio myRatio)
    {
        switch(myRatio.BaseValue())
        {
        case Values::ReferenceHigh:
            return "Reference High";
        case Values::ReferenceLow:
            return "Reference Low";
        case Values::ReferenceMissing:
            return "Reference Missing";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RATIO, HIGH, SHORT******************

    // Ratio from 0 to 10 with 0.05 resolution
    const char* RatioHighShort::ToString(RatioHighShort myRatioHighShort)
    {
        switch(myRatioHighShort.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RATIO, HIGH******************

    // Ratio from 0 to 65.000 with 0.001 resolution
    const char* RatioHigh::ToString(RatioHigh myRatioHigh)
    {
        switch(myRatioHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RATIO, VERY HIGH, BIPOLAR, SHORTISH******************

    // Ratio from -200.0 to +200.0 with 0.1 resolution.
    const char* RatioVeryHighBipolarShortish::ToString(RatioVeryHighBipolarShortish myRatioVeryHighBipolarShortish)
    {
        switch(myRatioVeryHighBipolarShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RATIO, ULTRA HIGH, BIPOLAR******************

    // Ratio from -3000.0 to +3000.0 with 0.1 resolution.
    const char* RatioUltraHighBipolar::ToString(RatioUltraHighBipolar myRatioUltraHighBipolar)
    {
        switch(myRatioUltraHighBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RESISTANCE******************

    // Resistance from 0 to 65500  (65.5 kΩ) with Ω resolution
    const char* Resistance::ToString(Resistance myResistance)
    {
        switch(myResistance.BaseValue())
        {
        case Values::Futile:
            return "Futile";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RESISTANCE, HIGH******************

    // Resistance from 0 to 655000 ohm (655 kilo-ohm) with deca-ohm resolution
    const char* ResistanceHigh::ToString(ResistanceHigh myResistanceHigh)
    {
        switch(myResistanceHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RESISTANCE, VERY LOW******************

    // Resistance from 0 to 655.00 ohm with centi-ohm resolution
    const char* ResistanceVeryLow::ToString(ResistanceVeryLow myResistanceVeryLow)
    {
        switch(myResistanceVeryLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************RESISTANCE, SUPER LOW******************

    // Resistance from 0 to 6.5500 ohm with 100-micro-ohm resolution
    const char* ResistanceSuperLow::ToString(ResistanceSuperLow myResistanceSuperLow)
    {
        switch(myResistanceSuperLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************CURRENT******************

    // Current from 0 to 65.500 amp with milli-amp resolution
    const char* Current::ToString(Current myCurrent)
    {
        switch(myCurrent.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************CURRENT, ULTRA LOW******************

    // Current from 0 to 0.0655 amp (65.5 mA) with micro-amp (0.001 mA) resolution
    const char* CurrentUltraLow::ToString(CurrentUltraLow myCurrentUltraLow)
    {
        switch(myCurrentUltraLow.BaseValue())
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

    // Current from -32.500 to +32.500 Amp with milli-Amp resolution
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

    //****************CURRENT SLEW RATE, ULTRA HIGH, SHORT******************

    // Current Slew Rate from 10 to 2500 A/s with 10 A/s resolution.
    // Designed to interoperate nicely with Current, Bipolar, Ultra High at a 100ms tick rate.
    const char* CurrentSlewRateUltraHighShort::ToString(CurrentSlewRateUltraHighShort myCurrentSlewRateUltraHighShort)
    {
        switch(myCurrentSlewRateUltraHighShort.BaseValue())
        {
        case Values::None:
            return "None";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************GAIN******************

    // Gain from 0 to 65.500 with milli resolution
    const char* Gain::ToString(Gain myGain)
    {
        switch(myGain.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************GAIN, BIPOLAR******************

    // Gain from -32.700 to 32.700 with milli resolution
    const char* GainBipolar::ToString(GainBipolar myGainBipolar)
    {
        switch(myGainBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************GAIN, LOW******************

    // Gain from 0 to 6.5500 with 100 micro resolution
    const char* GainLow::ToString(GainLow myGainLow)
    {
        switch(myGainLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************GAIN, SUPER HIGH, LONG******************

    // Gain from 0 to 4,200,000 with milli resolution
    const char* GainSuperHighLong::ToString(GainSuperHighLong myGainSuperHighLong)
    {
        switch(myGainSuperHighLong.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************GAIN, TREMENDOUSLY HIGH, LONGER******************

    // Gain from 0 to 280,000,000,000 with milli resolution
    const char* GainTremendouslyHighLonger::ToString(GainTremendouslyHighLonger myGainTremendouslyHighLonger)
    {
        switch(myGainTremendouslyHighLonger.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************GAIN, BIPOLAR, HIGH******************

    // Gain from -327.00 to 327.00 with centi resolution
    const char* GainBipolarHigh::ToString(GainBipolarHigh myGainBipolarHigh)
    {
        switch(myGainBipolarHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************POSITION******************

    // Axis position from -0.2 to 1.2 with 20-micro resolution. Nominal range is 0 to 1 but PV can exceed by +/-20%
    const char* Position::ToString(Position myPosition)
    {
        switch(myPosition.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PRESSURE, BIPOLAR******************

    // Pressure from -32500 to +32500 kilo-Pascal with kilo-Pascal resolution (-325.00 to +325.00 bar with centi-bar resolution)
    const char* PressureBipolar::ToString(PressureBipolar myPressureBipolar)
    {
        switch(myPressureBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PRESSURE, SHORT******************

    // Pressure from 0 to 25000 kilo-Pascal with hecto-kilo-Pascal resolution (0 to 250 bar with bar resolution)
    const char* PressureShort::ToString(PressureShort myPressureShort)
    {
        switch(myPressureShort.BaseValue())
        {
        case Values::OutOfLimit:
            return "Out Of Limit";
        case Values::OK:
            return "OK";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PRESSURE, BIPOLAR, SHORT******************

    // Pressure from -12500 to +12500 kilo-Pascal with hecto-kilo-Pascal resolution (-125 to +125 bar with bar resolution)
    const char* PressureBipolarShort::ToString(PressureBipolarShort myPressureBipolarShort)
    {
        switch(myPressureBipolarShort.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL******************

    // Time interval from 0 to 65.5 s with milli-second resolution
    const char* TimeInterval::ToString(TimeInterval myTimeInterval)
    {
        switch(myTimeInterval.BaseValue())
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

    // Time interval from 0 to 25.0 s with deci-second resolution
    const char* TimeIntervalShort::ToString(TimeIntervalShort myTimeIntervalShort)
    {
        switch(myTimeIntervalShort.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, SHORTER******************

    // Time interval from 0 to 60 s with second resolution. Values higher than 60 seconds can be represented by Out of Range High
    const char* TimeIntervalShorter::ToString(TimeIntervalShorter myTimeIntervalShorter)
    {
        switch(myTimeIntervalShorter.BaseValue())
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

    //****************TIME INTERVAL, ULTRA LOW******************

    // Time interval from 0 to 65.5 ms with micro-second resolution
    // WARNING: Units are ms, unlike all the other "Time Interval" types (apart from Very Low).
    // Use with caution!!
    const char* TimeIntervalUltraLow::ToString(TimeIntervalUltraLow myTimeIntervalUltraLow)
    {
        switch(myTimeIntervalUltraLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, VERY LOW******************

    // Time interval from 0 to 655 ms with 10 micro-second resolution.
    // WARNING: Units are ms, unlike all the other "Time Interval" types (apart from Ultra Low).
    // Use with caution!!
    const char* TimeIntervalVeryLow::ToString(TimeIntervalVeryLow myTimeIntervalVeryLow)
    {
        switch(myTimeIntervalVeryLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, LOW, SHORT******************

    // Time interval from 0 to 2.50 s with centi-second resolution
    const char* TimeIntervalLowShort::ToString(TimeIntervalLowShort myTimeIntervalLowShort)
    {
        switch(myTimeIntervalLowShort.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, HIGH******************

    // Time interval from 0 to 655 s (10 minutes 55 seconds) with centi-second resolution.
    const char* TimeIntervalHigh::ToString(TimeIntervalHigh myTimeIntervalHigh)
    {
        switch(myTimeIntervalHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, HIGH, SHORT, FINE******************

    // Time interval from 0 to 250 s (4 minutes, 10 seconds) with second resolution.
    const char* TimeIntervalHighShortFine::ToString(TimeIntervalHighShortFine myTimeIntervalHighShortFine)
    {
        switch(myTimeIntervalHighShortFine.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, VERY HIGH******************

    // Time interval from 0 to 6550 s (1hr 49 minutes 10 seconds) with deci-second resolution.
    // Values higher than 6550 seconds can be represented by Out of Range High
    const char* TimeIntervalVeryHigh::ToString(TimeIntervalVeryHigh myTimeIntervalVeryHigh)
    {
        switch(myTimeIntervalVeryHigh.BaseValue())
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

    //****************TIME INTERVAL, VERY HIGH, SHORT, FINE******************

    // Time interval from 0 to 2,500 s (41 minutes, 40 s) with ten-second resolution.
    const char* TimeIntervalVeryHighShortFine::ToString(TimeIntervalVeryHighShortFine myTimeIntervalVeryHighShortFine)
    {
        switch(myTimeIntervalVeryHighShortFine.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, ULTRA HIGH******************

    // Time interval from 0 to 65500 s (18 hours 11 minutes 40 seconds) with second resolution
    const char* TimeIntervalUltraHigh::ToString(TimeIntervalUltraHigh myTimeIntervalUltraHigh)
    {
        switch(myTimeIntervalUltraHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME INTERVAL, SUPER HIGH******************

    // Time from 0 to 393,300 s (=6,550 minutes, ~4.5 days) with 6 second (0.1 minute) resolution.
    // Values higher than this can be represented by Out of Range High
    const char* TimeIntervalSuperHigh::ToString(TimeIntervalSuperHigh myTimeIntervalSuperHigh)
    {
        switch(myTimeIntervalSuperHigh.BaseValue())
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

    //****************TIME INTERVAL, SUPER HIGH, SHORTISH******************

    // Time from 0 to 240,000 s (=4,000 minutes, ~2.7 days) with 60 second (1 minute) resolution.
    // Values higher than this can be represented by Out of Range High
    const char* TimeIntervalSuperHighShortish::ToString(TimeIntervalSuperHighShortish myTimeIntervalSuperHighShortish)
    {
        switch(myTimeIntervalSuperHighShortish.BaseValue())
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

    //****************TIME INTERVAL, SUPER HIGH, SHORTISHER******************

    // Time from 0 to 120,000 s (=2,000 minutes, ~1.38 days) with 60 second (1 minute) resolution.
    // Values higher than this can be represented by Out of Range High
    const char* TimeIntervalSuperHighShortisher::ToString(TimeIntervalSuperHighShortisher myTimeIntervalSuperHighShortisher)
    {
        switch(myTimeIntervalSuperHighShortisher.BaseValue())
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

    //****************TIME INTERVAL, TREMENDOUSLY HIGH, LONG******************

    // Time interval from 0 to 4,294,967,280 s (~136 years) with second resolution
    const char* TimeIntervalTremendouslyHighLong::ToString(TimeIntervalTremendouslyHighLong myTimeIntervalTremendouslyHighLong)
    {
        switch(myTimeIntervalTremendouslyHighLong.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************AREA INDEX******************

    // Area Index (maximum of 6 Areas)
    const char* AreaIndex::ToString(AreaIndex myAreaIndex)
    {
        switch(myAreaIndex.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************ENGINEERING STATION INDEX******************

    // Engineering Station Index (maximum of 8 Engineering Stations per Area (and total))
    // This is one per Propulsion-Line Location, plus one for the Vessel Status, plus one for Hybrid Status
    // This may be increased to up to 14 in future if there are more specific and complementary Roles created
    // See Engineering Station Role
    const char* EngineeringStationIndex::ToString(EngineeringStationIndex myEngineeringStationIndex)
    {
        switch(myEngineeringStationIndex.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************CONTROL STATION INDEX******************

    // Control Station Index (maximum of 6 Control Stations per Area (and total))
    const char* ControlStationIndex::ToString(ControlStationIndex myControlStationIndex)
    {
        switch(myControlStationIndex.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************OPERATING POSITION INDEX******************

    // Operating Position Index (maximum of 4 Operating Positions per Control Station)
    const char* OperatingPositionIndex::ToString(OperatingPositionIndex myOperatingPositionIndex)
    {
        switch(myOperatingPositionIndex.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************CONTROL SET INDEX******************

    // Control Set Index (maximum of 4 Control Sets (of any one type) per Operating Position)
    const char* ControlSetIndex::ToString(ControlSetIndex myControlSetIndex)
    {
        switch(myControlSetIndex.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************INSTANCE******************

    // Generic Instance (maximum of 31 instances)
    const char* Instance::ToString(Instance myInstance)
    {
        switch(myInstance.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************INSTANCE, LONGER******************

    // Generic Instance (maximum of 127 instances)
    const char* InstanceLonger::ToString(InstanceLonger myInstanceLonger)
    {
        switch(myInstanceLonger.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************SYSTEM INSTANCE******************

    // System Instance (maximum of 7 Systems)
    const char* SystemInstance::ToString(SystemInstance mySystemInstance)
    {
        switch(mySystemInstance.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************SUB-SYSTEM INSTANCE******************

    // Sub-System Instance (maximum of 15 Sub-Systems)
    const char* SubSystemInstance::ToString(SubSystemInstance mySubSystemInstance)
    {
        switch(mySubSystemInstance.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************DIAGNOSTIC INSTANCE******************

    // Diagnostic system instance (maximum of 15 instances).
    const char* DiagnosticInstance::ToString(DiagnosticInstance myDiagnosticInstance)
    {
        switch(myDiagnosticInstance.BaseValue())
        {
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ILLUMINATION LEVEL******************

    // Illumination level
    const char* IlluminationLevel::ToString(IlluminationLevel myIlluminationLevel)
    {
        switch(myIlluminationLevel.BaseValue())
        {
        case Values::Dazzling:
            return "Dazzling";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE DEGREES******************

    // Angle from 0 to 360 degrees with centi-degree resolution
    const char* AngleDegrees::ToString(AngleDegrees myAngleDegrees)
    {
        switch(myAngleDegrees.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE DEGREES, SHORTISH******************

    // Angle from 0 to 360 degrees with deci-degree resolution
    const char* AngleDegreesShortish::ToString(AngleDegreesShortish myAngleDegreesShortish)
    {
        switch(myAngleDegreesShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE DEGREES, BIPOLAR, SHORTISHER******************

    // Angle from -180.00 to +180.00 degrees with half-degree (0.5) resolution
    const char* AngleDegreesBipolarShortisher::ToString(AngleDegreesBipolarShortisher myAngleDegreesBipolarShortisher)
    {
        switch(myAngleDegreesBipolarShortisher.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE DEGREES, BIPOLAR, SHORTISH******************

    // Angle from -180.00 to +180.00 degrees with 20th degree resolution
    const char* AngleDegreesBipolarShortish::ToString(AngleDegreesBipolarShortish myAngleDegreesBipolarShortish)
    {
        switch(myAngleDegreesBipolarShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE DEGREES, BIPOLAR******************

    // Angle from -180 to 180 degrees with centi-degree resolution
    const char* AngleDegreesBipolar::ToString(AngleDegreesBipolar myAngleDegreesBipolar)
    {
        switch(myAngleDegreesBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE DEGREES, LONG******************

    // Angle from 0 to 360 degrees with extremely fine resolution.
    const char* AngleDegreesLong::ToString(AngleDegreesLong myAngleDegreesLong)
    {
        switch(myAngleDegreesLong.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE DEGREES, BIPOLAR, LONG******************

    // Angle from -180 to 180 degrees with extremely fine resolution (7 DP). Suitable for Lat/Long.
    // Google Maps works to 6 DP. E.g. -43.539036, 172.582886 is the location of my favourite table at my favourite cafe.
    // In UTM this is Easting 627885.74, Northing 5178106.32 (Zone = 59G).
    // According to https://www.gizmodo.com.au/2014/09/how-precise-is-one-degree-of-longitude-or-latitude/:
    // - The units digit (one decimal degree) gives a position up to 111 kilometers (60 nautical miles, about 69 miles).
    // It can tell us roughly what large state or country we are in.
    // - The first decimal place is worth up to 11.1 km:
    // - it can distinguish the position of one large city from a neighbouring large city.
    // - The second decimal place is worth up to 1.1 km:
    // - it can separate one village from the next.
    // - The third decimal place is worth up to 110 m:
    // - it can identify a large agricultural field or institutional campus.
    // - The fourth decimal place is worth up to 11 m:
    // - it can identify a parcel of land.
    // It is comparable to the typical accuracy of an uncorrected GPS unit with no interference.
    // - The fifth decimal place is worth up to 1.1 m:
    // - it distinguish trees from each other.
    // Accuracy to this level with commercial GPS units can only be achieved with differential correction.
    // - The sixth decimal place is worth up to 0.11 m:
    // - you can use this for laying out structures in detail, for designing landscapes, building roads.
    // It should be more than good enough for tracking movements of glaciers and rivers.
    // This can be achieved by taking painstaking measures with GPS, such as differentially corrected GPS.
    const char* AngleDegreesBipolarLong::ToString(AngleDegreesBipolarLong myAngleDegreesBipolarLong)
    {
        switch(myAngleDegreesBipolarLong.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE RADIANS******************

    // Angle from 0 rad to 6.2832 rad (~360 deg) with 0.0001 rad (~0.006 deg) resolution.
    const char* AngleRadians::ToString(AngleRadians myAngleRadians)
    {
        switch(myAngleRadians.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE RADIANS, BIPOLAR, SHORTISH******************

    // Angle from -3.141 rad to +3.141 rad (~180 deg) with 0.001 rad (~0.06 deg) resolution.
    const char* AngleRadiansBipolarShortish::ToString(AngleRadiansBipolarShortish myAngleRadiansBipolarShortish)
    {
        switch(myAngleRadiansBipolarShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE RADIANS, BIPOLAR******************

    // Angle from -3.1416 rad to +3.1416 rad (~180 deg) with 0.0001 rad (~0.006 deg) resolution.
    const char* AngleRadiansBipolar::ToString(AngleRadiansBipolar myAngleRadiansBipolar)
    {
        switch(myAngleRadiansBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL******************

    // Signal from -20 to 120 % with 5-milli-% resolution
    const char* Signal::ToString(Signal mySignal)
    {
        switch(mySignal.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL, SHORTISHISHISH******************

    // Signal from -20 to 120 % with 10-milli-% (0.01 %) resolution
    const char* SignalShortishishish::ToString(SignalShortishishish mySignalShortishishish)
    {
        switch(mySignalShortishishish.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL, SHORTISHISH******************

    // Signal from -20 to 120 % with 20-milli-% (0.02 %) resolution
    const char* SignalShortishish::ToString(SignalShortishish mySignalShortishish)
    {
        switch(mySignalShortishish.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL, SHORTISH******************

    // Signal from -20 to 120 % with 50-milli-% resolution
    const char* SignalShortish::ToString(SignalShortish mySignalShortish)
    {
        switch(mySignalShortish.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL, BIPOLAR******************

    // Signal from -120 to 120 % with 5-milli-% resolution. Corresponds to bA2 signal
    const char* SignalBipolar::ToString(SignalBipolar mySignalBipolar)
    {
        switch(mySignalBipolar.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL, BIPOLAR, SHORT******************

    // Signal from -120 to 120 % with single-% resolution
    const char* SignalBipolarShort::ToString(SignalBipolarShort mySignalBipolarShort)
    {
        switch(mySignalBipolarShort.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL, BIPOLAR, SHORTISH******************

    // Signal from -400 to 400 % with 50-milli-% resolution. Used for signals that can go way out of nominal range.
    const char* SignalBipolarShortish::ToString(SignalBipolarShortish mySignalBipolarShortish)
    {
        switch(mySignalBipolarShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL, BIPOLAR, SHORTISHER******************

    // Signal from -120 to 120 % with 0.05 % resolution
    const char* SignalBipolarShortisher::ToString(SignalBipolarShortisher mySignalBipolarShortisher)
    {
        switch(mySignalBipolarShortisher.BaseValue())
        {
        case Values::InvalidCalibration:
            return "Invalid Calibration";
        case Values::OutOfRangeLow:
            return "Out Of Range Low";
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SIGNAL, BIPOLAR, LONGISH******************

    // Signal from -300 to 300 % with 5-milli-% resolution. Used for signals that can go way out of nominal range.
    const char* SignalBipolarLongish::ToString(SignalBipolarLongish mySignalBipolarLongish)
    {
        switch(mySignalBipolarLongish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VALIDATED UINT4******************

    // A 4 bit unsigned integer, slightly truncated to allow for error values.
    const char* ValidatedUInt4::ToString(ValidatedUInt4 myValidatedUInt4)
    {
        switch(myValidatedUInt4.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VALIDATED UINT6******************

    // A 6 bit unsigned integer, slightly truncated to allow for error values.
    const char* ValidatedUInt6::ToString(ValidatedUInt6 myValidatedUInt6)
    {
        switch(myValidatedUInt6.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VALIDATED UINT8******************

    // An 8 bit unsigned integer, slightly truncated to allow for error values.
    const char* ValidatedUInt8::ToString(ValidatedUInt8 myValidatedUInt8)
    {
        switch(myValidatedUInt8.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VALIDATED INT8******************

    // An 8 bit signed integer, slightly truncated to allow for error values.
    const char* ValidatedInt8::ToString(ValidatedInt8 myValidatedInt8)
    {
        switch(myValidatedInt8.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VALIDATED UINT16******************

    // A 16 bit unsigned integer, slightly truncated to allow for error values.
    const char* ValidatedUInt16::ToString(ValidatedUInt16 myValidatedUInt16)
    {
        switch(myValidatedUInt16.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VALIDATED INT16******************

    // A 16 bit signed integer, slightly truncated to allow for error values.
    const char* ValidatedInt16::ToString(ValidatedInt16 myValidatedInt16)
    {
        switch(myValidatedInt16.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VALIDATED UINT32******************

    // A 32 bit unsigned integer, slightly truncated to allow for error values.
    const char* ValidatedUInt32::ToString(ValidatedUInt32 myValidatedUInt32)
    {
        switch(myValidatedUInt32.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************FOUR DIGIT PIN******************

    // A four digit PIN.
    const char* FourDigitPIN::ToString(FourDigitPIN myFourDigitPIN)
    {
        switch(myFourDigitPIN.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************FIVE DIGIT PIN******************

    const char* FiveDigitPIN::ToString(FiveDigitPIN myFiveDigitPIN)
    {
        switch(myFiveDigitPIN.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************FREQUENCY******************

    // Frequency from 0 to 65500 Hz with 1 Hz resolution.
    const char* Frequency::ToString(Frequency myFrequency)
    {
        switch(myFrequency.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************FREQUENCY, HIGH******************

    // Frequency from 0 to 655000 Hz with 10 Hz resolution.
    const char* FrequencyHigh::ToString(FrequencyHigh myFrequencyHigh)
    {
        switch(myFrequencyHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************LENGTH******************

    // Length from 0 to 64 metres with 1 mm resolution
    const char* Length::ToString(Length myLength)
    {
        switch(myLength.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************LENGTH, HIGH******************

    // Length from 0 to 640 metres with 10 mm (1 cm) resolution
    const char* LengthHigh::ToString(LengthHigh myLengthHigh)
    {
        switch(myLengthHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************LENGTH, LOW******************

    // Length from 0 to 6.4 metres with 0.1 mm (100 um) resolution
    const char* LengthLow::ToString(LengthLow myLengthLow)
    {
        switch(myLengthLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************LENGTH, BIPOLAR******************

    // Length from -32 to 32 metres with milli-metre resolution
    const char* LengthBipolar::ToString(LengthBipolar myLengthBipolar)
    {
        switch(myLengthBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLUME******************

    // Volume from 0 to 65500 cm^3 (0.0655 m^3) with 1 cubic centimeter resolution. This is also the same as milli litre (ml)
    const char* Volume::ToString(Volume myVolume)
    {
        switch(myVolume.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************UNITY SCALAR******************

    // Unity Scalar from 0 to 1 with 20 micro resolution.
    const char* UnityScalar::ToString(UnityScalar myUnityScalar)
    {
        switch(myUnityScalar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************UNITY SCALAR, SHORTISH******************

    // Unity Scalar from 0 to 1 with 250 micro resolution.
    const char* UnityScalarShortish::ToString(UnityScalarShortish myUnityScalarShortish)
    {
        switch(myUnityScalarShortish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************UNITY SCALAR, BIPOLAR, LONG******************

    // Unity Scalar from -1 to 1 with 500 pico resolution.
    const char* UnityScalarBipolarLong::ToString(UnityScalarBipolarLong myUnityScalarBipolarLong)
    {
        switch(myUnityScalarBipolarLong.BaseValue())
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

    // Velocity from 0 to 65.500 m/s with 0.001 m/s resolution.
    const char* Velocity::ToString(Velocity myVelocity)
    {
        switch(myVelocity.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VELOCITY, BIPOLAR******************

    // Velocity from -65.50m/s to 65.50 m/s with 0.002 m/s resolution.
    const char* VelocityBipolar::ToString(VelocityBipolar myVelocityBipolar)
    {
        switch(myVelocityBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGULAR VELOCITY, COARSE******************

    // Velocity from 0 rad/s to +6.55 rad/s (~375 deg/s) with 0.0001 rad/s (~0.006 deg/s) resolution.
    const char* AngularVelocityCoarse::ToString(AngularVelocityCoarse myAngularVelocityCoarse)
    {
        switch(myAngularVelocityCoarse.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGULAR VELOCITY******************

    // Velocity from 0 rad/s to +3.275 rad/s (~188 deg/s) with 0.00005 rad/s (~0.003 deg/s) resolution.
    const char* AngularVelocity::ToString(AngularVelocity myAngularVelocity)
    {
        switch(myAngularVelocity.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGULAR VELOCITY, BIPOLAR******************

    // Velocity from -3.275 rad/s to +3.275 rad/s (~188 deg/s) with 0.0001 rad/s (~0.006 deg/s) resolution.
    const char* AngularVelocityBipolar::ToString(AngularVelocityBipolar myAngularVelocityBipolar)
    {
        switch(myAngularVelocityBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ACCELERATION, BIPOLAR******************

    // Acceleration from -65.50m/s2 to 65.50 m/s2 with 0.002 m/s2 resolution.
    const char* AccelerationBipolar::ToString(AccelerationBipolar myAccelerationBipolar)
    {
        switch(myAccelerationBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************DISTANCE, VERY LOW, BIPOLAR******************

    // Distance from -320.00 to 320.00 m with 0.01 m resolution.
    const char* DistanceVeryLowBipolar::ToString(DistanceVeryLowBipolar myDistanceVeryLowBipolar)
    {
        switch(myDistanceVeryLowBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************DISTANCE, LOW, BIPOLAR******************

    // Distance from -3200.0 to 3200.0 m with 0.1 m resolution.
    const char* DistanceLowBipolar::ToString(DistanceLowBipolar myDistanceLowBipolar)
    {
        switch(myDistanceLowBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************DISTANCE, SUPER HIGH, BIPOLAR, LONG******************

    // Distance from -214748300.0 to 214748300.0 m with 0.1 m resolution.
    const char* DistanceSuperHighBipolarLong::ToString(DistanceSuperHighBipolarLong myDistanceSuperHighBipolarLong)
    {
        switch(myDistanceSuperHighBipolarLong.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************THRUST, LONG******************

    // Thrust from 0 to 4,200,000 N with 1 mN resolution.
    const char* ThrustLong::ToString(ThrustLong myThrustLong)
    {
        switch(myThrustLong.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************THRUST, TREMENDOUSLY HIGH, LONGER******************

    // Thrust from 0 to 280,000,000,000 N with 1 mN resolution.
    const char* ThrustTremendouslyHighLonger::ToString(ThrustTremendouslyHighLonger myThrustTremendouslyHighLonger)
    {
        switch(myThrustTremendouslyHighLonger.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************DENSITY******************

    // Density from 0 to 6550.0 kg/m^3 with 0.1 kg/m^3 resolution.
    const char* Density::ToString(Density myDensity)
    {
        switch(myDensity.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************VOLUME FLOW RATE******************

    // Volume Flow Rate from 0 to 655 l/min with 0.01 l/min ( or 10 ml/min ) resolution
    const char* VolumeFlowRate::ToString(VolumeFlowRate myVolumeFlowRate)
    {
        switch(myVolumeFlowRate.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************POWER, ULTRA HIGH******************

    // Power from 0 to 65500000 Watts (65.5 MW) with 1000 W (1 kW) resolution.
    const char* PowerUltraHigh::ToString(PowerUltraHigh myPowerUltraHigh)
    {
        switch(myPowerUltraHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************POWER, ULTRA HIGH, BIPOLAR******************

    // Power from -32750000 to 32750000 Watts (32.75 MW) with 1000 W (1 kW) resolution.
    const char* PowerUltraHighBipolar::ToString(PowerUltraHighBipolar myPowerUltraHighBipolar)
    {
        switch(myPowerUltraHighBipolar.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************POWER, TREMENDOUSLY HIGH, LONG******************

    // Power from 0 to 42,000,000,000.00 Watts (42 TW) with 10 W (0.01 kW) resolution.
    // An HJ212 has an impeller rating of 1.86 kW.
    // An HT1000 has an impeller rating of 10.5 MW
    const char* PowerTremendouslyHighLong::ToString(PowerTremendouslyHighLong myPowerTremendouslyHighLong)
    {
        switch(myPowerTremendouslyHighLong.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************COUNT, SHORTER******************

    const char* CountShorter::ToString(CountShorter myCountShorter)
    {
        switch(myCountShorter.BaseValue())
        {
        case Values::OutOfRangeHigh:
            return "Out Of Range High";
        case Values::Unknown:
            return "Unknown";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SEQUENCE NUMBER, SHORTER******************

    // Sequence number that goes 0,1, .. 13,14,0,1, ..
    // 15 (0x0F) represents no sequence number
    const char* SequenceNumberShorter::ToString(SequenceNumberShorter mySequenceNumberShorter)
    {
        switch(mySequenceNumberShorter.BaseValue())
        {
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************DISPLACEMENT, LOW******************

    // Displacement from 0 to 6550.0 t with 0.1 t resolution.
    const char* DisplacementLow::ToString(DisplacementLow myDisplacementLow)
    {
        switch(myDisplacementLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PATCH NUMBER, SHORT******************

    const char* PatchNumberShort::ToString(PatchNumberShort myPatchNumberShort)
    {
        switch(myPatchNumberShort.BaseValue())
        {
        case Values::OutOfRange:
            return "Out Of Range";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************PATCH NUMBER******************

    const char* PatchNumber::ToString(PatchNumber myPatchNumber)
    {
        switch(myPatchNumber.BaseValue())
        {
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************UNIX TIME******************

    // Point in time expressed as number of seconds since 00:00:00 Thursday, 1 January 1970,
    // Coordinated Universal Time (UTC), minus leap seconds. Also known as POSIX Time or
    // Unix Epoch time. This type can represent points in time between 1/1/1970 00:00:00 and
    // 07/02/2106 06:28:13.
    const char* UnixTime::ToString(UnixTime myUnixTime)
    {
        switch(myUnixTime.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************CENTI-SECONDS******************

    // Hundredths of a second. This type is not a time-interval because this one is restricted
    // to represent a proper fraction of a second, rather than any arbitrary time interval.
    const char* CentiSeconds::ToString(CentiSeconds myCentiSeconds)
    {
        switch(myCentiSeconds.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************TIME SOURCE ORDER******************

    // Relative Order of the Time Sources. The LOWER the number, the HIGHER the Order.
    const char* TimeSourceOrder::ToString(TimeSourceOrder myTimeSourceOrder)
    {
        switch(myTimeSourceOrder.BaseValue())
        {
        case Values::Highest:
            return "Highest";
        case Values::HighestGPS:
            return "Highest GPS";
        case Values::LowestGPS:
            return "Lowest GPS";
        case Values::HighestExternal:
            return "Highest External";
        case Values::LowestExternal:
            return "Lowest External";
        case Values::SupportTool:
            return "Support Tool";
        case Values::HighestLocal:
            return "Highest Local";
        case Values::LowestLocal:
            return "Lowest Local";
        case Values::Lowest:
            return "Lowest";
        case Values::None:
            return "None";
        default:
            return nullptr;
        }
    }

    //****************ENERGY******************

    // Energy from 0 to 6500 kWh with 0.1 kWh resolution.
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

    //****************FILE ID******************

    // Non-volatile file-system file names. This is the base type that all specific
    // systems should emulate to define their specific files.
    const char* FileID::ToString(FileID myFileID)
    {
        switch(myFileID.BaseValue())
        {
        case Values::None:
            return "None";
        case Values::Last:
            return "Last";
        default:
            return nullptr;
        }
    }

    //****************INTERNET PORT******************

    // A port number is a 16-bit unsigned integer, thus ranging from 0 to 65535.
    // For TCP, port number 0 is reserved and cannot be used, while for UDP,
    // the source port is optional and a value of zero means no port.
    // Note that this is a 17 bit type only to encode special HJ Not Fitted/Error values.
    // Therefore IF (and ONLY IF) it Is In Range it can be safely cast to a uint16_t.
    const char* InternetPort::ToString(InternetPort myInternetPort)
    {
        switch(myInternetPort.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************HOLDING REGISTER ADDRESS******************

    // A 16 bit unsigned integer representing a MODBUS address, slightly truncated to allow for a NotFitted value.
    // No Error value is supplied.
    const char* HoldingRegisterAddress::ToString(HoldingRegisterAddress myHoldingRegisterAddress)
    {
        switch(myHoldingRegisterAddress.BaseValue())
        {
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************EXTERNAL ELECTRICAL SYSTEM FUNCTION INDEX******************

    // Global index for an external electrical system function
    const char* ExternalElectricalSystemFunctionIndex::ToString(ExternalElectricalSystemFunctionIndex myExternalElectricalSystemFunctionIndex)
    {
        switch(myExternalElectricalSystemFunctionIndex.BaseValue())
        {
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************EXTERNAL ELECTRICAL SYSTEM FUNCTION SUB-SECTION******************

    // Index for a sub-section of an external electrical system function
    const char* ExternalElectricalSystemFunctionSubSection::ToString(ExternalElectricalSystemFunctionSubSection myExternalElectricalSystemFunctionSubSection)
    {
        switch(myExternalElectricalSystemFunctionSubSection.BaseValue())
        {
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************STRING GROUP ID******************

    // A "String Group" consists of one or more battery strings connected in parallel. Typically a String Group
    // would connect to the DC-Bus via a DC-DC Converter.
    const char* StringGroupID::ToString(StringGroupID myStringGroupID)
    {
        switch(myStringGroupID.BaseValue())
        {
        case Values::NotFitted:
            return "NotFitted";
        default:
            return nullptr;
        }
    }

    //****************IPV4 SUBNET PREFIX******************

    // A 32-bit IPv4 Address is divided into a network prefix and a host identifier.
    // This type represents the number of bits used for the network prefix, which can range from 0 to 32.
    // The remainder are used for the host identifier. Common values are multiples of 8.
    // An IPv4 Address subnet mask based on this prefix can be created via HJTypes::Convert::ToSubnetMask.
    const char* IPv4SubnetPrefix::ToString(IPv4SubnetPrefix myIPv4SubnetPrefix)
    {
        switch(myIPv4SubnetPrefix.BaseValue())
        {
        case Values::_0:
            return "/0";
        case Values::_1:
            return "/1";
        case Values::_2:
            return "/2";
        case Values::_3:
            return "/3";
        case Values::_4:
            return "/4";
        case Values::_5:
            return "/5";
        case Values::_6:
            return "/6";
        case Values::_7:
            return "/7";
        case Values::_8:
            return "/8";
        case Values::_9:
            return "/9";
        case Values::_10:
            return "/10";
        case Values::_11:
            return "/11";
        case Values::_12:
            return "/12";
        case Values::_13:
            return "/13";
        case Values::_14:
            return "/14";
        case Values::_15:
            return "/15";
        case Values::_16:
            return "/16";
        case Values::_17:
            return "/17";
        case Values::_18:
            return "/18";
        case Values::_19:
            return "/19";
        case Values::_20:
            return "/20";
        case Values::_21:
            return "/21";
        case Values::_22:
            return "/22";
        case Values::_23:
            return "/23";
        case Values::_24:
            return "/24";
        case Values::_25:
            return "/25";
        case Values::_26:
            return "/26";
        case Values::_27:
            return "/27";
        case Values::_28:
            return "/28";
        case Values::_29:
            return "/29";
        case Values::_30:
            return "/30";
        case Values::_31:
            return "/31";
        case Values::_32:
            return "/32";
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }


    bool operator==(const SteeringAngleSteeringOutputPair& a, const SteeringAngleSteeringOutputPair& b)
    {
        return ( a.SteeringAngle == b.SteeringAngle ) && ( a.SteeringOutput == b.SteeringOutput );
    }
    bool operator!=(const SteeringAngleSteeringOutputPair& a, const SteeringAngleSteeringOutputPair& b)
    {
        return !(a==b);
    }

    bool operator==(const ReverseCylinderReverseOutputPair& a, const ReverseCylinderReverseOutputPair& b)
    {
        return ( a.ReverseCylinder == b.ReverseCylinder ) && ( a.ReverseOutput == b.ReverseOutput );
    }
    bool operator!=(const ReverseCylinderReverseOutputPair& a, const ReverseCylinderReverseOutputPair& b)
    {
        return !(a==b);
    }

    bool operator==(const ShaftSpeedThrottleDemandPair& a, const ShaftSpeedThrottleDemandPair& b)
    {
        return ( a.ShaftSpeed == b.ShaftSpeed ) && ( a.ThrottleDemand == b.ThrottleDemand );
    }
    bool operator!=(const ShaftSpeedThrottleDemandPair& a, const ShaftSpeedThrottleDemandPair& b)
    {
        return !(a==b);
    }

    bool operator==(const ShaftSpeedPowerPair& a, const ShaftSpeedPowerPair& b)
    {
        return ( a.ShaftSpeed == b.ShaftSpeed ) && ( a.Power == b.Power );
    }
    bool operator!=(const ShaftSpeedPowerPair& a, const ShaftSpeedPowerPair& b)
    {
        return !(a==b);
    }

    bool operator==(const DEPRECATEDVesselThrustAllocationEnvelope& a, const DEPRECATEDVesselThrustAllocationEnvelope& b)
    {
        return ( a.SurgeMax == b.SurgeMax ) && ( a.SwayMax == b.SwayMax ) && ( a.YawMax == b.YawMax );
    }
    bool operator!=(const DEPRECATEDVesselThrustAllocationEnvelope& a, const DEPRECATEDVesselThrustAllocationEnvelope& b)
    {
        return !(a==b);
    }

    bool operator==(const VesselThrustAllocationEnvelope& a, const VesselThrustAllocationEnvelope& b)
    {
        return ( a.SurgeAsternMax == b.SurgeAsternMax ) && ( a.SwayMax == b.SwayMax ) && ( a.YawMax == b.YawMax ) && ( a.SurgeAheadMax == b.SurgeAheadMax );
    }
    bool operator!=(const VesselThrustAllocationEnvelope& a, const VesselThrustAllocationEnvelope& b)
    {
        return !(a==b);
    }

    bool operator==(const VesselAxisControlGains& a, const VesselAxisControlGains& b)
    {
        return ( a.PositionKp == b.PositionKp ) && ( a.RateKp == b.RateKp ) && ( a.RateKi == b.RateKi ) && ( a.RateKaw == b.RateKaw ) && ( a.RateKfftb == b.RateKfftb ) && ( a.RateKff == b.RateKff );
    }
    bool operator!=(const VesselAxisControlGains& a, const VesselAxisControlGains& b)
    {
        return !(a==b);
    }

    bool operator==(const VesselAxisTimeIntervals& a, const VesselAxisTimeIntervals& b)
    {
        return ( a.Surge == b.Surge ) && ( a.Sway == b.Sway ) && ( a.Yaw == b.Yaw );
    }
    bool operator!=(const VesselAxisTimeIntervals& a, const VesselAxisTimeIntervals& b)
    {
        return !(a==b);
    }

    bool operator==(const JetOffset& a, const JetOffset& b)
    {
        return ( a.InX == b.InX ) && ( a.InY == b.InY );
    }
    bool operator!=(const JetOffset& a, const JetOffset& b)
    {
        return !(a==b);
    }

    bool operator==(const SensorRatioHydraulicExtensionPair& a, const SensorRatioHydraulicExtensionPair& b)
    {
        return ( a.SensorRatio == b.SensorRatio ) && ( a.HydraulicExtension == b.HydraulicExtension );
    }
    bool operator!=(const SensorRatioHydraulicExtensionPair& a, const SensorRatioHydraulicExtensionPair& b)
    {
        return !(a==b);
    }

    bool operator==(const IPv4Address& a, const IPv4Address& b)
    {
        return ( a.Address0 == b.Address0 ) && ( a.Address1 == b.Address1 ) && ( a.Address2 == b.Address2 ) && ( a.Address3 == b.Address3 );
    }
    bool operator!=(const IPv4Address& a, const IPv4Address& b)
    {
        return !(a==b);
    }

    bool operator==(const InputDemandPair& a, const InputDemandPair& b)
    {
        return ( a.Input == b.Input ) && ( a.Demand == b.Demand );
    }
    bool operator!=(const InputDemandPair& a, const InputDemandPair& b)
    {
        return !(a==b);
    }

    bool operator==(const PropulsionPowerGensetContributionPair& a, const PropulsionPowerGensetContributionPair& b)
    {
        return ( a.RequiredPropulsionPower == b.RequiredPropulsionPower ) && ( a.GensetContribution == b.GensetContribution );
    }
    bool operator!=(const PropulsionPowerGensetContributionPair& a, const PropulsionPowerGensetContributionPair& b)
    {
        return !(a==b);
    }

    bool operator==(const ModbusSourceBinding& a, const ModbusSourceBinding& b)
    {
        return ( a.Address == b.Address ) && ( a.SourceID == b.SourceID );
    }
    bool operator!=(const ModbusSourceBinding& a, const ModbusSourceBinding& b)
    {
        return !(a==b);
    }

    bool operator==(const DIOConfiguration& a, const DIOConfiguration& b)
    {
        return ( a.Output == b.Output ) && ( a.Input == b.Input ) && ( a.ActiveState == b.ActiveState ) && ( a.PulseTime == b.PulseTime );
    }
    bool operator!=(const DIOConfiguration& a, const DIOConfiguration& b)
    {
        return !(a==b);
    }

    bool operator==(const ElectricalSystemInterfaceIdentifier& a, const ElectricalSystemInterfaceIdentifier& b)
    {
        return ( a.Position == b.Position ) && ( a.Instance == b.Instance );
    }
    bool operator!=(const ElectricalSystemInterfaceIdentifier& a, const ElectricalSystemInterfaceIdentifier& b)
    {
        return !(a==b);
    }

    bool operator==(const ElectricalSystemSubCodeInstanceBased& a, const ElectricalSystemSubCodeInstanceBased& b)
    {
        return ( a.Scope == b.Scope ) && ( a.Instance == b.Instance );
    }
    bool operator!=(const ElectricalSystemSubCodeInstanceBased& a, const ElectricalSystemSubCodeInstanceBased& b)
    {
        return !(a==b);
    }

    bool operator==(const ElectricalSystemSubCodeSystemBased& a, const ElectricalSystemSubCodeSystemBased& b)
    {
        return ( a.Scope == b.Scope ) && ( a.System == b.System ) && ( a.SubSystem == b.SubSystem );
    }
    bool operator!=(const ElectricalSystemSubCodeSystemBased& a, const ElectricalSystemSubCodeSystemBased& b)
    {
        return !(a==b);
    }


    const IPv4Address IPv4Address::Invalid = { 0, 0, 0, 0 };
}
