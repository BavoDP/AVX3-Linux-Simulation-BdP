/// AutopilotFeedbackActuatorFrequency is a Autopilot Feedback Actuator for Frequency-based
/// Autopilots.
///

#pragma once

// Includes
#include "AutopilotFeedbackActuator.h"


// Defines & Macros

// Types

namespace AVX3
{
    class AutopilotFeedbackActuatorFrequency : public AutopilotFeedbackActuator
    {
    public:
        /// Check in advance whether the parameters are supported.
        /// Invalid parameters may still be used, but the resulting Actuator will have an Invalid Status.
        ///
        static bool ParametersAreSupported( const FrequencyRange& range,
                                            HamJet::Drivers::HWMap::PWMChannel outputPWM,
                                            HamJet::Types::HJTypes::VoltageBipolar outputVoltage,
                                            HamJet::Drivers::HWMap::AACChannel outputDriver );


        /// Constructor for a Frequency-based Autopilot Feedback actuator
        /// Output will not actually be enabled until first call to 'SetOutput()'
        ///
        /// @param outputHardware   Hardware for the Actuator Output
        /// @param range            The Range for the Actuator Output
        /// @param outputVoltage    Output Voltage to be used - if negative, a bipolar range will be chosen
        ///
        AutopilotFeedbackActuatorFrequency( const AutopilotFeedbackOutputHardware& outputHardware,
                                            const FrequencyRange& range,
                                            HamJet::Types::HJTypes::VoltageBipolar outputVoltage );

        /// Destructor for a Frequency-based Autopilot Feedback actuator
        /// Returns the Output Hardware to a 'default' state
        ///
        ~AutopilotFeedbackActuatorFrequency() override;

        /// @see AutopilotFeedbackActuator::TypeOfAutopilotFeedback
        ///
        HamJet::Types::HJTypes::AutopilotFeedbackType TypeOfAutopilotFeedback() const override { return HamJet::Types::HJTypes::AutopilotFeedbackType::Frequency; }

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
        /// Get the Frequency value (in Hz) for the current output.
        /// If the Output value or any of the Parameters are not InRange, it will return the
        /// value for the mid-point specified by the Parameter if possible, and the minimum
        /// PWMDriver value if not.
        ///
        uint32_t CalculateFrequency() const;

        const AutopilotFeedbackOutputHardware& _OutputHardware;

        // Spans are ALWAYS symmetrical about the mid point - enforced by ParametersAreSupported()
        const HamJet::Types::HJTypes::Frequency _ValueSpan;
        const HamJet::Types::HJTypes::Frequency _MidValue;
        const bool _IsInverted;

        // This gets set to whichever we're using - the DAC Switch (Push-Pull) or the Open-Drain
        HamJet::Drivers::HWMap::PWMChannel _outputChannel;
    };

}
