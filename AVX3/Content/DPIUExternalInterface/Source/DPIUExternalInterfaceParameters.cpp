/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// Implements the GPIUCommonParameters as well as DPIU-specific stuff.
///

#include "DPIUExternalInterfaceParameters.h"
#include "DPIUExternalInterface.h"
#include "DataItem.h"
#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


namespace
{
    // Analog Outputs
    // Yes, we store a configuration for ALL Analog Outs as that's what the GPIUCommon I/O Manager needs
    // But we Reset them all and then only fill in the ones we actually need...
    DataItems<AnalogIOType, GPIUCommonParameters::AnalogOutputCapacity> analogOutputTypes( AnalogIOType::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogOutputCapacity> analogOutMinimumVoltage( Voltage::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogOutputCapacity> analogOutMaximumVoltage( Voltage::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogOutputCapacity> analogOutMinimumCurrent( CurrentUltraLow::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogOutputCapacity> analogOutMaximumCurrent( CurrentUltraLow::NotFitted );
    DataItems<PercentageUnipolar, GPIUCommonParameters::AnalogOutputCapacity> analogOutMinimumDutyCycle( PercentageUnipolar::NotFitted );
    DataItems<PercentageUnipolar, GPIUCommonParameters::AnalogOutputCapacity> analogOutMaximumDutyCycle( PercentageUnipolar::NotFitted );
    DataItems<Frequency, GPIUCommonParameters::AnalogOutputCapacity> analogOutMinimumFrequency( Frequency::NotFitted );
    DataItems<Frequency, GPIUCommonParameters::AnalogOutputCapacity> analogOutMaximumFrequency( Frequency::NotFitted );

    DataItem<ValidatedUInt4> azimuthFeedbackAOUT( ValidatedUInt4::NotFitted );
    DataItem<ValidatedUInt4> magnitudeFeedbackAOUT( ValidatedUInt4::NotFitted );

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

        azimuthFeedbackAOUT.ResetToDefault();
        magnitudeFeedbackAOUT.ResetToDefault();
    }

    // Analog Inputs
    // Yes, we store a configuration for ALL Analog Ins as that's what the GPIUCommon I/O Manager needs
    // But we Reset them all and then only fill in the ones we actually need...
    DataItems<AnalogIOType, GPIUCommonParameters::AnalogInputCapacity> analogInputTypes( AnalogIOType::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogInputCapacity> analogInMinimumVoltage( Voltage::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogInputCapacity> analogInMaximumVoltage( Voltage::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogInputCapacity> analogInOORLowVoltage( Voltage::NotFitted );
    DataItems<Voltage, GPIUCommonParameters::AnalogInputCapacity> analogInOORHighVoltage( Voltage::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogInputCapacity> analogInMinimumCurrent( CurrentUltraLow::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogInputCapacity> analogInMaximumCurrent( CurrentUltraLow::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogInputCapacity> analogInOORLowCurrent( CurrentUltraLow::NotFitted );
    DataItems<CurrentUltraLow, GPIUCommonParameters::AnalogInputCapacity> analogInOORHighCurrent( CurrentUltraLow::NotFitted );

    DataItem<ValidatedUInt4> azimuthDemandAIN( ValidatedUInt4::NotFitted );
    DataItem<ValidatedUInt4> magnitudeDemandAIN( ValidatedUInt4::NotFitted );

    void ResetAnalogInputData()
    {
        analogInputTypes.ResetToDefault();
        analogInMinimumVoltage.ResetToDefault();
        analogInMaximumVoltage.ResetToDefault();
        analogInOORLowVoltage.ResetToDefault();
        analogInOORHighVoltage.ResetToDefault();
        analogInMinimumCurrent.ResetToDefault();
        analogInMaximumCurrent.ResetToDefault();
        analogInOORLowCurrent.ResetToDefault();
        analogInOORHighCurrent.ResetToDefault();

        azimuthDemandAIN.ResetToDefault();
        magnitudeDemandAIN.ResetToDefault();
    }

    // Digital I/O
    DataItem<ValidatedUInt4> enableInputDIO( ValidatedUInt4::NotFitted );
    DataItem<ValidatedUInt4> allowedOutputDIO( ValidatedUInt4::NotFitted );
    DataItem<ValidatedUInt4> availableOutputDIO( ValidatedUInt4::NotFitted );
    DataItem<ValidatedUInt4> readyOutputDIO( ValidatedUInt4::NotFitted );

    DataItem<ValidatedUInt4> inputPowerSourceRelay( ValidatedUInt4::NotFitted );
}
// Anonymous namespace


void DPIUExternalInterfaceParameters::Init()
{
    // Always start with a clean slate - this resets all the Min/Max values that we won't be using...
    ResetAnalogOutputData();
    ResetAnalogInputData();

    if ( DPIUExternalInterface::NodeRecordExists() )
    {
        const auto& parameters = DPIUExternalInterface::Parameters();
        // Azimuth Feedback Analog Output
        // Parameter is 1-2 (matches Enum NAME) - Data Item value is 0-1 (matches Enum VALUE and used as an index)
        azimuthFeedbackAOUT.Set( parameters.FeedbackSignals.Allocation.AzimuthFeedbackAOUT - 1 );
        if ( const auto index = azimuthFeedbackAOUT.Value();
             index < GPIUInputOutputManager::AnalogOutputCount )
        {
            const auto outputType = parameters.FeedbackSignals.AzimuthFeedback.Type;

            analogOutputTypes.Set( index, outputType );
            switch ( outputType )
            {
            case AnalogIOType::Voltage:
                analogOutMinimumVoltage.Set( index, parameters.FeedbackSignals.AzimuthFeedback.VoltageMinimum );
                analogOutMaximumVoltage.Set( index, parameters.FeedbackSignals.AzimuthFeedback.VoltageMaximum );
                break;
            case AnalogIOType::Current:
                analogOutMinimumCurrent.Set( index, parameters.FeedbackSignals.AzimuthFeedback.CurrentMinimum );
                analogOutMaximumCurrent.Set( index, parameters.FeedbackSignals.AzimuthFeedback.CurrentMaximum );
                break;
            case AnalogIOType::Frequency:
            case AnalogIOType::PWM:
            default:
                _DEBUG_ASSERT_INFO_( outputType == AnalogIOType::NotFitted, "Output must be Voltage, Current, or NotFitted." );
                break;
            }
        }

        // Magnitude Feedback Analog Output
        // Parameter is 1-2 (matches Enum NAME) - Data Item value is 0-1 (matches Enum VALUE and used as an index)
        magnitudeFeedbackAOUT.Set( parameters.FeedbackSignals.Allocation.MagnitudeFeedbackAOUT - 1 );
        if ( const auto index = magnitudeFeedbackAOUT.Value();
             index < GPIUInputOutputManager::AnalogOutputCount )
        {
            const auto outputType = parameters.FeedbackSignals.MagnitudeFeedback.Type;

            analogOutputTypes.Set( index, outputType );
            switch ( outputType )
            {
            case AnalogIOType::Voltage:
                analogOutMinimumVoltage.Set( index, parameters.FeedbackSignals.MagnitudeFeedback.VoltageMinimum );
                analogOutMaximumVoltage.Set( index, parameters.FeedbackSignals.MagnitudeFeedback.VoltageMaximum );
                break;
            case AnalogIOType::Current:
                analogOutMinimumCurrent.Set( index, parameters.FeedbackSignals.MagnitudeFeedback.CurrentMinimum );
                analogOutMaximumCurrent.Set( index, parameters.FeedbackSignals.MagnitudeFeedback.CurrentMaximum );
                break;
            case AnalogIOType::Frequency:
            case AnalogIOType::PWM:
            default:
                _DEBUG_ASSERT_INFO_( outputType == AnalogIOType::NotFitted, "Output must be Voltage, Current, or NotFitted." );
                break;
            }
        }

        // Azimuth Demand Analog Input
        // Parameter is 1-4 (matches Enum NAME) - Data Item value is 0-3 (matches Enum VALUE and used as an index)
        azimuthDemandAIN.Set( parameters.DemandSignals.Allocation.AzimuthDemandAIN - 1 );
        if ( const auto index = azimuthDemandAIN.Value();
             index < GPIUInputOutputManager::AnalogInputCount )
        {
            const auto& azimuthDemand = parameters.DemandSignals.AzimuthDemand;
            const auto inputType = azimuthDemand.Type;

            analogInputTypes.Set( index, inputType );
            switch ( inputType )
            {
            case AnalogIOType::Voltage:
                analogInMinimumVoltage.Set( index, azimuthDemand.VoltageMinimum );
                analogInMaximumVoltage.Set( index, azimuthDemand.VoltageMaximum );
                analogInOORLowVoltage.Set( index, azimuthDemand.VoltageOORLowLimit );
                analogInOORHighVoltage.Set( index, azimuthDemand.VoltageOORHighLimit );
                break;
            case AnalogIOType::Current:
                analogInMinimumCurrent.Set( index, azimuthDemand.CurrentMinimum );
                analogInMaximumCurrent.Set( index, azimuthDemand.CurrentMaximum );
                analogInOORLowCurrent.Set( index, azimuthDemand.CurrentOORLowLimit );
                analogInOORHighCurrent.Set( index, azimuthDemand.CurrentOORHighLimit );
                break;
            default:
                _DEBUG_ASSERT_INFO_( inputType == AnalogIOType::NotFitted, "Input must be NotFitted." );
                break;
            }
        }

        // Magnitude Demand Analog Input
        // Parameter is 1-4 (matches Enum NAME) - Data Item value is 0-3 (matches Enum VALUE and used as an index)
        magnitudeDemandAIN.Set( parameters.DemandSignals.Allocation.MagnitudeDemandAIN - 1 );
        if ( const auto index = magnitudeDemandAIN.Value();
             index < GPIUInputOutputManager::AnalogInputCount )
        {
            const auto& magnitudeDemand = parameters.DemandSignals.MagnitudeDemand;
            const auto inputType = magnitudeDemand.Type;

            analogInputTypes.Set( index, inputType );
            switch ( inputType )
            {
            case AnalogIOType::Voltage:
                analogInMinimumVoltage.Set( index, magnitudeDemand.VoltageMinimum );
                analogInMaximumVoltage.Set( index, magnitudeDemand.VoltageMaximum );
                analogInOORLowVoltage.Set( index, magnitudeDemand.VoltageOORLowLimit );
                analogInOORHighVoltage.Set( index, magnitudeDemand.VoltageOORHighLimit );
                break;
            case AnalogIOType::Current:
                analogInMinimumCurrent.Set( index, magnitudeDemand.CurrentMinimum );
                analogInMaximumCurrent.Set( index, magnitudeDemand.CurrentMaximum );
                analogInOORLowCurrent.Set( index, magnitudeDemand.CurrentOORLowLimit );
                analogInOORHighCurrent.Set( index, magnitudeDemand.CurrentOORHighLimit );
                break;
            default:
                _DEBUG_ASSERT_INFO_( inputType == AnalogIOType::NotFitted, "Input must be NotFitted." );
                break;
            }
        }

        // Parameters are 1-10 (matches Enum NAME) - Data Item value is 0-9 (matches Enum VALUE and used as an index)
        // 'Enable' Digital Input
        enableInputDIO.Set( parameters.HandshakeSignals.EnableInputDIO - 1 );
        // 'Allowed' + 'Available' + 'Ready' Digital Output
        allowedOutputDIO.Set( parameters.HandshakeSignals.AllowedOutputDIO - 1 );
        availableOutputDIO.Set( parameters.HandshakeSignals.AvailableOutputDIO - 1 );
        readyOutputDIO.Set( parameters.HandshakeSignals.ReadyOutputDIO - 1 );
        // Relay Output that can be used as a power source for the (Enable) Digital Input
        // Parameter is 1-2 (matches Enum NAME) - Data Item value is 0-1 (matches Enum VALUE and used as an index)
        inputPowerSourceRelay.Set( parameters.HandshakeSignals.InputPowerSourceRelay - 1 );
    }
    else
    {
        enableInputDIO.ResetToDefault();
        allowedOutputDIO.ResetToDefault();
        availableOutputDIO.ResetToDefault();
        readyOutputDIO.ResetToDefault();
        inputPowerSourceRelay.ResetToDefault();
    }
    NewParametersLoaded();
}


GPIUInputOutputManager::DigitalIOID DPIUExternalInterfaceParameters::EnableInputDIO()
{
    if ( const uint_fast8_t value = enableInputDIO.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::DigitalIOID::Count )
    {
        return (GPIUInputOutputManager::DigitalIOID)value;
    }
    return GPIUInputOutputManager::DigitalIOID::Count;
}

GPIUInputOutputManager::DigitalIOID DPIUExternalInterfaceParameters::AllowedOutputDIO()
{
    if ( const uint_fast8_t value = allowedOutputDIO.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::DigitalIOID::Count )
    {
        return (GPIUInputOutputManager::DigitalIOID)value;
    }
    return GPIUInputOutputManager::DigitalIOID::Count;
}

GPIUInputOutputManager::DigitalIOID DPIUExternalInterfaceParameters::AvailableOutputDIO()
{
    if ( const uint_fast8_t value = availableOutputDIO.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::DigitalIOID::Count )
    {
        return (GPIUInputOutputManager::DigitalIOID)value;
    }
    return GPIUInputOutputManager::DigitalIOID::Count;
}

GPIUInputOutputManager::DigitalIOID DPIUExternalInterfaceParameters::ReadyOutputDIO()
{
    if ( const uint_fast8_t value = readyOutputDIO.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::DigitalIOID::Count )
    {
        return (GPIUInputOutputManager::DigitalIOID)value;
    }
    return GPIUInputOutputManager::DigitalIOID::Count;
}

GPIUInputOutputManager::RelayID DPIUExternalInterfaceParameters::InputPowerSourceRelay()
{
    if ( const uint_fast8_t value = inputPowerSourceRelay.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::RelayID::Count )
    {
        return (GPIUInputOutputManager::RelayID)value;
    }
    return GPIUInputOutputManager::RelayID::Count;
}


GPIUInputOutputManager::AnalogOutputID DPIUExternalInterfaceParameters::AzimuthFeedbackAOUT()
{
    if ( const uint_fast8_t value = azimuthFeedbackAOUT.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::AnalogOutputID::Count )
    {
        return (GPIUInputOutputManager::AnalogOutputID)value;
    }
    return GPIUInputOutputManager::AnalogOutputID::Count;
}

GPIUInputOutputManager::AnalogOutputID DPIUExternalInterfaceParameters::MagnitudeFeedbackAOUT()
{
    if ( const uint_fast8_t value = magnitudeFeedbackAOUT.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::AnalogOutputID::Count )
    {
        return (GPIUInputOutputManager::AnalogOutputID)value;
    }
    return GPIUInputOutputManager::AnalogOutputID::Count;
}

GPIUInputOutputManager::AnalogInputID DPIUExternalInterfaceParameters::AzimuthDemandAIN()
{
    if ( const uint_fast8_t value = azimuthDemandAIN.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::AnalogInputID::Count )
    {
        return (GPIUInputOutputManager::AnalogInputID)value;
    }
    return GPIUInputOutputManager::AnalogInputID::Count;
}

GPIUInputOutputManager::AnalogInputID DPIUExternalInterfaceParameters::MagnitudeDemandAIN()
{
    if ( const uint_fast8_t value = magnitudeDemandAIN.Value().BaseValue();
         value < (uint_fast8_t)GPIUInputOutputManager::AnalogInputID::Count )
    {
        return (GPIUInputOutputManager::AnalogInputID)value;
    }
    return GPIUInputOutputManager::AnalogInputID::Count;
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
    return analogInOORLowVoltage.Value( index );
}

Voltage GPIUCommonParameters::AnalogInOORHighVoltage( uint_fast8_t index )
{
    return analogInOORHighVoltage.Value( index );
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
    return analogInOORLowCurrent.Value( index );
}

CurrentUltraLow GPIUCommonParameters::AnalogInOORHighCurrent( uint_fast8_t index )
{
    return analogInOORHighCurrent.Value( index );
}
