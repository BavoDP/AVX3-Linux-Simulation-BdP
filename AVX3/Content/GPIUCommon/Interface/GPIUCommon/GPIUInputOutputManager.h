/// A static class that controls the generic I/O Functions of the GPIU.
/// This include Digital In, Digital Out, Relay Outputs, Analog In and Analog Out.
///
/// NOTE that this code is very specific to the GPIU and as such has intimate and detailed knowledge of the hardware.
/// It is not intended to be any kind of generic I/O Manager - it is targeted directly at the GPIU.
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/HAL.h"
#include "HJTypes/Types.h"
#include "HamRTime/Utilities/ChangeDetection.h"
#include "HamRTime/Utilities/IFilter.h"


namespace AVX3
{
    class GPIUInputOutputManager
    {
    public:
        static constexpr uint32_t DigitalIOCount = 10;
        static constexpr uint32_t RelayCount = 2;

        static constexpr uint32_t AnalogInputCount = 4;
        static constexpr uint32_t AnalogOutputCount = 2;

        // PENDING: Look at improving this with EnumMap feature.
        //
        enum class DigitalIOID
        {
            IO1 = 0,
            IO2,
            IO3,
            IO4,
            IO5,
            IO6,
            IO7,
            IO8,
            IO9,
            IO10,

            Count = DigitalIOCount
        };

        enum class AnalogInputID
        {
            In1 = 0,
            In2,
            In3,
            In4,

            Count = AnalogInputCount
        };

        enum class AnalogOutputID
        {
            Out1 = 0,
            Out2,

            Count = AnalogOutputCount
        };

        enum class RelayID
        {
            Relay1 = 0,
            Relay2,

            Count = RelayCount
        };


        /// Initialise this class - NOT INTENDED FOR MULTIPLE CALLS! Only call it ONCE!
        /// NOTE the underlying analogInputFilters pointed to in the array must persist (i.e. defined with static).
        static void Init( HamJet::RTE::Utilities::IFilter* ( &panalogInputFilters )[AnalogInputCount] );

        /// Getter and Setter for DIO Is Initialised.
        /// These are exposed here because PCXU and DPIU sets up the DIO differently.
        ///
        static bool DIOIsInitialised() { return _dioIsInitialised; }
        static void SetDIOIsInitialised() { _dioIsInitialised = true; }

        /// Get the last-read state of one of the Digital I/Os. If it is configured as Output this will return 'Not Fitted'.
        /// Reports the state read at the last 'Tick'.
        static HamJet::Types::HJTypes::Discrete InputState( DigitalIOID id );
        /// Get the last-read state of one of the Relay "Is On" feedbacks.
        /// Reports the state read at the last 'Tick'.
        static HamJet::Types::HJTypes::Discrete FeedbackState( RelayID id );
        /// Get the last-read value of one of the Analog Inputs.
        /// Reports the value read at the last 'Tick'.
        static HamJet::Types::HJTypes::Signal InputValue( AnalogInputID id );

        /// Set the state of one of the Digital I/Os. Writing to 'Not Fitted' will turn the pin into an Input.
        /// State will be written at the next 'Tick' (to take advantage of grouping them).
        /// NOTE: This uses a 1-based 'ID'! *NOT* an index!
        static void UpdateOutput( DigitalIOID id, HamJet::Types::HJTypes::Discrete value );
        /// Set the state of one of the output Relays.
        /// State will be written immediately.
        static void UpdateOutput( RelayID id, bool value );
        /// Set the value of one of the Analog Outputs.
        /// Value will be written immediately.
        /// NOTE that this uses a *Signal* to allow going up to 20% outside the configured limits (if supported by hardware).
        static void UpdateOutput( AnalogOutputID id, HamJet::Types::HJTypes::Signal value );


        /// @attribute Handler(NewParametersLoaded, Function)
        ///
        static void HandleNewParametersLoaded();

        /// Update the inputs every 50ms.
        ///
        /// @attribute Handler(CommandTick, 50)
        ///
        static void Tick();
        static const uint32_t TickPeriod = 50;

        /// Parameters for Analog Output configuration.
        /// Keep this matched to the Node Record structures in PCXU and DPIU!!!
        struct AnalogOutputParameters
        {
            HamJet::Types::HJTypes::AnalogIOType Type;
            HamJet::Types::HJTypes::Voltage VoltageMinimum;
            HamJet::Types::HJTypes::Voltage VoltageMaximum;
            HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
            HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
            HamJet::Types::HJTypes::Voltage FrequencyVoltage;
            HamJet::Types::HJTypes::PercentageUnipolar FrequencyDutyCycle;
            HamJet::Types::HJTypes::Frequency FrequencyMinimum;
            HamJet::Types::HJTypes::Frequency FrequencyMaximum;
            HamJet::Types::HJTypes::Voltage PWMVoltage;
            HamJet::Types::HJTypes::Frequency PWMFrequency;
            HamJet::Types::HJTypes::PercentageUnipolar PWMMinimum;
            HamJet::Types::HJTypes::PercentageUnipolar PWMMaximum;
        };

        /// Parameters for Analog Input configuration
        /// Keep this matched to the Node Record structures in DPIU!!!
        /// Note that PCXU has a different structure because it doesn't support custom OOR limits.
        struct AnalogInputParameters
        {
            HamJet::Types::HJTypes::AnalogIOType Type;
            HamJet::Types::HJTypes::Voltage VoltageMinimum;
            HamJet::Types::HJTypes::Voltage VoltageMaximum;
            HamJet::Types::HJTypes::Voltage VoltageOORLow;
            HamJet::Types::HJTypes::Voltage VoltageOORHigh;
            HamJet::Types::HJTypes::CurrentUltraLow CurrentMinimum;
            HamJet::Types::HJTypes::CurrentUltraLow CurrentMaximum;
            HamJet::Types::HJTypes::CurrentUltraLow CurrentOORLow;
            HamJet::Types::HJTypes::CurrentUltraLow CurrentOORHigh;
        };

        /// Check parameters
        static const char* ParametersAreSupported( const AnalogOutputParameters& aoutParameters, uint_fast8_t outputIndex );
        /// Check parameters
        static const char* ParametersAreSupported( const AnalogInputParameters& ainParameters, uint_fast8_t inputIndex );

        /// Diagnostics
        ///
        /// Read the state currently being driven on one of the Digital I/Os. Will report 'Not Fitted' if the I/O is an Input.
        /// Returns 'Error' if the id is invalid.
        static HamJet::Types::HJTypes::Discrete OutputState( DigitalIOID id );
        /// Read the state currently being driven on one of the output Relays.
        /// Returns 'false' if the id is invalid.
        static bool OutputState( RelayID id );
        /// Read the value currently being driven on one of the Analog Outputs. Will report 'Not Fitted' if the Output has never been set.
        /// Returns 'Error' if the id is invalid.
        static HamJet::Types::HJTypes::Signal OutputValue( AnalogOutputID id );
        static bool AnalogDeviceFaultIsPresent( bool aNotB, bool inputOnly );
        static bool AllAnalogDevicesHaveFaults( bool aNotB );
        static bool DigitalDeviceFaultIsPresent( bool inputOnly );

    private:
        /// Private / deleted constructor / destructor as this is a static class
        GPIUInputOutputManager() = delete;
        ~GPIUInputOutputManager() = delete;

        /// True to turn on Debug messages
        static const bool _Trace = false;

        /// This Trigger gets pulled whenever the Inputs are updated. This means *ALL* Inputs - Digital, Relay feedback, and Analog.
        /// If any of the Relay feedbacks or Digital I/P's have changed (including being switched to an Output) `dinHasChanged` will
        /// be 'true'.
        /// Analog I/P change is more of a subjective thing (WRT tolerance) so is left up to the Handler code to track and detect.
        ///
        /// @attribute Trigger(GPIUInputsUpdated, Function)
        ///
        static void GPIUInputsUpdated( bool dinHasChanged );


        static void ConfigureAIO();

        static bool _dioIsInitialised;
        static bool _aioIsInitialised;

        // Testing has shown that a minimum of 20 ms is required after powering-up the AD7327 ADC devices before we
        // can successfully configure them.
        // This is FAR too long to sit and wait, so we use a counter to wait for a few Tick()'s before configuring...
        static uint8_t _aioPowerUpCountdown;
        // We need to detect when the Mux changes so we can reinitialise some things...
        static HamJet::RTE::Utilities::ChangeDetector<bool> _haveMux;


        // Use the HAL Output struct for much betterer Hardware efficiency :-)
        using DigitalOutput = HamJet::Drivers::HAL::Output;
        // We can use `WriteMultiplePins()`!
        static DigitalOutput _digitalOutputs[DigitalIOCount * 2];
        // Hold constant pointers for easier use in code...
        static DigitalOutput* const _pDigitalOutPins;
        static DigitalOutput* const _pDigitalDirPins;
        // ...Same for the Device Drivers for reporting Status
        // NOTE that these all get connected to different physical devices when the Mux switches
        static HamJet::Drivers::GPIODriver* _pdigitalIO1;
        static HamJet::Drivers::GPIODriver* _pdigitalIO2;
        static HamJet::Drivers::ADCDriver* _panalogInA;
        static HamJet::Drivers::ADCDriver* _panalogInB;
        static const HamJet::Drivers::AACDriver* _panalogOutA;
        static const HamJet::Drivers::AACDriver* _panalogOutB;
        // There is also a (AD5623) DAC Driver used with the AAC, but we don't track that as it always reports 'ErrorOK'


        struct DigitalInput
        {
            const HamJet::Drivers::HWMap::InputPin Pin;
            HamJet::RTE::Utilities::ChangeOrFirstSetDetector<HamJet::Types::HJTypes::Discrete> State;
        };
        static DigitalInput _digitalInputs[DigitalIOCount];


        struct OutputRelay
        {
            const HamJet::Drivers::HWMap::OutputPin Pin;
            const HamJet::Drivers::HWMap::InputPin IsOnFeedbackPin;
            // This *should* always line up with the 'Is On' Feedback - but it doesn't cost much for us to be extra special certain...
            bool Active;
            HamJet::RTE::Utilities::ChangeDetector<bool> Feedback;
        };
        static OutputRelay _relays[RelayCount];


        struct AnalogOutput
        {
        public:
            // PENDING: FiFi: Output monitoring
            // PENDING: DP: Output monitoring
            AnalogOutput( HamJet::Drivers::HWMap::OutputPin enable,
                          HamJet::Drivers::HWMap::DACChannel dac1,
                          HamJet::Drivers::HWMap::DACChannel dac2,
                          HamJet::Drivers::HWMap::AACChannel aac,
                          HamJet::Drivers::HWMap::PWMChannel dacSwitch ) :
                Enable( enable ),
                DACOutput1( dac1 ),
                DACOutput2( dac2 ),
                AACOutput( aac ),
                DACSwitch( dacSwitch ),
                _maximumAACValue( 0 ),
                _minimumAACValue( 0 ),
                _value( HamJet::Types::HJTypes::Signal::Error )
            {}

            const HamJet::Drivers::HWMap::OutputPin Enable;
            // DAC output channel 1
            const HamJet::Drivers::HWMap::DACChannel DACOutput1;
            // DAC output channel 2
            const HamJet::Drivers::HWMap::DACChannel DACOutput2;
            // AAC output channel
            const HamJet::Drivers::HWMap::AACChannel AACOutput;
            // PWM channel to switch between DACOutput1 and DACOutput2
            const HamJet::Drivers::HWMap::PWMChannel DACSwitch;

            // Configure hardware
            void Config( HamJet::Types::HJTypes::AnalogIOType type,
                         HamJet::Types::HJTypes::Voltage minVoltage,
                         HamJet::Types::HJTypes::Voltage maxVoltage,
                         HamJet::Types::HJTypes::CurrentUltraLow minCurrent,
                         HamJet::Types::HJTypes::CurrentUltraLow maxCurrent,
                         HamJet::Types::HJTypes::Frequency minFrequency,
                         HamJet::Types::HJTypes::Frequency maxFrequency,
                         HamJet::Types::HJTypes::PercentageUnipolar minDutyCycle,
                         HamJet::Types::HJTypes::PercentageUnipolar maxDutyCycle );

            void UpdateOutput( const HamJet::Types::HJTypes::Signal output,
                               const HamJet::Types::HJTypes::Voltage min,
                               const HamJet::Types::HJTypes::Voltage max );

            void UpdateOutput( const HamJet::Types::HJTypes::Signal output,
                               const HamJet::Types::HJTypes::CurrentUltraLow min,
                               const HamJet::Types::HJTypes::CurrentUltraLow max );

            void UpdateOutput( const HamJet::Types::HJTypes::Signal output,
                               const HamJet::Types::HJTypes::Frequency min,
                               const HamJet::Types::HJTypes::Frequency max );

            void UpdateOutput( const HamJet::Types::HJTypes::Signal output,
                               const HamJet::Types::HJTypes::PercentageUnipolar min,
                               const HamJet::Types::HJTypes::PercentageUnipolar max );

            bool Flush( HamJet::Types::HJTypes::AnalogIOType type );

            HamJet::Types::HJTypes::Signal Value() const { return _value; }

        private:
            static_assert( std::is_same_v<HamJet::Types::HJTypes::Voltage::BaseT, uint16_t> &&
                           std::is_same_v<HamJet::Types::HJTypes::CurrentUltraLow::BaseT, uint16_t>,
                           "HJTypes Voltage and CurrentUltraLow must be uint16_t based." );
            uint16_t _maximumAACValue;
            uint16_t _minimumAACValue;
            // Holds the output value
            HamJet::Types::HJTypes::Signal _value;

            // This is used to store the value for setting the output to the hardware for different types
            // of AnalogIOType. These asserts are to make sure the value type works on all AnalogIOType.
            static_assert( std::is_same_v<HamJet::Types::HJTypes::Frequency::BaseT, uint16_t>,
                           "HJTypes Frequency must be uint16_t based." );
            static_assert( ( HamJet::Drivers::PWMDriver::BaseFSD == UINT16_MAX ) && ( HamJet::Drivers::DACDriver::BaseFSD == UINT16_MAX ),
                            "PWMDriver and DACDriver's BaseFSD must be UINT16_MAX." );
            uint16_t _hardwareOutputValue;

            template<typename T>
            void UpdateOutputAmplitude( HamJet::Types::HJTypes::Signal output, T min, T max );
        };
        static AnalogOutput _analogOutputs[AnalogOutputCount];


        struct AnalogInput
        {
            // Set active for current input
            const HamJet::Drivers::HWMap::OutputPin CurrentReturnEnable;
            // ADC channel to monitor the input voltage
            const HamJet::Drivers::HWMap::ADCChannel Input;
            // Shunt resistor value to monitor the input current
            const HamJet::Types::HJTypes::ResistanceVeryLow CurrentInputRShunt;

            // NOTE: Output enable pin is not stored here.
            //       In GPIU, one output enable pins controls two analog inputs.
            //       We will need to know the type of two inputs to set the state of the pin.
            //       Turning it on/off is done outside of AnalogInput struct.
            AnalogInput( HamJet::Drivers::HWMap::OutputPin currentReturnEnable,
                         HamJet::Drivers::HWMap::ADCChannel input,
                         HamJet::Types::HJTypes::ResistanceVeryLow shunt,
                         HamJet::RTE::Utilities::IFilter* pfilter ) :
                CurrentReturnEnable( currentReturnEnable ),
                Input( input ),
                CurrentInputRShunt( shunt ),
                _lastReadValue( HamJet::Types::HJTypes::Signal::Error ),
                _pFilter( pfilter )
            { }

            // Configure hardware
            // NOTE that we only expect the device to measure in a UNIPOLAR mode
            void Config( HamJet::Types::HJTypes::AnalogIOType type,
                         HamJet::Types::HJTypes::Voltage minVoltage,
                         HamJet::Types::HJTypes::Voltage maxVoltage,
                         HamJet::Types::HJTypes::CurrentUltraLow minCurrent,
                         HamJet::Types::HJTypes::CurrentUltraLow maxCurrent );

            /// Sets the last read signal value.
            /// This also resets the filter if reading is OOR to makes sure when reading becomes in range, all values are fresh.
            ///
            void Set( HamJet::Types::HJTypes::Signal value );
            HamJet::Types::HJTypes::Signal Value() { return _lastReadValue; }

            // Read the input and scale it into a signal between the min and max points.
            // Custom OOR limits can be supplied. If not using, they should be set to NotFitted so that only the default -20%/+120% is applied.
            HamJet::Types::HJTypes::Signal Read( const HamJet::Types::HJTypes::Voltage min,
                                                 const HamJet::Types::HJTypes::Voltage max,
                                                 const HamJet::Types::HJTypes::Voltage oorLow,
                                                 const HamJet::Types::HJTypes::Voltage oorHigh );
            HamJet::Types::HJTypes::Signal Read( const HamJet::Types::HJTypes::CurrentUltraLow min,
                                                 const HamJet::Types::HJTypes::CurrentUltraLow max,
                                                 const HamJet::Types::HJTypes::CurrentUltraLow oorLow,
                                                 const HamJet::Types::HJTypes::CurrentUltraLow oorHigh );
        private:
            HamJet::Types::HJTypes::Signal _lastReadValue;
            HamJet::RTE::Utilities::IFilter* _pFilter;

        };
        static AnalogInput* _panalogInputs;


        /// Diagnostics
        //
        // PENDING: FiFi: TBD...
        // PENDING: DP: TBD...
        //

    };

}
// namespace AVX3
