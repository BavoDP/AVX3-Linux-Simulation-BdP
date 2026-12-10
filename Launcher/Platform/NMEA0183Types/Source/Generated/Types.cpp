/// Protocol level NMEA0183Types formats definition, version 1.0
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
#include "NMEA0183Types/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::NMEA0183Types {

    // Enums

    // Identifying who's talking.
    const char* ToString(TalkerID myTalkerID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTalkerID)
        {
        case TalkerID::GPS:
            return abbreviated ? "GP" : "GPS";
        case TalkerID::Proprietary:
            return abbreviated ? "P" : "Proprietary";
        case TalkerID::ProprietaryVShip:
            return abbreviated ? "PR" : "Proprietary VShip";
        case TalkerID::ReceiverResponse:
            return abbreviated ? ">" : "Receiver Response";
        case TalkerID::PropulsionMachineryIncludingRemoteControlSystem:
            return abbreviated ? "RC" : "Propulsion Machinery Including Remote Control System";
        case TalkerID::SteeringGear:
            return abbreviated ? "SG" : "Steering Gear";
        case TalkerID::CWFHamiltonCoSpecific:
            return abbreviated ? "PCWF" : "CWFHamiltonCo Specific";
        case TalkerID::GNSS:
            return abbreviated ? "GN" : "GNSS";
        case TalkerID::Gyro:
            return abbreviated ? "HE" : "Gyro";
        case TalkerID::TurnIndicator:
            return abbreviated ? "TI" : "Turn Indicator";
        case TalkerID::Count:
            return "Count";
        case TalkerID::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    TalkerID StringTo(const char* pinput, TalkerID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "GPS" ) == 0)
           || (strcmp(pinput, "GP") == 0))
        {
            return TalkerID::GPS;
        }
        if((strcmp(pinput, "Proprietary" ) == 0)
           || (strcmp(pinput, "P") == 0))
        {
            return TalkerID::Proprietary;
        }
        if((strcmp(pinput, "Proprietary VShip" ) == 0)
           || (strcmp(pinput, "PR") == 0))
        {
            return TalkerID::ProprietaryVShip;
        }
        if((strcmp(pinput, "Receiver Response" ) == 0)
           || (strcmp(pinput, ">") == 0))
        {
            return TalkerID::ReceiverResponse;
        }
        if((strcmp(pinput, "Propulsion Machinery Including Remote Control System" ) == 0)
           || (strcmp(pinput, "RC") == 0))
        {
            return TalkerID::PropulsionMachineryIncludingRemoteControlSystem;
        }
        if((strcmp(pinput, "Steering Gear" ) == 0)
           || (strcmp(pinput, "SG") == 0))
        {
            return TalkerID::SteeringGear;
        }
        if((strcmp(pinput, "CWFHamiltonCo Specific" ) == 0)
           || (strcmp(pinput, "PCWF") == 0))
        {
            return TalkerID::CWFHamiltonCoSpecific;
        }
        if((strcmp(pinput, "GNSS" ) == 0)
           || (strcmp(pinput, "GN") == 0))
        {
            return TalkerID::GNSS;
        }
        if((strcmp(pinput, "Gyro" ) == 0)
           || (strcmp(pinput, "HE") == 0))
        {
            return TalkerID::Gyro;
        }
        if((strcmp(pinput, "Turn Indicator" ) == 0)
           || (strcmp(pinput, "TI") == 0))
        {
            return TalkerID::TurnIndicator;
        }
        if((strcmp(pinput, "Count" ) == 0)
           )
        {
            return TalkerID::Count;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return TalkerID::Unknown;
        }
        return fallback;

    }

    // The Proprietary sub-sentence IDs for the PSAT Sentence
    const char* ToString(HemisphereProprietaryID myHemisphereProprietaryID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHemisphereProprietaryID)
        {
        case HemisphereProprietaryID::Unknown:
            return "Unknown";
        case HemisphereProprietaryID::GBS:
            return abbreviated ? "GBS" : "GBS";
        case HemisphereProprietaryID::HPR:
            return abbreviated ? "HPR" : "HPR";
        case HemisphereProprietaryID::INTLT:
            return abbreviated ? "INTLT" : "INTLT";
        default:
            return nullptr;
        }
    }

    HemisphereProprietaryID StringTo(const char* pinput, HemisphereProprietaryID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return HemisphereProprietaryID::Unknown;
        }
        if((strcmp(pinput, "GBS" ) == 0)
           || (strcmp(pinput, "GBS") == 0))
        {
            return HemisphereProprietaryID::GBS;
        }
        if((strcmp(pinput, "HPR" ) == 0)
           || (strcmp(pinput, "HPR") == 0))
        {
            return HemisphereProprietaryID::HPR;
        }
        if((strcmp(pinput, "INTLT" ) == 0)
           || (strcmp(pinput, "INTLT") == 0))
        {
            return HemisphereProprietaryID::INTLT;
        }
        return fallback;

    }

    // The Mode of the Heading measurement
    const char* ToString(HeadingMode myHeadingMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myHeadingMode)
        {
        case HeadingMode::Unknown:
            return abbreviated ? "\0" : "Unknown";
        case HeadingMode::Gyro:
            return abbreviated ? "G" : "Gyro";
        case HeadingMode::GPS:
            return abbreviated ? "N" : "GPS";
        case HeadingMode::Invalid:
            return "Invalid";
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

        if((strcmp(pinput, "Unknown" ) == 0)
           || (strcmp(pinput, "") == 0))
        {
            return HeadingMode::Unknown;
        }
        if((strcmp(pinput, "Gyro" ) == 0)
           || (strcmp(pinput, "G") == 0))
        {
            return HeadingMode::Gyro;
        }
        if((strcmp(pinput, "GPS" ) == 0)
           || (strcmp(pinput, "N") == 0))
        {
            return HeadingMode::GPS;
        }
        if((strcmp(pinput, "Invalid" ) == 0)
           )
        {
            return HeadingMode::Invalid;
        }
        return fallback;

    }

    // System Type
    const char* ToString(SystemType mySystemType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySystemType)
        {
        case SystemType::Unknown:
            return "Unknown";
        case SystemType::AVX:
            return "AVX";
        default:
            return nullptr;
        }
    }

    SystemType StringTo(const char* pinput, SystemType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return SystemType::Unknown;
        }
        if((strcmp(pinput, "AVX" ) == 0)
           )
        {
            return SystemType::AVX;
        }
        return fallback;

    }

    // NMEA0183 Standard Control Station Name.
    // Enum values are chosen to match the valid range for Control Station ID.
    const char* ToString(ControlStationName myControlStationName, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myControlStationName)
        {
        case ControlStationName::Bridge:
            return abbreviated ? "B" : "Bridge";
        case ControlStationName::PortWing:
            return abbreviated ? "P" : "Port Wing";
        case ControlStationName::StarboardWing:
            return abbreviated ? "S" : "Starboard Wing";
        case ControlStationName::EngineControlRoom:
            return abbreviated ? "C" : "Engine Control Room";
        case ControlStationName::EngineSide:
            return abbreviated ? "E" : "Engine Side";
        case ControlStationName::Wing:
            return abbreviated ? "W" : "Wing";
        case ControlStationName::None:
            return abbreviated ? "\0" : "None";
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

        if((strcmp(pinput, "Bridge" ) == 0)
           || (strcmp(pinput, "B") == 0))
        {
            return ControlStationName::Bridge;
        }
        if((strcmp(pinput, "Port Wing" ) == 0)
           || (strcmp(pinput, "P") == 0))
        {
            return ControlStationName::PortWing;
        }
        if((strcmp(pinput, "Starboard Wing" ) == 0)
           || (strcmp(pinput, "S") == 0))
        {
            return ControlStationName::StarboardWing;
        }
        if((strcmp(pinput, "Engine Control Room" ) == 0)
           || (strcmp(pinput, "C") == 0))
        {
            return ControlStationName::EngineControlRoom;
        }
        if((strcmp(pinput, "Engine Side" ) == 0)
           || (strcmp(pinput, "E") == 0))
        {
            return ControlStationName::EngineSide;
        }
        if((strcmp(pinput, "Wing" ) == 0)
           || (strcmp(pinput, "W") == 0))
        {
            return ControlStationName::Wing;
        }
        if((strcmp(pinput, "None" ) == 0)
           || (strcmp(pinput, "") == 0))
        {
            return ControlStationName::None;
        }
        return fallback;

    }

    // Shaft Speed Source
    const char* ToString(ShaftSpeedSource myShaftSpeedSource, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myShaftSpeedSource)
        {
        case ShaftSpeedSource::NotFitted:
            return "Not Fitted";
        case ShaftSpeedSource::Engine:
            return abbreviated ? "E" : "Engine";
        case ShaftSpeedSource::JetShaft:
            return abbreviated ? "S" : "Jet Shaft";
        default:
            return nullptr;
        }
    }

    ShaftSpeedSource StringTo(const char* pinput, ShaftSpeedSource fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Not Fitted" ) == 0)
           )
        {
            return ShaftSpeedSource::NotFitted;
        }
        if((strcmp(pinput, "Engine" ) == 0)
           || (strcmp(pinput, "E") == 0))
        {
            return ShaftSpeedSource::Engine;
        }
        if((strcmp(pinput, "Jet Shaft" ) == 0)
           || (strcmp(pinput, "S") == 0))
        {
            return ShaftSpeedSource::JetShaft;
        }
        return fallback;

    }

    // bool
    const char* ToString(TransducerSwitchState myTransducerSwitchState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTransducerSwitchState)
        {
        case TransducerSwitchState::Normal:
            return "Normal";
        case TransducerSwitchState::NotNormal:
            return "Not Normal";
        case TransducerSwitchState::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    TransducerSwitchState StringTo(const char* pinput, TransducerSwitchState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Normal" ) == 0)
           )
        {
            return TransducerSwitchState::Normal;
        }
        if((strcmp(pinput, "Not Normal" ) == 0)
           )
        {
            return TransducerSwitchState::NotNormal;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return TransducerSwitchState::Unknown;
        }
        return fallback;

    }

    // General Switch State
    const char* ToString(SwitchState mySwitchState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySwitchState)
        {
        case SwitchState::Off:
            return "Off";
        case SwitchState::On:
            return "On";
        case SwitchState::Unknown:
            return "Unknown";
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

        if((strcmp(pinput, "Off" ) == 0)
           )
        {
            return SwitchState::Off;
        }
        if((strcmp(pinput, "On" ) == 0)
           )
        {
            return SwitchState::On;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return SwitchState::Unknown;
        }
        return fallback;

    }

    // bool
    const char* ToString(ValidState myValidState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myValidState)
        {
        case ValidState::Unknown:
            return "Unknown";
        case ValidState::True:
            return abbreviated ? "A" : "True";
        case ValidState::False:
            return abbreviated ? "V" : "False";
        default:
            return nullptr;
        }
    }

    ValidState StringTo(const char* pinput, ValidState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return ValidState::Unknown;
        }
        if((strcmp(pinput, "True" ) == 0)
           || (strcmp(pinput, "A") == 0))
        {
            return ValidState::True;
        }
        if((strcmp(pinput, "False" ) == 0)
           || (strcmp(pinput, "V") == 0))
        {
            return ValidState::False;
        }
        return fallback;

    }

    // bool
    const char* ToString(RPMValidState myRPMValidState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myRPMValidState)
        {
        case RPMValidState::Unknown:
            return "Unknown";
        case RPMValidState::True:
            return abbreviated ? "R" : "True";
        case RPMValidState::False:
            return abbreviated ? "V" : "False";
        default:
            return nullptr;
        }
    }

    RPMValidState StringTo(const char* pinput, RPMValidState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return RPMValidState::Unknown;
        }
        if((strcmp(pinput, "True" ) == 0)
           || (strcmp(pinput, "R") == 0))
        {
            return RPMValidState::True;
        }
        if((strcmp(pinput, "False" ) == 0)
           || (strcmp(pinput, "V") == 0))
        {
            return RPMValidState::False;
        }
        return fallback;

    }

    // bool
    const char* ToString(PercentageValidState myPercentageValidState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPercentageValidState)
        {
        case PercentageValidState::Unknown:
            return "Unknown";
        case PercentageValidState::True:
            return abbreviated ? "P" : "True";
        case PercentageValidState::False:
            return abbreviated ? "V" : "False";
        default:
            return nullptr;
        }
    }

    PercentageValidState StringTo(const char* pinput, PercentageValidState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return PercentageValidState::Unknown;
        }
        if((strcmp(pinput, "True" ) == 0)
           || (strcmp(pinput, "P") == 0))
        {
            return PercentageValidState::True;
        }
        if((strcmp(pinput, "False" ) == 0)
           || (strcmp(pinput, "V") == 0))
        {
            return PercentageValidState::False;
        }
        return fallback;

    }

    // Cardinal Direction
    const char* ToString(CardinalDirection myCardinalDirection, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myCardinalDirection)
        {
        case CardinalDirection::Unknown:
            return "Unknown";
        case CardinalDirection::North:
            return abbreviated ? "N" : "North";
        case CardinalDirection::South:
            return abbreviated ? "S" : "South";
        case CardinalDirection::East:
            return abbreviated ? "E" : "East";
        case CardinalDirection::West:
            return abbreviated ? "W" : "West";
        default:
            return nullptr;
        }
    }

    CardinalDirection StringTo(const char* pinput, CardinalDirection fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return CardinalDirection::Unknown;
        }
        if((strcmp(pinput, "North" ) == 0)
           || (strcmp(pinput, "N") == 0))
        {
            return CardinalDirection::North;
        }
        if((strcmp(pinput, "South" ) == 0)
           || (strcmp(pinput, "S") == 0))
        {
            return CardinalDirection::South;
        }
        if((strcmp(pinput, "East" ) == 0)
           || (strcmp(pinput, "E") == 0))
        {
            return CardinalDirection::East;
        }
        if((strcmp(pinput, "West" ) == 0)
           || (strcmp(pinput, "W") == 0))
        {
            return CardinalDirection::West;
        }
        return fallback;

    }

    // Satellite Mode
    const char* ToString(SatelliteMode mySatelliteMode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(mySatelliteMode)
        {
        case SatelliteMode::Unknown:
            return "Unknown";
        case SatelliteMode::NotUsed:
            return abbreviated ? "\0" : "Not Used";
        case SatelliteMode::NoFix:
            return abbreviated ? "N" : "No Fix";
        case SatelliteMode::Autonomous:
            return abbreviated ? "A" : "Autonomous";
        case SatelliteMode::Differential:
            return abbreviated ? "D" : "Differential";
        case SatelliteMode::Precise:
            return abbreviated ? "P" : "Precise";
        case SatelliteMode::RTK:
            return abbreviated ? "R" : "RTK";
        case SatelliteMode::FloatRTK:
            return abbreviated ? "F" : "Float RTK";
        case SatelliteMode::Estimated:
            return abbreviated ? "E" : "Estimated";
        case SatelliteMode::ManualInput:
            return abbreviated ? "M" : "Manual Input";
        case SatelliteMode::Simulator:
            return abbreviated ? "S" : "Simulator";
        default:
            return nullptr;
        }
    }

    SatelliteMode StringTo(const char* pinput, SatelliteMode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return SatelliteMode::Unknown;
        }
        if((strcmp(pinput, "Not Used" ) == 0)
           || (strcmp(pinput, "") == 0))
        {
            return SatelliteMode::NotUsed;
        }
        if((strcmp(pinput, "No Fix" ) == 0)
           || (strcmp(pinput, "N") == 0))
        {
            return SatelliteMode::NoFix;
        }
        if((strcmp(pinput, "Autonomous" ) == 0)
           || (strcmp(pinput, "A") == 0))
        {
            return SatelliteMode::Autonomous;
        }
        if((strcmp(pinput, "Differential" ) == 0)
           || (strcmp(pinput, "D") == 0))
        {
            return SatelliteMode::Differential;
        }
        if((strcmp(pinput, "Precise" ) == 0)
           || (strcmp(pinput, "P") == 0))
        {
            return SatelliteMode::Precise;
        }
        if((strcmp(pinput, "RTK" ) == 0)
           || (strcmp(pinput, "R") == 0))
        {
            return SatelliteMode::RTK;
        }
        if((strcmp(pinput, "Float RTK" ) == 0)
           || (strcmp(pinput, "F") == 0))
        {
            return SatelliteMode::FloatRTK;
        }
        if((strcmp(pinput, "Estimated" ) == 0)
           || (strcmp(pinput, "E") == 0))
        {
            return SatelliteMode::Estimated;
        }
        if((strcmp(pinput, "Manual Input" ) == 0)
           || (strcmp(pinput, "M") == 0))
        {
            return SatelliteMode::ManualInput;
        }
        if((strcmp(pinput, "Simulator" ) == 0)
           || (strcmp(pinput, "S") == 0))
        {
            return SatelliteMode::Simulator;
        }
        return fallback;

    }

    // Navigational Status
    const char* ToString(NavigationalStatus myNavigationalStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myNavigationalStatus)
        {
        case NavigationalStatus::Unknown:
            return "Unknown";
        case NavigationalStatus::Safe:
            return abbreviated ? "S" : "Safe";
        case NavigationalStatus::Caution:
            return abbreviated ? "C" : "Caution";
        case NavigationalStatus::Unsafe:
            return abbreviated ? "U" : "Unsafe";
        case NavigationalStatus::NotValidForNavigation:
            return abbreviated ? "V" : "Not Valid For Navigation";
        default:
            return nullptr;
        }
    }

    NavigationalStatus StringTo(const char* pinput, NavigationalStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return NavigationalStatus::Unknown;
        }
        if((strcmp(pinput, "Safe" ) == 0)
           || (strcmp(pinput, "S") == 0))
        {
            return NavigationalStatus::Safe;
        }
        if((strcmp(pinput, "Caution" ) == 0)
           || (strcmp(pinput, "C") == 0))
        {
            return NavigationalStatus::Caution;
        }
        if((strcmp(pinput, "Unsafe" ) == 0)
           || (strcmp(pinput, "U") == 0))
        {
            return NavigationalStatus::Unsafe;
        }
        if((strcmp(pinput, "Not Valid For Navigation" ) == 0)
           || (strcmp(pinput, "V") == 0))
        {
            return NavigationalStatus::NotValidForNavigation;
        }
        return fallback;

    }

    const char* ToString(GPSQuality myGPSQuality, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGPSQuality)
        {
        case GPSQuality::NoGPS:
            return "No GPS";
        case GPSQuality::GPSFix:
            return "GPS Fix";
        case GPSQuality::DGPSFix:
            return "DGPS Fix";
        case GPSQuality::PreciseGPS:
            return "Precise GPS";
        case GPSQuality::RTKFixedInteger:
            return "RTK Fixed Integer";
        case GPSQuality::RTKFloat:
            return "RTK Float";
        case GPSQuality::Error:
            return "Error";
        case GPSQuality::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    GPSQuality StringTo(const char* pinput, GPSQuality fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No GPS" ) == 0)
           )
        {
            return GPSQuality::NoGPS;
        }
        if((strcmp(pinput, "GPS Fix" ) == 0)
           )
        {
            return GPSQuality::GPSFix;
        }
        if((strcmp(pinput, "DGPS Fix" ) == 0)
           )
        {
            return GPSQuality::DGPSFix;
        }
        if((strcmp(pinput, "Precise GPS" ) == 0)
           )
        {
            return GPSQuality::PreciseGPS;
        }
        if((strcmp(pinput, "RTK Fixed Integer" ) == 0)
           )
        {
            return GPSQuality::RTKFixedInteger;
        }
        if((strcmp(pinput, "RTK Float" ) == 0)
           )
        {
            return GPSQuality::RTKFloat;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return GPSQuality::Error;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return GPSQuality::Unknown;
        }
        return fallback;

    }

    const char* ToString(GearboxState myGearboxState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGearboxState)
        {
        case GearboxState::Drive:
            return "Drive";
        case GearboxState::Neutral:
            return "Neutral";
        case GearboxState::Backflush:
            return "Backflush";
        case GearboxState::DriveAuto:
            return "Drive Auto";
        case GearboxState::NeutralAuto:
            return "Neutral Auto";
        case GearboxState::Unknown:
            return "Unknown";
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

        if((strcmp(pinput, "Drive" ) == 0)
           )
        {
            return GearboxState::Drive;
        }
        if((strcmp(pinput, "Neutral" ) == 0)
           )
        {
            return GearboxState::Neutral;
        }
        if((strcmp(pinput, "Backflush" ) == 0)
           )
        {
            return GearboxState::Backflush;
        }
        if((strcmp(pinput, "Drive Auto" ) == 0)
           )
        {
            return GearboxState::DriveAuto;
        }
        if((strcmp(pinput, "Neutral Auto" ) == 0)
           )
        {
            return GearboxState::NeutralAuto;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return GearboxState::Unknown;
        }
        return fallback;

    }

    const char* ToString(GearboxRatio myGearboxRatio, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGearboxRatio)
        {
        case GearboxRatio::LowRatio:
            return "Low Ratio";
        case GearboxRatio::HighRatio:
            return "High Ratio";
        case GearboxRatio::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    GearboxRatio StringTo(const char* pinput, GearboxRatio fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Low Ratio" ) == 0)
           )
        {
            return GearboxRatio::LowRatio;
        }
        if((strcmp(pinput, "High Ratio" ) == 0)
           )
        {
            return GearboxRatio::HighRatio;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return GearboxRatio::Unknown;
        }
        return fallback;

    }

    // JETfighter State of a single Propulsion-Line.
    const char* ToString(JETfighterState myJETfighterState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myJETfighterState)
        {
        case JETfighterState::Inactive:
            return "Inactive";
        case JETfighterState::Priming:
            return "Priming";
        case JETfighterState::Active:
            return "Active";
        case JETfighterState::PumpStationMode:
            return "Pump Station Mode";
        case JETfighterState::Unknown:
            return "Unknown";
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

        if((strcmp(pinput, "Inactive" ) == 0)
           )
        {
            return JETfighterState::Inactive;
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
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return JETfighterState::Unknown;
        }
        return fallback;

    }


    // Other stuff

    //****************JET ID******************

    const char* JetID::ToString(JetID myJetID)
    {
        switch(myJetID.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************FAULT FLAGS******************

    // This is a Type rather than an Enum as it is not an enumeration of FlagIDs,
    // but rather the result of the union of all present Fault Flag IDs ( 1 lsh 0 ) | ... | (1 lsh 32 ).
    // There are no special values defined as all combinations are Valid and InRange.
    // Note that this is uint32_t as a full-range uint64_t is not supported by all code-gens
    const char* FaultFlags::ToString(FaultFlags myFaultFlags)
    {
        // Fault Flags does not have any special values
        (void)myFaultFlags;
        return nullptr;
    }

    //****************DEPRECATED NOTIFICATION ID******************

    // The Identity Number of a Notification. The actual ID definition is defined
    // in the specific system type. e.g. AVX3 notification ID definition is in AVX3Types.
    const char* DEPRECATEDNotificationID::ToString(DEPRECATEDNotificationID myDEPRECATEDNotificationID)
    {
        switch(myDEPRECATEDNotificationID.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************NOTIFICATION ID******************

    // The Identity Number of a Notification. The actual ID definition is defined
    // in the specific system type. e.g. AVX3 notification ID definition is in AVX3Types.
    const char* NotificationID::ToString(NotificationID myNotificationID)
    {
        switch(myNotificationID.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************UNIT TYPE******************

    // Associates a Unit Type name with an ID for the AVX3 Product Family.
    const char* UnitType::ToString(UnitType myUnitType)
    {
        switch(myUnitType.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    //****************RPM, BIPOLAR******************

    // Revolutions Per Minute from 0 to 8100 with single resolution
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

    //****************PERCENTAGE, BIPOLAR******************

    // Percentage from -100 to 100 % with 5-milli-% resolution. Replaces, yet is bit compatible with, the now deprecated Demand, Bipolar type.
    const char* PercentageBipolar::ToString(PercentageBipolar myPercentageBipolar)
    {
        switch(myPercentageBipolar.BaseValue())
        {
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
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************CONTROL STATION ID******************

    // Control Station Identifier within the Vessel (maximum of 6 Control Stations per Vessel)
    const char* ControlStationID::ToString(ControlStationID myControlStationID)
    {
        switch(myControlStationID.BaseValue())
        {
        case Values::None:
            return "None";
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

    //****************ANGLE DEGREES, BIPOLAR, HIGH, LONGISH******************

    // Angle from -360.0 to 360.0 degrees with 0.01 degree resolution
    const char* AngleDegreesBipolarHighLongish::ToString(AngleDegreesBipolarHighLongish myAngleDegreesBipolarHighLongish)
    {
        switch(myAngleDegreesBipolarHighLongish.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************ANGLE DEGREES, BIPOLAR, SUPER HIGH, LONGISH******************

    // Angle from -40000.0 to 40000.0 degrees with 0.1 degree resolution
    const char* AngleDegreesBipolarSuperHighLongish::ToString(AngleDegreesBipolarSuperHighLongish myAngleDegreesBipolarSuperHighLongish)
    {
        switch(myAngleDegreesBipolarSuperHighLongish.BaseValue())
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

    // Velocity from -65.50 m/s to 65.50 m/s with 0.002 m/s resolution.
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

    //****************GUID28******************

    const char* GUID28::ToString(GUID28 myGUID28)
    {
        switch(myGUID28.BaseValue())
        {
        case Values::None:
            return "None";
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************KEY32******************

    const char* Key32::ToString(Key32 myKey32)
    {
        switch(myKey32.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************NODE NUMBER******************

    const char* NodeNumber::ToString(NodeNumber myNodeNumber)
    {
        switch(myNodeNumber.BaseValue())
        {
        case Values::Error:
            return "Error";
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

    //****************SPEED, KNOTS******************

    // Speed from 0 to 655 knots with 0.01 knot resolution
    const char* SpeedKnots::ToString(SpeedKnots mySpeedKnots)
    {
        switch(mySpeedKnots.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SPEED******************

    // Speed from 0 to 655 meters per second with 0.01 m/s resolution
    const char* Speed::ToString(Speed mySpeed)
    {
        switch(mySpeed.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }

    //****************SPEED, KPH******************

    // Speed from 0 to 655 km per hour with 0.01 km/hr resolution
    const char* SpeedKPH::ToString(SpeedKPH mySpeedKPH)
    {
        switch(mySpeedKPH.BaseValue())
        {
        case Values::Error:
            return "Error";
        case Values::NotFitted:
            return "Not Fitted";
        default:
            return nullptr;
        }
    }


    bool operator==(const FaultFlagsLong& a, const FaultFlagsLong& b)
    {
        return ( a.First32Flags == b.First32Flags ) && ( a.Second32Flags == b.Second32Flags ) && ( a.First32ExtendedFlags == b.First32ExtendedFlags ) && ( a.Second32ExtendedFlags == b.Second32ExtendedFlags );
    }
    bool operator!=(const FaultFlagsLong& a, const FaultFlagsLong& b)
    {
        return !(a==b);
    }

    bool operator==(const TimeInDay& a, const TimeInDay& b)
    {
        return ( a.Hour == b.Hour ) && ( a.Minute == b.Minute ) && ( a.Second == b.Second ) && ( a.CentiSeconds == b.CentiSeconds );
    }
    bool operator!=(const TimeInDay& a, const TimeInDay& b)
    {
        return !(a==b);
    }

    bool operator==(const SatellitesModeIndicator& a, const SatellitesModeIndicator& b)
    {
        return ( a.GPS == b.GPS ) && ( a.GLONASS == b.GLONASS ) && ( a.Other == b.Other );
    }
    bool operator!=(const SatellitesModeIndicator& a, const SatellitesModeIndicator& b)
    {
        return !(a==b);
    }

    bool operator==(const Date& a, const Date& b)
    {
        return ( a.Day == b.Day ) && ( a.Month == b.Month ) && ( a.Year == b.Year );
    }
    bool operator!=(const Date& a, const Date& b)
    {
        return !(a==b);
    }


}
