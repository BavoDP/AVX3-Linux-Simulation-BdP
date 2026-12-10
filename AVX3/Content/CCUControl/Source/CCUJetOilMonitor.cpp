/// CCUControl implementation of the JetOilMonitor
/// For more details, see JetOilMonitor
/// PENDING: create unit tests for CCUJetOilMonitor!
///

// Includes
#include "JetOilMonitor.h"
#include "CCUControlParameters.h"
#include "CCUSensorMap.h"

#include "MuxManager.h"

#include "AVX3NodeRecords/CCUControlNodeRecord.h"
#include "AVX3Population/CCUmainPopulation.h"
#include "AVX3Calibration/CCUmainCalibration.h"

#include "HJDataUtilities/Convert.h"
#include "HJTypes/Types.h"

#include "HJHAL/PGA116ADCDriver.h"
#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"

using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;

using namespace HamJet::Drivers;
using namespace HamJet::Drivers::HWMap;


// Defines & Macros

// Local Functions
namespace
{
    bool powerIsEnabled( false );

    // Local conversion function
    ADCChannel ConvertToCCUADCChannel( HamJet::Types::AVX3Types::JetSensorInput input )
    {
        switch ( input )
        {
        case HamJet::Types::AVX3Types::JetSensorInput::FILT_A:
            return ADCChannel::ADCSNS_FILT_A;
        case HamJet::Types::AVX3Types::JetSensorInput::FILT_B:
            return ADCChannel::ADCSNS_FILT_B;
        case HamJet::Types::AVX3Types::JetSensorInput::FILT_C:
            return ADCChannel::ADCSNS_FILT_C;
        case HamJet::Types::AVX3Types::JetSensorInput::FILT_D:
            return ADCChannel::ADCSNS_FILT_D;
        case HamJet::Types::AVX3Types::JetSensorInput::PT100_A:
            return ADCChannel::ADCSNS_PT100_A;
        case HamJet::Types::AVX3Types::JetSensorInput::PT100_B:
            return ADCChannel::ADCSNS_PT100_A;
        default:
            _DEBUG_ASSERT_INFO_( false, "Unsupported Jet Sensor Input" );
            return ADCChannel::ADCNone;
        }
    }
}

// Local data
namespace AVX3
{
    // Constant data

    // Class Implementation
    void JetOilMonitor::InitSensorChannels()
    {
        if ( MuxManager::HaveMux() )
        {
            // These output pins are on the shared GPIO expander.
            HAL::WriteMultiplePins(
                {
                    // Defaults
                    { OutputPin::OutputSNS_PWR_12V_A, false },
                    { OutputPin::OutputSNS_PWR_12V_B, false },
                    { OutputPin::OutputSNS_PWR_12V_C, false },
                    { OutputPin::OutputSNS_PWR_12V_D, false },
                    { OutputPin::OutputSNS_PULLUP_A, false },
                    { OutputPin::OutputSNS_PULLDOWN_A, false },
                    { OutputPin::OutputSNS_PULLUP_B, false },
                    { OutputPin::OutputSNS_PULLDOWN_B, false },
                    { OutputPin::OutputSNS_PULLUP_C, false },
                    { OutputPin::OutputSNS_PULLDOWN_C, false },
                    { OutputPin::OutputSNS_PULLUP_D, false },
                    { OutputPin::OutputSNS_PULLDOWN_D, false },

                    // Enable the main power to the sensors
                    { OutputPin::OutputSNS_PWR_EN, true},
                },
                true );
        }
        else
        {
            // We don't have Mux in this node! Wait for a bit before we start monitoring because the sensors might not have power yet.
            _initialGraceTimer.Start( _InitialGraceTime );
        }

        // AX: We can say power is enabled past this point no matter who turned on the switch.
        // We can read the level on the output pin but current interface does not support that. APR-2021
        // Probably not the best practice.
        powerIsEnabled = true;

        // Enable the ADC driver chip
        // PENDING: Should this ADC enabling be inside the driver?
        HAL::WritePin( OutputPin::OutputSNS_EN, true, true );
    }

    bool JetOilMonitor::PowerIsEnabled()
    {
        return powerIsEnabled;
    }

    bool JetOilMonitor::BuildHydraulicOilTemperatureSensor( const SensorConfigTemperature& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)CCUmainCalibration::InternalADCVREF;
        material.ADCChannel = PGA116ADCDriver::MakeChannel( ConvertToCCUADCChannel( sensorConfig.Input ),
                                                            CCUControlParameters::HydraulicOilTemperatureInputGain() );
        material.InputGain = CCUControlParameters::HydraulicOilTemperatureInputGain();

        switch ( sensorConfig.SignalType )
        {
        case SignalType::Voltage:
            material.SensorResistorHigh = CCUmainPopulation::SNSRHigh;
            material.SensorResistorLow = CCUmainPopulation::SNSRLow;
            break;
        case SignalType::ResistanceVeryLow:
            material.UnpluggedVoltageThresholdLow = (Voltage)CCUmainCalibration::PT100UnpluggedThresholdLow;
            material.UnpluggedVoltageThresholdHigh = (Voltage)CCUmainCalibration::PT100UnpluggedThresholdHigh;
            material.VoltageToResistanceCoeffM = (Gain)CCUmainCalibration::SNSVoltageToResistanceCoefficientM;
            material.VoltageToResistanceCoeffC = (ResistanceVeryLow)CCUmainCalibration::SNSVoltageToResistanceCoefficientC;
            material.VoltageToResistanceCoeffCIsPositive = (Discrete)CCUmainCalibration::SNSVoltageToResistanceCoefficientCIsPositive;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        CCUSensorMap::ConfigurationPins pins;
        if ( CCUSensorMap::GetConfigurationPins( sensorConfig.Input, pins ) )
        {
            HAL::WriteMultiplePins(
                {
                    { pins.Power12VSelect, CCUControlParameters::HydraulicOilTemperaturePowerIs12V() },
                    { pins.EnablePullUp, CCUControlParameters::HydraulicOilTemperatureEnablePullUp() },
                    { pins.EnablePullDown, CCUControlParameters::HydraulicOilTemperatureEnablePullDown() },
                },
                true );
        }
        // else, nothing to configure.

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::JHPUOilTemperature]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildHydraulicOilLevelSensor( const SensorConfigLevel& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)CCUmainCalibration::InternalADCVREF;
        material.InputGain = CCUControlParameters::HydraulicOilLevelInputGain();
        material.ADCChannel = PGA116ADCDriver::MakeChannel( ConvertToCCUADCChannel( sensorConfig.Input ), material.InputGain );

        switch ( sensorConfig.SignalType )
        {
        case SignalType::TTLSwitchNormallyLow:
            material.OnThreshold = (Voltage)CCUmainCalibration::TTLSwitchOnThreshold;
            material.OffThreshold = (Voltage)CCUmainCalibration::TTLSwitchOffThreshold;
            material.SensorResistorHigh = CCUmainPopulation::SNSRHigh;
            material.SensorResistorLow = CCUmainPopulation::SNSRLow;
            break;
        case SignalType::SwitchNormallyClosed:
            material.OnThreshold = (Voltage)CCUmainCalibration::TTLSwitchOnThreshold;
            material.OffThreshold = (Voltage)CCUmainCalibration::TTLSwitchOnThreshold;
            material.SensorResistorHigh = CCUmainPopulation::SNSRHigh;
            material.SensorResistorLow = CCUmainPopulation::SNSRLow;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        CCUSensorMap::ConfigurationPins pins;
        if ( CCUSensorMap::GetConfigurationPins( sensorConfig.Input, pins ) )
        {
            HAL::WriteMultiplePins(
                {
                    { pins.Power12VSelect, CCUControlParameters::HydraulicOilLevelPowerIs12V() },
                    { pins.EnablePullUp, CCUControlParameters::HydraulicOilLevelEnablePullUp() },
                    { pins.EnablePullDown, CCUControlParameters::HydraulicOilLevelEnablePullDown() },
                },
                true );
        }
        // else, nothing to configure.

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::JHPUOilLevel]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildHydraulicOilPressureSensor( const SensorConfigPressure& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)CCUmainCalibration::InternalADCVREF;
        material.InputGain = CCUControlParameters::HydraulicOilPressureInputGain();
        material.ADCChannel = PGA116ADCDriver::MakeChannel( ConvertToCCUADCChannel( sensorConfig.Input ), material.InputGain );

        switch ( sensorConfig.SignalType )
        {
        case SignalType::Current:
            material.SensorResistorShunt = (ResistanceVeryLow)CCUmainPopulation::SNS4TO20MARSense;
            material.UnpluggedVoltageThresholdLow = (Voltage)CCUmainCalibration::SNSUnpluggedThresholdLow;
            material.UnpluggedVoltageThresholdHigh = (Voltage)CCUmainCalibration::SNSUnpluggedThresholdHigh;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        CCUSensorMap::ConfigurationPins pins;
        if ( CCUSensorMap::GetConfigurationPins( sensorConfig.Input, pins ) )
        {
            HAL::WriteMultiplePins(
                {
                    { pins.Power12VSelect, CCUControlParameters::HydraulicOilPressurePowerIs12V() },
                    { pins.EnablePullUp, CCUControlParameters::HydraulicOilPressureEnablePullUp() },
                    { pins.EnablePullDown, CCUControlParameters::HydraulicOilPressureEnablePullDown() },
                },
                true );
        }
        // else, nothing to configure.

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::JHPUOilPressure]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildBearingOilTemperatureSensor( const SensorConfigTemperature& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)CCUmainCalibration::InternalADCVREF;
        material.InputGain = CCUControlParameters::BearingOilTemperatureInputGain();
        material.ADCChannel = PGA116ADCDriver::MakeChannel( ConvertToCCUADCChannel( sensorConfig.Input ), material.InputGain );

        switch ( sensorConfig.SignalType )
        {
        case SignalType::SwitchNormallyOpen:
        case SignalType::SwitchNormallyClosed:
            material.OnThreshold = (Voltage)CCUmainCalibration::SimpleSwitchOffThreshold;
            material.OffThreshold = (Voltage)CCUmainCalibration::SimpleSwitchOffThreshold;
            break;
        case SignalType::Voltage:
            material.SensorResistorHigh = CCUmainPopulation::SNSRHigh;
            material.SensorResistorLow = CCUmainPopulation::SNSRLow;
            break;
        case SignalType::ResistanceVeryLow:
            material.UnpluggedVoltageThresholdLow = (Voltage)CCUmainCalibration::PT100UnpluggedThresholdLow;
            material.UnpluggedVoltageThresholdHigh = (Voltage)CCUmainCalibration::PT100UnpluggedThresholdHigh;
            material.VoltageToResistanceCoeffM = (Gain)CCUmainCalibration::SNSVoltageToResistanceCoefficientM;
            material.VoltageToResistanceCoeffC = (ResistanceVeryLow)CCUmainCalibration::SNSVoltageToResistanceCoefficientC;
            material.VoltageToResistanceCoeffCIsPositive = (Discrete)CCUmainCalibration::SNSVoltageToResistanceCoefficientCIsPositive;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        CCUSensorMap::ConfigurationPins pins;
        if ( CCUSensorMap::GetConfigurationPins( sensorConfig.Input, pins ) )
        {
            HAL::WriteMultiplePins(
                {
                    { pins.Power12VSelect, CCUControlParameters::BearingOilTemperaturePowerIs12V() },
                    { pins.EnablePullUp, CCUControlParameters::BearingOilTemperatureEnablePullUp() },
                    { pins.EnablePullDown, CCUControlParameters::BearingOilTemperatureEnablePullDown() },
                },
                true );
        }
        // else, nothing to configure.

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::BearingOilTemperature]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildBearingOilLevelSensor( const SensorConfigLevel& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)CCUmainCalibration::InternalADCVREF;
        material.InputGain = CCUControlParameters::BearingOilLevelInputGain();
        material.ADCChannel = PGA116ADCDriver::MakeChannel( ConvertToCCUADCChannel( sensorConfig.Input ), material.InputGain );

        switch ( sensorConfig.SignalType )
        {
        case SignalType::SwitchNormallyClosed:
        case SignalType::SwitchNormallyOpen:
            material.OnThreshold = (Voltage)CCUmainCalibration::TTLSwitchOnThreshold;
            material.OffThreshold = (Voltage)CCUmainCalibration::TTLSwitchOnThreshold;
            material.SensorResistorHigh = CCUmainPopulation::SNSRHigh;
            material.SensorResistorLow = CCUmainPopulation::SNSRLow;
            break;
        case SignalType::TTLSwitchNormallyHigh:
        case SignalType::TTLSwitchNormallyLow:
            material.OnThreshold = (Voltage)CCUmainCalibration::TTLSwitchOnThreshold;
            material.OffThreshold = (Voltage)CCUmainCalibration::TTLSwitchOffThreshold;
            material.SensorResistorHigh = CCUmainPopulation::SNSRHigh;
            material.SensorResistorLow = CCUmainPopulation::SNSRLow;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        CCUSensorMap::ConfigurationPins pins;
        if ( CCUSensorMap::GetConfigurationPins( sensorConfig.Input, pins ) )
        {
            HAL::WriteMultiplePins(
                {
                    { pins.Power12VSelect, CCUControlParameters::BearingOilLevelPowerIs12V() },
                    { pins.EnablePullUp, CCUControlParameters::BearingOilLevelEnablePullUp() },
                    { pins.EnablePullDown, CCUControlParameters::BearingOilLevelEnablePullDown() },
                },
                true );
        }

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::BearingOilLevel]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildBearingOilPressureSensor( const SensorConfigPressure& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)CCUmainCalibration::InternalADCVREF;
        material.InputGain = CCUControlParameters::BearingOilPressureInputGain();
        material.ADCChannel = PGA116ADCDriver::MakeChannel( ConvertToCCUADCChannel( sensorConfig.Input ), material.InputGain );

        switch ( sensorConfig.SignalType )
        {
        case SignalType::SwitchNormallyClosed:
        case SignalType::SwitchNormallyOpen:
            material.OnThreshold = (Voltage)CCUmainCalibration::SimpleSwitchOffThreshold;
            material.OffThreshold = (Voltage)CCUmainCalibration::SimpleSwitchOffThreshold;
            material.SensorResistorHigh = CCUmainPopulation::SNSRHigh;
            material.SensorResistorLow = CCUmainPopulation::SNSRLow;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        CCUSensorMap::ConfigurationPins pins;
        if ( CCUSensorMap::GetConfigurationPins( sensorConfig.Input, pins ) )
        {
            HAL::WriteMultiplePins(
                {
                    { pins.Power12VSelect, CCUControlParameters::BearingOilPressurePowerIs12V() },
                    { pins.EnablePullUp, CCUControlParameters::BearingOilPressureEnablePullUp() },
                    { pins.EnablePullDown, CCUControlParameters::BearingOilPressureEnablePullDown() },
                },
                true );
        }

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::BearingOilPressure]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    template<>
    bool JetOilMonitor::HardwareDependentParametersAreSupported( CCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection& jetOilStatusParameters )
    {
        // PENDING: add checks for 5V/12V sensors cannot be fitted to the PT100 specific channels.
        (void)jetOilStatusParameters;
        return true;
    }
}
