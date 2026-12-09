/// Manages the Jet Axes Indicators corresponding to the state of the Steering Axis
/// and Reverse Axis of the Jet for the LCU.
///
/// Indicators include:
///    Jet Steering Trackbar
///    Jet Reverse Trackbar
///    Trackbar center indicator
///

#pragma once

// Includes
#include "JetAxesLamp.h"

#include "AVX3SystemModel/SystemModel.h"


namespace AVX3
{
class LocalJetAxesLamp : public JetAxesLamp
{

public:
    /// Use the base JetAxesLamp::Init().
    /// There is nothing special required for the LocalJetAxesLamp.

    /// Handle PropulsionIndicationFeedbackUpdated function.
    ///
    /// @attribute Handler(IndicationFeedbackUpdated, Function)
    ///
    static void HandleIndicationFeedbackUpdated( HamJet::Models::SystemModels::AVX3::PropulsionLine &propulsionLine,
                                                 const HamJet::Models::SystemModels::AVX3::SourceEvents& eventFlags );

    /// Tick at the `JetAxesLamp::_TickPeriod`
    ///
    /// @attribute Handler(CommandTick, 100)
    ///
    static void Tick();

private:
    // Private constructor as this is a static class
    LocalJetAxesLamp() = delete;

};

}
// namespace AVX3
