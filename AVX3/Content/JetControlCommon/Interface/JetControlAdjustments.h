/// Defines the Adjustments Interface required by the Jet Control Common library.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HamRTime/ErrorNo.h"


// Types
namespace AVX3
{
class JetControlAdjustments
{
public:
    static ErrorNo Status();
    // Get the Steering Open Loop Current Adjustment in terms of ABSOLUTE Current Percentage.
    static HamJet::Types::HJTypes::PercentageShortBipolar SteeringOpenLoopCurrentAdjustment();
    // Get the SteeringOpen Loop Pulse Time Adjustment in terms of ABSOLUTE Duration Percentage.
    static HamJet::Types::HJTypes::PercentageShortBipolar SteeringOpenLoopPulseTimeAdjustment();
    // Get the Reverse Open Loop Current Adjustment in terms of ABSOLUTE Current Percentage.
    static HamJet::Types::HJTypes::PercentageShortBipolar ReverseOpenLoopCurrentAdjustment();
    // Get the Reverse Open Loop Pulse Time Adjustment in terms of ABSOLUTE Duration Percentage.
    static HamJet::Types::HJTypes::PercentageShortBipolar ReverseOpenLoopPulseTimeAdjustment();

private:
    JetControlAdjustments() = delete;
};

}
// namespace AVX3
