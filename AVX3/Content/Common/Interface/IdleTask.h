/// Application Idle class and loop.
///

#pragma once

// Includes
#include "HamRTime/Blocking/EventGroup.h"


// Defines & Macros

// Types

namespace AVX3
{
    /// Application Idle class and loop.
    ///
    class IdleTask
    {
    public:
        static void Init( HamJet::RTE::Blocking::EventGroup* peventGroup );
        static void Start();

    private:
        /// Private constructor as this is a static class
        IdleTask() = delete;
        ~IdleTask() = default;

    };

}
// namespace AVX3
