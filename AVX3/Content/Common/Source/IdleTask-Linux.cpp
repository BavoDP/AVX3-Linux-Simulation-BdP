/// Real-time node application Idle class and loop.
///
/// 
///
/// @file   IdleTask-Linux.cpp
/// @date   21/07/2016
///

// Includes
#include "IdleTask.h"

#include <stdint.h>
#include <unistd.h>
#include "HamRTime/Memory/SystemHeap.h"
#include "HamRTime/OSAL.h"
#include "HamRTime/Blocking/Event.h"
#include "HamRTime/Timing/SystemTick.h"

using HamJet::RTE::OSAL;
using HamJet::RTE::Blocking::Event;
using HamJet::RTE::Timing::SystemTick;

// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation

namespace AVX3
{
    void IdleTask::Init(HamJet::RTE::Blocking::EventGroup* pEventGroup)
    {
        static Event mainTick = pEventGroup->MakeEvent();
        SystemTick::Init(1, &mainTick);
    }

    void IdleTask::Start()
    {
        volatile uint32_t idleCounter = 0;
        // Lock the system heap: no 'new' calls allowed from here on out
        HamJet::RTE::Memory::SystemHeap::Lock();

        for (;;)
        {
            // Power down can go here if supported

            // Stack checking can go here if supported

            // Linux idle threads need to be slept because priorities are
            // not used
            usleep( 500 * 1000 );
            idleCounter = idleCounter + 1;
        }
    }

} // namespace AVX3
