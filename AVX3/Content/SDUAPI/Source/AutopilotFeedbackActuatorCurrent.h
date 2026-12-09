/// An Autopilot Feedback Actuator for Current-based Autopilots.
///

#pragma once

// Includes
#include "AutopilotFeedbackActuator.h"


// Defines & Macros

// Types

namespace AVX3
{
    class AutopilotFeedbackActuatorCurrent : public AutopilotFeedbackActuator
    {
    public:
        /// Check in advance whether the parameters are supported.
        /// Invalid parameters may still be used, but the resulting Actuator will have an Invalid Status.
        ///
        static bool ParametersAreSupported( const CurrentRange& range,
                                            HamJet::Drivers::HWMap::AACChannel outputChannel );


        /// Constructor for a Current-based Autopilot Feedback actuator
        /// Output will not actually be enabled until first call to 'SetOutput()'
        ///
        /// @param outputHardware   Hardware for the Actuator Output
        /// @param range            The Range for the Actuator Output
        ///
        AutopilotFeedbackActuatorCurrent( const AutopilotFeedbackOutputHardware& outputHardware,
                                          const CurrentRange& range );

        /// Destructor for a Current-based Autopilot Feedback actuator
        /// Returns the Output Hardware to a 'default' state
        ///
        ~AutopilotFeedbackActuatorCurrent() override;

        /// @see AutopilotFeedbackActuator::TypeOfAutopilotFeedback
        ///
        HamJet::Types::HJTypes::AutopilotFeedbackType TypeOfAutopilotFeedback() const override { return HamJet::Types::HJTypes::AutopilotFeedbackType::Current; }

        /// @see AutopilotFeedbackActuator::SetOutput
        ///
        void SetOutput( HamJet::Types::HJTypes::PercentageBipolar output ) override;

        /// @see AutopilotFeedbackActuator::UpdateOutputMonitor
        ///
        void UpdateOutputMonitor() override;

        /// @see AutopilotFeedbackActuator::MonitoredOutputVoltage
        ///
        HamJet::Types::HJTypes::VoltageBipolar MonitoredOutputVoltage() const override { return HamJet::Types::HJTypes::VoltageBipolar::NotFitted; }

    private:
        const AutopilotFeedbackOutputHardware& _OutputHardware;

        // Spans are ALWAYS symmetrical about the mid point - enforced by ParametersAreSupported()
        const CurrentRange _Range;
        const bool _IsInverted;
        const HamJet::Types::HJTypes::CurrentUltraLow _MinimumOutputValue;
        const HamJet::Types::HJTypes::CurrentUltraLow _MaximumOutputValue;

        // Current-based Actuators use a DAC in combination with an AAC that can
        // output one of a number of Voltage/Current ranges proportional to DAC 0-FSD.
        // The Actuator needs to record the actual minimum and maximum of the range it gets.
        HamJet::Types::HJTypes::CurrentUltraLow _minimumAACValue;
        HamJet::Types::HJTypes::CurrentUltraLow _maximumAACValue;
    };

}
