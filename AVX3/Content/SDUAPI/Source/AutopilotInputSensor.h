/// AutopilotInputSensor
///
/// Senses input from an external Autopilot and translates to a Bipolar Signal position input .
///
/// The actual reading of the Autopilot Input is done by derived classes.
///
/// @file   AutopilotInputSensor.h
/// @date   28/01/2019
///

#ifndef __AUTOPILOTINPUTSENSOR_H__
#define __AUTOPILOTINPUTSENSOR_H__

// Includes
#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"
#include "HamRTime/ErrorNo.h"


// Defines & Macros

// Types

namespace AVX3
{
    class AutopilotInputSensor
    {
    public:
        AutopilotInputSensor() :
            _input( HamJet::Types::HJTypes::SignalBipolar::Error )
        { }

        /// The AutopilotManager needs to be able to destroy Sensors once it's done with them.
        /// Make this one virtual so that the destructors of other Sensors will be called
        /// automatically.
        ///
        virtual ~AutopilotInputSensor() = default;

        /// Accessor to the type of Autopilot Input sensor
        ///
        /// @return         The type of Autopilot Input sensor
        ///
        virtual HamJet::Types::HJTypes::AutopilotInputType TypeOfAutopilotInput() const = 0;

        /// Read the Autopilot Input sensor via the monitoring channel.
        /// Designed to be polled regularly.
        ///
        virtual void UpdateInput( bool isActivated ) = 0;

        /// Accessor to the last read Autopilot Input via the monitoring channel.
        ///
        /// @return         The last read input, can be error
        ///
        HamJet::Types::HJTypes::SignalBipolar Input() const { return _input; }

        /// Accessor to the last read Autopilot Input via the monitoring channel as
        /// a Voltage (if applicable).
        /// Used for Diagnostic purposes.
        ///
        /// @return         The last read input as a Bipolar Voltage, can be error
        ///
        virtual HamJet::Types::HJTypes::VoltageBipolar InputVoltage() const = 0;

    protected:
        HamJet::Types::HJTypes::SignalBipolar _input;

        ErrorNo Status;
    };


    /// The Input Hardware common to all Autopilot Input Sensors (although there's actually
    /// nothing 'Common' - this is really a Hardware "Aggregator" to make life easier for the
    /// AutopilotTransducerBuilder).
    /// Derived classes may require extra Hardware.
    struct AutopilotInputSensorHardware
    {
    public:
        /// Using a constructor rather than an initialiser list enforces that 
        /// all values are specified.
        ///
        AutopilotInputSensorHardware( HamJet::Drivers::HWMap::InputPin portPin,
                                        HamJet::Drivers::HWMap::InputPin stbdPin,
                                        HamJet::Drivers::HWMap::ADCChannel inputSensor ) :
            PortPin( portPin ),
            StbdPin( stbdPin ),
            InputSensor( inputSensor )
        { }

        bool IsValid() const
        {
            return ( (PortPin != HamJet::Drivers::HWMap::ChannelNone) &&
                    (StbdPin != HamJet::Drivers::HWMap::ChannelNone) &&
                    (PortPin != StbdPin) &&
                    (InputSensor != HamJet::Drivers::HWMap::ChannelNone) );
        }

        // Input Pin for "Steer to Port"
        const HamJet::Drivers::HWMap::InputPin PortPin;
        // Input Pin for "Steer to Starboard"
        const HamJet::Drivers::HWMap::InputPin StbdPin;
        // ADC channel for Input Sensor
        const HamJet::Drivers::HWMap::ADCChannel InputSensor;
    };

} // namespace AVX3


// Global data

// Functions

#endif // __AUTOPILOTINPUTSENSOR_H__


