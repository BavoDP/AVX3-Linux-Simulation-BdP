/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "PCXUInputOutputParameters.h"
#include "PCXUInputOutput.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


namespace
{
    // Analog Outputs
    DataItems<AnalogIOType, GPIUCommonParameters::AnalogOutputCapacity> analogOutputTypes( AnalogIOType::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogOutputCapacity> analogOutMinimumVoltage( Voltage::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogOutputCapacity> analogOutMaximumVoltage( Voltage::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogOutputCapacity> analogOutMinimumCurrent( CurrentUltraLow::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogOutputCapacity> analogOutMaximumCurrent( CurrentUltraLow::NotFitted );
    DataItems<PercentageUnipolar, GPIUCommonParameters::AnalogOutputCapacity> analogOutMinimumDutyCycle( PercentageUnipolar::NotFitted );
    DataItems<PercentageUnipolar, GPIUCommonParameters::AnalogOutputCapacity> analogOutMaximumDutyCycle( PercentageUnipolar::NotFitted );
    DataItems<Frequency, GPIUCommonParameters::AnalogOutputCapacity> analogOutMinimumFrequency( Frequency::NotFitted );
    DataItems<Frequency, GPIUCommonParameters::AnalogOutputCapacity> analogOutMaximumFrequency( Frequency::NotFitted );

    void ResetAnalogOutputData()
    {
        analogOutputTypes.ResetToDefault();
        analogOutMinimumVoltage.ResetToDefault();
        analogOutMaximumVoltage.ResetToDefault();
        analogOutMinimumCurrent.ResetToDefault();
        analogOutMaximumCurrent.ResetToDefault();
        analogOutMinimumDutyCycle.ResetToDefault();
        analogOutMaximumDutyCycle.ResetToDefault();
        analogOutMinimumFrequency.ResetToDefault();
        analogOutMaximumFrequency.ResetToDefault();
    }

    // Analog Inputs
    DataItems<AnalogIOType, GPIUCommonParameters::AnalogInputCapacity> analogInputTypes( AnalogIOType::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogInputCapacity> analogInMinimumVoltage( Voltage::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogInputCapacity> analogInMaximumVoltage( Voltage::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogInputCapacity> analogInMinimumCurrent( CurrentUltraLow::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogInputCapacity> analogInMaximumCurrent( CurrentUltraLow::NotFitted );

    void ResetAnalogInputData()
    {
        analogInputTypes.ResetToDefault();
        analogInMinimumVoltage.ResetToDefault();
        analogInMaximumVoltage.ResetToDefault();
        analogInMinimumCurrent.ResetToDefault();
        analogInMaximumCurrent.ResetToDefault();
    }
}
// Anonymous namespace

void PCXUInputOutputParameters::Init()
{
    if ( PCXUInputOutput::NodeRecordExists() )
    {
        const auto& parameters = PCXUInputOutput::Parameters();

        // Analog Outputs
        ResetAnalogOutputData();

        const auto& analogOutput = parameters.AnalogIOs.Output;
        for ( uint_fast8_t i = 0; ( i < GPIUCommonParameters::AnalogOutputCapacity ) &&
                                  ( i < parameters.AnalogIOs.MaximumOutputCount ); ++i )
        {
            const auto& outputType = analogOutput[i].Type;
            analogOutputTypes.Set( i, outputType );

            switch ( outputType )
            {
                case AnalogIOType::Voltage:
                    analogOutMinimumVoltage.Set( i, analogOutput[i].VoltageMinimum );
                    analogOutMaximumVoltage.Set( i, analogOutput[i].VoltageMaximum );
                    break;
                case AnalogIOType::Current:
                    analogOutMinimumCurrent.Set( i, analogOutput[i].CurrentMinimum );
                    analogOutMaximumCurrent.Set( i, analogOutput[i].CurrentMaximum );
                    break;
                case AnalogIOType::Frequency:
                    analogOutMinimumFrequency.Set( i, analogOutput[i].FrequencyMinimum );
                    analogOutMaximumFrequency.Set( i, analogOutput[i].FrequencyMaximum );
                    // Store the Output Voltage in BOTH Min/Max Voltage
                    analogOutMinimumVoltage.Set( i, analogOutput[i].FrequencyVoltage );
                    analogOutMaximumVoltage.Set( i, analogOutput[i].FrequencyVoltage );
                    // Store the Output Duty Cycle in BOTH Min/Max Duty Cycle
                    analogOutMinimumDutyCycle.Set( i, analogOutput[i].FrequencyDutyCycle );
                    analogOutMaximumDutyCycle.Set( i, analogOutput[i].FrequencyDutyCycle );
                    break;
                case AnalogIOType::PWM:
                    analogOutMinimumDutyCycle.Set( i, analogOutput[i].PWMMinimum );
                    analogOutMaximumDutyCycle.Set( i, analogOutput[i].PWMMaximum );
                    // Store the Output Voltage in BOTH Min/Max Voltage
                    analogOutMinimumVoltage.Set( i, analogOutput[i].PWMVoltage );
                    analogOutMaximumVoltage.Set( i, analogOutput[i].PWMVoltage );
                    // Store the Output Frequency in BOTH Min/Max Frequency
                    analogOutMinimumFrequency.Set( i, analogOutput[i].PWMFrequency );
                    analogOutMaximumFrequency.Set( i, analogOutput[i].PWMFrequency );
                    break;
                default:
                    _DEBUG_ASSERT_INFO_( outputType == AnalogIOType::NotFitted, "Output must be NotFitted." );
                    break;
            }
        }

        // Analog Inputs
        ResetAnalogInputData();

        const auto& analogInput = parameters.AnalogIOs.Input;
        for ( uint_fast8_t i = 0; ( i < GPIUCommonParameters::AnalogInputCapacity ) &&
                                  ( i < parameters.AnalogIOs.MaximumInputCount ); ++i )
        {
            const auto& inputType = analogInput[i].Type;
            analogInputTypes.Set( i, inputType );

            switch ( inputType )
            {
                case AnalogIOType::Voltage:
                    analogInMinimumVoltage.Set( i, analogInput[i].VoltageMinimum );
                    analogInMaximumVoltage.Set( i, analogInput[i].VoltageMaximum );
                    break;
                case AnalogIOType::Current:
                    analogInMinimumCurrent.Set( i, analogInput[i].CurrentMinimum );
                    analogInMaximumCurrent.Set( i, analogInput[i].CurrentMaximum );
                    break;
                default:
                    _DEBUG_ASSERT_INFO_( inputType == AnalogIOType::NotFitted, "Input must be NotFitted." );
                    break;
            }
        }
    }
    else
    {
        // Analog Outputs
        ResetAnalogOutputData();

        // Analog Inputs
        ResetAnalogInputData();
    }

    NewParametersLoaded();
}

AnalogIOType GPIUCommonParameters::AnalogOutputType( uint_fast8_t index )
{
    return analogOutputTypes.Value( index );
}

Voltage GPIUCommonParameters::AnalogOutMinimumVoltage( uint_fast8_t index )
{
    return analogOutMinimumVoltage.Value( index );
}

Voltage GPIUCommonParameters::AnalogOutMaximumVoltage( uint_fast8_t index )
{
    return analogOutMaximumVoltage.Value( index );
}

CurrentUltraLow GPIUCommonParameters::AnalogOutMinimumCurrent( uint_fast8_t index )
{
    return analogOutMinimumCurrent.Value( index );
}

CurrentUltraLow GPIUCommonParameters::AnalogOutMaximumCurrent( uint_fast8_t index )
{
    return analogOutMaximumCurrent.Value( index );
}

PercentageUnipolar GPIUCommonParameters::AnalogOutMinimumDutyCycle( uint_fast8_t index )
{
    return analogOutMinimumDutyCycle.Value( index );
}

PercentageUnipolar GPIUCommonParameters::AnalogOutMaximumDutyCycle( uint_fast8_t index )
{
    return analogOutMaximumDutyCycle.Value( index );
}

Frequency GPIUCommonParameters::AnalogOutMinimumFrequency( uint_fast8_t index )
{
    return analogOutMinimumFrequency.Value( index );
}

Frequency GPIUCommonParameters::AnalogOutMaximumFrequency( uint_fast8_t index )
{
    return analogOutMaximumFrequency.Value( index );
}

AnalogIOType GPIUCommonParameters::AnalogInputType( uint_fast8_t index )
{
    return analogInputTypes.Value( index );
}

Voltage GPIUCommonParameters::AnalogInMinimumVoltage( uint_fast8_t index )
{
    return analogInMinimumVoltage.Value( index );
}

Voltage GPIUCommonParameters::AnalogInMaximumVoltage( uint_fast8_t index )
{
    return analogInMaximumVoltage.Value( index );
}

Voltage GPIUCommonParameters::AnalogInOORLowVoltage( uint_fast8_t index )
{
    // Not supported in PCXU
    return Voltage::NotFitted;
}

Voltage GPIUCommonParameters::AnalogInOORHighVoltage( uint_fast8_t index )
{
    // Not supported in PCXU
    return Voltage::NotFitted;
}

CurrentUltraLow GPIUCommonParameters::AnalogInMinimumCurrent( uint_fast8_t index )
{
    return analogInMinimumCurrent.Value( index );
}

CurrentUltraLow GPIUCommonParameters::AnalogInMaximumCurrent( uint_fast8_t index )
{
    return analogInMaximumCurrent.Value( index );
}

CurrentUltraLow GPIUCommonParameters::AnalogInOORLowCurrent( uint_fast8_t index )
{
    // Not supported in PCXU
    return CurrentUltraLow::NotFitted;
}

CurrentUltraLow GPIUCommonParameters::AnalogInOORHighCurrent( uint_fast8_t index )
{
    // Not supported in PCXU
    return CurrentUltraLow::NotFitted;
}