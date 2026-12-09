/// AutopilotInputSensorAnalog is a Autopilot Input Sensor for Analog-Input-based Autopilots.
///

#pragma once

// Includes
#include "AutopilotInputSensor.h"


// Types

namespace AVX3
{
    class AutopilotInputSensorAnalog : public AutopilotInputSensor
    {
    public:
        /// Check in advance whether the parameters are supported.
        /// Invalid parameters may still be used, but the resulting Sensor will have an Invalid Status.
        ///
        static bool ParametersAreSupported( HamJet::Types::HJTypes::VoltageBipolar portValue,
                                            HamJet::Types::HJTypes::VoltageBipolar midValue,
                                            HamJet::Types::HJTypes::VoltageBipolar starboardValue );


        /// Constructor for a Analog-Input-based Autopilot Input sensor
        /// Input will not actually be read until first call to 'UpdateInput()'
        ///
        /// @param portValue        Input Voltage for steering hard-to-port
        /// @param midValue         Input Voltage for steering dead-ahead (must be mid-way between Port and Starboard)
        /// @param starboardValue   Input Voltage for steering hard-to-starboard
        /// @param inputSensor      ADC Channel for reading the actual Input signal from the Autopilot
        ///
        AutopilotInputSensorAnalog( HamJet::Types::HJTypes::VoltageBipolar portValue,
                                    HamJet::Types::HJTypes::VoltageBipolar midValue,
                                    HamJet::Types::HJTypes::VoltageBipolar starboardValue,
                                    HamJet::Drivers::HWMap::ADCChannel inputSensor);

        /// Destructor for a Analog-Input-based Autopilot Input sensor
        /// Currently doesn't have anything to do...
        ///
        ~AutopilotInputSensorAnalog() override = default;

        /// @see AutopilotInputSensor::TypeOfAutopilotInput
        ///
        HamJet::Types::HJTypes::AutopilotInputType TypeOfAutopilotInput() const override { return HamJet::Types::HJTypes::AutopilotInputType::Analog; }

        /// @see AutopilotInputSensor::UpdateInput
        ///
        void UpdateInput( bool isActivated ) override;

        /// @see AutopilotInputSensor::InputVoltage
        ///
        HamJet::Types::HJTypes::VoltageBipolar InputVoltage() const override { return _inputVoltage; }

    private:
        HamJet::Types::HJTypes::SignalBipolar CalculateInputValue( HamJet::Types::HJTypes::VoltageBipolarLong adcReading );

        const HamJet::Drivers::HWMap::ADCChannel _InputSensor;

        // Spans are ALWAYS symmetrical about the mid point - enforced by ParametersAreSupported()
        const HamJet::Types::HJTypes::VoltageBipolar _ValueSpan;
        const HamJet::Types::HJTypes::VoltageBipolar _MidValue;
        const bool _IsInverted;

        HamJet::Types::HJTypes::VoltageBipolar _inputVoltage;
    };

}
// namespace AVX3
