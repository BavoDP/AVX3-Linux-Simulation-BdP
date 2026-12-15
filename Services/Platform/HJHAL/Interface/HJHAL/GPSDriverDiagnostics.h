/// Diagnostics interface for GPS Driver.
///
/// @file   GPSDriverDiagnostics.h
/// @date   14/02/2018
///

#ifndef __GPSDRIVERDIAGNOSTICS_H__
#define __GPSDRIVERDIAGNOSTICS_H__

// Includes
#include <stdint.h>
#include "HJTypes/Types.h"

// Defines

// Types

namespace HamJet {
namespace Drivers
{
class GPSDriverDiagnostics
{
public:


    GPSDriverDiagnostics()
    { }

    // Diagnostic Attributes

    /// The Software Version reported by the GPS Device
    ///
    virtual const char* SoftwareVersion() const
    {
        static const char* DefaultSoftwareVersion = "Invalid";
        return DefaultSoftwareVersion;
    }

    /// The Latitude reported by the GPS Device
    ///
    virtual HamJet::Types::HJTypes::AngleDegreesBipolarLong Latitude() const
    {
        return HamJet::Types::HJTypes::AngleDegreesBipolarLong::NotFitted;
    }

    /// The Longitude reported by the GPS Device
    ///
    virtual HamJet::Types::HJTypes::AngleDegreesBipolarLong Longitude() const
    {
        return HamJet::Types::HJTypes::AngleDegreesBipolarLong::NotFitted;
    }

    /// The Heading reported by the GPS Device. 0 is North.
    ///
    virtual HamJet::Types::HJTypes::AngleDegrees Heading() const
    {
        return HamJet::Types::HJTypes::AngleDegrees::NotFitted;
    }

    /// The Fix Status reported by the GPS Device
    ///
    virtual HamJet::Types::HJTypes::PositionFixStatus FixStatus() const
    {
        return HamJet::Types::HJTypes::PositionFixStatus::NotFitted;
    }

    /// The HDOP (Horizontal Dilution of Precision) reported by the GPS Device
    ///
    virtual HamJet::Types::HJTypes::PercentageLowShort HDOP() const
    {
        return HamJet::Types::HJTypes::PercentageLowShort::NotFitted;
    }

    /// The Number of Satellites reported by the GPS Device
    ///
    virtual HamJet::Types::HJTypes::CountShorter SatelliteCount() const
    {
        return HamJet::Types::HJTypes::CountShorter::NotFitted;
    }

    virtual HamJet::Types::HJTypes::HeadingMode HeadingMode() const
    {
        return HamJet::Types::HJTypes::HeadingMode::NotFitted;
    }

    /// Elapsed time in the current Fix Status
    ///
    virtual HamJet::Types::HJTypes::TimeIntervalUltraHigh FixStatusTime()
    {
        return HamJet::Types::HJTypes::TimeIntervalUltraHigh::NotFitted;
    }
};

}   // namespace Drivers
}   // namespace HamJet


#endif // __GPSDRIVERDIAGNOSTICS_H__
