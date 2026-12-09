/// AutopilotFeedbackActuatorPWM is a Autopilot Feedback Actuator for PWM-based
/// Autopilots.
///

#pragma once

// Includes
#include "AutopilotFeedbackActuator.h"


// Defines & Macros

// Types

namespace AVX3
{
class AutopilotFeedbackActuatorPWM : public AutopilotFeedbackActuator
{
public:
    /// Check in advance whether the parameters are supported.
    /// Invalid parameters may still be used, but the resulting Actuator will have an Invalid Status.
    ///
    static bool ParametersAreSupported( const PWMRange& range,
                                        HamJet::Drivers::HWMap::PWMChannel outputPWM,
                                        HamJet::Types::HJTypes::Frequency outputFrequency,
                                        HamJet::Types::HJTypes::VoltageBipolar outputVoltage,
                                        HamJet::Drivers::HWMap::AACChannel outputDriver );


    /// Constructor for a PWM-based Autopilot Feedback actuator
    /// Output will not actually be enabled until first call to 'SetOutput()'
    ///
    /// @param outputHardware   Hardware for the Actuator Output
    /// @param range            The Range for the Actuator Output
    /// @param outputFrequency  Output Frequency to be used
    /// @param outputVoltage    Output Voltage to be used - if negative, a bipolar range will be chosen
    ///
    AutopilotFeedbackActuatorPWM( const AutopilotFeedbackOutputHardware& outputHardware,
                                  const PWMRange& range,
                                  HamJet::Types::HJTypes::Frequency outputFrequency,
                                  HamJet::Types::HJTypes::VoltageBipolar outputVoltage );

    /// Destructor for a PWM-based Autopilot Feedback actuator
    /// Returns the Output Hardware to a 'default' state
    ///
    ~AutopilotFeedbackActuatorPWM() override;

    /// @see AutopilotFeedbackActuator::TypeOfAutopilotFeedback
    ///
    HamJet::Types::HJTypes::AutopilotFeedbackType TypeOfAutopilotFeedback() const override { return HamJet::Types::HJTypes::AutopilotFeedbackType::PWM; }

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
    /// Get the PWM Duty-Cycle value (as 16-bit normalised to PWMDriver::BaseFSD) for the
    /// current output.
    /// If the Output value or any of the Parameters are not InRange, it will return the
    /// value for the mid-point specified by the Parameter if possible, and the minimum
    /// PWMDriver value if not.
    ///
    uint16_t CalculateDutyCycle() const;

    const AutopilotFeedbackOutputHardware& _OutputHardware;

    // Spans are ALWAYS symmetrical about the mid point - enforced by ParametersAreSupported()
    const HamJet::Types::HJTypes::PercentageUnipolar _ValueSpan;
    const HamJet::Types::HJTypes::PercentageUnipolar _MidValue;
    const bool _IsInverted;

    // This gets set to whichever we're using - the DAC Switch (Push-Pull) or the Open-Drain
    HamJet::Drivers::HWMap::PWMChannel _outputChannel;
};

}
