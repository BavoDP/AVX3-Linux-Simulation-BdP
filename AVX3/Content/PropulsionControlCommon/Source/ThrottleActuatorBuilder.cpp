/// A Builder for Throttle Actuators.
/// Can only provide one Throttle Actuator Type at a time.
///

// Includes
#include "ThrottleActuatorBuilder.h"
#include <new>

#include "HJDataUtilities/Convert.h"

using namespace HamJet::Types::HJTypes;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data
namespace
{
    static constexpr auto FiftyPercentDutyCycle = PercentageUnipolar::FromConstant( 50 );
}

// Local Functions

// Class Implementation
using AVX3::ThrottleActuator;
using AVX3::ThrottleMonitorHardware;
using AVX3::ThrottleOutputHardware;
using AVX3::ThrottleActuatorBuilder;

ThrottleActuatorBuilder::ThrottleActuatorBuilder( ThrottleOutputHardware outputHardware,
                                                  ThrottleMonitorHardware throttleMonitorHardware ) :
    _OutputHardware( outputHardware ),
    _ThrottleMonitorHardware( throttleMonitorHardware )
{
}

ThrottleActuatorBuilder::~ThrottleActuatorBuilder()
{
    Clear();
}


bool ThrottleActuatorBuilder::ParametersAreSupported( ThrottleType type,
                                                      Voltage minimumVoltage,
                                                      Voltage maximumVoltage,
                                                      CurrentUltraLow minimumCurrent,
                                                      CurrentUltraLow maximumCurrent,
                                                      PercentageUnipolar minimumDutyCycle,
                                                      PercentageUnipolar maximumDutyCycle,
                                                      Voltage pwmVoltage,
                                                      Frequency pwmFrequency,
                                                      Frequency minimumFrequency,
                                                      Frequency maximumFrequency,
                                                      Voltage frequencyVoltage )
{
    switch ( type )
    {
    case ThrottleType::Voltage:
        return ThrottleActuatorVoltage::ParametersAreSupported( minimumVoltage, maximumVoltage, _OutputHardware.AACThrottleOutput );
    case ThrottleType::Current:
        return ThrottleActuatorCurrent::ParametersAreSupported( minimumCurrent, maximumCurrent, _OutputHardware.AACThrottleOutput );
    case ThrottleType::Frequency:
        return ThrottleActuatorPulse::ParametersAreSupported( type, frequencyVoltage,
                                                              minimumFrequency, maximumFrequency,
                                                              FiftyPercentDutyCycle, FiftyPercentDutyCycle,
                                                              _OutputHardware.ThrottleSwitch, _OutputHardware.AACThrottleOutput );
    case ThrottleType::PWM:
        return ThrottleActuatorPulse::ParametersAreSupported( type, pwmVoltage,
                                                              pwmFrequency, pwmFrequency,
                                                              minimumDutyCycle, maximumDutyCycle,
                                                              _OutputHardware.ThrottleSwitch, _OutputHardware.AACThrottleOutput );
    case ThrottleType::NotFitted:
        return true;
    case ThrottleType::Invalid:
    case ThrottleType::Unset:
    default:
        // Unsupported Configuration
        return false;
        break;
    }
}

ThrottleActuator* ThrottleActuatorBuilder::Make( ThrottleType type,
                                                 Voltage minimumVoltage,
                                                 Voltage maximumVoltage,
                                                 CurrentUltraLow minimumCurrent,
                                                 CurrentUltraLow maximumCurrent,
                                                 PercentageUnipolar minimumDutyCycle,
                                                 PercentageUnipolar maximumDutyCycle,
                                                 Frequency minimumFrequency,
                                                 Frequency maximumFrequency,
                                                 ResistanceVeryLow shuntResistance )
{
    Clear();

    switch ( type )
    {
    case ThrottleType::Voltage:
        _pactiveThrottle = new( &_storage )
            ThrottleActuatorVoltage( _OutputHardware, _ThrottleMonitorHardware, minimumVoltage, maximumVoltage );
        break;
    case ThrottleType::Current:
        _pactiveThrottle = new( &_storage )
            ThrottleActuatorCurrent( _OutputHardware, _ThrottleMonitorHardware, minimumCurrent, maximumCurrent, shuntResistance );
        break;
    case ThrottleType::Frequency:
        // Duty Cycle is hard-coded to be 50%
        // The output voltage is expected to be specified in 'maximumVoltage' (set to 'NotFitted' for 'Open-Drain')
        _pactiveThrottle = new( &_storage )
            ThrottleActuatorPulse( type, _OutputHardware, _ThrottleMonitorHardware,
                                   maximumVoltage,
                                   minimumFrequency, maximumFrequency,
                                   FiftyPercentDutyCycle, FiftyPercentDutyCycle );
        break;
    case ThrottleType::PWM:
        // Frequency is expected to be specified in 'maximumFrequency'
        // The output voltage is expected to be specified in 'maximumVoltage' (set to 'NotFitted' for 'Open-Drain')
        _pactiveThrottle = new( &_storage )
            ThrottleActuatorPulse( type, _OutputHardware, _ThrottleMonitorHardware,
                                        maximumVoltage,
                                        maximumFrequency, maximumFrequency,
                                        minimumDutyCycle, maximumDutyCycle );
        break;
    case ThrottleType::NotFitted:
    case ThrottleType::Invalid:
    case ThrottleType::Unset:
    default:
        _pactiveThrottle = nullptr;
        break;
    }

    return _pactiveThrottle;
}

void ThrottleActuatorBuilder::Clear()
{
    if ( _pactiveThrottle != nullptr )
    {
        // Clean up first (relies on the base ThrottleActuator destructor being virtual):
        _pactiveThrottle->~ThrottleActuator();
    }
}

