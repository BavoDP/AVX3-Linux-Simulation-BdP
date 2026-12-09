/// A Builder for Absolute Sensors.
/// Can only provide one Absolute Sensor Type at a time.
///
///

// Includes
#include "AbsoluteSensorBuilder.h"
#include <new>

using namespace HamJet::Types::HJTypes;


// Defines & Macros

// Types

// External Functions & Data

// Global data

// Local data

// Constant data

// Local Functions

// Class Implementation
using AVX3::IAbsoluteSensor;
using AVX3::AbsoluteSensorMaterial;
using AVX3::AbsoluteSensorBuilder;

AbsoluteSensorBuilder::AbsoluteSensorBuilder( )
{
}

AbsoluteSensorBuilder::~AbsoluteSensorBuilder()
{
    Clear();
}

IAbsoluteSensor* AbsoluteSensorBuilder::Make( HamJet::Types::HJTypes::SignalType type,
                                              AbsoluteSensorMaterial material )
{
    Clear();

    switch ( type )
    {
    case SignalType::Voltage:
        _pactiveAbsoluteSensor = new( &_storage )
            AbsoluteSensorVoltage( material.ADCChannel, material.ReferenceVoltage, material.SensorResistorHigh, material.SensorResistorLow,
                                   material.InputGain, material.UnpluggedVoltageThresholdLow, material.UnpluggedVoltageThresholdHigh );
        break;
    case SignalType::Current:
        _pactiveAbsoluteSensor = new( &_storage )
            AbsoluteSensorCurrent( material.ADCChannel, material.ReferenceVoltage, material.SensorResistorHigh, material.SensorResistorLow,
                                   material.InputGain, material.SensorResistorShunt,
                                   material.UnpluggedVoltageThresholdLow, material.UnpluggedVoltageThresholdHigh );
        break;
    case SignalType::SwitchNormallyClosed:
    case SignalType::SwitchNormallyOpen:
    case SignalType::TTLSwitchNormallyLow:
    case SignalType::TTLSwitchNormallyHigh:
        _pactiveAbsoluteSensor = new( &_storage )
            AbsoluteSensorDiscrete( material.ADCChannel, material.ReferenceVoltage, material.OnThreshold, material.OffThreshold,
                                    material.SensorResistorHigh, material.SensorResistorLow, material.InputGain,
                                    material.UnpluggedVoltageThresholdLow, material.UnpluggedVoltageThresholdHigh );
        break;
    case SignalType::ResistanceVeryLow:
        _pactiveAbsoluteSensor = new(&_storage)
            AbsoluteSensorResistance( material.ADCChannel, material.ReferenceVoltage,
                                      material.VoltageToResistanceCoeffM, material.VoltageToResistanceCoeffC,
                                      material.VoltageToResistanceCoeffCIsPositive,
                                      material.UnpluggedVoltageThresholdLow, material.UnpluggedVoltageThresholdHigh );
        break;
    case SignalType::NotFitted:
    case SignalType::Invalid:
    default:
        _pactiveAbsoluteSensor = nullptr;
        break;
    }

    return _pactiveAbsoluteSensor;
}

void AbsoluteSensorBuilder::Clear()
{
    if ( _pactiveAbsoluteSensor != nullptr )
    {
        // Clean up first (relies on the base AbsoluteSensor destructor being virtual):
        _pactiveAbsoluteSensor->~IAbsoluteSensor();
    }
}
