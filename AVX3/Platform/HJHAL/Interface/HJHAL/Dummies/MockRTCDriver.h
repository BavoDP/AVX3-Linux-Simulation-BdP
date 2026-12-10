/// A mock RTCDriver for use in Unit Tests.
///
/// @file   MockRTCDriver.h
/// @date   11/10/2019
///

#pragma once

#include <stdint.h>

#include "HJHAL/RTCDriver.h"

namespace HamJet {
namespace Drivers
{

class MockRTCDriver : public RTCDriver
{
public:
    /// RTCDriver mock implementation
    MockRTCDriver();

    /// @see RTCDriver::Time
    ///
    bool Time( HamJet::Types::HJTypes::UnixTime& time, HamJet::Types::HJTypes::CentiSeconds& centiSeconds ) const override;

    /// @see RTCDriver::SetTime
    ///
    bool SetTime( HamJet::Types::HJTypes::UnixTime time, HamJet::Types::HJTypes::CentiSeconds centiSeconds ) override;

private:
    HamJet::Types::HJTypes::UnixTime _currentTime;
    HamJet::Types::HJTypes::CentiSeconds _currentCentiSeconds;

public:
    // Mock control functions

    // Add some seconds...
    void Advance( uint32_t seconds );

    // Make it all bung...
    void Invalidate();
};

}
}
// namespace HamJet::Drivers
