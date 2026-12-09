/// A mock implementation of a uPDriver for use in unit tests.
///
/// @file   MockuPDriver.mock.cpp
/// @date   06/05/2016
///

#include "HJHAL/Dummies/MockuPDriver.h"
#include "HamRTime/Math/Arithmetic.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types::HJTypes;

// Static instance, this is a Highlander so we can just instantiate it here and everyone else can see it,
// without needing to create an instance themselves.
namespace
{
    MockuPDriver theOneAndOnly;
}

// uPDriver mock implementation
HamJet::Types::HJTypes::ResetType uPDriver::LastReset = ResetType::Normal;
/// 'Unlock' key that must be in a 'Command Reset Processor' Boot Message for the Reset-To-Boot
/// to be actioned.
/// Key is 5 ASCII readable bytes.
const char* uPDriver::ResetUnlockKey = "OFFON";


MockuPDriver::MockuPDriver() :
    _mockedTickCount( 0),
    _resetCount(0)
{
}

void MockuPDriver::Reset(ResetType type)
{
    LastReset = type;
    _resetCount++;
}

void MockuPDriver::FeedWatchdog()
{
    // PENDING: Implement if needed
}

void MockuPDriver::Delay(uint16_t usec)
{
    usec = HamJet::RTE::Math::Min( usec, MaximumDelay );
    _mockedTickCount += usec;
}

uint16_t MockuPDriver::GetTickCount()
{
    /// Emulate a 16-bit timer
    return static_cast<uint16_t>( _mockedTickCount );
}

uint32_t MockuPDriver::GetFullTickCount()
{
    return _mockedTickCount;
}

void MockuPDriver::SetMockedTickCount(uint16_t tickCount)
{
    _mockedTickCount = tickCount;
}
