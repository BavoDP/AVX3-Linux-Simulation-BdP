#pragma once

namespace AVX3::PropulsionControl
{
    enum class PowertrainStatus
    {
        Invalid,
        // In the desired state - may or may not be engaged
        Ready,
        // Transitioning between states:
        WaitingForElectricMachine,
        WaitingForGearboxEngagement,
        WaitingForGearboxDisengagement,
        WaitingForAuxiliaryClutchEngagement,
        WaitingForAuxiliaryClutchDisengagement,
        WaitingForThrottleRamp
    };
}

