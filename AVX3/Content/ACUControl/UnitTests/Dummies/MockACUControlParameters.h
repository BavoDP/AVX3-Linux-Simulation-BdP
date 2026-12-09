/// Mocks the Parameters and Configuration in this Node for Unit Tests.
///
/// Not really a 'Mock' in the true sense of the word - just really provides an easy way for
/// us to change Parameters and get new values for them into the Unit Tests.
///
/// @file   MockACUControlParameters.h
/// @date   16/02/2018
///

#pragma once

// Includes
#include "ACUControlParameters.h"


// Defines

// Types
namespace AVX3
{
class MockACUControlParameters
{
public:
    // Configuration
    static bool RTCMIsFitted;

    // AH Reference
    static HamJet::Types::HJTypes::UnityScalarBipolarLong AHReferenceQw;
    static HamJet::Types::HJTypes::UnityScalarBipolarLong AHReferenceQx;
    static HamJet::Types::HJTypes::UnityScalarBipolarLong AHReferenceQy;
    static HamJet::Types::HJTypes::UnityScalarBipolarLong AHReferenceQz;

    // GPS Antenna Location
    static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetX;
    static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetY;
    static HamJet::Types::HJTypes::LengthBipolar GPSAntennaOffsetZ;

    // PENDING:(WLF:) "Alarms" name taken direct from blueARROW - better name required...
    // Alarms 
    static HamJet::Types::HJTypes::DistanceSuperHighBipolarLong PositionJumpLimit;
    static HamJet::Types::HJTypes::AngleDegrees HeadingJumpLimit;

    // Vessel Characteristics Parameters
    static HamJet::Types::HJTypes::LengthHigh WaterlineLength;

    // Advanced Controls Parameters
    static HamJet::Types::HJTypes::SignalBipolar ZeroInputDeadband;

private:
    // Private constructor as this is a static class
    MockACUControlParameters() = delete;

};

}
// namespace AVX3
