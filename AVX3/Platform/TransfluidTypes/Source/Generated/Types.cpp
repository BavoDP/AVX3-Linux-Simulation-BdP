/// Protocol level TransfluidTypes formats definition, version 1.0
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
#include "TransfluidTypes/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::TransfluidTypes {

    // Enums

    // Diagnostic Code - Identifies a diagnostic entry. Analogous to SPN (Suspect Parameter Number) in SAE-J1939.
    // Specific to Transfluid Hybrid Systems BUT MUST NOT OVERLAP with AVX3 or HJ or anything else used with Transfluid System Support.
    const char* ToString(DiagnosticCode myDiagnosticCode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDiagnosticCode)
        {
        case DiagnosticCode::None:
            return "None";
        case DiagnosticCode::CommandStationIsEnabled:
            return "Command Station Is Enabled";
        case DiagnosticCode::CommandStationIsRequestingCommand:
            return "Command Station Is Requesting Command";
        case DiagnosticCode::CommandStationIsInCommand:
            return "Command Station Is In Command";
        case DiagnosticCode::CommandStationIsInThrottleWarmUp:
            return "Command Station Is In Throttle Warm-Up";
        case DiagnosticCode::GearboxDemand:
            return "Gearbox Demand";
        case DiagnosticCode::ThrottleDemand:
            return "Throttle Demand";
        case DiagnosticCode::DriveMode:
            return "Drive Mode";
        case DiagnosticCode::IsDemandingBoostMode:
            return "Is Demanding Boost Mode";
        case DiagnosticCode::ToggleGenerationMode:
            return "Toggle Generation Mode";
        case DiagnosticCode::ActivateDieselMode:
            return "Activate Diesel Mode";
        case DiagnosticCode::ActivateElectricMode:
            return "Activate Electric Mode";
        case DiagnosticCode::DieselModeAvailable:
            return "Diesel Mode Available";
        case DiagnosticCode::ElectricModeAvailable:
            return "Electric Mode Available";
        case DiagnosticCode::BoostModeAvailable:
            return "Boost Mode Available";
        case DiagnosticCode::GenerationModeAvailable:
            return "Generation Mode Available";
        case DiagnosticCode::RPMOutput:
            return "RPM Output";
        case DiagnosticCode::ThrottleAttenuation:
            return "Throttle Attenuation";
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
        if((strcmp(pinput, "Command Station Is Enabled" ) == 0)
           )
        {
            return DiagnosticCode::CommandStationIsEnabled;
        }
        if((strcmp(pinput, "Command Station Is Requesting Command" ) == 0)
           )
        {
            return DiagnosticCode::CommandStationIsRequestingCommand;
        }
        if((strcmp(pinput, "Command Station Is In Command" ) == 0)
           )
        {
            return DiagnosticCode::CommandStationIsInCommand;
        }
        if((strcmp(pinput, "Command Station Is In Throttle Warm-Up" ) == 0)
           )
        {
            return DiagnosticCode::CommandStationIsInThrottleWarmUp;
        }
        if((strcmp(pinput, "Gearbox Demand" ) == 0)
           )
        {
            return DiagnosticCode::GearboxDemand;
        }
        if((strcmp(pinput, "Throttle Demand" ) == 0)
           )
        {
            return DiagnosticCode::ThrottleDemand;
        }
        if((strcmp(pinput, "Drive Mode" ) == 0)
           )
        {
            return DiagnosticCode::DriveMode;
        }
        if((strcmp(pinput, "Is Demanding Boost Mode" ) == 0)
           )
        {
            return DiagnosticCode::IsDemandingBoostMode;
        }
        if((strcmp(pinput, "Toggle Generation Mode" ) == 0)
           )
        {
            return DiagnosticCode::ToggleGenerationMode;
        }
        if((strcmp(pinput, "Activate Diesel Mode" ) == 0)
           )
        {
            return DiagnosticCode::ActivateDieselMode;
        }
        if((strcmp(pinput, "Activate Electric Mode" ) == 0)
           )
        {
            return DiagnosticCode::ActivateElectricMode;
        }
        if((strcmp(pinput, "Diesel Mode Available" ) == 0)
           )
        {
            return DiagnosticCode::DieselModeAvailable;
        }
        if((strcmp(pinput, "Electric Mode Available" ) == 0)
           )
        {
            return DiagnosticCode::ElectricModeAvailable;
        }
        if((strcmp(pinput, "Boost Mode Available" ) == 0)
           )
        {
            return DiagnosticCode::BoostModeAvailable;
        }
        if((strcmp(pinput, "Generation Mode Available" ) == 0)
           )
        {
            return DiagnosticCode::GenerationModeAvailable;
        }
        if((strcmp(pinput, "RPM Output" ) == 0)
           )
        {
            return DiagnosticCode::RPMOutput;
        }
        if((strcmp(pinput, "Throttle Attenuation" ) == 0)
           )
        {
            return DiagnosticCode::ThrottleAttenuation;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return DiagnosticCode::Invalid;
        }
        return fallback;

    }

    // CANopen Node ID as used in Transfluid Lever-controlled Hybrid System.
    // NOTE that this is a pretty loose usage of Node ID - treat with a healthy suspicion. As such we don't actually use it in the Protocol,
    // this is only here for reference really.
    const char* ToString(NodeID myNodeID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myNodeID)
        {
        case NodeID::Broadcast:
            return "Broadcast";
        case NodeID::TransfluidStation:
            return "Transfluid Station";
        case NodeID::HJStation:
            return "HJ Station";
        case NodeID::PortThrottleAttenuation:
            return "Port Throttle Attenuation";
        case NodeID::StarboardThrottleAttenuation:
            return "Starboard Throttle Attenuation";
        case NodeID::PortControlFeedback:
            return "Port Control Feedback";
        case NodeID::StarboardControlFeedback:
            return "Starboard Control Feedback";
        default:
            return nullptr;
        }
    }

    NodeID StringTo(const char* pinput, NodeID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Broadcast" ) == 0)
           )
        {
            return NodeID::Broadcast;
        }
        if((strcmp(pinput, "Transfluid Station" ) == 0)
           )
        {
            return NodeID::TransfluidStation;
        }
        if((strcmp(pinput, "HJ Station" ) == 0)
           )
        {
            return NodeID::HJStation;
        }
        if((strcmp(pinput, "Port Throttle Attenuation" ) == 0)
           )
        {
            return NodeID::PortThrottleAttenuation;
        }
        if((strcmp(pinput, "Starboard Throttle Attenuation" ) == 0)
           )
        {
            return NodeID::StarboardThrottleAttenuation;
        }
        if((strcmp(pinput, "Port Control Feedback" ) == 0)
           )
        {
            return NodeID::PortControlFeedback;
        }
        if((strcmp(pinput, "Starboard Control Feedback" ) == 0)
           )
        {
            return NodeID::StarboardControlFeedback;
        }
        return fallback;

    }

    const char* ToString(GearState myGearState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGearState)
        {
        case GearState::Neutral:
            return "Neutral";
        case GearState::Forward:
            return "Forward";
        default:
            return nullptr;
        }
    }

    GearState StringTo(const char* pinput, GearState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Neutral" ) == 0)
           )
        {
            return GearState::Neutral;
        }
        if((strcmp(pinput, "Forward" ) == 0)
           )
        {
            return GearState::Forward;
        }
        return fallback;

    }

    const char* ToString(HeartbeatStatus myHeartbeatStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHeartbeatStatus)
        {
        case HeartbeatStatus::Bootup:
            return "Bootup";
        case HeartbeatStatus::Stopped:
            return "Stopped";
        case HeartbeatStatus::Operational:
            return "Operational";
        case HeartbeatStatus::Preoperational:
            return "Preoperational";
        default:
            return nullptr;
        }
    }

    HeartbeatStatus StringTo(const char* pinput, HeartbeatStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Bootup" ) == 0)
           )
        {
            return HeartbeatStatus::Bootup;
        }
        if((strcmp(pinput, "Stopped" ) == 0)
           )
        {
            return HeartbeatStatus::Stopped;
        }
        if((strcmp(pinput, "Operational" ) == 0)
           )
        {
            return HeartbeatStatus::Operational;
        }
        if((strcmp(pinput, "Preoperational" ) == 0)
           )
        {
            return HeartbeatStatus::Preoperational;
        }
        return fallback;

    }

    const char* ToString(DriveMode myDriveMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDriveMode)
        {
        case DriveMode::NoControl:
            return "No Control";
        case DriveMode::DieselMode:
            return "Diesel Mode";
        case DriveMode::ElectricMode:
            return "Electric Mode";
        case DriveMode::BoostMode:
            return "Boost Mode";
        case DriveMode::GenerationMode:
            return "Generation Mode";
        case DriveMode::TransitionMode:
            return "Transition Mode";
        default:
            return nullptr;
        }
    }

    DriveMode StringTo(const char* pinput, DriveMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Control" ) == 0)
           )
        {
            return DriveMode::NoControl;
        }
        if((strcmp(pinput, "Diesel Mode" ) == 0)
           )
        {
            return DriveMode::DieselMode;
        }
        if((strcmp(pinput, "Electric Mode" ) == 0)
           )
        {
            return DriveMode::ElectricMode;
        }
        if((strcmp(pinput, "Boost Mode" ) == 0)
           )
        {
            return DriveMode::BoostMode;
        }
        if((strcmp(pinput, "Generation Mode" ) == 0)
           )
        {
            return DriveMode::GenerationMode;
        }
        if((strcmp(pinput, "Transition Mode" ) == 0)
           )
        {
            return DriveMode::TransitionMode;
        }
        return fallback;

    }


    // Other stuff

    //****************PERCENT******************

    const char* Percent::ToString(Percent myPercent)
    {
        // Percent does not have any special values
        (void)myPercent;
        return nullptr;
    }

    //****************RPM******************

    const char* RPM::ToString(RPM myRPM)
    {
        // RPM does not have any special values
        (void)myRPM;
        return nullptr;
    }



}
