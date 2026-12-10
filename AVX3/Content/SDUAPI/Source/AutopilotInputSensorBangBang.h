/// AutopilotInputSensorBangBang is a Autopilot Input Sensor for Bang-Bang-based
/// Autopilots.
///
/// @file   AutopilotInputSensorBangBang.h
/// @date   28/01/2019
///

#pragma once

// Includes
#include "AutopilotInputSensor.h"
#include "Utilities.h"


// Defines & Macros

// Types

namespace AVX3
{
    class AutopilotInputSensorBangBang : public AutopilotInputSensor
    {
    public:
        /// Check in advance whether the parameters are supported.
        /// Invalid parameters may still be used, but the resulting Sensor will have an Invalid Status.
        ///
        static bool ParametersAreSupported( HamJet::Types::HJTypes::TimeIntervalShort inputSlewRate );


        /// Constructor for a Bang-Bang-based Autopilot Input sensor
        /// Input will not actually be read until first call to 'UpdateInput()'
        ///
        /// @param portPin          GP Input Pin for "Steer to Port"
        /// @param starboardPin     GP Input Pin for "Steer to Starboard"
        /// @param inputSlewRate    Time for driving from hard-to-port to hard-to-starboard
        ///                             or vice versa
        /// @param updateTime       Time between calls to UpdateInput()
        ///
        AutopilotInputSensorBangBang( HamJet::Drivers::HWMap::InputPin portPin,
                                      HamJet::Drivers::HWMap::InputPin starboardPin,
                                      HamJet::Types::HJTypes::TimeIntervalShort inputSlewRate,
                                      HamJet::Types::HJTypes::TimeInterval updateTime );

        /// Destructor for a Bang-Bang-based Autopilot Input sensor
        /// Currently doesn't have anything to do...
        ///
        ~AutopilotInputSensorBangBang() override = default;

        /// @see AutopilotInputSensor::TypeOfAutopilotInput
        ///
        HamJet::Types::HJTypes::AutopilotInputType TypeOfAutopilotInput() const override
        {
            return HamJet::Types::HJTypes::AutopilotInputType::BangBang;
        }

        /// @see AutopilotInputSensor::UpdateInput
        ///
        void UpdateInput( bool isActivated ) override;

        /// @see AutopilotInputSensor::InputVoltage
        ///
        HamJet::Types::HJTypes::VoltageBipolar InputVoltage() const override
        {
            return HamJet::Types::HJTypes::VoltageBipolar::NotFitted;
        }

    private:
        /// Minimum extent of Position for 'Bang-Bang' Autopilot types
        /// SignalBipolar's normally range +/-120%, but this is improper for this use-case
        static constexpr HamJet::Types::HJTypes::SignalBipolar _PositionMinimum = HamJet::Types::HJTypes::SignalBipolar::NominalMinimum;
        /// Maximum extent of Position for 'Bang-Bang' Autopilot types
        /// SignalBipolar's normally range +/-120%, but this is improper for this use-case
        static constexpr HamJet::Types::HJTypes::SignalBipolar _PositionMaximum = HamJet::Types::HJTypes::SignalBipolar::NominalMaximum;
        /// Span of Position for 'Bang-Bang' Autopilot types (in SignalBipolar Scale)
        static constexpr int32_t _PositionSpan = ((int32_t)_PositionMaximum - (int32_t)_PositionMinimum);

        /// Calculate the amount to step the steering position by
        ///
        /// @param  slewRate    The time to steer the boat from hard port to hard starboard
        /// @param  updateTime  The time between each call to UpdateInput()
        /// @return             The amount to step the steering position by (in 'SignalBipolar' Scale)
        ///
        static int32_t CalculatePositionStep( HamJet::Types::HJTypes::TimeIntervalShort slewRate, HamJet::Types::HJTypes::TimeInterval updateTime );

        const HamJet::Drivers::HWMap::InputPin _PortPin;
        const HamJet::Drivers::HWMap::InputPin _StarboardPin;

        int32_t _positionStep;
    };

}
// namespace AVX3


// Global data

// Functions
