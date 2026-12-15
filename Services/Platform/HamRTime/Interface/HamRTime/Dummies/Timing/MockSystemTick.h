/// The way we mock the System Tick for unit tests is to stub out winmm.lib,
/// which then leaves us free to manually tick it when required.
/// Note that to test a class that call SystemTick::Wait, you'll need to call
/// MockSystemTick::Wait() in a separate thread.
///

#pragma once

#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Timing/SystemTick.h"

namespace HamJet {
namespace RTE {
namespace Timing
{
class MockSystemTick : public SystemTick
{
public:
    /// Tick the System clock forward by one ms
    ///
    static void Tick();

    /// Tick the System Clock forward by a number of ms
    ///
    static void Wait( uint32_t ms );

    /// Fast forward the tickcounter by a number of ms
    /// Only expose this method here for unit testing.
    static void Spin( uint32_t ms );

private:
    static HamJet::RTE::Blocking::EventGroup* _pEventGroup;
};

}
}
}
