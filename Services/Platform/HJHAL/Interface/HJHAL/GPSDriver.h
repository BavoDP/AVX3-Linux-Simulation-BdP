/// GPS Drivers
///
/// Based off the CrescentGPS Driver in the CTL SKIM
/// This driver support both the Hemisphere GNSS Vector Vx0x, the generic NMEA0183
/// and the vShip simulator message protocol but gives preference to the
/// proprietary Hemisphere messages
///
/// NOTE: Expected messages from the supported GPS and the information provided
/// vShip messages:
/// ProprietaryVShipMotion -> velocity
/// ProprietaryVShipRollPitchYaw -> heading, heading mode, rate of turn
/// RecommendedMinimumSpecificGNSSData -> position, hdop, fix status, sat count
///
/// VectorVx0x messages:
/// HemisphereProprietary -> heading, heading mode (see HPR)
/// RateOfTurn -> rate of turn
/// GNSSPosition -> position, velocity, fix status, sat count
/// GPSDOPs -> hdop
///
/// Generic messages:
/// TrueHeading -> heading, heading mode
/// COGAndGroundSpeed -> velocity
/// GPSPositionAndFixData -> position, fix status, sat count, hdop
/// RateOfTurn -> rate of turn
///

#pragma once

// Includes
#include <stdint.h>

#include "GPSDriverDiagnostics.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Timing/ExpiryTimer.h"
#include "HamRTime/Timing/Stopwatch.h"
#include "HJTypes/Types.h"
#include "HJHAL/USARTDriver.h"
#include "BaseProtocol/HemisphereGNSSCodec.h"
#include "BaseProtocol/NMEA0183Codec.h"


// Defines

// Types

namespace HamJet::Drivers
{
/// GPS driver interface.
///
class GPSDriver : public GPSDriverDiagnostics
{
public:

    /// Default constructor for non-normal usage such as Unit Test Mocks
    ///
    GPSDriver() :
        _pusart( nullptr ),
        _gpsType ( HamJet::Types::HJTypes::GPSType::Invalid ),
        _syncToRTC( false )
    { }

    /// Construct and Initialise the Generic GPS Compass driver.
    ///
    /// @param pusart   A pointer to the USART over which to communicate with the GPS.
    ///                 If nullptr, this driver will always report the chip as missing, with all values as 0.
    ///
    explicit GPSDriver( HamJet::Drivers::USARTDriver* pusart );


    void SetGPSType( HamJet::Types::HJTypes::GPSType gpsType );

    /// Function to determine whether the GPSType is a Hemisphere Vector Vxxx GPS/GNSS
    ///
    bool GPSTypeIsHemisphereVectorVxxx();

    /// Latitude in decimal degrees
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the latitude was able to be read, false on failure.
    ///
    bool Latitude( double& degrees );

    /// Longitude in decimal degrees
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the longitude was able to be read, false on failure.
    ///
    bool Longitude( double& degrees );

    /// Velocity north in m/s
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the velocity was able to be read, false on failure.
    ///
    bool VelocityNorth( float& metersPerSecond );

    /// Velocity east in m/s
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the velocity was able to be read, false on failure.
    ///
    bool VelocityEast( float& metersPerSecond );

    /// Horizontal dilution of precision
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the HDOP was able to be read, false on failure.
    ///
    bool HDOP(HamJet::Types::HJTypes::PercentageLowShort& hdop);

    /// Number of satellites used
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the Satellite Count was able to be read, false on failure.
    ///
    bool SatelliteCount(HamJet::Types::HJTypes::CountShorter& satelliteCount);

    /// FixStatus
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the Fix Status was able to be read, false on failure.
    ///
    bool FixStatus(HamJet::Types::HJTypes::PositionFixStatus& fixStatus);

    /// Elapsed time in the current Fix Status
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the Fix Status Time was able to be read, false on failure.
    ///
    bool FixStatusTime(HamJet::Types::HJTypes::TimeIntervalUltraHigh& fixStatusTime);

    /// Heading in radians. 0 is north.  Range 0 to 2PI.
    /// Could belong to a CompassDriver interface instead if we need to support pure GPS units.
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the heading was able to be read, false on failure.
    ///
    bool Heading( float& radians );

    /// Mode the Heading is derived from
    /// Could belong to a CompassDriver interface instead if we need to support pure GPS units.
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the Heading Mode was able to be read, false on failure.
    ///
    bool HeadingMode(HamJet::Types::HJTypes::HeadingMode& headingMode);

    /// Elapsed time in the current Heading Mode
    /// Could belong to a CompassDriver interface instead if we need to support pure GPS units.
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the Heading Mode Time was able to be read, false on failure.
    ///
    bool HeadingModeTime(HamJet::Types::HJTypes::TimeIntervalUltraHigh& headingModeTime);

    /// Rate of turn in rad/s
    /// Could belong to a CompassDriver interface instead if we need to support pure GPS units.
    /// Will not change the value of the reference given on failure.
    ///
    /// @return true if the rate was able to be read, false on failure.
    ///
    bool RateOfTurn( float& radiansPerSecond );

    /// Software version as a null terminated UTF-8 string
    ///
    /// @return true if the Software Version was able to be read, false on failure.
    ///
    bool SoftwareVersion( const char** ppsoftwareVersion );

    /// GPSDriver Status
    ///
    /// @return status of the GPS Driver.
    ///
    ErrorNo Status() const;

    /// Check for any messages sitting in the buffer and decode them all.
    /// Should be called periodically at a reasonably high rate for best results.
    /// Automatically called on an attempt to get a value out of the driver,
    /// which may be good enough for some use cases.
    ///
    void Update();

    // Diagnostic Interface (GPSDriverDiagnostics class) Implementation
    const char* SoftwareVersion() const override;
    HamJet::Types::HJTypes::AngleDegreesBipolarLong Latitude() const override;
    HamJet::Types::HJTypes::AngleDegreesBipolarLong Longitude() const override;
    HamJet::Types::HJTypes::AngleDegrees Heading() const override;
    HamJet::Types::HJTypes::PositionFixStatus FixStatus() const override;
    HamJet::Types::HJTypes::TimeIntervalUltraHigh FixStatusTime() override;
    HamJet::Types::HJTypes::PercentageLowShort HDOP() const override;
    HamJet::Types::HJTypes::CountShorter SatelliteCount() const override;
    HamJet::Types::HJTypes::HeadingMode HeadingMode() const override;

private:
    /// Driver configuration
    HamJet::Drivers::USARTDriver* _pusart;
    HamJet::Types::HJTypes::GPSType _gpsType;
    bool _syncToRTC;

    /// Protocol

    // Message decoding
    HamJet::Protocols::BaseProtocol::HemisphereGNSSCodec _hemisphereCodec;
    HamJet::Protocols::BaseProtocol::NMEA0183Codec _nmea0183Codec;

    /// Decode the NMEA0183 Sentence Frame from the codec. Populates internal data if the message was decoded successfully.
    ///
    void DecodeNMEA0183Frame( HamJet::Protocols::BaseProtocol::NMEA0183Frame& frame );

    /// Decode the Vx0x Binary Message Frame from the codec. Populates internal data if the message was decoded successfully.
    ///
    void DecodeHemisphereGNSSFrame( HamJet::Protocols::BaseProtocol::HemisphereGNSSFrame& frame );

    // The Rate Of Turn from the GPS is bad for the first minute or so on power up, so don't trust it during this time.
    // http://hamctl/trac/ticket/6238
    static const uint32_t _RateOfTurnUntrustedTimeout = 60000;

    // Set the slow rate messages to timeout after 3300ms (the time of three consecutive missed samples + jitter)
    static const uint32_t _SlowRateMessageTimeout = 3300;

    // Set the fast rate messages to timeout after 330ms (the time of three consecutive missed samples + jitter)
    static const uint32_t _FastRateMessageTimeout = 330;

    /// GPS State: The validity of each field depends on whether
    /// we've received the message that contains each set of fields from the GPS
    /// Some GPS's use proprietary message for sending information whilst others
    /// use the generic NMEA0183 message and some use both. Hence there are timers
    /// for the general groupings of the different information. In most case preference
    /// is given to the proprietary messages except in the case of heading.

    HamJet::RTE::Timing::ExpiryTimer _genericVelocityMessageTimer;
    HamJet::RTE::Timing::ExpiryTimer _genericPositionMessageTimer;
    HamJet::RTE::Timing::ExpiryTimer _genericHeadingMessageTimer;
    HamJet::RTE::Timing::ExpiryTimer _genericDOPsMessageTimer;

    HamJet::RTE::Timing::ExpiryTimer _proprietaryVelocityMessageTimer;
    HamJet::RTE::Timing::ExpiryTimer _proprietaryPositionMessageTimer;
    HamJet::RTE::Timing::ExpiryTimer _proprietaryHeadingMessageTimer;
    HamJet::RTE::Timing::ExpiryTimer _proprietaryDOPsMessageTimer;

    HamJet::RTE::Timing::ExpiryTimer _rateOfTurnUntrustedTimer;
    HamJet::RTE::Timing::ExpiryTimer _rateOfTurnMessageTimer;

    // NOTE that we use the specific 'double' value for Infinity (to avoid warnings)
    // These should be checked with "IsFinite" rather than "!IsNaN"
    double _latitude = HUGE_VAL;
    double _longitude = HUGE_VAL;
    float _velocityNorth = NAN;
    float _velocityEast = NAN;

    HamJet::Types::HJTypes::CountShorter _satelliteCount = HamJet::Types::HJTypes::CountShorter::Error;
    HamJet::Types::HJTypes::PositionFixStatus _fixStatus = HamJet::Types::HJTypes::PositionFixStatus::Error;
    HamJet::RTE::Timing::Stopwatch _fixStatusTime;
    HamJet::Types::HJTypes::TimeInterval _differentialAge = HamJet::Types::HJTypes::TimeInterval::Error;

    HamJet::Types::HJTypes::PercentageLowShort _hdop = HamJet::Types::HJTypes::PercentageLowShort::Error;

    float _headingDegrees = NAN;
    HamJet::Types::HJTypes::HeadingMode _headingMode = HamJet::Types::HJTypes::HeadingMode::Error;
    HamJet::RTE::Timing::Stopwatch _headingModeTime;

    float _rateOfTurnDegreesPerMinute = NAN;


    bool _softwareVersionIsKnown = false;
    // This value should be set to the NMEA0183Protocol::HemisphereReceiverInformation::MaxSoftwareVersionLength
    // however to avoid adding NMEA0183Protocol to every project it is not referenced here. However there is a
    // static_assert in the GPSDriver.cpp to check these values are the same
    static constexpr uint32_t _SoftwareVersionLength = 11;
    char _softwareVersion[_SoftwareVersionLength] = "Unknown";
    // No version info from vShip or a generic GPS, but we support it!
    const char* _pAllowedSoftwareVersion = "Allowed";

    // Logging the Vx0x GPS data it was found that the GPS as it
    // transitions from Gyro to GPS mode occasionally sent an
    // 'unknown' packet. In the event there were 5 consecutive sentences
    // as mode as 'unknown' then accept this as correct and don't update the Heading.
    // Otherwise leave the Mode field alone and update the Heading as normal.
    static const uint32_t _UnknownModeGraceThreshold = 5;

    static constexpr float SpeedKnotsToMeterPerSecond = 0.5144439999984337f;
};

}
// namespace HamJet::Drivers
