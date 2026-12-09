/// A static class that controls the I/O Functions of the PCXU.
/// This include Digital In, Digital Out, Relay Outputs, Analog In and Analog Out.
///

// Includes
#include "InputOutputManager.h"

#include "AVX3Protocol/Protocol.h"
#include "HJDataUtilities/Convert.h"

#include "HamRTime/Utilities/MovingAverageFilter.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Models;
using namespace HamJet::Data::Utilities;
using namespace HamJet::RTE::Utilities;


// Local data
// Slow-rate and Burst on change (burst of 3)
BurstOnChangeSender InputOutputManager::_digitalInputSender( 100, 1000, 3 );
BurstOnChangeSender InputOutputManager::_analogInputSender( 100, 1000, 3 );

HamJet::RTE::Utilities::ChangeDetectorWithTolerance<Signal> InputOutputManager::_lastSentAINs[GPIUInputOutputManager::AnalogInputCount] =
{
    { Signal::NotFitted, _AnalogInChangedTolerance, IsInRange },
    { Signal::NotFitted, _AnalogInChangedTolerance, IsInRange },
    { Signal::NotFitted, _AnalogInChangedTolerance, IsInRange },
    { Signal::NotFitted, _AnalogInChangedTolerance, IsInRange }
};


// Class Implementation

void InputOutputManager::Init()
{
    const uint16_t movingAverageFilterSampleCount = 5;
    static_assert( GPIUInputOutputManager::AnalogInputCount == 4, "Hard-coded expectation that AnalogInputCount = 4" );
    static MovingAverageFilter analogInputFilters[GPIUInputOutputManager::AnalogInputCount] =
    {
        MovingAverageFilter( movingAverageFilterSampleCount ),
        MovingAverageFilter( movingAverageFilterSampleCount ),
        MovingAverageFilter( movingAverageFilterSampleCount ),
        MovingAverageFilter( movingAverageFilterSampleCount )
    };
    IFilter* panalogInputFilters[GPIUInputOutputManager::AnalogInputCount] =
    {
        &analogInputFilters[0],
        &analogInputFilters[1],
        &analogInputFilters[2],
        &analogInputFilters[3]
    };

    GPIUInputOutputManager::Init( panalogInputFilters );
}

const char* InputOutputManager::ParametersAreSupported( const PCXUInputOutputNodeRecord::ParametersSection& parameters )
{
    static_assert( sizeof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData ) == sizeof( GPIUInputOutputManager::AnalogOutputParameters ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, Type ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, Type ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, VoltageMinimum ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, VoltageMinimum ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, VoltageMaximum ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, VoltageMaximum ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, CurrentMinimum ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, CurrentMinimum ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, CurrentMaximum ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, CurrentMaximum ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, FrequencyVoltage ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, FrequencyVoltage ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, FrequencyDutyCycle ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, FrequencyDutyCycle ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, FrequencyMinimum ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, FrequencyMinimum ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, FrequencyMaximum ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, FrequencyMaximum ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, PWMVoltage ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, PWMVoltage ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, PWMFrequency ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, PWMFrequency ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, PWMMinimum ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, PWMMinimum ) );
    static_assert( offsetof( PCXUInputOutputNodeRecord::ParametersSection::AnalogIOsSection::OutputData, PWMMaximum ) == offsetof( GPIUInputOutputManager::AnalogOutputParameters, PWMMaximum ) );

    const char* pmessage = nullptr;
    // Check outputs
    for ( uint_fast8_t i = 0; i < ( parameters.AnalogIOs.OutputCount ) && ( pmessage == nullptr ); i++ )
    {
        // We KNOW we can do the cast 'cos we've checked...
        const GPIUInputOutputManager::AnalogOutputParameters& analogOutput = (GPIUInputOutputManager::AnalogOutputParameters&)( parameters.AnalogIOs.Output[i] );
        pmessage = GPIUInputOutputManager::ParametersAreSupported( analogOutput, i );
    }

    // Check inputs
    for ( uint_fast8_t i = 0; i < ( parameters.AnalogIOs.InputCount ) && ( pmessage == nullptr ); i++ )
    {
        // Note that this is different to the same analog input parameters check in DPIU.
        // Custom OOR limits are not supported in PCXU. To keep the struct the same in order to be able to use casting,
        // unnecessary data needs to be added to PCXU's Node Record. The benefit is very low considering this code is only run
        // on new Node Record loaded.
        //
        // Create new object and copy over the parameters we want to check.
        GPIUInputOutputManager::AnalogInputParameters analogInput;
        analogInput.Type = parameters.AnalogIOs.Input[i].Type;
        analogInput.VoltageMinimum = parameters.AnalogIOs.Input[i].VoltageMinimum;
        analogInput.VoltageMaximum = parameters.AnalogIOs.Input[i].VoltageMaximum;
        analogInput.CurrentMinimum = parameters.AnalogIOs.Input[i].CurrentMinimum;
        analogInput.CurrentMaximum = parameters.AnalogIOs.Input[i].CurrentMaximum;
        pmessage = GPIUInputOutputManager::ParametersAreSupported( analogInput, i );
    }

    return pmessage;
}


void InputOutputManager::HandleGPIUInputsUpdated( bool dinHasChanged )
{
    // Update and send digital input
    {
        PropulsionLineExtendedDigitalInput feedbackMessage;

        // Update all of the Digital Inputs - these are on an external I/O Expander (PCA9655E) and
        // in order to minimise I2C transactions it has a 5 tick "Stale Data" counter..
        for ( uint_fast8_t i = 0; i < GPIUInputOutputManager::DigitalIOCount; i++ )
        {
            feedbackMessage.InputIsActive[i] = GPIUInputOutputManager::InputState( (GPIUInputOutputManager::DigitalIOID)i );
        }

        // Now update the Relay "Is On" Feedbacks...
        feedbackMessage.Relay1IsOn = GPIUInputOutputManager::FeedbackState( GPIUInputOutputManager::RelayID::Relay1 ) == Discrete::On;
        feedbackMessage.Relay2IsOn = GPIUInputOutputManager::FeedbackState( GPIUInputOutputManager::RelayID::Relay2 ) == Discrete::On;

        _digitalInputSender.SendAsRequired( &feedbackMessage, dinHasChanged );
    }

    // Update and send analog input
    {
        PropulsionLineExtendedAnalogInput feedbackMessage;
        bool changed = false;

        for ( uint_fast8_t i = 0; i < GPIUInputOutputManager::AnalogInputCount; i++ )
        {
            HJTypes::Signal valueToSend = GPIUInputOutputManager::InputValue( (GPIUInputOutputManager::AnalogInputID)i );
            _lastSentAINs[i].DetectChange( changed, valueToSend );
            // We will ALWAYS send the latest value - even if it hasn't triggered a change.
            feedbackMessage.Inputs[i] = valueToSend;
        }

        if ( _analogInputSender.SendAsRequired( &feedbackMessage, changed ) )
        {
            // Make sure we're updated to what we last sent - they can get out-of-sync as the Change Detector only
            // updates its internal value on a *change*, whereas we ALWAYS send the latest value
            for ( uint_fast8_t i = 0; i < GPIUInputOutputManager::AnalogInputCount; i++ )
            {
                _lastSentAINs[i].ForceUpdate( feedbackMessage.Inputs[i] );
            }
        }
    }
}


void InputOutputManager::HandleExtendedIOOutputUpdated( SystemModels::AVX3::PropulsionOutputController& owner,
                                                        const System::SourceEvents& eventFlags )
{
    if ( eventFlags.LatchedSourceUpdated )
    {
        // For digital and relay outputs:
        // We're only interested in Updates - in every other case we leave the Hardware unchanged...

        for ( uint_fast8_t i = 0; i < GPIUInputOutputManager::DigitalIOCount; i++ )
        {
            // This check means that an 'Error' value would leave the Hardware UNCHANGED!
            if ( !owner.DigitalOutputState( i ).IsDysfunctional() )
            {
                GPIUInputOutputManager::UpdateOutput( (GPIUInputOutputManager::DigitalIOID)i, owner.DigitalOutputState( i ).Value( Discrete::Error ) );
            }
        }
        // NOTE that the fallback value is irrelevant here. These Sources are bool's so they CANNOT go out of range, and
        // we have already filtered out Expiries at the top of the function...
        GPIUInputOutputManager::UpdateOutput( GPIUInputOutputManager::RelayID::Relay1, owner.Relay1OutputState().Value( false ) );
        GPIUInputOutputManager::UpdateOutput( GPIUInputOutputManager::RelayID::Relay2, owner.Relay2OutputState().Value( false ) );

        if ( !GPIUInputOutputManager::DIOIsInitialised() )
        {
            // Init DIO and force a read immediately
            GPIUInputOutputManager::SetDIOIsInitialised();
            GPIUInputOutputManager::Tick();
        }
    }

    for ( uint_fast8_t i = 0; i < GPIUInputOutputManager::AnalogOutputCount; i++ )
    {
        GPIUInputOutputManager::UpdateOutput( (GPIUInputOutputManager::AnalogOutputID)i,
                                              // If source is expired or invalid, we set output to Minimum (0%) if fitted.
                                              Convert::TypeTo<Signal>( owner.AnalogOutput( i ).Value( PercentageShortishish::Minimum ) ) );
    }
}
