/// AutopilotFeedbackActuatorVoltage is a Autopilot Feedback Actuator for Voltage-based
/// Autopilots.
///

#pragma once

// Includes
#include "AutopilotFeedbackActuator.h"


// Defines & Macros

// Types

namespace AVX3
{
    class AutopilotFeedbackActuatorVoltage : public AutopilotFeedbackActuator
    {
    public:
        /// Check in advance whether the parameters are supported.
        /// Invalid parameters may still be used, but the resulting Actuator will have an Invalid Status.
        ///
        static bool ParametersAreSupported( const VoltageRange& range,
                                            HamJet::Drivers::HWMap::AACChannel outputChannel );


        /// Constructor for a Voltage-based Autopilot Feedback actuator
        /// Output will not actually be enabled until first call to 'SetOutput()'
        ///
        /// @param outputHardware   Hardware for the Actuator Output
        /// @param range            The Range for the Actuator Output
        /// @param outputMonitor    ADC Channel for monitoring the actual feedback being output
        ///
        AutopilotFeedbackActuatorVoltage( const AutopilotFeedbackOutputHardware& outputHardware,
                                          const VoltageRange& range,
                                          HamJet::Drivers::HWMap::ADCChannel outputMonitor );

        /// Destructor for a Voltage-based Autopilot Feedback actuator
        /// Returns the Output Hardware to a 'default' state
        ///
        ~AutopilotFeedbackActuatorVoltage() override;

        /// @see AutopilotFeedbackActuator::TypeOfAutopilotFeedback
        ///
        HamJet::Types::HJTypes::AutopilotFeedbackType TypeOfAutopilotFeedback() const override { return HamJet::Types::HJTypes::AutopilotFeedbackType::Voltage; }

        /// @see AutopilotFeedbackActuator::SetOutput
        ///
        void SetOutput( HamJet::Types::HJTypes::PercentageBipolar output ) override;

        /// @see AutopilotFeedbackActuator::UpdateOutputMonitor
        ///
        void UpdateOutputMonitor() override;

        /// @see AutopilotFeedbackActuator::MonitoredOutputVoltage
        ///
        HamJet::Types::HJTypes::VoltageBipolar MonitoredOutputVoltage() const override { return _monitoredOutput; }

    private:
        /// Get the DAC value (a uint16_t as a % of FSD) for the current output.
        /// If the Output value or any of the Parameters are not InRange, it will return the
        /// value for the mid-point specified by the Parameter if possible, and the minimum DAC
        /// voltage if not.
        ///
        uint16_t CalculateDACValue() const;

        /// Get the Monitored Output value from the ADC Voltage reading in `_monitoredOutput`.
        ///
        HamJet::Types::HJTypes::SignalBipolar CalculateMonitoredValue();

        const AutopilotFeedbackOutputHardware& _OutputHardware;
        const HamJet::Drivers::HWMap::ADCChannel _OutputMonitor;

        // Spans are ALWAYS symmetrical about the mid point - enforced by ParametersAreSupported()
        const HamJet::Types::HJTypes::VoltageBipolar _ValueSpan;
        const HamJet::Types::HJTypes::VoltageBipolar _MidValue;
        const bool _IsInverted;
        const bool _IsBipolar;
        // Voltage-based Actuators use a DAC in combination with an AAC that can output one of
        // a number of Voltage/Current ranges proportional to DAC 0-FSD.
        // The Actuator needs to record the actual maximum of the range it gets.
        HamJet::Types::HJTypes::VoltageBipolar _maximumAACValue;

        HamJet::Types::HJTypes::VoltageBipolar _monitoredOutput;

    };

}
