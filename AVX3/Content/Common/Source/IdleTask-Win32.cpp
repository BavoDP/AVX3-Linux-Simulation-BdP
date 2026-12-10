/// Simulated node application Idle class and loop.
///

// Includes
#include "IdleTask.h"

#include <stdint.h>
#include "HamRTime/Threading/ThreadHelper.h"
#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/StackChecker.h"

using namespace HamJet::RTE::Diagnostics;

using HamJet::RTE::Threading::ThreadHelper;
using HamJet::RTE::Blocking::Event;
using HamJet::RTE::Timing::SystemTick;


// Defines & Macros

// Types

// Class Implementation

namespace AVX3
{
    void IdleTask::Init(HamJet::RTE::Blocking::EventGroup* peventGroup)
    {
        static Event mainTick = peventGroup->MakeEvent();
        SystemTick::Init(1, &mainTick);
    }

    void IdleTask::Start()
    {
        volatile uint32_t idleCounter = 0;

        for (;;)
        {
            // Win32 idle threads need to be slept because priorities are
            // not used and there can be ALOT of them running at once.
            ThreadHelper::Sleep(500);

            idleCounter++;
        }
    }
}
// namespace AVX3
