/// SentenceID definition for NMEA0183Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ./Templates/SentenceID.h.tmpl -o Interface/NMEA0183Protocol/SentenceID.h -d ../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml Definitions/Protocol.xml
///



#pragma once

// Includes
#include "HamRTime/Collections/StaticMap.h"

// Defines

// Types

namespace HamJet {
namespace Protocols {
namespace NMEA0183Protocol {

/// All of the sentence IDs

enum class SentenceID : uint32_t
{
    /*_________________________GENERAL_________________________*/
    DatumReference = 0,
    GPSPositionAndFixData = 1,
    GeographicPosition = 2,
    GNSSPositionAndFixData = 3,
    GNSSRangeResidual = 4,
    GNSSDOPAndActiveSatellites = 5,
    GNSSPseudoRangeStatistics = 6,
    GNSSSatellitesInView = 7,
    MagneticDeviationAndVariation = 8,
    MagneticHeading = 9,
    TrueHeading = 10,
    Heave = 11,
    RecommendedMinimumSpecificGNSSData = 12,
    RateOfTurn = 13,
    RangeResidualAndPositionError = 14,
    COGAndGroundSpeed = 15,
    TimeHeadingRollAndPitch = 16,
    /* Hemisphere Proprietary sentence. Current implementation only supports HPR (Heading Pitch Roll).
            The first field specifies the data format in this sentence.
            GBS:
            HPR:
            INTLT:
            When we need to support other data other than HPR, we need to implement something that's
            similar to Request / Command / Acknowledge Function Group in NMEA2000 Protocol. */
    HemisphereProprietary = 17,
    HemisphereReceiverInformation = 18,
    ProprietaryVShipMotion = 19,
    ProprietaryVShipRollPitchYaw = 20,
    Alarm = 21,
    PropulsionRemoteControl = 22,
    RevolutionsPerMinute = 23,
    RudderOrderAngle = 24,
    RudderSensorAngle = 25,
    TransducerJetBearingOilSwitchTemp = 26,
    TransducerJetBearingOilPT100Temp = 27,
    TransducerJetHydraulicOil = 28,
    TransducerFeedback = 29,
    TransducerDemand = 30,
    TimeAndDate = 31,
    ActiveFault = 32,
    JetSensorData = 33,
    JetSteeringDemand = 34,
    JetSteeringFeedback = 35,
    StationMapping = 36,
    SystemVersion = 37,
    FireFighting = 38,
    /* Marks the number of sentences */
    Count = 39,
    /* Unknown Sentence */
    Unknown = 39,
};

using NMEA0183ProtocolSentenceIDMap = HamJet::RTE::Collections::StaticMap<HamJet::RTE::Collections::StringKeyType, SentenceID>;
constexpr NMEA0183ProtocolSentenceIDMap NMEA0183ProtocolSentences[] =
{
    { "DTM", SentenceID::DatumReference },
    { "GGA", SentenceID::GPSPositionAndFixData },
    { "GLL", SentenceID::GeographicPosition },
    { "GNS", SentenceID::GNSSPositionAndFixData },
    { "GRS", SentenceID::GNSSRangeResidual },
    { "GSA", SentenceID::GNSSDOPAndActiveSatellites },
    { "GST", SentenceID::GNSSPseudoRangeStatistics },
    { "GSV", SentenceID::GNSSSatellitesInView },
    { "HDG", SentenceID::MagneticDeviationAndVariation },
    { "HDM", SentenceID::MagneticHeading },
    { "HDT", SentenceID::TrueHeading },
    { "HEV", SentenceID::Heave },
    { "RMC", SentenceID::RecommendedMinimumSpecificGNSSData },
    { "ROT", SentenceID::RateOfTurn },
    { "RRE", SentenceID::RangeResidualAndPositionError },
    { "VTG", SentenceID::COGAndGroundSpeed },
    { "SHR", SentenceID::TimeHeadingRollAndPitch },
    { "SAT", SentenceID::HemisphereProprietary },
    { "JI", SentenceID::HemisphereReceiverInformation },
    { "MOT", SentenceID::ProprietaryVShipMotion },
    { "DID", SentenceID::ProprietaryVShipRollPitchYaw },
    { "ALR", SentenceID::Alarm },
    { "PRC", SentenceID::PropulsionRemoteControl },
    { "RPM", SentenceID::RevolutionsPerMinute },
    { "ROR", SentenceID::RudderOrderAngle },
    { "RSA", SentenceID::RudderSensorAngle },
    { "XDR", SentenceID::TransducerJetBearingOilSwitchTemp },
    { "XDR", SentenceID::TransducerJetBearingOilPT100Temp },
    { "XDR", SentenceID::TransducerJetHydraulicOil },
    { "XDR", SentenceID::TransducerFeedback },
    { "XDR", SentenceID::TransducerDemand },
    { "ZDA", SentenceID::TimeAndDate },
    { "FLT", SentenceID::ActiveFault },
    { "JSN", SentenceID::JetSensorData },
    { "RRC", SentenceID::JetSteeringDemand },
    { "RSX", SentenceID::JetSteeringFeedback },
    { "SMP", SentenceID::StationMapping },
    { "SVR", SentenceID::SystemVersion },
    { "FFI", SentenceID::FireFighting },
};

}
}
}

// namespace HamJet::Protocols::NMEA0183Protocol
