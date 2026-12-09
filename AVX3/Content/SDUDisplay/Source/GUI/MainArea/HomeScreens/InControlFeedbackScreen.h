/// Static class to manage the InControl Feedback Screen in the MainScreen area
///

#pragma once

// Includes
#include <stdint.h>
#include "GUI/StandardFeedbackViewModel.h"
#include "VesselViewModel.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "HJHAL/PipeDriver.h"
#include "HamRTime/Collections/List.h"
#include "HamRTime/Utilities/ChangeFilter.h"
// Defines

// Types

namespace AVX3
{
class InControlFeedbackScreen
{
public:
    /// Refresh all ViewModels in this manager
    ///
    static void Refresh();

    /// Update the Feedback from the system model
    /// Done periodically
    ///
    /// @attribute Handler(CommandTick, 50)
    ///
    static void UpdateFeedback();

private:
    // Private constructor as this is a static class
    InControlFeedbackScreen() = delete;
    ~InControlFeedbackScreen() = delete;

    static StandardFeedbackViewModel _standardFeedbackViewModel;
    static VesselViewModel _vesselViewModel;

    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _portReverse;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _portInnerReverse;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _centreReverse;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _stbdInnerReverse;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _stbdReverse;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::Signal> _portThrottle;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::Signal> _portInnerThrottle;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::Signal> _centreThrottle;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::Signal> _stbdInnerThrottle;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::Signal> _stbdThrottle;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageBipolar> _steering;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageShort> _portElectricThrottleContribution;
    static HamJet::RTE::Utilities::ChangeFilter<HamJet::Types::HJTypes::PercentageShort> _stbdElectricThrottleContribution;
};

}
