/// A mock implementation of a GPSDriver for use in ACUControl Unit Tests.
///

#pragma once

#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"
#include "HamRTime/Math/Math.h"

namespace MockGPSDriver
{

inline double Latitude = HUGE_VAL;
inline double Longitude = HUGE_VAL;
inline float VelocityNorth = NAN;
inline float VelocityEast = NAN;
inline HamJet::Types::HJTypes::PercentageLowShort HDOP = HamJet::Types::HJTypes::PercentageLowShort::Error;
inline uint8_t SatelliteCount = UINT8_MAX;
inline HamJet::Types::HJTypes::PositionFixStatus  FixStatus = HamJet::Types::HJTypes::PositionFixStatus::NoFix;
inline HamJet::Types::HJTypes::TimeIntervalUltraHigh FixStatusTime = HamJet::Types::HJTypes::TimeIntervalUltraHigh::Error;
inline float Heading = NAN;
inline HamJet::Types::HJTypes::HeadingMode HeadingMode = HamJet::Types::HJTypes::HeadingMode::Error;
inline HamJet::Types::HJTypes::TimeIntervalUltraHigh HeadingModeTime = HamJet::Types::HJTypes::TimeIntervalUltraHigh::Error;
inline float RateOfTurn = NAN;
inline const char* pSoftwareVersion = "Unknown";

inline ErrorNo Status = ErrorNo::ErrorOK;

}
// namespace MockGPSDriver
