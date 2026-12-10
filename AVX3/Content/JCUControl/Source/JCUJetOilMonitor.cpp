/// JCUControl implementation of the JetOilMonitor
/// For more details, see JetOilMonitor
///

// Includes
#include "JetOilMonitor.h"

#include "AVX3NodeRecords/JCUControlNodeRecord.h"
#include "AVX3Population/JCUmainPopulation.h"
#include "AVX3Calibration/JCUmainCalibration.h"

#include "HJTypes/Types.h"

#include "HJHAL/HAL.h"
#include "Generated/HWMap.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Drivers::HWMap;

using namespace HamJet::Characteristics::Population;
using namespace HamJet::Characteristics::Calibration;

using namespace HamJet::Drivers;


// Defines & Macros

// Local data
namespace AVX3
{
    // Constant data

    // Local Functions
    namespace
    {
        // Local conversion function
        ADCChannel ConvertToJCUADCChannel( JetSensorInput input )
        {
            switch ( input )
            {
            case JetSensorInput::JHPU_TEMP:
                return ADCChannel::ADCJHPU_TEMP;
            case JetSensorInput::JHPU_LVL:
                return ADCChannel::ADCJHPU_LVL;
            case JetSensorInput::BRNG_LVL:
                return ADCChannel::ADCBRNG_LVL;
            case JetSensorInput::FLEX_RES:
                return ADCChannel::ADCFLEX_RES;
            case JetSensorInput::FLEX_4TO20MA:
                return ADCChannel::ADCFLEX_4TO20MA;
            default:
                _DEBUG_ASSERT_INFO_( false, "Unsupported Jet Sensor Input" );
                return ADCChannel::ADCNone;
            }
        }
    }

    // Class Implementation
    void JetOilMonitor::InitSensorChannels()
    {
        // Nothing!
    }

    bool JetOilMonitor::PowerIsEnabled()
    {
        // Always on.
        return true;
    }

    bool JetOilMonitor::BuildHydraulicOilTemperatureSensor( const SensorConfigTemperature& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)JCUmainCalibration::InternalADCVREF;
        material.ADCChannel = ConvertToJCUADCChannel( sensorConfig.Input );
        switch ( sensorConfig.SignalType )
        {
        case SignalType::Voltage:
            //// The unplugged voltage for this input depends on the loom & sensor connected, so we have to rely on the
            //// sensor minimum / maximum being set to appropriate values so that we can detect an unplugged sensor.
            material.SensorResistorHigh = JCUmainPopulation::JHPUTEMPRHigh;
            material.SensorResistorLow = JCUmainPopulation::JHPUTEMPRLow;
            material.InputGain = (Gain)JCUmainPopulation::JHPUTEMPGain;
            break;
        case SignalType::ResistanceVeryLow:
            material.UnpluggedVoltageThresholdLow = (Voltage)JCUmainCalibration::FLEXRESUnpluggedThresholdLow;
            material.UnpluggedVoltageThresholdHigh = (Voltage)JCUmainCalibration::FLEXRESUnpluggedThresholdHigh;
            material.VoltageToResistanceCoeffM = (Gain)JCUmainCalibration::FLEXRESVoltageToResistanceCoefficientM;
            material.VoltageToResistanceCoeffC = (ResistanceVeryLow)JCUmainCalibration::FLEXRESVoltageToResistanceCoefficientC;
            material.VoltageToResistanceCoeffCIsPositive = Discrete::On;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::JHPUOilTemperature]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildHydraulicOilLevelSensor( const SensorConfigLevel& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)JCUmainCalibration::InternalADCVREF;
        material.ADCChannel = ConvertToJCUADCChannel( sensorConfig.Input );
        switch ( sensorConfig.SignalType )
        {
        case SignalType::TTLSwitchNormallyLow:
            //// This is a TTL type sensor, so the "unplugged" voltage is in between the On and Off Thresholds.
            material.OnThreshold = (Voltage)JCUmainCalibration::TTLSwitchOnThreshold;
            material.OffThreshold = (Voltage)JCUmainCalibration::TTLSwitchOffThreshold;
            break;
        case SignalType::SwitchNormallyClosed:
            //// Switch open gives the same voltage as an unplugged sensor so set
            //// unpluggedThresholdHigh = unpluggedThresholdLow = TTLSwitchOnThreshold so that voltages above this register
            //// as switch closed and below as switch open.
            material.OnThreshold = (Voltage)JCUmainCalibration::TTLSwitchOnThreshold;
            material.OffThreshold = (Voltage)JCUmainCalibration::TTLSwitchOnThreshold;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::JHPUOilLevel]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildHydraulicOilPressureSensor( const SensorConfigPressure& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)JCUmainCalibration::InternalADCVREF;
        material.ADCChannel = ConvertToJCUADCChannel( sensorConfig.Input );
        switch ( sensorConfig.SignalType )
        {
        case SignalType::Current:
            //// Systems have defined that the sensor readings should be clipped to be between 4-20mA
            //// and that they should error if they outside the range of 3-21mA see ticket #7397
            material.SensorResistorHigh = JCUmainPopulation::FLEX4TO20MARHigh;
            material.SensorResistorLow = JCUmainPopulation::FLEX4TO20MARLow;
            material.InputGain = (Gain)JCUmainPopulation::FLEX4TO20MAGain;
            material.SensorResistorShunt = (ResistanceVeryLow)JCUmainPopulation::FLEX4TO20MARSense;
            material.UnpluggedVoltageThresholdLow = (Voltage)JCUmainCalibration::FLEX4TO20MAUnpluggedThresholdLow;
            material.UnpluggedVoltageThresholdHigh = (Voltage)JCUmainCalibration::FLEX4TO20MAUnpluggedThresholdHigh;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::JHPUOilPressure]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildBearingOilTemperatureSensor( const SensorConfigTemperature& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)JCUmainCalibration::InternalADCVREF;
        material.ADCChannel = ConvertToJCUADCChannel( sensorConfig.Input );
        switch ( sensorConfig.SignalType )
        {
        // NOTE - the KYSOR Temperature Sensor is fitted on the same input as the Hydraulic Temp LM60 / PT100
        // and the Bearing Level sensor. Only ONE at a time may be fitted. This is checked when loading parameters.
        case SignalType::SwitchNormallyOpen:
        case SignalType::SwitchNormallyClosed:
            //// Can't detect sensor unplugged for this one - the unplugged voltage is the same as switch open!
            material.OnThreshold = (Voltage)JCUmainCalibration::SimpleSwitchOffThreshold;
            material.OffThreshold = (Voltage)JCUmainCalibration::SimpleSwitchOffThreshold;
            break;
        case SignalType::Voltage:
            //// The unplugged voltage for this input depends on the loom & sensor connected, so we have to rely on the
            //// sensor minimum / maximum being set to appropriate values so that we can detect an unplugged sensor.
            material.SensorResistorHigh = JCUmainPopulation::JHPUTEMPRHigh;
            material.SensorResistorLow = JCUmainPopulation::JHPUTEMPRLow;
            material.InputGain = (Gain)JCUmainPopulation::JHPUTEMPGain;
            break;
        case SignalType::ResistanceVeryLow:
            material.UnpluggedVoltageThresholdLow = (Voltage)JCUmainCalibration::FLEXRESUnpluggedThresholdLow;
            material.UnpluggedVoltageThresholdHigh = (Voltage)JCUmainCalibration::FLEXRESUnpluggedThresholdHigh;
            material.VoltageToResistanceCoeffM = (Gain)JCUmainCalibration::FLEXRESVoltageToResistanceCoefficientM;
            material.VoltageToResistanceCoeffC = (ResistanceVeryLow)JCUmainCalibration::FLEXRESVoltageToResistanceCoefficientC;
            material.VoltageToResistanceCoeffCIsPositive = Discrete::On;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::BearingOilTemperature]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildBearingOilLevelSensor( const SensorConfigLevel& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)JCUmainCalibration::InternalADCVREF;
        material.ADCChannel = ConvertToJCUADCChannel( sensorConfig.Input );
        switch ( sensorConfig.SignalType )
        {
        case SignalType::SwitchNormallyClosed:
        case SignalType::SwitchNormallyOpen:
            //// Switch open gives the same voltage as an unplugged sensor so set
            //// unpluggedThresholdHigh = unpluggedThresholdLow = TTLSwitchOnThreshold so that voltages above this register
            //// as switch closed and below as switch open.
            material.OnThreshold = (Voltage)JCUmainCalibration::TTLSwitchOnThreshold;
            material.OffThreshold = (Voltage)JCUmainCalibration::TTLSwitchOnThreshold;
            break;
        case SignalType::TTLSwitchNormallyHigh:
        case SignalType::TTLSwitchNormallyLow:
            //// This is a TTL type sensor, so the "unplugged" voltage is in between the On and Off Thresholds.
            material.OnThreshold = (Voltage)JCUmainCalibration::TTLSwitchOnThreshold;
            material.OffThreshold = (Voltage)JCUmainCalibration::TTLSwitchOffThreshold;
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::BearingOilLevel]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    bool JetOilMonitor::BuildBearingOilPressureSensor( const SensorConfigPressure& sensorConfig )
    {
        // Figure out what materials we need
        AbsoluteSensorMaterial material;
        material.ReferenceVoltage = (Voltage)JCUmainCalibration::InternalADCVREF;
        material.ADCChannel = ConvertToJCUADCChannel( sensorConfig.Input );
        switch ( sensorConfig.SignalType )
        {
        case SignalType::SwitchNormallyClosed:
        case SignalType::SwitchNormallyOpen:
            switch ( sensorConfig.Input )
            {
            case JetSensorInput::BRNG_LVL:
            case JetSensorInput::JHPU_LVL:
                //// Switch open gives the same voltage as an unplugged sensor so set
                //// unpluggedThresholdHigh = unpluggedThresholdLow = TTLSwitchOnThreshold so that voltages above this register
                //// as switch closed and below as switch open.
                material.OnThreshold = (Voltage)JCUmainCalibration::TTLSwitchOnThreshold;
                material.OffThreshold = (Voltage)JCUmainCalibration::TTLSwitchOnThreshold;
                break;
            case JetSensorInput::JHPU_TEMP:
                //// Can't detect sensor unplugged for this one - the unplugged voltage is the same as switch open!
                material.OnThreshold = (Voltage)JCUmainCalibration::SimpleSwitchOffThreshold;
                material.OffThreshold = (Voltage)JCUmainCalibration::SimpleSwitchOffThreshold;
                break;
            default:
                // Unsupported Signal Input
                return false;
            }
            break;
        default:
            // Unsupported sensor Signal Type
            return false;
        }

        return ( _jetOilSensorBuilders[(uint32_t)JetOilFunctionID::BearingOilPressure]->Make( sensorConfig.SignalType, material ) ) != nullptr;
    }

    template<>
    bool JetOilMonitor::HardwareDependentParametersAreSupported(
                                JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetOilStatusSection& jetOilStatusParameters )
    {
        bool hardwareDependentParametersAreSupported = true;

        if ( hardwareDependentParametersAreSupported && jetOilStatusParameters.HydraulicOilTemperatureIsFitted )
        {
            switch ( jetOilStatusParameters.HydraulicOilTemperature.SignalType )
            {
            case SignalType::Voltage:
                // Hydraulic Oil Temperature Voltage input is only valid on JHPU_TEMP
                hardwareDependentParametersAreSupported &= ( jetOilStatusParameters.HydraulicOilTemperature.Input == JetSensorInput::JHPU_TEMP );
                break;
            case SignalType::ResistanceVeryLow:
                // Hydraulic Oil Temperature Resistance input is only valid on FLEX_RES
                hardwareDependentParametersAreSupported &= ( jetOilStatusParameters.HydraulicOilTemperature.Input == JetSensorInput::FLEX_RES );
                break;
            case SignalType::NotFitted:
                // Sensor not fitted - perfectly valid.
                break;
            default:
                // Invalid configuration!
                hardwareDependentParametersAreSupported = false;
                break;
            }
        }

        if ( hardwareDependentParametersAreSupported && jetOilStatusParameters.HydraulicOilLevelIsFitted )
        {
            switch ( jetOilStatusParameters.HydraulicOilLevel.SignalType )
            {
            case SignalType::TTLSwitchNormallyLow:
            case SignalType::SwitchNormallyClosed:
                // Hydraulic Oil Level switch input is only valid on JHPU_LVL
                hardwareDependentParametersAreSupported &= ( jetOilStatusParameters.HydraulicOilLevel.Input == JetSensorInput::JHPU_LVL );
                break;
            case SignalType::NotFitted:
                // Valid - nothing extra to check
                break;
            default:
                // Invalid configuration!
                hardwareDependentParametersAreSupported = false;
                break;
            }
        }

        if ( hardwareDependentParametersAreSupported && jetOilStatusParameters.HydraulicOilPressureIsFitted )
        {
            switch ( jetOilStatusParameters.HydraulicOilPressure.SignalType )
            {
            case SignalType::Current:
                // Hydraulic Oil Pressure current input is only valid on FLEX_4TO20MA
                hardwareDependentParametersAreSupported &= ( jetOilStatusParameters.HydraulicOilPressure.Input == JetSensorInput::FLEX_4TO20MA );
                break;
            case SignalType::NotFitted:
                // Sensor not fitted - perfectly valid. No need to check the Gain / Offset / Limits
                break;
            default:
                hardwareDependentParametersAreSupported = false;
                break;
            }
        }

        if ( hardwareDependentParametersAreSupported && jetOilStatusParameters.BearingOilTemperatureIsFitted )
        {
            switch ( jetOilStatusParameters.BearingOilTemperature.SignalType )
            {
            case SignalType::Voltage:
                // Bearing Oil Temperature voltage input is only valid on JHPU_TEMP
                hardwareDependentParametersAreSupported &= ( jetOilStatusParameters.BearingOilTemperature.Input == JetSensorInput::JHPU_TEMP );
                break;
            case SignalType::ResistanceVeryLow:
                // Bearing Oil Temperature resistance input is only valid on FLEX_RES
                hardwareDependentParametersAreSupported &= ( jetOilStatusParameters.BearingOilTemperature.Input == JetSensorInput::FLEX_RES );
                break;
            case SignalType::SwitchNormallyClosed:
            case SignalType::SwitchNormallyOpen:
                // Bearing Oil Temperature switch input is only valid on JHPU_TEMP
                hardwareDependentParametersAreSupported &= ( jetOilStatusParameters.BearingOilTemperature.Input == JetSensorInput::JHPU_TEMP );
                break;
            case SignalType::NotFitted:
                // Valid
                break;
            default:
                hardwareDependentParametersAreSupported = false;
                break;
            }
        }

        if ( hardwareDependentParametersAreSupported && jetOilStatusParameters.BearingOilLevelIsFitted )
        {
            switch ( jetOilStatusParameters.BearingOilLevel.SignalType )
            {
            case SignalType::TTLSwitchNormallyLow:
            case SignalType::SwitchNormallyClosed:
            case SignalType::SwitchNormallyOpen:
                // Bearing Oil Level switch input is only valid on BRNG_LVL
                hardwareDependentParametersAreSupported &= ( jetOilStatusParameters.BearingOilLevel.Input == JetSensorInput::BRNG_LVL );
                break;
            case SignalType::NotFitted:
                // Valid - nothing extra to check
                break;
            default:
                // Invalid configuration!
                hardwareDependentParametersAreSupported = false;
                break;
            }
        }

        if ( hardwareDependentParametersAreSupported && jetOilStatusParameters.BearingOilPressureIsFitted )
        {
            switch ( jetOilStatusParameters.BearingOilPressure.SignalType )
            {
            case SignalType::SwitchNormallyClosed:
            case SignalType::SwitchNormallyOpen:
                // Bearing Oil Pressure switch input is valid on BRNG_LVL, JHPU_LVL or JHPU_TEMP
                hardwareDependentParametersAreSupported &= ( ( jetOilStatusParameters.BearingOilPressure.Input == JetSensorInput::JHPU_TEMP ) ||
                                                             ( jetOilStatusParameters.BearingOilPressure.Input == JetSensorInput::JHPU_LVL ) ||
                                                             ( jetOilStatusParameters.BearingOilPressure.Input == JetSensorInput::BRNG_LVL ) );
                break;
            case SignalType::NotFitted:
                // Valid - nothing extra to check
                break;
            default:
                // Invalid configuration!
                hardwareDependentParametersAreSupported = false;
                break;
            }
        }

        return hardwareDependentParametersAreSupported;
    }
}
