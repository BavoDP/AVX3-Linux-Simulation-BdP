/// A mock CANDriver for use in unit tests.
///
/// @file   MockCANDriver.h
/// @date   14/12/2015
///

#pragma once

#include <stdint.h>
#include <string.h>

#include "HJHAL/CANDriver.h"
#include "HamRTime/Collections/List.h"

namespace HamJet {
namespace Drivers
{
class MockCANDriver : public CANDriver
{
public:
    /// CANDriver mock implementation
    ///
    MockCANDriver();

    /// @see CANDriver::Send
    ///
    bool Send( const HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

    /// @see CANDriver::Fetch
    ///
    bool Fetch( HamJet::Protocols::BaseProtocol::CANFrame& frame ) override;

    /// @see CANDriver::HasFramesToFetch
    ///
    bool HasFramesToFetch() override;

    /// @see CANDriver::DumpCounters
    ///
    void DumpCounters() override;

    /// @see CANDriver::ApplyFilter
    ///
    void ApplyFilter( CANFrameFilter filter ) override;

private:
    bool _sendWillReturn = true;
    bool _hasFramesToFetch = false;
    bool _fetchWillReturn = true;
    HamJet::Protocols::BaseProtocol::CANFrame _frame = HamJet::Protocols::BaseProtocol::CANFrame();
    uint32_t _sendTemporaryReturnCount;
    bool _sendWillFinallyReturn;

public:
    // Mock control functions
    /// Send will return this value until it is set otherwise
    ///
    void SendWillReturn(bool value);

    /// Send will return a temporary value until it is set otherwise
    /// or send is called n times, at which point it will return the final
    /// value until it is set otherwise.
    ///
    void SendWillReturnNTimesAndThen( bool tempValue, uint32_t n, bool finalValue );

    /// HasFramesToFetch will return this value until it is set otherwise
    ///
    void HasFramesToFetchWillReturn(bool value);

    /// Fetch will return this value until it is set otherwise
    ///
    void FetchWillReturn(bool value);

    /// Initialise the Mocked Frame
    ///
    void InitMockedFrame();

    /// Set the mocked frame to some configurable value
    ///
    void SetMockedFrame(uint32_t identifier, uint8_t dlc, uint8_t* data);

    /// Set the mocked frame time stamp
    ///
    void SetMockedFrameTimeStamp(uint32_t timeStamp);

    // This number can grow for future unit tests, but be careful shrinking it!
    static const uint32_t TransmittedFrameCapacity = 2;
    // A record of all of the frames transmitted by this Mock CAN Driver
    HamJet::RTE::Collections::List<HamJet::Protocols::BaseProtocol::CANFrame> TransmittedFrames;

};
}
}
