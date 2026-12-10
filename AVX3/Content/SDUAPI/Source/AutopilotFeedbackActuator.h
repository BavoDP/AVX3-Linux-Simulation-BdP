/// AutopilotFeedbackActuator
///
/// Drives an Autopilot Feedback actuator given limits of both the output control (dictated
/// by the connected Autopilot or Analog Interface) and limits of the output driver (dictated by the hardware).
///
/// The actual Setting of the Autopilot Feedback Output and reading of Monitored Feedback is
/// done by derived classes.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "HamRTime/ErrorNo.h"


// Defines & Macros

// Types

namespace AVX3
{
    class AutopilotFeedbackActuator
    {
    public:
        template<typename T>
        struct ActuatorRange
        {
            T Port;
            T Mid;
            T Stbd;
        };

        using VoltageRange = ActuatorRange<HamJet::Types::HJTypes::VoltageBipolar>;
        using FrequencyRange = ActuatorRange<HamJet::Types::HJTypes::Frequency>;
        using PWMRange = ActuatorRange<HamJet::Types::HJTypes::PercentageUnipolar>;
        using CurrentRange = ActuatorRange<HamJet::Types::HJTypes::CurrentUltraLow>;

        AutopilotFeedbackActuator() :
            _output( HamJet::Types::HJTypes::PercentageBipolar::Error ),
            _monitor( HamJet::Types::HJTypes::SignalBipolar::Error )
        { }

        /// The AutopilotManager needs to be able to destroy Actuators once it's done with them.
        /// Make this one virtual so that the destructors of other Actuators will be called
        /// automatically.
        ///
        virtual ~AutopilotFeedbackActuator() = default;

        /// Accessor to the type of Autopilot Feedback actuator
        ///
        /// @return         The type of Autopilot Feedback actuator
        ///
        virtual HamJet::Types::HJTypes::AutopilotFeedbackType TypeOfAutopilotFeedback() const = 0;

        /// Set the Autopilot Feedback actuator to the specified output.
        /// PENDING: This value may be set to Error in a fault condition
        /// PENDING: This value may be set to Not Fitted in normal operation
        /// PENDING: Adam to define the behaviour (fail set vs return to midpoint vs disable HW)
        /// There may be scope for different responses based on the underlying hardware.
        /// Currently (check for yourself) all Actuators:
        /// "Set to the mid point if possible, otherwise set to the minimum"
        ///
        /// @param output   The output (in %) to set the feedback to
        ///
        virtual void SetOutput( HamJet::Types::HJTypes::PercentageBipolar output ) = 0;

        /// Read the Autopilot Feedback actuator output via the monitoring channel.
        ///
        virtual void UpdateOutputMonitor() = 0;

        /// Accessor to the last set Autopilot Feedback output. Will not be the actual value
        /// when it's in error.
        ///
        /// @return         The last set output, can be error PENDING: Can it actually be error?
        ///
        HamJet::Types::HJTypes::PercentageBipolar Output() { return _output; }

        /// Accessor to the last read Autopilot Feedback output via the monitoring channel.
        ///
        /// @return         The last read output, can be error
        ///
        HamJet::Types::HJTypes::SignalBipolar MonitoredOutput() const { return _monitor; }

        /// Accessor to the last read Autopilot Feedback output via the monitoring channel as
        /// a Voltage.
        /// Used for Diagnostic purposes.
        ///
        /// @return         The last read output as a Bipolar Voltage, can be error
        ///
        virtual HamJet::Types::HJTypes::VoltageBipolar MonitoredOutputVoltage() const = 0;

    protected:
        HamJet::Types::HJTypes::PercentageBipolar _output;
        HamJet::Types::HJTypes::SignalBipolar _monitor;

        ErrorNo Status;
    };


    /// The Input Hardware common to all Autopilot Feedback Actuators.
    /// Derived classes may require extra Hardware.
    struct AutopilotFeedbackOutputHardware
    {
    public:
        /// Using a constructor rather than an initialiser list enforces that
        /// all values are specified.
        ///
        AutopilotFeedbackOutputHardware( HamJet::Drivers::HWMap::DACChannel output1,
                                        HamJet::Drivers::HWMap::DACChannel output2,
                                        HamJet::Drivers::HWMap::AACChannel outputDriver,
                                        HamJet::Drivers::HWMap::PWMChannel outputSwitch,
                                        HamJet::Drivers::HWMap::PWMChannel openDrainSwitch ) :
            Output1( output1 ),
            Output2( output2 ),
            OutputDriver( outputDriver ),
            OutputSwitch( outputSwitch ),
            OpenDrainSwitch( openDrainSwitch )
        { }

        bool IsValid() const
        {
            return ((Output1 != HamJet::Drivers::HWMap::ChannelNone) &&
                    (Output2 != HamJet::Drivers::HWMap::ChannelNone) &&
                    (Output1 != Output2) &&
                    (OutputDriver != HamJet::Drivers::HWMap::ChannelNone) &&
                    (OutputSwitch != HamJet::Drivers::HWMap::ChannelNone) &&
                    (OpenDrainSwitch != HamJet::Drivers::HWMap::ChannelNone) &&
                    (OutputSwitch != OpenDrainSwitch));
        }

        HamJet::Drivers::HWMap::PWMChannel OutputPWMChannel( HamJet::Types::HJTypes::VoltageBipolar outputVoltage ) const
        {
            // If the Voltage is 'Not Fitted' - that means it's 'Open-Drain'.
            return (outputVoltage == HamJet::Types::HJTypes::VoltageBipolar::NotFitted) ? OpenDrainSwitch : OutputSwitch;
        }

        // DAC channel for Output 1
        const HamJet::Drivers::HWMap::DACChannel Output1;
        // DAC channel for Output 2
        const HamJet::Drivers::HWMap::DACChannel Output2;
        // AAC channel for Output Driver
        const HamJet::Drivers::HWMap::AACChannel OutputDriver;
        // PWM channel to switch between Output channels 1 and 2
        const HamJet::Drivers::HWMap::PWMChannel OutputSwitch;
        // PWM channel to control the Output as an Open-Drain switch
        const HamJet::Drivers::HWMap::PWMChannel OpenDrainSwitch;
    };
}
