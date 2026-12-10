/// A Builder for Autopilot Transducers (Sensors and  Actuators).
/// According to the Wikipedia page for "Transducer":
///     Transducers can be categorized by which direction information passes through them :
///      - A *sensor* is a transducer that receives and responds to a signal or stimulus from
///         a physical system. It produces a signal [...]
///      - An *actuator* is a device that is responsible for moving or controlling a mechanism
///         or system. It is controlled by a signal [...]
///
/// Can only provide ONE Actuator Type and ONE Sensor Type at a time.
///
/// @file   AutopilotTransducerBuilder.cpp
/// @date   05/03/2019
///

// Includes
#include "AutopilotTransducerBuilder.h"
#include <new>

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Drivers;


// Defines & Macros

// Types

// Class Implementation
using namespace AVX3;

using namespace HamJet::Drivers;


AutopilotTransducerBuilder::AutopilotTransducerBuilder( AutopilotFeedbackOutputHardware outputHardware,
                                                        HWMap::ADCChannel outputMonitor,
                                                        AutopilotInputSensorHardware inputHardware ) :
    _OutputHardware( outputHardware ),
    _OutputMonitor( outputMonitor ),
    _InputHardware( inputHardware ),
    _pactiveActuator( nullptr ),
    _pactiveSensor( nullptr )
{
    _DEBUG_ASSERT_( _OutputHardware.IsValid() );
    _DEBUG_ASSERT_( _OutputMonitor != ( HWMap::ADCChannel )( HWMap::ChannelNone ) );
    _DEBUG_ASSERT_( _InputHardware.IsValid() );
}

AutopilotTransducerBuilder::~AutopilotTransducerBuilder()
{
    Clear();
}


bool AutopilotTransducerBuilder::ParametersAreSupported( AutopilotFeedbackType type,
                                                         const AutopilotFeedbackActuator::VoltageRange& voltageRange,
                                                         const AutopilotFeedbackActuator::FrequencyRange& frequencyRange,
                                                         const AutopilotFeedbackActuator::PWMRange& pwmRange,
                                                         const AutopilotFeedbackActuator::CurrentRange& currentRange )
{
    switch ( type )
    {
    case AutopilotFeedbackType::Voltage:
        return AutopilotFeedbackActuatorVoltage::ParametersAreSupported( voltageRange,
                                                                         _OutputHardware.OutputDriver );
    case AutopilotFeedbackType::Frequency:
        // NOTE: When using Frequency Feedback - we expect the 'midVoltage' to hold the desired Output range of the AAC.
        return AutopilotFeedbackActuatorFrequency::ParametersAreSupported( frequencyRange,
                                                                           _OutputHardware.OutputPWMChannel( voltageRange.Mid ),
                                                                           voltageRange.Mid, _OutputHardware.OutputDriver );
    case AutopilotFeedbackType::PWM:
        // NOTE: When using PWM Feedback - we expect the 'midVoltage' to hold the desired Output range of the AAC,
        // AND we expect the 'midFrequency' to hold the desired Output Frequency.
        return AutopilotFeedbackActuatorPWM::ParametersAreSupported( pwmRange,
                                                                     _OutputHardware.OutputPWMChannel( voltageRange.Mid ),
                                                                     frequencyRange.Mid,
                                                                     voltageRange.Mid, _OutputHardware.OutputDriver );

    case AutopilotFeedbackType::Current:
        return AutopilotFeedbackActuatorCurrent::ParametersAreSupported( currentRange,
                                                                         _OutputHardware.OutputDriver );
    case AutopilotFeedbackType::NotFitted:
        return true;
    case AutopilotFeedbackType::Invalid:
    default:
        // Unsupported Configuration
        return false;
        break;
    }
}

bool AutopilotTransducerBuilder::ParametersAreSupported( AutopilotInputType type,
                                                         TimeIntervalShort inputSlewRate,
                                                         VoltageBipolar portVoltage,
                                                         VoltageBipolar midVoltage,
                                                         VoltageBipolar stbdVoltage )
{
    switch ( type )
    {
    case AutopilotInputType::BangBang:
        return AutopilotInputSensorBangBang::ParametersAreSupported( inputSlewRate );
    case AutopilotInputType::Analog:
        return AutopilotInputSensorAnalog::ParametersAreSupported( portVoltage, midVoltage, stbdVoltage );
    case AutopilotInputType::NotFitted:
        return true;
    case AutopilotInputType::Invalid:
    default:
        // Unsupported Configuration
        return false;
        break;
    }
}


AutopilotFeedbackActuator* AutopilotTransducerBuilder::Make( AutopilotFeedbackType type,
                                                             const AutopilotFeedbackActuator::VoltageRange& voltageRange,
                                                             const AutopilotFeedbackActuator::FrequencyRange& frequencyRange,
                                                             const AutopilotFeedbackActuator::PWMRange& pwmRange,
                                                             const AutopilotFeedbackActuator::CurrentRange& currentRange )
{
    ClearActuator();

    switch ( type )
    {
    case AutopilotFeedbackType::Voltage:
        _pactiveActuator = new( &_actuatorStorage )
            AutopilotFeedbackActuatorVoltage( _OutputHardware,
                                              voltageRange,
                                              _OutputMonitor );
        break;
    case AutopilotFeedbackType::Frequency:
        // NOTE: When using Frequency Feedback - we expect the 'midVoltage' to hold the desired Output range of the AAC.
        // If the 'midVoltage' is 'Not Fitted' - that means it's 'Open-Drain'.
        _pactiveActuator = new( &_actuatorStorage )
            AutopilotFeedbackActuatorFrequency( _OutputHardware,
                                                frequencyRange,
                                                voltageRange.Mid );
        break;
    case AutopilotFeedbackType::PWM:
        // NOTE: When using PWM Feedback - we expect the 'midVoltage' to hold the desired Output range of the AAC,
        // AND we expect the 'midFrequency' to hold the desired Output Frequency.
        // If the 'midVoltage' is 'Not Fitted' - that means it's 'Open-Drain'.
        _pactiveActuator = new( &_actuatorStorage )
            AutopilotFeedbackActuatorPWM( _OutputHardware,
                                          pwmRange,
                                          frequencyRange.Mid,
                                          voltageRange.Mid );
        break;
    case AutopilotFeedbackType::Current:
        _pactiveActuator = new( &_actuatorStorage )
            AutopilotFeedbackActuatorCurrent( _OutputHardware,
                                              currentRange );
        break;
    case AutopilotFeedbackType::NotFitted:
    case AutopilotFeedbackType::Invalid:
    default:
        _pactiveActuator = nullptr;
        break;
    }
    return _pactiveActuator;
}

AutopilotInputSensor* AutopilotTransducerBuilder::Make( AutopilotInputType type,
                                                        TimeIntervalShort inputSlewRate,
                                                        TimeInterval updateTime,
                                                        VoltageBipolar portVoltage,
                                                        VoltageBipolar midVoltage,
                                                        VoltageBipolar stbdVoltage )
{
    ClearSensor();

    switch ( type )
    {
    case AutopilotInputType::BangBang:
        _pactiveSensor = new( &_sensorStorage )
            AutopilotInputSensorBangBang( _InputHardware.PortPin, _InputHardware.StbdPin,
                                          inputSlewRate, updateTime );
        break;
    case AutopilotInputType::Analog:
        _pactiveSensor = new( &_sensorStorage )
            AutopilotInputSensorAnalog( portVoltage, midVoltage, stbdVoltage,
                                        _InputHardware.InputSensor );
        break;
    case AutopilotInputType::NotFitted:
    case AutopilotInputType::Invalid:
    default:
        _pactiveSensor = nullptr;
        break;
    }
    return _pactiveSensor;
}


void AutopilotTransducerBuilder::Clear()
{
    ClearActuator();
    ClearSensor();
}

void AutopilotTransducerBuilder::ClearActuator()
{
    if ( _pactiveActuator != nullptr )
    {
        // Clean up first (relies on the base Actuator destructor being virtual):
        _pactiveActuator->~AutopilotFeedbackActuator();
        _pactiveActuator = nullptr;
    }
}

void AutopilotTransducerBuilder::ClearSensor()
{
    if ( _pactiveSensor != nullptr )
    {
        // Clean up first (relies on the base Sensor destructor being virtual):
        _pactiveSensor->~AutopilotInputSensor();
        _pactiveSensor = nullptr;
    }
}
