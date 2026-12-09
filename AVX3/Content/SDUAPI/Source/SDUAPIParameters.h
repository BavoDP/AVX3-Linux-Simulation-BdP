/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// @file   SDUAPIParameters.h
/// @date   11/12/17
///

#pragma once

// Includes
#include "DataItem.h"

// Defines

// Types
namespace AVX3
{
    class SDUAPIParameters
    {
    public:
        static void Init();

        static HamJet::Types::HJTypes::AutopilotInputType InputType();

        static HamJet::Types::HJTypes::TimeIntervalShort BangBangInputSlewRate();

        static HamJet::Types::HJTypes::VoltageBipolar AnalogInputPort();

        static HamJet::Types::HJTypes::VoltageBipolar AnalogInputMid();

        static HamJet::Types::HJTypes::VoltageBipolar AnalogInputStarboard();

        static HamJet::Types::HJTypes::AutopilotFeedbackType FeedbackType();

        static HamJet::Types::HJTypes::VoltageBipolar FeedbackVoltagePort();

        static HamJet::Types::HJTypes::VoltageBipolar FeedbackVoltageMid();

        static HamJet::Types::HJTypes::VoltageBipolar FeedbackVoltageStarboard();

        static HamJet::Types::HJTypes::Frequency FeedbackFrequencyPort();

        static HamJet::Types::HJTypes::Frequency FeedbackFrequencyMid();

        static HamJet::Types::HJTypes::Frequency FeedbackFrequencyStarboard();

        static HamJet::Types::HJTypes::PercentageUnipolar FeedbackDutyCyclePort();

        static HamJet::Types::HJTypes::PercentageUnipolar FeedbackDutyCycleMid();

        static HamJet::Types::HJTypes::PercentageUnipolar FeedbackDutyCycleStarboard();

        static HamJet::Types::HJTypes::CurrentUltraLow FeedbackCurrentPort();

        static HamJet::Types::HJTypes::CurrentUltraLow FeedbackCurrentMid();

        static HamJet::Types::HJTypes::CurrentUltraLow FeedbackCurrentStarboard();

        static HamJet::Types::HJTypes::PercentageUnipolar FeedbackOutputMonitorTolerance();

        static bool AutopilotIsFitted();

        static HamJet::Types::HJTypes::AnalogOutputSource AutopilotFeedbackSource();

        static bool IsProvidingExtendedVesselIO();

    private:
        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<HamJet::Types::HJTypes::AutopilotInputType> _inputType;
        static DataItem<HamJet::Types::HJTypes::TimeIntervalShort> _bangBangInputSlewRate;
        static DataItem<HamJet::Types::HJTypes::VoltageBipolar> _analogInputPort;
        static DataItem<HamJet::Types::HJTypes::VoltageBipolar> _analogInputMid;
        static DataItem<HamJet::Types::HJTypes::VoltageBipolar> _analogInputStarboard;

        static DataItem<HamJet::Types::HJTypes::AutopilotFeedbackType> _feedbackType;
        static DataItem<HamJet::Types::HJTypes::VoltageBipolar> _feedbackVoltagePort;
        static DataItem<HamJet::Types::HJTypes::VoltageBipolar> _feedbackVoltageMid;
        static DataItem<HamJet::Types::HJTypes::VoltageBipolar> _feedbackVoltageStarboard;
        static DataItem<HamJet::Types::HJTypes::Frequency> _feedbackFrequencyPort;
        static DataItem<HamJet::Types::HJTypes::Frequency> _feedbackFrequencyMid;
        static DataItem<HamJet::Types::HJTypes::Frequency> _feedbackFrequencyStarboard;
        static DataItem<HamJet::Types::HJTypes::PercentageUnipolar> _feedbackDutyCyclePort;
        static DataItem<HamJet::Types::HJTypes::PercentageUnipolar> _feedbackDutyCycleMid;
        static DataItem<HamJet::Types::HJTypes::PercentageUnipolar> _feedbackDutyCycleStarboard;
        static DataItem<HamJet::Types::HJTypes::CurrentUltraLow> _feedbackCurrentPort;
        static DataItem<HamJet::Types::HJTypes::CurrentUltraLow> _feedbackCurrentMid;
        static DataItem<HamJet::Types::HJTypes::CurrentUltraLow> _feedbackCurrentStarboard;
        static DataItem<HamJet::Types::HJTypes::PercentageUnipolar> _feedbackOutputMonitorTolerance;

        static DataItem<bool> _autopilotIsFitted;
        static DataItem<HamJet::Types::HJTypes::AnalogOutputSource> _autopilotFeedbackSource;

        static DataItem<bool> _isProvidingExtendedVesselIO;

    };

}
