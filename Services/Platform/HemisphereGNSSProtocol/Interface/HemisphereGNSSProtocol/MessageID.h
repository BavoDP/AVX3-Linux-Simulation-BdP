/// HemisphereGNSS Message IDs.
///
/// @file   MessageID.h
/// @date   11/10/2017
///

#ifndef __HEMISPHEREGNSS_MESSAGEID_H__
#define __HEMISPHEREGNSS_MESSAGEID_H__

// Includes
#include <stdint.h>

// Defines

// Types
namespace HamJet {
namespace Protocols {
namespace HemisphereGNSSProtocol
{
/// Hemisphere GNSS Binary Message IDs
/// The actual values match the value on the wire.
///
/// Taken from the V104s GPS Compass User Guide
/// Part No. 875 - 0346 - 0 Rev.A2
/// Table 3-4: Binary messages
enum class MessageID : uint8_t
{
    GNSSPosition = 1,
    GPSDOPs = 2,
    SBAS = 80,
    SBASEphemeris = 93,
    IonosphereAndUTCConversion = 94,
    SatelliteEphemeris = 95,
    CodeAndCarrierPhase = 96,
    ProcessorStatistics = 97,
    SatellitesAndAlmanac = 98,
    GPSDiagnostics = 99,
    MaximumMessageID,
    Unknown = MaximumMessageID
};

} // namespace HemisphereGNSSProtocol
} // namespace Protocols
} // namespace HamJet

#endif //__HEMISPHEREGNSS_MESSAGEID_H__
