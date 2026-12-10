/// Protocol level NMEA2000Types formats definition, version 2.101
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
#include "NMEA2000Types/Types.h"

// Defines & Macros

// Types

// External data

// Local data

// Constant data

// Global data

// Macros

// External functions

// Local functions

namespace HamJet::Types::NMEA2000Types {

    // Enums

    // DD002: DF52 Bit field
    const char* ToString(GenericStatusPair myGenericStatusPair, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGenericStatusPair)
        {
        case GenericStatusPair::No:
            return "No";
        case GenericStatusPair::Yes:
            return "Yes";
        case GenericStatusPair::Error:
            return "Error";
        case GenericStatusPair::Unknown:
            return "Unknown";
        default:
            return nullptr;
        }
    }

    GenericStatusPair StringTo(const char* pinput, GenericStatusPair fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No" ) == 0)
           )
        {
            return GenericStatusPair::No;
        }
        if((strcmp(pinput, "Yes" ) == 0)
           )
        {
            return GenericStatusPair::Yes;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return GenericStatusPair::Error;
        }
        if((strcmp(pinput, "Unknown" ) == 0)
           )
        {
            return GenericStatusPair::Unknown;
        }
        return fallback;

    }

    // DD025: DF52 Bit field
    const char* ToString(ModeData myModeData, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myModeData)
        {
        case ModeData::AutonomousMode:
            return "Autonomous Mode";
        case ModeData::DifferentialEnhancedMode:
            return "Differential, Enhanced Mode";
        case ModeData::EstimatedMode:
            return "Estimated Mode";
        case ModeData::SimulatorMode:
            return "Simulator Mode";
        case ModeData::ManualMode:
            return "Manual Mode";
        case ModeData::Error:
            return "Error";
        case ModeData::DataNotAvailable:
            return "Data Not Available";
        default:
            return nullptr;
        }
    }

    ModeData StringTo(const char* pinput, ModeData fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Autonomous Mode" ) == 0)
           )
        {
            return ModeData::AutonomousMode;
        }
        if((strcmp(pinput, "Differential, Enhanced Mode" ) == 0)
           )
        {
            return ModeData::DifferentialEnhancedMode;
        }
        if((strcmp(pinput, "Estimated Mode" ) == 0)
           )
        {
            return ModeData::EstimatedMode;
        }
        if((strcmp(pinput, "Simulator Mode" ) == 0)
           )
        {
            return ModeData::SimulatorMode;
        }
        if((strcmp(pinput, "Manual Mode" ) == 0)
           )
        {
            return ModeData::ManualMode;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ModeData::Error;
        }
        if((strcmp(pinput, "Data Not Available" ) == 0)
           )
        {
            return ModeData::DataNotAvailable;
        }
        return fallback;

    }

    // DD037: DF52 Bit field
    const char* ToString(ErrorCodesAcknowledgement myErrorCodesAcknowledgement, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myErrorCodesAcknowledgement)
        {
        case ErrorCodesAcknowledgement::NoErrorAckOK:
            return "No Error Ack OK";
        case ErrorCodesAcknowledgement::NotSupported:
            return "Not Supported";
        case ErrorCodesAcknowledgement::CurrentlyUnavailable:
            return "Currently Unavailable";
        case ErrorCodesAcknowledgement::AccessDenied:
            return "Access Denied";
        case ErrorCodesAcknowledgement::RequestOrCommandNotSupported:
            return "Request Or Command Not Supported";
        case ErrorCodesAcknowledgement::HJErrorInvalidParameter:
            return "HJ Error Invalid Parameter";
        case ErrorCodesAcknowledgement::HJErrorIncompleteParameters:
            return "HJ Error Incomplete Parameters";
        case ErrorCodesAcknowledgement::HJErrorUnknown:
            return "HJ Error Unknown";
        default:
            return nullptr;
        }
    }

    ErrorCodesAcknowledgement StringTo(const char* pinput, ErrorCodesAcknowledgement fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Error Ack OK" ) == 0)
           )
        {
            return ErrorCodesAcknowledgement::NoErrorAckOK;
        }
        if((strcmp(pinput, "Not Supported" ) == 0)
           )
        {
            return ErrorCodesAcknowledgement::NotSupported;
        }
        if((strcmp(pinput, "Currently Unavailable" ) == 0)
           )
        {
            return ErrorCodesAcknowledgement::CurrentlyUnavailable;
        }
        if((strcmp(pinput, "Access Denied" ) == 0)
           )
        {
            return ErrorCodesAcknowledgement::AccessDenied;
        }
        if((strcmp(pinput, "Request Or Command Not Supported" ) == 0)
           )
        {
            return ErrorCodesAcknowledgement::RequestOrCommandNotSupported;
        }
        if((strcmp(pinput, "HJ Error Invalid Parameter" ) == 0)
           )
        {
            return ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
        if((strcmp(pinput, "HJ Error Incomplete Parameters" ) == 0)
           )
        {
            return ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
        }
        if((strcmp(pinput, "HJ Error Unknown" ) == 0)
           )
        {
            return ErrorCodesAcknowledgement::HJErrorUnknown;
        }
        return fallback;

    }

    // DD058: DF52 Bit field
    const char* ToString(ModeGNSS myModeGNSS, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myModeGNSS)
        {
        case ModeGNSS::_1D:
            return "1D";
        case ModeGNSS::_2D:
            return "2D";
        case ModeGNSS::_3D:
            return "3D";
        case ModeGNSS::Auto:
            return "Auto";
        case ModeGNSS::Reserved0:
            return "Reserved0";
        case ModeGNSS::Reserved1:
            return "Reserved1";
        case ModeGNSS::Error:
            return "Error";
        case ModeGNSS::Null:
            return "Null";
        default:
            return nullptr;
        }
    }

    ModeGNSS StringTo(const char* pinput, ModeGNSS fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "1D" ) == 0)
           )
        {
            return ModeGNSS::_1D;
        }
        if((strcmp(pinput, "2D" ) == 0)
           )
        {
            return ModeGNSS::_2D;
        }
        if((strcmp(pinput, "3D" ) == 0)
           )
        {
            return ModeGNSS::_3D;
        }
        if((strcmp(pinput, "Auto" ) == 0)
           )
        {
            return ModeGNSS::Auto;
        }
        if((strcmp(pinput, "Reserved0" ) == 0)
           )
        {
            return ModeGNSS::Reserved0;
        }
        if((strcmp(pinput, "Reserved1" ) == 0)
           )
        {
            return ModeGNSS::Reserved1;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return ModeGNSS::Error;
        }
        if((strcmp(pinput, "Null" ) == 0)
           )
        {
            return ModeGNSS::Null;
        }
        return fallback;

    }

    // DD066: DF52 Bit field
    const char* ToString(TimeSource myTimeSource, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTimeSource)
        {
        case TimeSource::GPS:
            return "GPS";
        case TimeSource::GLONASS:
            return "GLONASS";
        case TimeSource::WWVorequivalentRadioStationTimeSync:
            return "WWV or equivalent Radio Station Time Sync";
        case TimeSource::LocalCesiumClock:
            return "Local Cesium Clock";
        case TimeSource::LocalRubidiumClock:
            return "Local Rubidium Clock";
        case TimeSource::LocalCrystalClock:
            return "Local Crystal Clock";
        case TimeSource::Null:
            return "Null";
        default:
            return nullptr;
        }
    }

    TimeSource StringTo(const char* pinput, TimeSource fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "GPS" ) == 0)
           )
        {
            return TimeSource::GPS;
        }
        if((strcmp(pinput, "GLONASS" ) == 0)
           )
        {
            return TimeSource::GLONASS;
        }
        if((strcmp(pinput, "WWV or equivalent Radio Station Time Sync" ) == 0)
           )
        {
            return TimeSource::WWVorequivalentRadioStationTimeSync;
        }
        if((strcmp(pinput, "Local Cesium Clock" ) == 0)
           )
        {
            return TimeSource::LocalCesiumClock;
        }
        if((strcmp(pinput, "Local Rubidium Clock" ) == 0)
           )
        {
            return TimeSource::LocalRubidiumClock;
        }
        if((strcmp(pinput, "Local Crystal Clock" ) == 0)
           )
        {
            return TimeSource::LocalCrystalClock;
        }
        if((strcmp(pinput, "Null" ) == 0)
           )
        {
            return TimeSource::Null;
        }
        return fallback;

    }

    // DD067: DF52 Bit field
    // Values 9-13 are Reserved.
    // Precise GNSS means no deliberate degradation (such as SA) and higher resolution code (P-code),
    // and 2 frequencies are used to correct atmospheric delays.
    const char* ToString(QualityGNSS myQualityGNSS, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myQualityGNSS)
        {
        case QualityGNSS::NoGPS:
            return "No GPS";
        case QualityGNSS::GNSSFix:
            return "GNSS Fix";
        case QualityGNSS::DGNSSFix:
            return "DGNSS Fix";
        case QualityGNSS::PreciseGNSS:
            return "Precise GNSS";
        case QualityGNSS::RTKFixedInteger:
            return "RTK Fixed Integer";
        case QualityGNSS::RTKFloat:
            return "RTK Float";
        case QualityGNSS::EstimatedDRMode:
            return "Estimated DR Mode";
        case QualityGNSS::ManualInput:
            return "Manual Input";
        case QualityGNSS::SimulateMode:
            return "Simulate Mode";
        case QualityGNSS::Error:
            return "Error";
        case QualityGNSS::Null:
            return "Null";
        default:
            return nullptr;
        }
    }

    QualityGNSS StringTo(const char* pinput, QualityGNSS fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No GPS" ) == 0)
           )
        {
            return QualityGNSS::NoGPS;
        }
        if((strcmp(pinput, "GNSS Fix" ) == 0)
           )
        {
            return QualityGNSS::GNSSFix;
        }
        if((strcmp(pinput, "DGNSS Fix" ) == 0)
           )
        {
            return QualityGNSS::DGNSSFix;
        }
        if((strcmp(pinput, "Precise GNSS" ) == 0)
           )
        {
            return QualityGNSS::PreciseGNSS;
        }
        if((strcmp(pinput, "RTK Fixed Integer" ) == 0)
           )
        {
            return QualityGNSS::RTKFixedInteger;
        }
        if((strcmp(pinput, "RTK Float" ) == 0)
           )
        {
            return QualityGNSS::RTKFloat;
        }
        if((strcmp(pinput, "Estimated DR Mode" ) == 0)
           )
        {
            return QualityGNSS::EstimatedDRMode;
        }
        if((strcmp(pinput, "Manual Input" ) == 0)
           )
        {
            return QualityGNSS::ManualInput;
        }
        if((strcmp(pinput, "Simulate Mode" ) == 0)
           )
        {
            return QualityGNSS::SimulateMode;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return QualityGNSS::Error;
        }
        if((strcmp(pinput, "Null" ) == 0)
           )
        {
            return QualityGNSS::Null;
        }
        return fallback;

    }

    // DD117: DF52 Bit field
    const char* ToString(DirectionReference myDirectionReference, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDirectionReference)
        {
        case DirectionReference::TrueNorth:
            return "True North";
        case DirectionReference::Magnetic:
            return "Magnetic";
        case DirectionReference::Error:
            return "Error";
        case DirectionReference::Null:
            return "Null";
        default:
            return nullptr;
        }
    }

    DirectionReference StringTo(const char* pinput, DirectionReference fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "True North" ) == 0)
           )
        {
            return DirectionReference::TrueNorth;
        }
        if((strcmp(pinput, "Magnetic" ) == 0)
           )
        {
            return DirectionReference::Magnetic;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return DirectionReference::Error;
        }
        if((strcmp(pinput, "Null" ) == 0)
           )
        {
            return DirectionReference::Null;
        }
        return fallback;

    }

    // DD119: DF52 Bit field
    const char* ToString(CalculationType myCalculationType, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myCalculationType)
        {
        case CalculationType::GreatCircleCalculations:
            return "Great Circle Calculations";
        case CalculationType::RhumbLineCalculations:
            return "Rhumb Line Calculations";
        case CalculationType::Error:
            return "Error";
        case CalculationType::Null:
            return "Null";
        default:
            return nullptr;
        }
    }

    CalculationType StringTo(const char* pinput, CalculationType fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Great Circle Calculations" ) == 0)
           )
        {
            return CalculationType::GreatCircleCalculations;
        }
        if((strcmp(pinput, "Rhumb Line Calculations" ) == 0)
           )
        {
            return CalculationType::RhumbLineCalculations;
        }
        if((strcmp(pinput, "Error" ) == 0)
           )
        {
            return CalculationType::Error;
        }
        if((strcmp(pinput, "Null" ) == 0)
           )
        {
            return CalculationType::Null;
        }
        return fallback;

    }

    // DD139: DF52 Bit field
    const char* ToString(ErrorCodesTransmitIntervalAcknowledgement myErrorCodesTransmitIntervalAcknowledgement, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myErrorCodesTransmitIntervalAcknowledgement)
        {
        case ErrorCodesTransmitIntervalAcknowledgement::NoErrorAckOK:
            return "No Error Ack OK";
        case ErrorCodesTransmitIntervalAcknowledgement::NotSupported:
            return "Not Supported";
        case ErrorCodesTransmitIntervalAcknowledgement::IntervalTooSmall:
            return "Interval Too Small";
        case ErrorCodesTransmitIntervalAcknowledgement::AccessDenied:
            return "Access Denied";
        case ErrorCodesTransmitIntervalAcknowledgement::RequestOrCommandNotSupported:
            return "Request Or Command Not Supported";
        default:
            return nullptr;
        }
    }

    ErrorCodesTransmitIntervalAcknowledgement StringTo(const char* pinput, ErrorCodesTransmitIntervalAcknowledgement fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Error Ack OK" ) == 0)
           )
        {
            return ErrorCodesTransmitIntervalAcknowledgement::NoErrorAckOK;
        }
        if((strcmp(pinput, "Not Supported" ) == 0)
           )
        {
            return ErrorCodesTransmitIntervalAcknowledgement::NotSupported;
        }
        if((strcmp(pinput, "Interval Too Small" ) == 0)
           )
        {
            return ErrorCodesTransmitIntervalAcknowledgement::IntervalTooSmall;
        }
        if((strcmp(pinput, "Access Denied" ) == 0)
           )
        {
            return ErrorCodesTransmitIntervalAcknowledgement::AccessDenied;
        }
        if((strcmp(pinput, "Request Or Command Not Supported" ) == 0)
           )
        {
            return ErrorCodesTransmitIntervalAcknowledgement::RequestOrCommandNotSupported;
        }
        return fallback;

    }

    // DD141: DF52 Bit field
    const char* ToString(ErrorCodesCommandAcknowledgement myErrorCodesCommandAcknowledgement, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myErrorCodesCommandAcknowledgement)
        {
        case ErrorCodesCommandAcknowledgement::NoErrorAckOK:
            return "No Error Ack OK";
        case ErrorCodesCommandAcknowledgement::InvalidField:
            return "Invalid Field";
        case ErrorCodesCommandAcknowledgement::CurrentlyUnavailable:
            return "Currently Unavailable";
        case ErrorCodesCommandAcknowledgement::OutOfRange:
            return "Out Of Range";
        case ErrorCodesCommandAcknowledgement::AccessDenied:
            return "Access Denied";
        case ErrorCodesCommandAcknowledgement::RequestOrCommandNotSupported:
            return "Request Or Command Not Supported";
        case ErrorCodesCommandAcknowledgement::ReadOrWriteNotSupported:
            return "Read Or Write Not Supported";
        case ErrorCodesCommandAcknowledgement::HJErrorUnknown:
            return "HJ Error Unknown";
        default:
            return nullptr;
        }
    }

    ErrorCodesCommandAcknowledgement StringTo(const char* pinput, ErrorCodesCommandAcknowledgement fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Error Ack OK" ) == 0)
           )
        {
            return ErrorCodesCommandAcknowledgement::NoErrorAckOK;
        }
        if((strcmp(pinput, "Invalid Field" ) == 0)
           )
        {
            return ErrorCodesCommandAcknowledgement::InvalidField;
        }
        if((strcmp(pinput, "Currently Unavailable" ) == 0)
           )
        {
            return ErrorCodesCommandAcknowledgement::CurrentlyUnavailable;
        }
        if((strcmp(pinput, "Out Of Range" ) == 0)
           )
        {
            return ErrorCodesCommandAcknowledgement::OutOfRange;
        }
        if((strcmp(pinput, "Access Denied" ) == 0)
           )
        {
            return ErrorCodesCommandAcknowledgement::AccessDenied;
        }
        if((strcmp(pinput, "Request Or Command Not Supported" ) == 0)
           )
        {
            return ErrorCodesCommandAcknowledgement::RequestOrCommandNotSupported;
        }
        if((strcmp(pinput, "Read Or Write Not Supported" ) == 0)
           )
        {
            return ErrorCodesCommandAcknowledgement::ReadOrWriteNotSupported;
        }
        if((strcmp(pinput, "HJ Error Unknown" ) == 0)
           )
        {
            return ErrorCodesCommandAcknowledgement::HJErrorUnknown;
        }
        return fallback;

    }

    // DD144: DF53 Integer, 8 bit unsigned
    const char* ToString(GroupFunction myGroupFunction, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGroupFunction)
        {
        case GroupFunction::RequestMessage:
            return "Request Message";
        case GroupFunction::CommandMessage:
            return "Command Message";
        case GroupFunction::AcknowledgeMessage:
            return "Acknowledge Message";
        case GroupFunction::ReadFields:
            return "Read Fields";
        case GroupFunction::ReadFieldsReply:
            return "Read Fields Reply";
        case GroupFunction::WriteFields:
            return "Write Fields";
        case GroupFunction::WriteFieldsReply:
            return "Write Fields Reply";
        default:
            return nullptr;
        }
    }

    GroupFunction StringTo(const char* pinput, GroupFunction fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Request Message" ) == 0)
           )
        {
            return GroupFunction::RequestMessage;
        }
        if((strcmp(pinput, "Command Message" ) == 0)
           )
        {
            return GroupFunction::CommandMessage;
        }
        if((strcmp(pinput, "Acknowledge Message" ) == 0)
           )
        {
            return GroupFunction::AcknowledgeMessage;
        }
        if((strcmp(pinput, "Read Fields" ) == 0)
           )
        {
            return GroupFunction::ReadFields;
        }
        if((strcmp(pinput, "Read Fields Reply" ) == 0)
           )
        {
            return GroupFunction::ReadFieldsReply;
        }
        if((strcmp(pinput, "Write Fields" ) == 0)
           )
        {
            return GroupFunction::WriteFields;
        }
        if((strcmp(pinput, "Write Fields Reply" ) == 0)
           )
        {
            return GroupFunction::WriteFieldsReply;
        }
        return fallback;

    }

    // DD182: DF52 Bit field
    const char* ToString(PrioritySet myPrioritySet, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myPrioritySet)
        {
        case PrioritySet::DoNotChangePriority:
            return "Do Not Change Priority";
        case PrioritySet::ReturnPriorityToDefault:
            return "Return Priority To Default";
        default:
            return nullptr;
        }
    }

    PrioritySet StringTo(const char* pinput, PrioritySet fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Do Not Change Priority" ) == 0)
           )
        {
            return PrioritySet::DoNotChangePriority;
        }
        if((strcmp(pinput, "Return Priority To Default" ) == 0)
           )
        {
            return PrioritySet::ReturnPriorityToDefault;
        }
        return fallback;

    }

    // DD207: DF52 Bit field
    // Values 5-15 are reserved for future combinations.
    const char* ToString(TypeOfSystem myTypeOfSystem, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTypeOfSystem)
        {
        case TypeOfSystem::GPS:
            return "GPS";
        case TypeOfSystem::GLONASS:
            return "GLONASS";
        case TypeOfSystem::GPSandGLONASS:
            return "GPS and GLONASS";
        case TypeOfSystem::GPSandSBASWAAS:
            return "GPS and SBAS (WAAS)";
        case TypeOfSystem::GPSandSBASandGLONASS:
            return "GPS and SBAS and GLONASS";
        default:
            return nullptr;
        }
    }

    TypeOfSystem StringTo(const char* pinput, TypeOfSystem fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "GPS" ) == 0)
           )
        {
            return TypeOfSystem::GPS;
        }
        if((strcmp(pinput, "GLONASS" ) == 0)
           )
        {
            return TypeOfSystem::GLONASS;
        }
        if((strcmp(pinput, "GPS and GLONASS" ) == 0)
           )
        {
            return TypeOfSystem::GPSandGLONASS;
        }
        if((strcmp(pinput, "GPS and SBAS (WAAS)" ) == 0)
           )
        {
            return TypeOfSystem::GPSandSBASWAAS;
        }
        if((strcmp(pinput, "GPS and SBAS and GLONASS" ) == 0)
           )
        {
            return TypeOfSystem::GPSandSBASandGLONASS;
        }
        return fallback;

    }

    // DD209: DF52 Bit field
    // No Integrity Checking means the receiver does not have this capability
    const char* ToString(GNSSIntegrity myGNSSIntegrity, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myGNSSIntegrity)
        {
        case GNSSIntegrity::NoIntegrityChecking:
            return "No Integrity Checking";
        case GNSSIntegrity::Safe:
            return "Safe";
        case GNSSIntegrity::Caution:
            return "Caution";
        case GNSSIntegrity::Unsafe:
            return "Unsafe";
        default:
            return nullptr;
        }
    }

    GNSSIntegrity StringTo(const char* pinput, GNSSIntegrity fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "No Integrity Checking" ) == 0)
           )
        {
            return GNSSIntegrity::NoIntegrityChecking;
        }
        if((strcmp(pinput, "Safe" ) == 0)
           )
        {
            return GNSSIntegrity::Safe;
        }
        if((strcmp(pinput, "Caution" ) == 0)
           )
        {
            return GNSSIntegrity::Caution;
        }
        if((strcmp(pinput, "Unsafe" ) == 0)
           )
        {
            return GNSSIntegrity::Unsafe;
        }
        return fallback;

    }

    // DD226: DF53 Integer, 8 bit unsigned
    // As of February 2015 and Version 2.000 of the NMEA 2000 Main Document, Certification Level Field (7) shall be set to 2
    // meaning “Not Applicable”.
    const char* ToString(NMEACertificationLevel myNMEACertificationLevel, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myNMEACertificationLevel)
        {
        case NMEACertificationLevel::LevelA:
            return "Level A";
        case NMEACertificationLevel::LevelB:
            return "Level B";
        case NMEACertificationLevel::NotApplicable:
            return "Not Applicable";
        default:
            return nullptr;
        }
    }

    NMEACertificationLevel StringTo(const char* pinput, NMEACertificationLevel fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Level A" ) == 0)
           )
        {
            return NMEACertificationLevel::LevelA;
        }
        if((strcmp(pinput, "Level B" ) == 0)
           )
        {
            return NMEACertificationLevel::LevelB;
        }
        if((strcmp(pinput, "Not Applicable" ) == 0)
           )
        {
            return NMEACertificationLevel::NotApplicable;
        }
        return fallback;

    }

    // DD384: DF52 Bit field
    const char* ToString(CANState myCANState, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myCANState)
        {
        case CANState::ErrorActive:
            return "Error Active";
        case CANState::ErrorPassive:
            return "Error Passive";
        case CANState::BusOff:
            return "Bus Off";
        case CANState::NotAvailable:
            return "Not Available";
        default:
            return nullptr;
        }
    }

    CANState StringTo(const char* pinput, CANState fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Error Active" ) == 0)
           )
        {
            return CANState::ErrorActive;
        }
        if((strcmp(pinput, "Error Passive" ) == 0)
           )
        {
            return CANState::ErrorPassive;
        }
        if((strcmp(pinput, "Bus Off" ) == 0)
           )
        {
            return CANState::BusOff;
        }
        if((strcmp(pinput, "Not Available" ) == 0)
           )
        {
            return CANState::NotAvailable;
        }
        return fallback;

    }

    // DD385: DF52 Bit field
    const char* ToString(DeviceStatus myDeviceStatus, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myDeviceStatus)
        {
        case DeviceStatus::Operational:
            return "Operational";
        case DeviceStatus::Fault:
            return "Fault";
        case DeviceStatus::Reserved:
            return "Reserved";
        case DeviceStatus::NotAvailable:
            return "Not Available";
        default:
            return nullptr;
        }
    }

    DeviceStatus StringTo(const char* pinput, DeviceStatus fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Operational" ) == 0)
           )
        {
            return DeviceStatus::Operational;
        }
        if((strcmp(pinput, "Fault" ) == 0)
           )
        {
            return DeviceStatus::Fault;
        }
        if((strcmp(pinput, "Reserved" ) == 0)
           )
        {
            return DeviceStatus::Reserved;
        }
        if((strcmp(pinput, "Not Available" ) == 0)
           )
        {
            return DeviceStatus::NotAvailable;
        }
        return fallback;

    }

    // DD145: DF53 Integer, 8 bit unsigned
    // Group Function, Transmit and Receive PGN List
    const char* ToString(TransmittedPGNGroupFunctionCode myTransmittedPGNGroupFunctionCode, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myTransmittedPGNGroupFunctionCode)
        {
        case TransmittedPGNGroupFunctionCode::TransmitPGNListMessage:
            return "Transmit PGN List Message";
        case TransmittedPGNGroupFunctionCode::ReceivePGNListMessage:
            return "Receive PGN List Message";
        default:
            return nullptr;
        }
    }

    TransmittedPGNGroupFunctionCode StringTo(const char* pinput, TransmittedPGNGroupFunctionCode fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Transmit PGN List Message" ) == 0)
           )
        {
            return TransmittedPGNGroupFunctionCode::TransmitPGNListMessage;
        }
        if((strcmp(pinput, "Receive PGN List Message" ) == 0)
           )
        {
            return TransmittedPGNGroupFunctionCode::ReceivePGNListMessage;
        }
        return fallback;

    }

    // DD206: DF52 Bit field
    const char* ToString(EngineDiscreteWarningStatus1FlagID myEngineDiscreteWarningStatus1FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEngineDiscreteWarningStatus1FlagID)
        {
        case EngineDiscreteWarningStatus1FlagID::CheckEngine:
            return "Check Engine";
        case EngineDiscreteWarningStatus1FlagID::OverTemperature:
            return "Over Temperature";
        case EngineDiscreteWarningStatus1FlagID::LowOilPressure:
            return "Low Oil Pressure";
        case EngineDiscreteWarningStatus1FlagID::LowOilLevel:
            return "Low Oil Level";
        case EngineDiscreteWarningStatus1FlagID::LowFuelPressure:
            return "Low Fuel Pressure";
        case EngineDiscreteWarningStatus1FlagID::LowSystemVoltage:
            return "Low System Voltage";
        case EngineDiscreteWarningStatus1FlagID::LowCoolantLevel:
            return "Low Coolant Level";
        case EngineDiscreteWarningStatus1FlagID::WaterFlow:
            return "Water Flow";
        case EngineDiscreteWarningStatus1FlagID::WaterInFuel:
            return "Water In Fuel";
        case EngineDiscreteWarningStatus1FlagID::ChargeIndicator:
            return "Charge Indicator";
        case EngineDiscreteWarningStatus1FlagID::PreheatIndicator:
            return "Preheat Indicator";
        case EngineDiscreteWarningStatus1FlagID::HighBoostPressure:
            return "High Boost Pressure";
        case EngineDiscreteWarningStatus1FlagID::RevLimitExceeded:
            return "Rev Limit Exceeded";
        case EngineDiscreteWarningStatus1FlagID::EGRSystem:
            return "EGR System";
        case EngineDiscreteWarningStatus1FlagID::ThrottlePositionSensor:
            return "Throttle Position Sensor";
        case EngineDiscreteWarningStatus1FlagID::EngineEmergencyStopMode:
            return "Engine Emergency Stop Mode";
        default:
            return nullptr;
        }
    }

    EngineDiscreteWarningStatus1FlagID StringTo(const char* pinput, EngineDiscreteWarningStatus1FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Check Engine" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::CheckEngine;
        }
        if((strcmp(pinput, "Over Temperature" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::OverTemperature;
        }
        if((strcmp(pinput, "Low Oil Pressure" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::LowOilPressure;
        }
        if((strcmp(pinput, "Low Oil Level" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::LowOilLevel;
        }
        if((strcmp(pinput, "Low Fuel Pressure" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::LowFuelPressure;
        }
        if((strcmp(pinput, "Low System Voltage" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::LowSystemVoltage;
        }
        if((strcmp(pinput, "Low Coolant Level" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::LowCoolantLevel;
        }
        if((strcmp(pinput, "Water Flow" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::WaterFlow;
        }
        if((strcmp(pinput, "Water In Fuel" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::WaterInFuel;
        }
        if((strcmp(pinput, "Charge Indicator" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::ChargeIndicator;
        }
        if((strcmp(pinput, "Preheat Indicator" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::PreheatIndicator;
        }
        if((strcmp(pinput, "High Boost Pressure" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::HighBoostPressure;
        }
        if((strcmp(pinput, "Rev Limit Exceeded" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::RevLimitExceeded;
        }
        if((strcmp(pinput, "EGR System" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::EGRSystem;
        }
        if((strcmp(pinput, "Throttle Position Sensor" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::ThrottlePositionSensor;
        }
        if((strcmp(pinput, "Engine Emergency Stop Mode" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus1FlagID::EngineEmergencyStopMode;
        }
        return fallback;

    }

    // DD223: DF52 Bit field
    const char* ToString(EngineDiscreteWarningStatus2FlagID myEngineDiscreteWarningStatus2FlagID, bool abbreviated /*=false*/)
    {
        // Avoid compiler warnings:
        (void)abbreviated;

        switch(myEngineDiscreteWarningStatus2FlagID)
        {
        case EngineDiscreteWarningStatus2FlagID::WarningLevel1:
            return "Warning Level 1";
        case EngineDiscreteWarningStatus2FlagID::WarningLevel2:
            return "Warning Level 2";
        case EngineDiscreteWarningStatus2FlagID::PowerReduction:
            return "Power Reduction";
        case EngineDiscreteWarningStatus2FlagID::MaintenanceNeeded:
            return "Maintenance Needed";
        case EngineDiscreteWarningStatus2FlagID::EngineCommError:
            return "Engine Comm Error";
        case EngineDiscreteWarningStatus2FlagID::SubOrSecondaryThrottle:
            return "Sub Or Secondary Throttle";
        case EngineDiscreteWarningStatus2FlagID::NeutralStartProtect:
            return "Neutral Start Protect";
        case EngineDiscreteWarningStatus2FlagID::EngineShuttingDown:
            return "Engine Shutting Down";
        default:
            return nullptr;
        }
    }

    EngineDiscreteWarningStatus2FlagID StringTo(const char* pinput, EngineDiscreteWarningStatus2FlagID fallback)
    {
        if (pinput == nullptr)
        {
            return fallback;
        }

        if((strcmp(pinput, "Warning Level 1" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus2FlagID::WarningLevel1;
        }
        if((strcmp(pinput, "Warning Level 2" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus2FlagID::WarningLevel2;
        }
        if((strcmp(pinput, "Power Reduction" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus2FlagID::PowerReduction;
        }
        if((strcmp(pinput, "Maintenance Needed" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus2FlagID::MaintenanceNeeded;
        }
        if((strcmp(pinput, "Engine Comm Error" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus2FlagID::EngineCommError;
        }
        if((strcmp(pinput, "Sub Or Secondary Throttle" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus2FlagID::SubOrSecondaryThrottle;
        }
        if((strcmp(pinput, "Neutral Start Protect" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus2FlagID::NeutralStartProtect;
        }
        if((strcmp(pinput, "Engine Shutting Down" ) == 0)
           )
        {
            return EngineDiscreteWarningStatus2FlagID::EngineShuttingDown;
        }
        return fallback;

    }


    // Other stuff

    //****************PGN******************

    // DD009: DF52 Bit field
    // 24-Bit Parameter Group Number (PGN) expressed in binary, LSB is transmitted first
    const char* PGN::ToString(PGN myPGN)
    {
        // PGN does not have any special values
        (void)myPGN;
        return nullptr;
    }

    //****************GENERIC COUNTER, SHORT******************

    // DD006: DF53 Integer, 8 bit unsigned
    // Numeric count, event counter, sequence counter
    const char* GenericCounterShort::ToString(GenericCounterShort myGenericCounterShort)
    {
        // Generic Counter, Short does not have any special values
        (void)myGenericCounterShort;
        return nullptr;
    }

    //****************GENERIC NUMERIC ID, MEDIUM******************

    // DD007: DF54 Integer, 16 bit unsigned
    const char* GenericNumericIDMedium::ToString(GenericNumericIDMedium myGenericNumericIDMedium)
    {
        // Generic Numeric ID, Medium does not have any special values
        (void)myGenericNumericIDMedium;
        return nullptr;
    }

    //****************GENERIC NUMERIC ID, LARGE******************

    // DD010: DF55 Integer, 32 bit unsigned
    const char* GenericNumericIDLarge::ToString(GenericNumericIDLarge myGenericNumericIDLarge)
    {
        // Generic Numeric ID, Large does not have any special values
        (void)myGenericNumericIDLarge;
        return nullptr;
    }

    //****************LATITUDE, WGS-84******************

    // DD022: DF23 Latitude
    // Latitude from -90 deg to +90 deg with 0.0000001 deg ( ~1.1cm ) resolution.
    const char* LatitudeWGS84::ToString(LatitudeWGS84 myLatitudeWGS84)
    {
        switch(myLatitudeWGS84.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************LONGITUDE, WGS-84******************

    // DD023: DF25 Longitude
    // Longitude from -180 deg to +180 deg with 0.0000001 deg ( ~1.1cm ) resolution.
    const char* LongitudeWGS84::ToString(LongitudeWGS84 myLongitudeWGS84)
    {
        switch(myLongitudeWGS84.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************GENERIC DATE******************

    // DD039: DF41 Date, day count
    // Days since January 1, 1970. Date is relative to UTC Time.
    const char* GenericDate::ToString(GenericDate myGenericDate)
    {
        // Generic Date does not have any special values
        (void)myGenericDate;
        return nullptr;
    }

    //****************GENERIC SPEED******************

    // DD044: DF35 Speed
    // Speed from 0 to +655.32 m/s with 0.01 m/s resolution.
    const char* GenericSpeed::ToString(GenericSpeed myGenericSpeed)
    {
        switch(myGenericSpeed.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************CURRENT FLOW DIRECTION******************

    // DD048: DF02 Angle
    // Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution.
    const char* CurrentFlowDirection::ToString(CurrentFlowDirection myCurrentFlowDirection)
    {
        switch(myCurrentFlowDirection.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************DOP******************

    // DD055: DF69 Ratio, Relative measure
    // Dilution of Precision (DOP) indicates the contribution of satellite configuration geometry to positioning error.
    // A lower DOP value is preferred because less error is being introduced. Reported as components: HDOP (Horizontal),
    // VDOP (Vertical), TDOP (Time). Minimum DOP value is 1.0 (no error introduced).
    const char* DOP::ToString(DOP myDOP)
    {
        switch(myDOP.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************SEQUENCE ID******************

    // DD056: DF52: Integer, 8 bit unsigned
    // An upward counting number used to tie related information together
    // between different PGNs. For example, the SID would be used to tie together
    // the COG, SOG and RAIM values to a given position. 255=no valid position fix
    // to tie it to. Range 0 to 252 for valid position fixes.
    const char* SequenceID::ToString(SequenceID mySequenceID)
    {
        switch(mySequenceID.BaseValue())
        {
        case Values::Invalid:
            return "Invalid";
        default:
            return nullptr;
        }
    }

    //****************GEOIDAL SEPARATION******************

    // DD069: DF15 Distance, signed
    // Distance from -2.147 *10^7 m to 2.147 *10^7 m with 10^-2 deg (1 cm) resolution.
    const char* GeoidalSeparation::ToString(GeoidalSeparation myGeoidalSeparation)
    {
        switch(myGeoidalSeparation.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************HEADING SENSOR READING******************

    // DD118: DF02 Angle
    // Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution.
    const char* HeadingSensorReading::ToString(HeadingSensorReading myHeadingSensorReading)
    {
        switch(myHeadingSensorReading.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************XTE******************

    // DD114: DF15 Distance, signed
    // Cross-track-error of a route. "-" = Left of track, need to steer right.
    // Distance from -2.147 *10^7 m to 2.147 *10^7 m with 10^-2 deg (1 cm) resolution.
    const char* XTE::ToString(XTE myXTE)
    {
        switch(myXTE.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************MAGNETIC HEADING CORRECTION******************

    // DD151: DF04 Angle, Signed
    // Angle from -3.1416 radians to +3.1416 radians (~180 deg) with 0.0001 radian (~0.006 deg) resolution.
    // Positive values are Easterly and negative values are Westerly
    const char* MagneticHeadingCorrection::ToString(MagneticHeadingCorrection myMagneticHeadingCorrection)
    {
        switch(myMagneticHeadingCorrection.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************GENERIC TIME OF DAY******************

    // DD158: DF06 Time of day
    // 24 hour clock, 0 = midnight. Time is in UTC.
    const char* GenericTimeOfDay::ToString(GenericTimeOfDay myGenericTimeOfDay)
    {
        // Generic Time Of Day does not have any special values
        (void)myGenericTimeOfDay;
        return nullptr;
    }

    //****************BEARING******************

    // DD164: DF02 Angle
    // Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution.
    const char* Bearing::ToString(Bearing myBearing)
    {
        switch(myBearing.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************COURSE-OVER-GROUND******************

    // DD165: DF02 Angle
    // Angle from 0 radians to +6.2831 radian/s (~360 deg) with 0.0001 radian (~0.006 deg) resolution.
    const char* CourseOverGround::ToString(CourseOverGround myCourseOverGround)
    {
        switch(myCourseOverGround.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************DISTANCE, UNSIGNED******************

    // DD199: DF09 Distance
    // Distance from 0 m to 4.295 *10^7 m with 10^-2 deg (1 cm) resolution.
    const char* DistanceUnsigned::ToString(DistanceUnsigned myDistanceUnsigned)
    {
        switch(myDistanceUnsigned.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************LATITUDE (EXTENDED RESOLUTION)******************

    // DD202: DF76 Latitude (Extended)
    // Latitude from -90 deg to +90 deg with 10^-16 deg ( ~0.01 nm ) resolution.
    const char* LatitudeExtendedResolution::ToString(LatitudeExtendedResolution myLatitudeExtendedResolution)
    {
        switch(myLatitudeExtendedResolution.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************LONGITUDE (EXTENDED RESOLUTION)******************

    // DD203: DF77 Longitude (Extended)
    // Longitude from -180 deg to +180 deg with 10^-16 deg ( ~0.01 nm ) resolution.
    const char* LongitudeExtendedResolution::ToString(LongitudeExtendedResolution myLongitudeExtendedResolution)
    {
        switch(myLongitudeExtendedResolution.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************ALTITUDE (EXTENDED RESOLUTION)******************

    // DD204: DF78 Distance (Extended)
    // Distance from -9.233 *10^12 m to 9.233 *10^12 m with 10^-6 deg ( 1 micro metre ) resolution.
    const char* AltitudeExtendedResolution::ToString(AltitudeExtendedResolution myAltitudeExtendedResolution)
    {
        switch(myAltitudeExtendedResolution.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************RATE OF TURN******************

    // DD224: DF85: Angular rate, signed - Precise
    // Angular rate from -67.0 radians/second to +67.0 radians/second with 1/32 x 10E-6 rad/s resolution.
    // + = Bow turning to starboard, 1 deg/min = .00029 rad/sec
    const char* RateofTurn::ToString(RateofTurn myRateofTurn)
    {
        switch(myRateofTurn.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************GENERIC SPEED, SIGNED - LARGE******************

    // DD228: DF87 Speed, signed - large
    // Positive values represent ahead or starboard transverse speed and negative values represent astern or port transverse speed.
    // Speed from 327.66 m/s to +327.32 m/s with 0.01 m/s resolution.
    const char* GenericSpeedSignedLarge::ToString(GenericSpeedSignedLarge myGenericSpeedSignedLarge)
    {
        switch(myGenericSpeedSignedLarge.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************LOAD EQUIVALENCY NUMBER******************

    // DD257: DF53 Integer, 8 bit unsigned
    // The "Load Equivalency Number" is defined in the NMEA 2000 Standard's Main
    // Document in section 2.4.7 Interface Power. Please consult this for details
    const char* LoadEquivalencyNumber::ToString(LoadEquivalencyNumber myLoadEquivalencyNumber)
    {
        // Load Equivalency Number does not have any special values
        (void)myLoadEquivalencyNumber;
        return nullptr;
    }

    //****************DATA INTERVAL******************

    // DD383: DF116 Time Interval, .001 sec
    const char* DataInterval::ToString(DataInterval myDataInterval)
    {
        switch(myDataInterval.BaseValue())
        {
        case Values::Reserved:
            return "Reserved";
        case Values::Error:
            return "Error";
        case Values::DataNotAvailable:
            return "Data Not Available";
        default:
            return nullptr;
        }
    }

    //****************RATE OF ROTATION******************

    // DD129: DF72 Rotational Rate, Unsigned
    const char* RateOfRotation::ToString(RateOfRotation myRateOfRotation)
    {
        switch(myRateOfRotation.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************GENERIC PRESSURE******************

    // DD049: DF47 Pressure, Medium
    const char* GenericPressure::ToString(GenericPressure myGenericPressure)
    {
        switch(myGenericPressure.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************GENERIC PRESSURE, HIGH******************

    // DD225: DF29 Pressure
    const char* GenericPressureHigh::ToString(GenericPressureHigh myGenericPressureHigh)
    {
        switch(myGenericPressureHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************GENERIC PERCENT OF RANGE******************

    // DD138: DF30 Percent, Relative Measure
    const char* GenericPercentOfRange::ToString(GenericPercentOfRange myGenericPercentOfRange)
    {
        switch(myGenericPercentOfRange.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************TEMPERATURE, HIGH******************

    // DD130: DF38 Temperature, High
    const char* TemperatureHigh::ToString(TemperatureHigh myTemperatureHigh)
    {
        switch(myTemperatureHigh.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************GENERIC TEMPERATURE******************

    // DD043: DF39 Temperature, Low
    const char* GenericTemperature::ToString(GenericTemperature myGenericTemperature)
    {
        switch(myGenericTemperature.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************VOLTAGE, DC******************

    // DD136: DF42 Voltage, High
    const char* VoltageDC::ToString(VoltageDC myVoltageDC)
    {
        switch(myVoltageDC.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************FLOW RATE, LOW******************

    // DD131: DF18 Flow Rate, Low
    const char* FlowRateLow::ToString(FlowRateLow myFlowRateLow)
    {
        switch(myFlowRateLow.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }

    //****************RUN TIME, ENGINE******************

    // DD132: DF67 Time Interval, Large
    const char* RunTimeEngine::ToString(RunTimeEngine myRunTimeEngine)
    {
        switch(myRunTimeEngine.BaseValue())
        {
        case Values::Error:
            return "Error";
        default:
            return nullptr;
        }
    }



}
