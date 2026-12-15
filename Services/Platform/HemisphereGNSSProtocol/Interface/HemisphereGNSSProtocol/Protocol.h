/// HemisphereGNSS message structures.
///
/// @file   Protocol.h
/// @date   11/10/2017
///

#pragma once

// Includes
#include "HemisphereGNSSProtocol/Types.h"
#include "HemisphereGNSSProtocol/Message.h"

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace HemisphereGNSSProtocol
{
struct GNSSPosition : public Message
{
public:

    GNSSPosition() : AgeOfDiff( 0 ), NumOfSats( 0 ), Latitude( 0.0 ), Longitude( 0.0 ),
        VNorth( 0.0 ), VEast( 0.0 ), NavMode( NavigationMode::NoFix ), ExtendedAgeOfDiff( 0 )
    {
    }

    uint8_t AgeOfDiff;
    uint8_t NumOfSats;
    double Latitude;
    double Longitude;
    float VNorth;
    float VEast;
    NavigationMode NavMode;
    uint16_t ExtendedAgeOfDiff;

    /// @see Message::Decode
    ///
    bool Decode( const HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame& frame ) override;

private:
    // The sizes of each field, in the order they appear in the message
    static const uint32_t AgeOfDiffBitCount = 8;
    static const uint32_t NumOfSatsBitCount = 8;
    static const uint32_t GPSWeekBitCount = 16;
    static const uint32_t GPSTimeOfWeekBitCount = 64;
    static const uint32_t LatitudeBitCount = 64;
    static const uint32_t LongitudeBitCount = 64;
    static const uint32_t HeightBitCount = 32;
    static const uint32_t VNorthBitCount = 32;
    static const uint32_t VEastBitCount = 32;
    static const uint32_t VUpBitCount = 32;
    static const uint32_t StdDevResidualBitCount = 32;
    static const uint32_t NavModeBitCount = 16;
    static const uint32_t ExtendedAgeOfDiffBitCount = 16;

    // Page 350 BIN1 Message. https://www.hemispheregnss.com/wp-content/uploads/2020/08/hemi-trm.pdf
    // The Number of satellites used in the GPS solution range is 0 - 255.
    static constexpr uint8_t MaxNumberOfSatellites = 255;
};

struct GPSDOPs : public Message
{
public:
    GPSDOPs() : HDOPTimesTen( 0 ) {}
    uint16_t HDOPTimesTen;

    /// @see Message::Decode
    ///
    bool Decode( const HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame& frame ) override;

private:
    // The sizes of each field, in the order they appear in the message
    static const uint32_t MaskSatsTrackedBitCount = 32;
    static const uint32_t MaskSatsUsedBitCount = 32;
    static const uint32_t GPSUTCDiffBitCount = 16;
    static const uint32_t HDOPTimesTenBitCount = 16;
    static const uint32_t VDOPTimesTenBitCount = 16;
    static const uint32_t WAASPRNBitmaskBitCount = 16;
};

// Global data

// Macros

// Functions
} // namespace BaseProtocol
} // namespace Protocols
} // namespace HamJet