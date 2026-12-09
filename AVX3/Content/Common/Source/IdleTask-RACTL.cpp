/// Real-time node application Idle class and loop.
///

// Includes
#include "IdleTask.h"

#include <stdint.h>
#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Timing/SystemTick.h"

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
            // Power down can go here if supported

            // Stack checking can go here if supported

            idleCounter = idleCounter + 1;
        }
    }

}
// namespace AVX3
