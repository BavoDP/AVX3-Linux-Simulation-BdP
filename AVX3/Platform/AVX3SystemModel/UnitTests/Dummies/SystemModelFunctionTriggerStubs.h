#pragma once
#include <stdint.h>

namespace HamJet::Models::SystemModels::AVX3::Mocks
{
    class TriggerCallCounts
    {
    public:
        // These get incremented every time the relevant trigger is pulled
        // Feel free to reset to zero as you wish
        static inline uint32_t FeedbackSync;
        static inline uint32_t DemandSync;

    };
}
