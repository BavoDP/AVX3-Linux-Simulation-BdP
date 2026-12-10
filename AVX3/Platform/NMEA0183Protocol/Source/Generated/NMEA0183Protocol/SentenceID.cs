/// SentenceID definition for NMEA0183 Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ./Templates/SentenceID.cs.tmpl -o Source/Generated/NMEA0183Protocol/SentenceID.cs -d ../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml Definitions/Protocol.xml
///


// Defines

// Types

namespace HamJet.Protocols.NMEA0183Protocol 
{ 

/// All of the parameter group numbers

public enum SentenceID : uint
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

} // namespace HamJet.Protocols.NMEA0183Protocol
