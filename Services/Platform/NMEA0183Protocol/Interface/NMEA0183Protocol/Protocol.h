/// Parameter Group struct declaration for NMEA0183 Protocol.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolGen.py
/// XML Model:
///     BuildTools/CodeGen/ProtocolGen/Source/ProtocolCodeModel.py
/// Generator Command Line:
///     -t ./Templates/Protocol.h.tmpl -o Interface/NMEA0183Protocol/Protocol.h -d ../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml Definitions/Protocol.xml
///



#pragma once

// Includes

#include "NMEA0183Protocol/SentenceID.h"

#include "HJTypes/Types.h"

#include "NMEA0183Protocol/ProtocolDefinitions.h"

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace NMEA0183Protocol
{

struct DatumReference : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    DatumReference() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::DatumReference; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct GPSPositionAndFixData : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::TimeInDay UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
    HamJet::Types::NMEA0183Types::AngleDegreesLong Latitude = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
    HamJet::Types::NMEA0183Types::CardinalDirection LatitudeNS = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CardinalDirection>();
    HamJet::Types::NMEA0183Types::AngleDegreesLong Longitude = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
    HamJet::Types::NMEA0183Types::CardinalDirection LongitudeEW = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CardinalDirection>();
    HamJet::Types::NMEA0183Types::GPSQuality GPSQuality = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GPSQuality>();
    uint8_t NumberOfSatellites = HamJet::Types::Default<uint8_t>();
    HamJet::Types::NMEA0183Types::PercentageUnipolar HDOP = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageUnipolar>();
    HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong OrthometricHeight = HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong::Values::NotFitted;
    HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong GeoidSeperation = HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong::Values::NotFitted;
    uint32_t AgeOfDiffGPS = 0;
    uint16_t ReferencestationID = 0;

    /// Create a new, unfilled sentence
    GPSPositionAndFixData() {};

    /// Create a new sentence filled with the given values
    GPSPositionAndFixData(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::AngleDegreesLong latitude, HamJet::Types::NMEA0183Types::CardinalDirection latitudens, HamJet::Types::NMEA0183Types::AngleDegreesLong longitude, HamJet::Types::NMEA0183Types::CardinalDirection longitudeew, HamJet::Types::NMEA0183Types::GPSQuality gpsquality, uint8_t numberofsatellites, HamJet::Types::NMEA0183Types::PercentageUnipolar hdop, HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong orthometricheight, HamJet::Types::NMEA0183Types::DistanceSuperHighBipolarLong geoidseperation, uint32_t ageofdiffgps, uint16_t referencestationid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::GPSPositionAndFixData; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct GeographicPosition : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    GeographicPosition() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::GeographicPosition; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct GNSSPositionAndFixData : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    GNSSPositionAndFixData() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::GNSSPositionAndFixData; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct GNSSRangeResidual : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    GNSSRangeResidual() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::GNSSRangeResidual; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct GNSSDOPAndActiveSatellites : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    GNSSDOPAndActiveSatellites() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::GNSSDOPAndActiveSatellites; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct GNSSPseudoRangeStatistics : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    GNSSPseudoRangeStatistics() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::GNSSPseudoRangeStatistics; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct GNSSSatellitesInView : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    GNSSSatellitesInView() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::GNSSSatellitesInView; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct MagneticDeviationAndVariation : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    MagneticDeviationAndVariation() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::MagneticDeviationAndVariation; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct MagneticHeading : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    MagneticHeading() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::MagneticHeading; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct TrueHeading : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::AngleDegreesLong HeadingDegrees = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();

    /// Create a new, unfilled sentence
    TrueHeading() {};

    /// Create a new sentence filled with the given values
    TrueHeading(HamJet::Types::NMEA0183Types::AngleDegreesLong headingdegrees);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::TrueHeading; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct Heave : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    Heave() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::Heave; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct RecommendedMinimumSpecificGNSSData : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::TimeInDay UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
    HamJet::Types::NMEA0183Types::ValidState Status = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
    HamJet::Types::NMEA0183Types::AngleDegreesLong Latitude = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
    HamJet::Types::NMEA0183Types::CardinalDirection LatitudeNS = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CardinalDirection>();
    HamJet::Types::NMEA0183Types::AngleDegreesLong Longitude = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();
    HamJet::Types::NMEA0183Types::CardinalDirection LongitudeEW = HamJet::Types::Default<HamJet::Types::NMEA0183Types::CardinalDirection>();
    HamJet::Types::NMEA0183Types::SpeedKnots SpeedOverGround = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SpeedKnots>();
    HamJet::Types::NMEA0183Types::AngleDegreesLong CourseOverGround = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesLong>();

    /// Create a new, unfilled sentence
    RecommendedMinimumSpecificGNSSData() {};

    /// Create a new sentence filled with the given values
    RecommendedMinimumSpecificGNSSData(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::ValidState status, HamJet::Types::NMEA0183Types::AngleDegreesLong latitude, HamJet::Types::NMEA0183Types::CardinalDirection latitudens, HamJet::Types::NMEA0183Types::AngleDegreesLong longitude, HamJet::Types::NMEA0183Types::CardinalDirection longitudeew, HamJet::Types::NMEA0183Types::SpeedKnots speedoverground, HamJet::Types::NMEA0183Types::AngleDegreesLong courseoverground);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::RecommendedMinimumSpecificGNSSData; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct RateOfTurn : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::AngleDegreesBipolarSuperHighLongish RateOfTurnDegreesPerMinute = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarSuperHighLongish>();
    HamJet::Types::NMEA0183Types::ValidState Status = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();

    /// Create a new, unfilled sentence
    RateOfTurn() {};

    /// Create a new sentence filled with the given values
    RateOfTurn(HamJet::Types::NMEA0183Types::AngleDegreesBipolarSuperHighLongish rateofturndegreesperminute, HamJet::Types::NMEA0183Types::ValidState status);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::RateOfTurn; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct RangeResidualAndPositionError : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    RangeResidualAndPositionError() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::RangeResidualAndPositionError; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct COGAndGroundSpeed : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::AngleDegreesLong TrackMadeGoodTrue = HamJet::Types::NMEA0183Types::AngleDegreesLong::Values::NotFitted;
    HamJet::Types::NMEA0183Types::AngleDegreesLong TrackMadeGoodMagnetic = HamJet::Types::NMEA0183Types::AngleDegreesLong::Values::NotFitted;
    HamJet::Types::NMEA0183Types::SpeedKnots SpeedKnots = HamJet::Types::NMEA0183Types::SpeedKnots::Values::Error;
    HamJet::Types::NMEA0183Types::SpeedKPH SpeedOverGroundKmPerHour = HamJet::Types::NMEA0183Types::SpeedKPH::Values::NotFitted;

    /// Create a new, unfilled sentence
    COGAndGroundSpeed() {};

    /// Create a new sentence filled with the given values
    COGAndGroundSpeed(HamJet::Types::NMEA0183Types::AngleDegreesLong trackmadegoodtrue, HamJet::Types::NMEA0183Types::AngleDegreesLong trackmadegoodmagnetic, HamJet::Types::NMEA0183Types::SpeedKnots speedknots, HamJet::Types::NMEA0183Types::SpeedKPH speedovergroundkmperhour);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::COGAndGroundSpeed; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct TimeHeadingRollAndPitch : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:

    /// Create a new, unfilled sentence
    TimeHeadingRollAndPitch() {};


    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::TimeHeadingRollAndPitch; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



/* ///////////////////////////////////////////////////////////////////////////
Hemisphere Proprietary sentence. Current implementation only supports HPR (Heading Pitch Roll).
            The first field specifies the data format in this sentence.
            GBS:
            HPR:
            INTLT:
            When we need to support other data other than HPR, we need to implement something that's
            similar to Request / Command / Acknowledge Function Group in NMEA2000 Protocol.
/////////////////////////////////////////////////////////////////////////// */
struct HemisphereProprietary : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::TimeInDay UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
    HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish Heading = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>();
    HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish Pitch = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>();
    HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish Roll = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>();
    HamJet::Types::NMEA0183Types::HeadingMode Mode = HamJet::Types::Default<HamJet::Types::NMEA0183Types::HeadingMode>();

    /// Create a new, unfilled sentence
    HemisphereProprietary() {};

    /// Create a new sentence filled with the given values
    HemisphereProprietary(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish heading, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish pitch, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish roll, HamJet::Types::NMEA0183Types::HeadingMode mode);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::HemisphereProprietary; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct HemisphereReceiverInformation : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::GUID28 SerialNumber = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GUID28>();
    HamJet::Types::NMEA0183Types::ValidatedUInt8 FleetNumber = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
    HamJet::Types::NMEA0183Types::ValidatedUInt8 HardwareVersion = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
    HamJet::Types::NMEA0183Types::Date ProductionDate = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Date>();
    HamJet::Types::NMEA0183Types::Date SubscriptionBeginDate = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Date>();
    HamJet::Types::NMEA0183Types::Date SubscriptionEndDate = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Date>();
    static const uint32_t MaxSoftwareVersionLength = 11;
    char SoftwareVersion[MaxSoftwareVersionLength] = { HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>() };

    HamJet::Types::NMEA0183Types::ValidatedUInt8 DSPVersion = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();

    /// Create a new, unfilled sentence
    HemisphereReceiverInformation() {};

    /// Create a new sentence filled with the given values
    HemisphereReceiverInformation(HamJet::Types::NMEA0183Types::GUID28 serialnumber, HamJet::Types::NMEA0183Types::ValidatedUInt8 fleetnumber, HamJet::Types::NMEA0183Types::ValidatedUInt8 hardwareversion, HamJet::Types::NMEA0183Types::Date productiondate, HamJet::Types::NMEA0183Types::Date subscriptionbegindate, HamJet::Types::NMEA0183Types::Date subscriptionenddate, const char* softwareversion, uint32_t numSoftwareVersion, HamJet::Types::NMEA0183Types::ValidatedUInt8 dspversion);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::HemisphereReceiverInformation; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct ProprietaryVShipMotion : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::VelocityBipolar XMotion = 0;
    HamJet::Types::NMEA0183Types::VelocityBipolar YMotion = 0;
    HamJet::Types::NMEA0183Types::VelocityBipolar ZMotion = 0;

    /// Create a new, unfilled sentence
    ProprietaryVShipMotion() {};

    /// Create a new sentence filled with the given values
    ProprietaryVShipMotion(HamJet::Types::NMEA0183Types::VelocityBipolar xmotion, HamJet::Types::NMEA0183Types::VelocityBipolar ymotion, HamJet::Types::NMEA0183Types::VelocityBipolar zmotion);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::ProprietaryVShipMotion; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct ProprietaryVShipRollPitchYaw : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish Pitch = 0;
    HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish Roll = 0;
    HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish Heading = HamJet::Types::Default<HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish>();

    /// Create a new, unfilled sentence
    ProprietaryVShipRollPitchYaw() {};

    /// Create a new sentence filled with the given values
    ProprietaryVShipRollPitchYaw(HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish pitch, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish roll, HamJet::Types::NMEA0183Types::AngleDegreesBipolarHighLongish heading);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::ProprietaryVShipRollPitchYaw; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct Alarm : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::TimeInDay UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
    HamJet::Types::NMEA0183Types::NotificationID Code = HamJet::Types::Default<HamJet::Types::NMEA0183Types::NotificationID>();
    HamJet::Types::NMEA0183Types::ValidState Active = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
    HamJet::Types::NMEA0183Types::ValidState Acknowledged = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
    static const uint32_t MaxDescriptionLength = 51;
    char Description[MaxDescriptionLength] = { HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>() };


    /// Create a new, unfilled sentence
    Alarm() {};

    /// Create a new sentence filled with the given values
    Alarm(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::NotificationID code, HamJet::Types::NMEA0183Types::ValidState active, HamJet::Types::NMEA0183Types::ValidState acknowledged, const char* description, uint32_t numDescription);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::Alarm; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct PropulsionRemoteControl : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::PercentageUnipolar ThrottleDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageUnipolar>();
    HamJet::Types::NMEA0183Types::ValidState ThrottleDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
    HamJet::Types::NMEA0183Types::RPMBipolar RPMFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::RPMBipolar>();
    HamJet::Types::NMEA0183Types::RPMValidState RPMFeedbackIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::RPMValidState>();
    HamJet::Types::NMEA0183Types::PercentageBipolar ReverseDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::PercentageValidState ReverseDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageValidState>();
    HamJet::Types::NMEA0183Types::ControlStationID InControlStation = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();

    /// Create a new, unfilled sentence
    PropulsionRemoteControl() {};

    /// Create a new sentence filled with the given values
    PropulsionRemoteControl(HamJet::Types::NMEA0183Types::PercentageUnipolar throttledemand, HamJet::Types::NMEA0183Types::ValidState throttledemandisvalid, HamJet::Types::NMEA0183Types::RPMBipolar rpmfeedback, HamJet::Types::NMEA0183Types::RPMValidState rpmfeedbackisvalid, HamJet::Types::NMEA0183Types::PercentageBipolar reversedemand, HamJet::Types::NMEA0183Types::PercentageValidState reversedemandisvalid, HamJet::Types::NMEA0183Types::ControlStationID incontrolstation, HamJet::Types::NMEA0183Types::JetID jetid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::PropulsionRemoteControl; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct RevolutionsPerMinute : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::ShaftSpeedSource RPMSource = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ShaftSpeedSource>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
    HamJet::Types::NMEA0183Types::RPMBipolar RPM = HamJet::Types::Default<HamJet::Types::NMEA0183Types::RPMBipolar>();
    HamJet::Types::NMEA0183Types::PercentageBipolar ReverseFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::ValidState DataIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();

    /// Create a new, unfilled sentence
    RevolutionsPerMinute() {};

    /// Create a new sentence filled with the given values
    RevolutionsPerMinute(HamJet::Types::NMEA0183Types::ShaftSpeedSource rpmsource, HamJet::Types::NMEA0183Types::JetID jetid, HamJet::Types::NMEA0183Types::RPMBipolar rpm, HamJet::Types::NMEA0183Types::PercentageBipolar reversefeedback, HamJet::Types::NMEA0183Types::ValidState dataisvalid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::RevolutionsPerMinute; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct RudderOrderAngle : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::PercentageBipolar StarboardSteeringDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::ValidState StarboardSteeringDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
    HamJet::Types::NMEA0183Types::PercentageBipolar PortSteeringDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::ValidState PortSteeringDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
    HamJet::Types::NMEA0183Types::ControlStationID InControlStation = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();

    /// Create a new, unfilled sentence
    RudderOrderAngle() {};

    /// Create a new sentence filled with the given values
    RudderOrderAngle(HamJet::Types::NMEA0183Types::PercentageBipolar starboardsteeringdemand, HamJet::Types::NMEA0183Types::ValidState starboardsteeringdemandisvalid, HamJet::Types::NMEA0183Types::PercentageBipolar portsteeringdemand, HamJet::Types::NMEA0183Types::ValidState portsteeringdemandisvalid, HamJet::Types::NMEA0183Types::ControlStationID incontrolstation);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::RudderOrderAngle; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct RudderSensorAngle : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::PercentageBipolar StarboardSteeringFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::ValidState StarboardSteeringFeedbackIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
    HamJet::Types::NMEA0183Types::PercentageBipolar PortSteeringFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::ValidState PortSteeringFeedbackIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();

    /// Create a new, unfilled sentence
    RudderSensorAngle() {};

    /// Create a new sentence filled with the given values
    RudderSensorAngle(HamJet::Types::NMEA0183Types::PercentageBipolar starboardsteeringfeedback, HamJet::Types::NMEA0183Types::ValidState starboardsteeringfeedbackisvalid, HamJet::Types::NMEA0183Types::PercentageBipolar portsteeringfeedback, HamJet::Types::NMEA0183Types::ValidState portsteeringfeedbackisvalid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::RudderSensorAngle; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct TransducerJetBearingOilSwitchTemp : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::TransducerSwitchState PressureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::TransducerSwitchState TemperatureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::TransducerSwitchState LevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();

    /// Create a new, unfilled sentence
    TransducerJetBearingOilSwitchTemp() {};

    /// Create a new sentence filled with the given values
    TransducerJetBearingOilSwitchTemp(HamJet::Types::NMEA0183Types::TransducerSwitchState pressureok, HamJet::Types::NMEA0183Types::TransducerSwitchState temperatureok, HamJet::Types::NMEA0183Types::TransducerSwitchState levelok, HamJet::Types::NMEA0183Types::JetID jetid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::TransducerJetBearingOilSwitchTemp; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct TransducerJetBearingOilPT100Temp : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::TransducerSwitchState PressureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::TemperatureBipolarShortish Temperature = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>();
    HamJet::Types::NMEA0183Types::TransducerSwitchState LevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();

    /// Create a new, unfilled sentence
    TransducerJetBearingOilPT100Temp() {};

    /// Create a new sentence filled with the given values
    TransducerJetBearingOilPT100Temp(HamJet::Types::NMEA0183Types::TransducerSwitchState pressureok, HamJet::Types::NMEA0183Types::TemperatureBipolarShortish temperature, HamJet::Types::NMEA0183Types::TransducerSwitchState levelok, HamJet::Types::NMEA0183Types::JetID jetid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::TransducerJetBearingOilPT100Temp; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct TransducerJetHydraulicOil : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::PressureShort Pressure = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PressureShort>();
    HamJet::Types::NMEA0183Types::TemperatureBipolarShortish Temperature = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>();
    HamJet::Types::NMEA0183Types::TransducerSwitchState LevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();

    /// Create a new, unfilled sentence
    TransducerJetHydraulicOil() {};

    /// Create a new sentence filled with the given values
    TransducerJetHydraulicOil(HamJet::Types::NMEA0183Types::PressureShort pressure, HamJet::Types::NMEA0183Types::TemperatureBipolarShortish temperature, HamJet::Types::NMEA0183Types::TransducerSwitchState levelok, HamJet::Types::NMEA0183Types::JetID jetid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::TransducerJetHydraulicOil; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct TransducerFeedback : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::PercentageBipolar Steering = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::PercentageBipolar Reverse = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::GearboxState Gearbox = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();

    /// Create a new, unfilled sentence
    TransducerFeedback() {};

    /// Create a new sentence filled with the given values
    TransducerFeedback(HamJet::Types::NMEA0183Types::PercentageBipolar steering, HamJet::Types::NMEA0183Types::PercentageBipolar reverse, HamJet::Types::NMEA0183Types::GearboxState gearbox, HamJet::Types::NMEA0183Types::JetID jetid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::TransducerFeedback; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct TransducerDemand : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::PercentageBipolar Steering = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::PercentageBipolar Reverse = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::PercentageUnipolar Throttle = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageUnipolar>();
    HamJet::Types::NMEA0183Types::ControlStationID InControlStation = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::NMEA0183Types::GearboxState Gearbox = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();

    /// Create a new, unfilled sentence
    TransducerDemand() {};

    /// Create a new sentence filled with the given values
    TransducerDemand(HamJet::Types::NMEA0183Types::PercentageBipolar steering, HamJet::Types::NMEA0183Types::PercentageBipolar reverse, HamJet::Types::NMEA0183Types::PercentageUnipolar throttle, HamJet::Types::NMEA0183Types::ControlStationID incontrolstation, HamJet::Types::NMEA0183Types::GearboxState gearbox, HamJet::Types::NMEA0183Types::JetID jetid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::TransducerDemand; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct TimeAndDate : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::TimeInDay UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
    HamJet::Types::NMEA0183Types::ValidatedUInt8 Day = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
    HamJet::Types::NMEA0183Types::ValidatedUInt8 Month = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();
    HamJet::Types::NMEA0183Types::ValidatedUInt16 Year = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt16>();
    HamJet::Types::NMEA0183Types::ValidatedInt8 LocalHours = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedInt8>();
    HamJet::Types::NMEA0183Types::ValidatedUInt8 LocalMinutes = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidatedUInt8>();

    /// Create a new, unfilled sentence
    TimeAndDate() {};

    /// Create a new sentence filled with the given values
    TimeAndDate(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::ValidatedUInt8 day, HamJet::Types::NMEA0183Types::ValidatedUInt8 month, HamJet::Types::NMEA0183Types::ValidatedUInt16 year, HamJet::Types::NMEA0183Types::ValidatedInt8 localhours, HamJet::Types::NMEA0183Types::ValidatedUInt8 localminutes);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::TimeAndDate; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct ActiveFault : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::TimeInDay UTCTime = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TimeInDay>();
    HamJet::Types::NMEA0183Types::UnitType UnitType = HamJet::Types::Default<HamJet::Types::NMEA0183Types::UnitType>();
    HamJet::Types::NMEA0183Types::GUID28 UnitGUID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GUID28>();
    HamJet::Types::NMEA0183Types::NodeNumber NodeID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::NodeNumber>();
    HamJet::Types::NMEA0183Types::FaultFlagsLong Fault = HamJet::Types::Default<HamJet::Types::NMEA0183Types::FaultFlagsLong>();

    /// Create a new, unfilled sentence
    ActiveFault() {};

    /// Create a new sentence filled with the given values
    ActiveFault(HamJet::Types::NMEA0183Types::TimeInDay utctime, HamJet::Types::NMEA0183Types::UnitType unittype, HamJet::Types::NMEA0183Types::GUID28 unitguid, HamJet::Types::NMEA0183Types::NodeNumber nodeid, HamJet::Types::NMEA0183Types::FaultFlagsLong fault);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::ActiveFault; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct JetSensorData : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
    HamJet::Types::NMEA0183Types::TransducerSwitchState BearingOilPressureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::TransducerSwitchState BearingOilTemperatureOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::TemperatureBipolarShortish BearingOilTemperature = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>();
    HamJet::Types::NMEA0183Types::TransducerSwitchState BearingOilLevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();
    HamJet::Types::NMEA0183Types::PressureShort HydraulicOilPressure = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PressureShort>();
    HamJet::Types::NMEA0183Types::TemperatureBipolarShortish HydraulicOilTemperature = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TemperatureBipolarShortish>();
    HamJet::Types::NMEA0183Types::TransducerSwitchState HydraulicOilLevelOK = HamJet::Types::Default<HamJet::Types::NMEA0183Types::TransducerSwitchState>();

    /// Create a new, unfilled sentence
    JetSensorData() {};

    /// Create a new sentence filled with the given values
    JetSensorData(HamJet::Types::NMEA0183Types::JetID jetid, HamJet::Types::NMEA0183Types::TransducerSwitchState bearingoilpressureok, HamJet::Types::NMEA0183Types::TransducerSwitchState bearingoiltemperatureok, HamJet::Types::NMEA0183Types::TemperatureBipolarShortish bearingoiltemperature, HamJet::Types::NMEA0183Types::TransducerSwitchState bearingoillevelok, HamJet::Types::NMEA0183Types::PressureShort hydraulicoilpressure, HamJet::Types::NMEA0183Types::TemperatureBipolarShortish hydraulicoiltemperature, HamJet::Types::NMEA0183Types::TransducerSwitchState hydraulicoillevelok);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::JetSensorData; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct JetSteeringDemand : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::PercentageBipolar SteeringDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::PercentageValidState SteeringDemandIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageValidState>();
    HamJet::Types::NMEA0183Types::ControlStationID InControlStation = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();

    /// Create a new, unfilled sentence
    JetSteeringDemand() {};

    /// Create a new sentence filled with the given values
    JetSteeringDemand(HamJet::Types::NMEA0183Types::PercentageBipolar steeringdemand, HamJet::Types::NMEA0183Types::PercentageValidState steeringdemandisvalid, HamJet::Types::NMEA0183Types::ControlStationID incontrolstation, HamJet::Types::NMEA0183Types::JetID jetid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::JetSteeringDemand; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct JetSteeringFeedback : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::PercentageBipolar SteeringFeedback = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageBipolar>();
    HamJet::Types::NMEA0183Types::ValidState SteeringFeedbackIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();

    /// Create a new, unfilled sentence
    JetSteeringFeedback() {};

    /// Create a new sentence filled with the given values
    JetSteeringFeedback(HamJet::Types::NMEA0183Types::PercentageBipolar steeringfeedback, HamJet::Types::NMEA0183Types::ValidState steeringfeedbackisvalid, HamJet::Types::NMEA0183Types::JetID jetid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::JetSteeringFeedback; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct StationMapping : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::ControlStationID Identifier1 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::HJTypes::ControlStationName Name1 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
    HamJet::Types::NMEA0183Types::ControlStationID Identifier2 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::HJTypes::ControlStationName Name2 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
    HamJet::Types::NMEA0183Types::ControlStationID Identifier3 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::HJTypes::ControlStationName Name3 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
    HamJet::Types::NMEA0183Types::ControlStationID Identifier4 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::HJTypes::ControlStationName Name4 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
    HamJet::Types::NMEA0183Types::ControlStationID Identifier5 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::HJTypes::ControlStationName Name5 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();
    HamJet::Types::NMEA0183Types::ControlStationID Identifier6 = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ControlStationID>();
    HamJet::Types::HJTypes::ControlStationName Name6 = HamJet::Types::Default<HamJet::Types::HJTypes::ControlStationName>();

    /// Create a new, unfilled sentence
    StationMapping() {};

    /// Create a new sentence filled with the given values
    StationMapping(HamJet::Types::NMEA0183Types::ControlStationID identifier1, HamJet::Types::HJTypes::ControlStationName name1, HamJet::Types::NMEA0183Types::ControlStationID identifier2, HamJet::Types::HJTypes::ControlStationName name2, HamJet::Types::NMEA0183Types::ControlStationID identifier3, HamJet::Types::HJTypes::ControlStationName name3, HamJet::Types::NMEA0183Types::ControlStationID identifier4, HamJet::Types::HJTypes::ControlStationName name4, HamJet::Types::NMEA0183Types::ControlStationID identifier5, HamJet::Types::HJTypes::ControlStationName name5, HamJet::Types::NMEA0183Types::ControlStationID identifier6, HamJet::Types::HJTypes::ControlStationName name6);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::StationMapping; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct SystemVersion : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::SystemType SystemType = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SystemType>();
    uint8_t Version = HamJet::Types::Default<uint8_t>();
    static const uint32_t MaxSoftwarePackageVersionLength = 25;
    char SoftwarePackageVersion[MaxSoftwarePackageVersionLength] = { HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>(),
        HamJet::Types::Default<char>() };

    HamJet::Types::NMEA0183Types::Key32 SystemKey = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Key32>();
    uint8_t NumberOfJets = HamJet::Types::Default<uint8_t>();
    uint8_t NumberOfStations = HamJet::Types::Default<uint8_t>();

    /// Create a new, unfilled sentence
    SystemVersion() {};

    /// Create a new sentence filled with the given values
    SystemVersion(HamJet::Types::NMEA0183Types::SystemType systemtype, uint8_t version, const char* softwarepackageversion, uint32_t numSoftwarePackageVersion, HamJet::Types::NMEA0183Types::Key32 systemkey, uint8_t numberofjets, uint8_t numberofstations);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::SystemVersion; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



struct FireFighting : public HamJet::Protocols::NMEA0183Protocol::Sentence
{
    /// Fields:
    HamJet::Types::NMEA0183Types::JetID JetID = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JetID>();
    HamJet::Types::NMEA0183Types::JETfighterState FiFiState = HamJet::Types::Default<HamJet::Types::NMEA0183Types::JETfighterState>();
    HamJet::Types::NMEA0183Types::SwitchState FiFiFault = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SwitchState>();
    HamJet::Types::NMEA0183Types::GearboxState Gearbox = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxState>();
    HamJet::Types::NMEA0183Types::GearboxRatio FiFiRatio = HamJet::Types::Default<HamJet::Types::NMEA0183Types::GearboxRatio>();
    HamJet::Types::NMEA0183Types::PercentageShorter FiFiThrottleDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::PercentageShorter>();
    HamJet::Types::NMEA0183Types::Signal PumpStationThrottleDemand = HamJet::Types::Default<HamJet::Types::NMEA0183Types::Signal>();
    HamJet::Types::NMEA0183Types::SwitchState FiFiClutch = HamJet::Types::Default<HamJet::Types::NMEA0183Types::SwitchState>();
    HamJet::Types::NMEA0183Types::ValidState DataIsValid = HamJet::Types::Default<HamJet::Types::NMEA0183Types::ValidState>();

    /// Create a new, unfilled sentence
    FireFighting() {};

    /// Create a new sentence filled with the given values
    FireFighting(HamJet::Types::NMEA0183Types::JetID jetid, HamJet::Types::NMEA0183Types::JETfighterState fifistate, HamJet::Types::NMEA0183Types::SwitchState fififault, HamJet::Types::NMEA0183Types::GearboxState gearbox, HamJet::Types::NMEA0183Types::GearboxRatio fifiratio, HamJet::Types::NMEA0183Types::PercentageShorter fifithrottledemand, HamJet::Types::NMEA0183Types::Signal pumpstationthrottledemand, HamJet::Types::NMEA0183Types::SwitchState fificlutch, HamJet::Types::NMEA0183Types::ValidState dataisvalid);

    /// @return  The ID for this sentence.
    ///
    SentenceID ID() const { return SentenceID::FireFighting; }

    // PENDING: Calculate maximum encoded size. For now we don't really care. Set to frame's max
    static const uint32_t MaxEncodedSize = HamJet::Protocols::BaseProtocol::NMEA0183Frame::MaximumLength;

    /// Encode the contents of the sentence into bytes
    int32_t PackIntoBytes( HamJet::Types::NMEA0183Types::TalkerID talkerID, uint8_t* pbuffer, uint32_t bufferCapacity ) const override;

    /// Decode the contents of the sentence
    /// If the Sentence ID does not match this will have no effect and will return false.
    ///
    bool Decode( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame ) override;

};



}
}
}
// namespace HamJet::Protocols::NMEA0183Protocol


