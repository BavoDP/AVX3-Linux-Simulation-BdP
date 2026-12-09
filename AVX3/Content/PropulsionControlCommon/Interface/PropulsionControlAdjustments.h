/// Defines the Adjustments Interface required by the Propulsion Control Common library.

#pragma once

// Includes
#include "HJTypes/Types.h"

// Types
namespace AVX3
{
    class PropulsionControlAdjustments
    {
    public:

        // Accessor methods for Adjustments - All values are guaranteed to be 'In Range'
        // Even tho' these are short (maybe one-line) functions, we still put them in the .cpp file
        // so that they can be mocked by Unit Tests (and we mock them mercilessly!)

        static HamJet::Types::HJTypes::PercentageShortBipolar PropulsionLineThrottleOutputMinimum();
        static HamJet::Types::HJTypes::PercentageShortBipolar PropulsionLineThrottleOutputMaximum();
        static HamJet::Types::HJTypes::PercentageShortBipolar PropulsionLineSteeringOpenLoopCurrent();
        static HamJet::Types::HJTypes::PercentageShortBipolar PropulsionLineSteeringOpenLoopPulseTime();
        static HamJet::Types::HJTypes::PercentageShortBipolar PropulsionLineReverseOpenLoopCurrent();
        static HamJet::Types::HJTypes::PercentageShortBipolar PropulsionLineReverseOpenLoopPulseTime();
        static HamJet::Types::HJTypes::Discrete PropulsionLineForceOpenLoopBackup();
        // 'DPOverride' overrides *ALL* DPs for *THIS* Propulsion-Line only
        static HamJet::Types::HJTypes::Discrete DPOverride();

        /// Get the Minimum Throttle Adjustment in terms of ABSOLUTE Throttle.
        static HamJet::Types::HJTypes::PercentageBipolar ThrottleOutputMinimumAdjustment();

        /// Get the Maximum Throttle Adjustment in terms of ABSOLUTE Throttle.
        static HamJet::Types::HJTypes::PercentageBipolar ThrottleOutputMaximumAdjustment();

        static HamJet::Types::HJTypes::PercentageBipolar ThrottleOutputAbsoluteAdjustment(
            HamJet::Types::HJTypes::PercentageShortBipolar& throttleAdjustment );

        static HamJet::Types::AVX3Types::PropulsionLinePowerModeLock PropulsionLinePowerModeLock();

    private:
        PropulsionControlAdjustments() = delete;

    };

}
