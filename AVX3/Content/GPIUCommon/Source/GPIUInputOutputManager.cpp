/// A static class that controls the generic I/O Functions of the GPIU.
/// This include Digital In, Digital Out, Relay Outputs, Analog In and Analog Out.
///

// Includes
#include "GPIUCommon/GPIUInputOutputManager.h"
#include "GPIUCommon/GPIUCommonParameters.h"
#include "GPIUCommon/Generated/HWMap.h"

#include "MuxManager.h"
#include "Utilities.h"

#include "HamRTime/Math/Math.h"
#include "HJDataUtilities/Convert.h"
#include "AVX3Population/GPIUmainPopulation.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Protocols::AVX3Protocol;
using namespace HamJet::Drivers;
using namespace HamJet::RTE;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Characteristics::Population;


// Local data
bool GPIUInputOutputManager::_dioIsInitialised( false );
bool GPIUInputOutputManager::_aioIsInitialised( false );
uint8_t GPIUInputOutputManager::_aioPowerUpCountdown;

GPIUInputOutputManager::DigitalInput GPIUInputOutputManager::_digitalInputs[DigitalIOCount] =
{
    { HWMap::InputDIO_IN_A },
    { HWMap::InputDIO_IN_B },
    { HWMap::InputDIO_IN_C },
    { HWMap::InputDIO_IN_D },
    { HWMap::InputDIO_IN_E },
    { HWMap::InputDIO_IN_F },
    { HWMap::InputDIO_IN_G },
    { HWMap::InputDIO_IN_H },
    { HWMap::InputDIO_IN_I },
    { HWMap::InputDIO_IN_J }
};

GPIUInputOutputManager::DigitalOutput GPIUInputOutputManager::_digitalOutputs[DigitalIOCount * 2] =
{
    // These match the initial state from the HAL XML
    { HWMap::OutputDIO_OUT_A, false },
    { HWMap::OutputDIO_OUT_B, false },
    { HWMap::OutputDIO_OUT_C, false },
    { HWMap::OutputDIO_OUT_D, false },
    { HWMap::OutputDIO_OUT_E, false },
    { HWMap::OutputDIO_OUT_F, false },
    { HWMap::OutputDIO_OUT_G, false },
    { HWMap::OutputDIO_OUT_H, false },
    { HWMap::OutputDIO_OUT_I, false },
    { HWMap::OutputDIO_OUT_J, false },
    { HWMap::OutputDIO_DIR_A, true },
    { HWMap::OutputDIO_DIR_B, true },
    { HWMap::OutputDIO_DIR_C, true },
    { HWMap::OutputDIO_DIR_D, true },
    { HWMap::OutputDIO_DIR_E, true },
    { HWMap::OutputDIO_DIR_F, true },
    { HWMap::OutputDIO_DIR_G, true },
    { HWMap::OutputDIO_DIR_H, true },
    { HWMap::OutputDIO_DIR_I, true },
    { HWMap::OutputDIO_DIR_J, true }
};
GPIUInputOutputManager::DigitalOutput* const GPIUInputOutputManager::_pDigitalOutPins = &GPIUInputOutputManager::_digitalOutputs[0];
GPIUInputOutputManager::DigitalOutput* const GPIUInputOutputManager::_pDigitalDirPins = &GPIUInputOutputManager::_digitalOutputs[DigitalIOCount];

ChangeDetector<bool> GPIUInputOutputManager::_haveMux( false );

GPIUInputOutputManager::OutputRelay GPIUInputOutputManager::_relays[RelayCount] =
{
    { HWMap::OutputIPWR_EN_A, HWMap::InputIPWR_ISON_A, false },
    { HWMap::OutputIPWR_EN_B, HWMap::InputIPWR_ISON_B, false }
};

GPIUInputOutputManager::AnalogOutput GPIUInputOutputManager::_analogOutputs[AnalogOutputCount] =
{
    AnalogOutput( HWMap::OutputAIO_A_OUT_EN,
                  HWMap::DACAIO_A_DAC1, HWMap::DACAIO_A_DAC2,
                  HWMap::AACAIO_A_xOUT_DRIVE, HWMap::PWMAIO_A_DAC_SW ),

    AnalogOutput( HWMap::OutputAIO_B_OUT_EN,
                  HWMap::DACAIO_B_DAC1, HWMap::DACAIO_B_DAC2,
                  HWMap::AACAIO_B_xOUT_DRIVE, HWMap::PWMAIO_B_DAC_SW )
};

// Analog inputs are not constructed here.
// They need values from the hardware table which are not yet available.
// They are constructed in Init().
GPIUInputOutputManager::AnalogInput* GPIUInputOutputManager::_panalogInputs( nullptr );

      GPIODriver* GPIUInputOutputManager::_pdigitalIO1( nullptr );
      GPIODriver* GPIUInputOutputManager::_pdigitalIO2( nullptr );
      ADCDriver*  GPIUInputOutputManager::_panalogInA( nullptr );
      ADCDriver*  GPIUInputOutputManager::_panalogInB( nullptr );
const AACDriver*  GPIUInputOutputManager::_panalogOutA( nullptr );
const AACDriver*  GPIUInputOutputManager::_panalogOutB( nullptr );


// Class Implementation

void GPIUInputOutputManager::Init( IFilter* (&panalogInputFilters)[AnalogInputCount] )
{
    // HAL initialises:
    //  - ALL DIO to "Output - Inactive (OFF)"
    //  - ALL Relays OFF
    //  - ALL Analog Power off
    //  - ALL Analog Inputs disabled
    //  - ALL Analog Outputs disabled

    // NOTE that these all get connected to different physical devices when the Mux switches
    _pdigitalIO1 = HAL::GPIOPort( HWMap::GPIOPort::GPIOD1 );
    _pdigitalIO2 = HAL::GPIOPort( HWMap::GPIOPort::GPIOD2 );
    _panalogInA = HAL::ADCPort( HWMap::ADCPort::AIO_A_ADC );
    _panalogInB = HAL::ADCPort( HWMap::ADCPort::AIO_B_ADC );
    _panalogOutA = HAL::AACPort( HWMap::AACPort::AIO_A_OUT );
    _panalogOutB = HAL::AACPort( HWMap::AACPort::AIO_B_OUT );

    if ( IsInRange( GPIUmainPopulation::AIN1RShunt ) && IsInRange( GPIUmainPopulation::AIN2RShunt ) )
    {
        static_assert( AnalogInputCount == 4, "Hard-coded expectation that AnalogInputCount = 4" );
        static GPIUInputOutputManager::AnalogInput analogInputs[AnalogInputCount] =
        {
            AnalogInput( HWMap::OutputAIO_A_IN1_CRNT,
                         HWMap::ADCAIO_A_MON_IN1,
                         (ResistanceVeryLow)GPIUmainPopulation::AIN1RShunt,
                         panalogInputFilters[0] ),
            AnalogInput( HWMap::OutputAIO_A_IN2_CRNT,
                         HWMap::ADCAIO_A_MON_IN2,
                         (ResistanceVeryLow)GPIUmainPopulation::AIN2RShunt,
                         panalogInputFilters[1] ),

            AnalogInput( HWMap::OutputAIO_B_IN1_CRNT,
                         HWMap::ADCAIO_B_MON_IN1,
                         (ResistanceVeryLow)GPIUmainPopulation::AIN1RShunt,
                         panalogInputFilters[2] ),
            AnalogInput( HWMap::OutputAIO_B_IN2_CRNT,
                         HWMap::ADCAIO_B_MON_IN2,
                         (ResistanceVeryLow)GPIUmainPopulation::AIN2RShunt,
                         panalogInputFilters[3] )
        };
        _DEBUG_ASSERT_INFO_( _panalogInputs == nullptr, "Re-Init is not supported! Analog Inputs are not correctly initialised." );
        _panalogInputs = analogInputs;
    }
}


Discrete GPIUInputOutputManager::InputState( DigitalIOID id )
{
    if ( id < DigitalIOID::Count )
    {
        // A Digital Output will return 'Not Fitted' here...
        return _digitalInputs[(uint_fast8_t)id].State;
    }
    // This is fine and we handle it OK - but let's tell someone in case it was by accident...
    Diagnostics::Trace::WriteLineIf( _Trace, "%s: ERROR: Illegal value for DigitalIOID!", __FUNCTION__ );
    return Discrete::Error;
}

Discrete GPIUInputOutputManager::FeedbackState( RelayID id )
{
    // PENDING: FiFi: Ideally, it should return NotFitted when the Relay is not configured.
    if ( id < RelayID::Count )
    {
        return _relays[(uint_fast8_t)id].Feedback ? Discrete::On : Discrete::Off;
    }
    // This is fine and we handle it OK - but let's tell someone in case it was by accident...
    Diagnostics::Trace::WriteLineIf( _Trace, "%s: ERROR: Illegal value for RelayID!", __FUNCTION__ );
    return Discrete::Error;
}

Signal GPIUInputOutputManager::InputValue( AnalogInputID id )
{
    if ( _panalogInputs == nullptr )
    {
        return Signal::NotFitted;
    }
    if ( id < AnalogInputID::Count )
    {
        return _panalogInputs[(uint_fast8_t)id].Value();
    }
    // This is fine and we handle it OK - but let's tell someone in case it was by accident...
    Diagnostics::Trace::WriteLineIf( _Trace, "%s: ERROR: Illegal value for AnalogInputID!", __FUNCTION__ );
    return Signal::Error;
}


void GPIUInputOutputManager::UpdateOutput( DigitalIOID id, Discrete value )
{
    // This check means that an 'Error' value would leave the Hardware UNCHANGED!
    if ( IsValid( value ) && ( id < DigitalIOID::Count ) )
    {
        // GPIU Rev C:
        // For output, drive DIR active (Hi) to disconnect the input opto.
        // For input, drive DIR inactive (Low) to connect the input opto and
        //            drive OUT# inactive (Hi) to disable the output relay.

        // In ALL cases except "On" the OUT# pin is OFF (Hi)
        _pDigitalOutPins[(uint_fast8_t)id].Active = ( value == Discrete::On );
        // "Not Fitted" means "Set as Input" - In ALL other cases the DIR pin is ON (Hi)
        _pDigitalDirPins[(uint_fast8_t)id].Active = ( value != Discrete::NotFitted );
    }
    else
    {
        // This is fine and we handle it OK - but let's tell someone in case it was by accident...
        Diagnostics::Trace::WriteLineIf( _Trace && ( id >= DigitalIOID::Count ), "%s: ERROR: Illegal value for DigitalIOID!", __FUNCTION__ );
    }
}

void GPIUInputOutputManager::UpdateOutput( RelayID id, bool value )
{
    // NOTE that the Relays are on individual Output Pins so aren't dependent on a bulk "flush" like the Digital Outputs.
    // We write these to the hardware here and now!
    if ( id < RelayID::Count )
    {
        auto& relay = _relays[(uint_fast8_t)id];
        (void)HAL::WritePin( relay.Pin, value, true );
        relay.Active = value;
    }
    else
    {
        // This is fine and we handle it OK - but let's tell someone in case it was by accident...
        Diagnostics::Trace::WriteLineIf( _Trace, "%s: ERROR: Illegal value for RelayID!", __FUNCTION__ );
    }
}

void GPIUInputOutputManager::UpdateOutput( AnalogOutputID id, Signal value )
{
    if ( id < AnalogOutputID::Count )
    {
        // This check means that an 'Error' or Out-Of-Range value would set the output to NOMINAL MINIMUM (if fitted).
        value = IsInRange( value ) ? value
                                   : Signal::NominalMinimum;

        uint_fast8_t index = (uint_fast8_t)id;
        // PENDING: DP: Handle failure. Can we always treat this as OK and rely on the output monitoring?
        // Remember tho' that only the Node with the Mux should do Output Monitoring. Both sides can read the output, but only
        // one can drive it and the other side won't know what level it is driving it to...
        switch ( GPIUCommonParameters::AnalogOutputType( index ) )
        {
        case AnalogIOType::Voltage:
            (void)_analogOutputs[index].UpdateOutput( value, GPIUCommonParameters::AnalogOutMinimumVoltage( index ),
                                                             GPIUCommonParameters::AnalogOutMaximumVoltage( index ) );
            break;
        case AnalogIOType::Current:
            (void)_analogOutputs[index].UpdateOutput( value, GPIUCommonParameters::AnalogOutMinimumCurrent( index ),
                                                             GPIUCommonParameters::AnalogOutMaximumCurrent( index ) );
            break;
        case AnalogIOType::Frequency:
            (void)_analogOutputs[index].UpdateOutput( value, GPIUCommonParameters::AnalogOutMinimumFrequency( index ),
                                                             GPIUCommonParameters::AnalogOutMaximumFrequency( index ) );
            break;
        case AnalogIOType::PWM:
            (void)_analogOutputs[index].UpdateOutput( value, GPIUCommonParameters::AnalogOutMinimumDutyCycle( index ),
                                                             GPIUCommonParameters::AnalogOutMaximumDutyCycle( index ) );
            break;
        case AnalogIOType::NotFitted:
        default:
            // Do nothing
            break;
        }
    }
    else
    {
        // This is fine and we handle it OK - but let's tell someone in case it was by accident...
        Diagnostics::Trace::WriteLineIf( _Trace, "%s: ERROR: Illegal value for AnalogOutputID!", __FUNCTION__ );
    }
}


Discrete GPIUInputOutputManager::OutputState( DigitalIOID id )
{
    if ( id < DigitalIOID::Count )
    {
        if ( _pDigitalDirPins[(uint_fast8_t)id].Active )
        {
            return _pDigitalOutPins[(uint_fast8_t)id].Active ? Discrete::On
                                                             : Discrete::Off;
        }
        // Else - Is configured as Input
        return Discrete::NotFitted;
    }
    // This is fine and we handle it OK - but let's tell someone in case it was by accident...
    Diagnostics::Trace::WriteLineIf( _Trace, "%s: ERROR: Illegal value for DigitalIOID!", __FUNCTION__ );
    return Discrete::Error;
}

bool GPIUInputOutputManager::OutputState( RelayID id )
{
    if ( id < RelayID::Count )
    {
        return _relays[(uint_fast8_t)id].Active;
    }
    // This is fine and we handle it OK - but let's tell someone in case it was by accident...
    Diagnostics::Trace::WriteLineIf( _Trace, "%s: ERROR: Illegal value for RelayID!", __FUNCTION__ );
    return false;
}

Signal GPIUInputOutputManager::OutputValue( AnalogOutputID id )
{
    if ( id < AnalogOutputID::Count )
    {
        return _analogOutputs[(uint_fast8_t)id].Value();
    }
    // This is fine and we handle it OK - but let's tell someone in case it was by accident...
    Diagnostics::Trace::WriteLineIf( _Trace, "%s: ERROR: Illegal value for AnalogOutputID!", __FUNCTION__ );
    return Signal::Error;
}


void GPIUInputOutputManager::Tick()
{
    if ( _panalogInputs == nullptr )
    {
        return;
    }
    if ( _aioPowerUpCountdown != 0 )
    {
        if ( --_aioPowerUpCountdown == 0 )
        {
            ConfigureAIO();
        }
        else
        {
            return;
        }
    }
    if ( !_aioIsInitialised || !_dioIsInitialised )
    {
        return;
    }

    bool muxSwitched = false;
    _haveMux.DetectChange( muxSwitched, MuxManager::HaveMux() );
    if ( muxSwitched )
    {
        // Mux has switched. Re-Init digital IO and analog Input drivers.
        if ( _pdigitalIO1 != nullptr && _haveMux )
        {
            // Only the Mux-owning node can talk to digitalIO1
            _pdigitalIO1->Reinitialise();
        }
        if ( _pdigitalIO2 != nullptr )
        {
            _pdigitalIO2->Reinitialise();
        }

        if ( GPIUCommonParameters::AnalogInputAIsUsed() && ( _panalogInA != nullptr ) )
        {
            _panalogInA->Reinitialise();
        }
        if ( GPIUCommonParameters::AnalogInputBIsUsed() && ( _panalogInB != nullptr ) )
        {
            _panalogInB->Reinitialise();
        }
        // Experience has shown that a 50 us delay is required after (re)configuring these devices
        uPDriver::Instance().Delay( 50 );
    }

    // Only the Node with the Mux can change the outputs!
    if ( _haveMux )
    {
        // Optimise for the Hardware - these are all on an external I/O Expander (PCA9655E)...
        (void)HAL::WriteMultiplePins<DigitalIOCount * 2>( _digitalOutputs, true );

        // Flush the analog outputs
        for ( uint_fast8_t i = 0; i < AnalogOutputCount; i++ )
        {
            (void) _analogOutputs[i].Flush( GPIUCommonParameters::AnalogOutputType( i ) );
        }
    }

    // Firstly, update all of the Analog Input values.
    // We do this FIRST as we may have just switched a Digital I/O from Output to Input and we want to at least *TRY* to give
    // it a little time before we start reading it...
    for ( uint_fast8_t i = 0; i < AnalogInputCount; i++ )
    {
        switch ( GPIUCommonParameters::AnalogInputType( i ) )
        {
        case AnalogIOType::Voltage:
            // If not using custom OOR limits, they should be set to NotFitted so that only the default -20%/+120% is applied.
            _panalogInputs[i].Read( GPIUCommonParameters::AnalogInMinimumVoltage( i ),
                                    GPIUCommonParameters::AnalogInMaximumVoltage( i ),
                                    GPIUCommonParameters::AnalogInOORLowVoltage( i ),
                                    GPIUCommonParameters::AnalogInOORHighVoltage( i ) );
            break;
        case AnalogIOType::Current:
            // If not using custom OOR limits, they should be set to NotFitted so that only the default -20%/+120% is applied.
            _panalogInputs[i].Read( GPIUCommonParameters::AnalogInMinimumCurrent( i ),
                                    GPIUCommonParameters::AnalogInMaximumCurrent( i ),
                                    GPIUCommonParameters::AnalogInOORLowCurrent( i ),
                                    GPIUCommonParameters::AnalogInOORHighCurrent( i ) );
            break;
        case AnalogIOType::Frequency:
        case AnalogIOType::PWM:
            _DEBUG_ASSERT_INFO_( false, "Analog input type is not supported!" );
            _panalogInputs[i].Set( Signal::Error );
            break;
        case AnalogIOType::NotFitted:
        default:
            _panalogInputs[i].Set( Signal::NotFitted );
            break;
        }
    }

    bool dinHasChanged = false;

    // Now update the Relay "Is On" Feedbacks...
    {
        for ( uint_fast8_t i = 0; i < RelayCount; i++ )
        {
            if ( bool isOn = false;
                 HAL::ReadPin( _relays[i].IsOnFeedbackPin, isOn, true ) )
            {
                _relays[i].Feedback.DetectChange( dinHasChanged, isOn );
            }
        }
    }

    // Finally, update all of the Digital Input states.
    // NOTE that we have this Tick as the *ONLY* reader of the inputs as these are on an external I/O Expander (PCA9655E) and
    // in order to minimise I2C transactions it has a 5 tick "Stale Data" counter..
    for ( uint_fast8_t i = 0; i < DigitalIOCount; i++ )
    {
        // DIR inactive = INPUT
        if ( !_pDigitalDirPins[i].Active )
        {
            bool state;
            if ( HAL::ReadPin( _digitalInputs[i].Pin, state, true ) )
            {
                _digitalInputs[i].State.DetectChange( dinHasChanged, state ? Discrete::On : Discrete::Off );
            }
            else
            {
                _digitalInputs[i].State.DetectChange( dinHasChanged, Discrete::Error );
            }
        }
        else
        {
            _digitalInputs[i].State.DetectChange( dinHasChanged, Discrete::NotFitted );
        }
    }

    // Notify any Handlers that we have just updated *ALL* of the input values
    GPIUInputsUpdated( dinHasChanged );
}


void GPIUInputOutputManager::HandleNewParametersLoaded()
{
    bool inputAIsUsed = GPIUCommonParameters::AnalogInputAIsUsed();
    bool inputBIsUsed = GPIUCommonParameters::AnalogInputBIsUsed();
    bool outputAIsUsed = GPIUCommonParameters::AnalogOutputAIsUsed();
    bool outputBIsUsed = GPIUCommonParameters::AnalogOutputBIsUsed();

    (void)HAL::WritePin( HWMap::OutputPin::OutputAIO_A_PWR_EN, inputAIsUsed || outputAIsUsed, true );
    (void)HAL::WritePin( HWMap::OutputPin::OutputAIO_B_PWR_EN, inputBIsUsed || outputBIsUsed, true );
    (void)HAL::WritePin( HWMap::OutputAIO_A_IN_EN, inputAIsUsed, true );
    (void)HAL::WritePin( HWMap::OutputAIO_B_IN_EN, inputBIsUsed, true );

    // Testing has shown that a minimum of 20 ms is required after powering-up the AD7327 ADC devices before we
    // can successfully configure them.
    // This is FAR too long to sit and wait, and the next Tick() may happen RFN, so we will configure them on
    // the *2nd* Tick() from now.
    _aioPowerUpCountdown = 2;
    _aioIsInitialised = false;
}

void GPIUInputOutputManager::ConfigureAIO()
{
    // Record the state of the Mux before we set up the Mux'ed SPI-based things...
    bool dummy;
    _haveMux.DetectChange( dummy, MuxManager::HaveMux() );

    for ( uint_fast8_t i = 0; i < AnalogOutputCount; i++ )
    {
        _analogOutputs[i].Config( GPIUCommonParameters::AnalogOutputType( i ),
                                  GPIUCommonParameters::AnalogOutMinimumVoltage( i ),
                                  GPIUCommonParameters::AnalogOutMaximumVoltage( i ),
                                  GPIUCommonParameters::AnalogOutMinimumCurrent( i ),
                                  GPIUCommonParameters::AnalogOutMaximumCurrent( i ),
                                  GPIUCommonParameters::AnalogOutMinimumFrequency( i ),
                                  GPIUCommonParameters::AnalogOutMaximumFrequency( i ),
                                  GPIUCommonParameters::AnalogOutMinimumDutyCycle( i ),
                                  GPIUCommonParameters::AnalogOutMaximumDutyCycle( i ) );
    }
    _TRACE_ASSERT_INFO_( _panalogInputs != nullptr, "ERROR: Analog Inputs un-initialised! This must not happen." );
    for ( uint_fast8_t i = 0; i < AnalogInputCount; i++ )
    {
        _panalogInputs[i].Config( GPIUCommonParameters::AnalogInputType( i ), GPIUCommonParameters::AnalogInMinimumVoltage( i ),
                                                                              GPIUCommonParameters::AnalogInMaximumVoltage( i ),
                                                                              GPIUCommonParameters::AnalogInMinimumCurrent( i ),
                                                                              GPIUCommonParameters::AnalogInMaximumCurrent( i ) );
    }
    // Experience has shown that a 500 us delay is required after initial configuration of the AD7327 ADC devices before we get
    // a good reading
    uPDriver::Instance().Delay( 500 );
    _aioIsInitialised = true;
}

const char* GPIUInputOutputManager::ParametersAreSupported( const AnalogOutputParameters& aoutParameters, uint_fast8_t outputIndex )
{
    if ( outputIndex >= AnalogOutputCount )
    {
        return "AnalogIO: Output does not exist";
    }
    // Check Output
    switch ( aoutParameters.Type )
    {
    case AnalogIOType::Voltage:
        {
            const auto& min = aoutParameters.VoltageMinimum;
            const auto& max = aoutParameters.VoltageMaximum;
            const bool supported = IsInRange( min ) &&
                                   IsInRange( max ) &&
                                   ( min != max ) &&
                                   // NOTE: GPIU AAC device is Unipolar ONLY!
                                   // Also the monitoring device can only go up to 10 V but we don't let that limit our Output.
                                   // If we need 10.5 V Output and the AAC can supply that, then we shouldn't stop ourselves from
                                   // supplying it. The monitoring and any diagnostics should just deal with it...
                                   ( Math::Max( min, max ) <= HAL::AACMaximumVoltage( _analogOutputs[outputIndex].AACOutput ) );
            if ( !supported )
            {
                return "AnalogIO: Unsupported Output Voltage Parameters";
            }
            break;
        }
    case AnalogIOType::Current:
        {
            const auto& min = aoutParameters.CurrentMinimum;
            const auto& max = aoutParameters.CurrentMaximum;
            const bool supported = IsInRange( min ) &&
                                   IsInRange( max ) &&
                                   ( min != max ) &&
                                   ( Math::Max( min, max ) <= HAL::AACMaximumCurrent( _analogOutputs[outputIndex].AACOutput ) );
            if ( !supported )
            {
                return "AnalogIO: Unsupported Output Current Parameters";
            }
            break;
        }
    case AnalogIOType::Frequency:
        {
            const auto& min = aoutParameters.FrequencyMinimum;
            const auto& max = aoutParameters.FrequencyMaximum;
            bool supported = IsInRange( min ) &&
                             IsInRange( max ) &&
                             ( min != max ) &&
                             ( Math::Max( min, max ) <= HAL::PWMMaximumFrequency( _analogOutputs[outputIndex].DACSwitch ) ) &&
                             IsInRange( aoutParameters.FrequencyDutyCycle ) &&
                             IsInRange( aoutParameters.FrequencyVoltage ) &&
                             ( aoutParameters.FrequencyVoltage <= HAL::AACMaximumVoltage( _analogOutputs[outputIndex].AACOutput ) );
            if ( !supported )
            {
                return "AnalogIO: Unsupported Output Frequency Parameters";
            }
            break;
        }
    case AnalogIOType::PWM:
        {
            const auto& min = aoutParameters.PWMMinimum;
            const auto& max = aoutParameters.PWMMaximum;
            bool supported = IsInRange( min ) &&
                             IsInRange( max ) &&
                             ( min != max ) &&
                             IsInRange( aoutParameters.PWMFrequency ) &&
                             ( PWMDriver::MinFrequencyLimit <= aoutParameters.PWMFrequency ) &&
                             ( aoutParameters.PWMFrequency <= HAL::PWMMaximumFrequency( _analogOutputs[outputIndex].DACSwitch ) ) &&
                             IsInRange( aoutParameters.PWMVoltage ) &&
                             ( aoutParameters.PWMVoltage <= HAL::AACMaximumVoltage( _analogOutputs[outputIndex].AACOutput ) );
            if ( !supported )
            {
                return "AnalogIO: Unsupported Output PWM Parameters";
            }
            break;
        }
    case AnalogIOType::NotFitted:
        // Not Fitted is OK
        break;
    default:
        return "AnalogIO: Unsupported Output Type";
    }
    // All good!
    return nullptr;
}

const char* GPIUInputOutputManager::ParametersAreSupported( const AnalogInputParameters& ainParameters, uint_fast8_t inputIndex )
{
    if ( inputIndex >= AnalogInputCount )
    {
        return "AnalogIO: Input does not exist";
    }
    // Check Input
    switch ( ainParameters.Type )
    {
    case AnalogIOType::Voltage:
        {
            const auto& min = ainParameters.VoltageMinimum;
            const auto& max = ainParameters.VoltageMaximum;
            bool supported = IsInRange( min ) &&
                             IsInRange( max ) &&
                             ( min != max ) &&
                             ( _panalogInputs != nullptr ) &&
                             ( Math::Max( min, max ) <= HAL::ADCMaximumVoltage( _panalogInputs[inputIndex].Input ) );
            if ( !supported )
            {
                return "AnalogIO: Unsupported Input Voltage Parameters";
            }
            break;
        }
    case AnalogIOType::Current:
        {
            Current ADCMaximumCurrent = Current::Error;
            if ( ( _panalogInputs != nullptr ) && IsInRange( _panalogInputs[inputIndex].CurrentInputRShunt ) )
            {
                ADCMaximumCurrent = Utilities::VoltageTo<Current>( HAL::ADCMaximumVoltage( _panalogInputs[inputIndex].Input ),
                                                                   _panalogInputs[inputIndex].CurrentInputRShunt );
            }
            const auto& min = ainParameters.CurrentMinimum;
            const auto& max = ainParameters.CurrentMaximum;
            bool supported = IsInRange( min ) &&
                             IsInRange( max ) &&
                             ( min != max ) &&
                             IsInRange( ADCMaximumCurrent ) &&
                             ( Convert::TypeTo<Current>( Math::Max( min, max ) ) <= ADCMaximumCurrent );
            if ( !supported )
            {
                return "AnalogIO: Unsupported Input Current Parameters";
            }
            break;
        }
    case AnalogIOType::NotFitted:
        // Not Fitted is OK
        break;
    default:
        return "AnalogIO: Unsupported Input Type";
    }
    // All good!
    return nullptr;
}


bool GPIUInputOutputManager::AnalogDeviceFaultIsPresent( bool aNotB, bool inputOnly )
{
    if ( !_aioIsInitialised )
    {
        return false;
    }
    // NOTE: We count "No Driver" as "No Fault"
    if ( aNotB )
    {
        if ( ( _panalogInA != nullptr ) && GPIUCommonParameters::AnalogInputAIsUsed() && ( _panalogInA->Status() != ErrorNo::ErrorOK ) )
        {
            return true;
        }
    }
    else
    {
        if ( ( _panalogInB != nullptr ) && GPIUCommonParameters::AnalogInputBIsUsed() && ( _panalogInB->Status() != ErrorNo::ErrorOK ) )
        {
            return true;
        }
    }
    if ( !inputOnly )
    {
        if ( aNotB )
        {
            if ( ( _panalogOutA != nullptr ) && GPIUCommonParameters::AnalogOutputAIsUsed() &&
                 ( _panalogOutA->Status() != ErrorNo::ErrorOK ) && ( _panalogOutA->Status() != ErrorNo::ErrorNotInitialised ) )
            {
                return true;
            }
        }
        else
        {
            if ( ( _panalogOutB != nullptr ) && GPIUCommonParameters::AnalogOutputBIsUsed() &&
                 ( _panalogOutB->Status() != ErrorNo::ErrorOK ) && ( _panalogOutB->Status() != ErrorNo::ErrorNotInitialised ) )
            {
                return true;
            }
        }
    }
    return false;
}

bool GPIUInputOutputManager::AllAnalogDevicesHaveFaults( bool aNotB )
{
    if ( !_aioIsInitialised )
    {
        return false;
    }
    // NOTE: We count "No Driver" as "No Fault"
    if ( aNotB )
    {
        if ( ( _panalogInA == nullptr ) && ( _panalogOutA == nullptr ) )
        {
            return false;
        }
        if ( ( ( _panalogInA != nullptr ) && GPIUCommonParameters::AnalogInputAIsUsed() && ( _panalogInA->Status() != ErrorNo::ErrorOK ) ) &&
             ( ( _panalogOutA != nullptr ) && GPIUCommonParameters::AnalogOutputAIsUsed() &&
               ( _panalogOutA->Status() != ErrorNo::ErrorOK ) && ( _panalogOutA->Status() != ErrorNo::ErrorNotInitialised ) ) )
        {
            return true;
        }
    }
    else
    {
        if ( ( _panalogInB == nullptr ) && ( _panalogOutB == nullptr ) )
        {
            return false;
        }
        if ( ( ( _panalogInB != nullptr ) && GPIUCommonParameters::AnalogInputBIsUsed() && ( _panalogInB->Status() != ErrorNo::ErrorOK ) ) &&
             ( ( _panalogOutB != nullptr ) && GPIUCommonParameters::AnalogOutputBIsUsed() &&
               ( _panalogOutB->Status() != ErrorNo::ErrorOK ) && ( _panalogOutB->Status() != ErrorNo::ErrorNotInitialised ) ) )
        {
            return true;
        }
    }
    return false;
}

bool GPIUInputOutputManager::DigitalDeviceFaultIsPresent( bool inputOnly )
{
    if ( !_dioIsInitialised )
    {
        return false;
    }
    // Here we count "No Driver" as "No Fault"
    if ( ( _pdigitalIO2 != nullptr ) && ( _pdigitalIO2->Status() != ErrorNo::ErrorOK ) )
    {
        return true;
    }
    if ( !inputOnly &&
        ( _pdigitalIO1 != nullptr ) && ( _pdigitalIO1->Status() != ErrorNo::ErrorOK ) )
    {
        return true;
    }
    return false;

}


void GPIUInputOutputManager::AnalogOutput::Config( AnalogIOType type, Voltage minVoltage, Voltage maxVoltage,
                                                                      CurrentUltraLow minCurrent, CurrentUltraLow maxCurrent,
                                                                      Frequency minFrequency, Frequency maxFrequency,
                                                                      PercentageUnipolar minDutyCycle, PercentageUnipolar maxDutyCycle )
{
    switch ( type )
    {
    case AnalogIOType::Voltage:
        {
            // Set to what we want first. The Maximum will get overwritten when we configure the AAC...
            // NOTE: GPIU AAC device is Unipolar ONLY!
            // Also the monitoring device can only go up to 10 V but we don't let that limit our Output.
            // If we need 10.5 V Output and the AAC can supply that, then we shouldn't stop ourselves from
            // supplying it. The monitoring and any diagnostics should just deal with it...
            Voltage minimumAACValue = Voltage::FromConstant( 0 );
            // We need to try to provide some headroom (if possible) so that Calibration has something to play with...
            // This scales the maximum required to +120% of the requested V range, while clamping to the 'Voltage' type limits.
            Voltage maximumAACValue = Convert::ScaleTo<Voltage, Signal>( Signal::Maximum, Math::Min( minVoltage, maxVoltage ),
                                                                                          Math::Max( minVoltage, maxVoltage ) );
            // Clip to the absolute maximum the device can supply
            maximumAACValue = Math::Min( maximumAACValue, HAL::AACMaximumVoltage( AACOutput ) );

            (void)HAL::EnablePWM( DACSwitch, false );
            (void)HAL::ConfigureAACOutput( AACOutput, maximumAACValue, false );
            (void)HAL::WritePin( Enable, true, true );

            // Record the actual values the device is using so that we can scale our DAC output correctly...
            _minimumAACValue = minimumAACValue.BaseValue();
            _maximumAACValue = maximumAACValue.BaseValue();

            //
            // PENDING: DP: TO-DO: Set up the monitoring ADC channel for the appropriate voltage range
            //

            // Initialised to NOMINAL Minimum (0)
            UpdateOutput( Signal::NominalMinimum, minVoltage, maxVoltage );
            break;
        }
    case AnalogIOType::Current:
        {
            // Set to what we want first. These will get overwritten when we configure the AAC...
            // We need to try to provide some headroom (and foot-room) so that Calibration has something to play with...
            // This scales the minimum required to -20% of the requested I range, while clamping to the 'CurrentUltraLow' type limits.
            CurrentUltraLow minimumAACValue = Convert::ScaleTo<CurrentUltraLow, Signal>( Signal::Minimum, Math::Min( minCurrent, maxCurrent ),
                                                                                                          Math::Max( minCurrent, maxCurrent ) );
            // This scales the maximum required to +120% of the requested I range, while clamping to the 'CurrentUltraLow' type limits.
            CurrentUltraLow maximumAACValue = Convert::ScaleTo<CurrentUltraLow, Signal>( Signal::Maximum, Math::Min( minCurrent, maxCurrent ),
                                                                                                           Math::Max( minCurrent, maxCurrent ) );
            // Clip to the absolute maximum the device can supply
            maximumAACValue = Math::Min( maximumAACValue, HAL::AACMaximumCurrent( AACOutput ) );

            (void)HAL::EnablePWM( DACSwitch, false );
            (void)HAL::ConfigureAACOutput( AACOutput, minimumAACValue, maximumAACValue );
            (void)HAL::WritePin( Enable, true, true );

            // Record the actual values the device is using so that we can scale our DAC output correctly...
            _minimumAACValue = minimumAACValue.BaseValue();
            _maximumAACValue = maximumAACValue.BaseValue();

            //
            // PENDING: DP: TO-DO: Set up the monitoring ADC channel for the appropriate voltage range (for the shunt in use)
            //

            // Initialised to NOMINAL Minimum (0)
            UpdateOutput( Signal::NominalMinimum, minCurrent, maxCurrent );
            break;
        }
    case AnalogIOType::Frequency:
    case AnalogIOType::PWM:
        {
            // Set to what we want first. It will get overwritten when we configure the AAC
            auto maximumAACValue = maxVoltage;

            (void)HAL::ConfigureAACOutput( AACOutput, maximumAACValue );
            _minimumAACValue = Voltage::Minimum;
            _maximumAACValue = maximumAACValue;

            // PENDING:(WLF:) For now, we assume Active HIGH PWM - so 10% duty cycle = 10% HIGH : 90% LOW.
            // This is what decides which DAC Channel is at 0 and which is at FSD.
            // At some point CJ thinks we will probably need to make this configurable...
            HAL::SetDAC( DACOutput1, 0u );
            HAL::SetDAC( DACOutput2, Convert::ScaleToInteger<uint16_t>( maxVoltage, Voltage( _minimumAACValue ), Voltage( _maximumAACValue ),
                                                                        0u, DACDriver::BaseFSD ) );
            (void)HAL::EnableAAC( AACOutput, true );

            // Set fixed frequency / duty cycle
            UpdateOutput( Signal::NominalMinimum, minFrequency, maxFrequency );
            UpdateOutput( Signal::NominalMinimum, minDutyCycle, maxDutyCycle );

            (void)HAL::EnablePWM( DACSwitch, true );
            (void)HAL::WritePin( Enable, true, true );
            break;
        }
    case AnalogIOType::NotFitted:
    default:
        // OFF!
        (void)HAL::WritePin( Enable, false, true );
        (void)HAL::EnablePWM( DACSwitch, false );
        (void)HAL::EnableAAC( AACOutput, false );

        _minimumAACValue = 0;
        _maximumAACValue = 0;
        _value = Signal::NotFitted;
        break;
    }
}

void GPIUInputOutputManager::AnalogOutput::UpdateOutput( Signal output, Voltage min, Voltage max )
{
    UpdateOutputAmplitude( output, min, max );
}

void GPIUInputOutputManager::AnalogOutput::UpdateOutput( Signal output, CurrentUltraLow min, CurrentUltraLow max )
{
    UpdateOutputAmplitude( output, min, max );
}

void GPIUInputOutputManager::AnalogOutput::UpdateOutput( Signal output, PercentageUnipolar min, PercentageUnipolar max )
{
    _value = output;

    PercentageUnipolar dutyCycle = Convert::ScaleToWithAutoInversion( output, min, max, min );
    _hardwareOutputValue = Convert::ScaleToInteger<uint16_t>( dutyCycle, { PercentageUnipolar::Minimum }, { PercentageUnipolar::Maximum },
                                                                         0u, PWMDriver::BaseFSD );
}

void GPIUInputOutputManager::AnalogOutput::UpdateOutput( Signal output, Frequency min, Frequency max )
{
    _value = output;

    static_assert( Frequency::Scale == 1u,
                   "ERROR: Incorrect assumption about HJTypes::Frequency - no longer matches PWMDriver scale." );
    _hardwareOutputValue = Convert::ScaleToWithAutoInversion( output, min, max, min );
}

template<typename T>
void GPIUInputOutputManager::AnalogOutput::UpdateOutputAmplitude( Signal output, T min, T max )
{
    _value = output;

    // Set the Output in terms of the Parameter points:
    T value = Convert::ScaleToWithAutoInversion( output, min, max, min );
    _hardwareOutputValue = Convert::ScaleToInteger<uint16_t>( value, T( _minimumAACValue ), T( _maximumAACValue ),
                                                              0, DACDriver::BaseFSD );
}

bool GPIUInputOutputManager::AnalogOutput::Flush( AnalogIOType type )
{
    switch ( type )
    {
        case HamJet::Types::HJTypes::AnalogIOType::Voltage:
        case HamJet::Types::HJTypes::AnalogIOType::Current:
            // NOTE that we don't check if we have the Mux here - even tho' only the Node with the Mux can drive the output.
            // All that happens is we send SPI messages to NOTHING - our DAC_SYNC and OUT_SYNC 'CS' lines will be stopped by
            // the Mux so nothing will be listening...

            // Set both DACs to be the same to remove any chance of output 'glitches' if the switch unexpectedly switches.
            // See #8780 (http://hamctl/trac/ticket/8780)
            HAL::SetDAC( DACOutput1, _hardwareOutputValue );
            HAL::SetDAC( DACOutput2, _hardwareOutputValue );

            // Enable the output after setting the DAC value
            // This is so on AAC reset we don't drive the output until we've set the new value
            return HAL::EnableAAC( AACOutput, true );
        case HamJet::Types::HJTypes::AnalogIOType::Frequency:
            // NOTE that we don't check if we have the Mux here - even tho' only the Node with the Mux can drive the output.
            // All that happens is we're PWM'ing to NOTHING - our DAC_SW line will be stopped by the Mux so nothing will be driven...
            return HAL::SetPWMFrequency( DACSwitch, _hardwareOutputValue );
        case HamJet::Types::HJTypes::AnalogIOType::PWM:
            // NOTE that we don't check if we have the Mux here - even tho' only the Node with the Mux can drive the output.
            // All that happens is we're PWM'ing to NOTHING - our DAC_SW line will be stopped by the Mux so nothing will be driven...
            return HAL::SetPWMDutyCycle( DACSwitch, _hardwareOutputValue );
        case HamJet::Types::HJTypes::AnalogIOType::NotFitted:
            return false;
    }
    return false;
}


void GPIUInputOutputManager::AnalogInput::Config( AnalogIOType type, Voltage minVoltage, Voltage maxVoltage,
                                                                     CurrentUltraLow minCurrent, CurrentUltraLow maxCurrent )
{
    Voltage maximumADCVoltage = Voltage::NotFitted;
    Voltage minimumADCVoltage = Voltage::NotFitted;
    bool useCurrentReturn = false;

    switch ( type )
    {
    case AnalogIOType::Voltage:
        maximumADCVoltage = Math::Max( minVoltage, maxVoltage );
        minimumADCVoltage = Math::Min( minVoltage, maxVoltage );
        Set( Signal::Error );
        break;
    case AnalogIOType::Current:
        if ( IsInRange( CurrentInputRShunt ) )
        {
            useCurrentReturn = true;
            // Calculate current as a uint32_t to avoid overflowing the 16-bit integer Voltage type.

            // Double-check that we can ignore the Offsets
            static_assert( ( HJTypes::Voltage::Offset == 0 ) &&
                           ( HJTypes::CurrentUltraLow::Offset == 0 ) &&
                           ( HJTypes::ResistanceVeryLow::Offset == 0 ),
                            "Incorrect assumption made about V/I/R HJTypes Offsets" );
            // Double-check that we can't end up with Zero
            static_assert( ( HJTypes::CurrentUltraLow::Scale * HJTypes::ResistanceVeryLow::Scale ) / HJTypes::Voltage::Scale != 0,
                            "Incorrect assumption made about V/I/R HJTypes Scales" );
            // Double-check that we end up with a pure integer
            static_assert( ( HJTypes::CurrentUltraLow::Scale * HJTypes::ResistanceVeryLow::Scale ) % HJTypes::Voltage::Scale == 0,
                            "Incorrect assumption made about V/I/R HJTypes Scales" );
            // NOTE that this uses the `Scale` value for ALL the types involved. That value will ONLY exist if the `ScaleDiv` is exactly 1.
            // So we can disregard the `ScaleDiv` altogether.
            // If something changes and we *DO* need to include it the compiler will tell us as there will be no such think as `Scale`.
            static constexpr uint32_t Scale = ( HJTypes::CurrentUltraLow::Scale * HJTypes::ResistanceVeryLow::Scale ) / HJTypes::Voltage::Scale;
            if ( uint32_t calculatedVoltage = Math::Max( minCurrent, maxCurrent ) * CurrentInputRShunt / Scale;
                calculatedVoltage <= HJTypes::Voltage::Maximum )
            {
                maximumADCVoltage = (uint16_t)calculatedVoltage;
            }
            if ( uint32_t calculatedVoltage = Math::Min( minCurrent, maxCurrent ) * CurrentInputRShunt / Scale;
                calculatedVoltage <= HJTypes::Voltage::Maximum )
            {
                minimumADCVoltage = (uint16_t)calculatedVoltage;
            }
        }
        Set( Signal::Error );
        break;
    case AnalogIOType::Frequency:
    case AnalogIOType::PWM:
    case AnalogIOType::NotFitted:
    default:
        // We're not measuring ANYTHING with this channel, so we will turn the 'CurrentReturnEnable' OFF
        Set( Signal::NotFitted );
        break;
    }
    (void)HAL::WritePin( CurrentReturnEnable, useCurrentReturn, true );
    if ( IsInRange( minimumADCVoltage ) && IsInRange( maximumADCVoltage ) )
    {
        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "AnalogInput %08X wants min=%.3f, max=%.3f", Input, Convert::ToFloat( minimumADCVoltage ),
                                                                                                                  Convert::ToFloat( maximumADCVoltage ) );
        // We need to try to provide some headroom (if possible) so that Calibration has something to play with...
        // This scales the maximum required to +120% of the requested Max V, while clamping to the 'Voltage' type limits.
        maximumADCVoltage = Convert::ScaleTo<Voltage, Signal>( Signal::Maximum, Voltage::Minimum, maximumADCVoltage );
        // Clip to the absolute maximum the device can deal with
        maximumADCVoltage = Math::Min( maximumADCVoltage, HAL::ADCMaximumVoltage( Input ) );

        HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "To give 120%% Signal reading (when possible), bumping up the max to %.3f (after clipping to device max)",
                                                              Convert::ToFloat( maximumADCVoltage ) );

        // NOTE that we only expect the device to measure in a UNIPOLAR mode, although it may choose to put itself in a Bipolar range.
        (void)HAL::ConfigureADCInput( Input, maximumADCVoltage, false );
    }
}

void GPIUInputOutputManager::AnalogInput::Set( Signal value )
{
    if ( !IsInRange( value ) &&
         ( _pFilter != nullptr ) )
    {
        // Reset the filter if reading is OOR.
        // This makes sure when reading becomes in range, all values are fresh.
        _pFilter->Reset();
    }
    _lastReadValue = value;
}

Signal GPIUInputOutputManager::AnalogInput::Read( const Voltage min, const Voltage max,
                                                  const Voltage oorLow, const Voltage oorHigh )
{
    if ( VoltageBipolarLong voltage{};
         HAL::ReadADC( Input, voltage ) )
    {
        auto reading = Convert::TypeTo<Voltage>( voltage );
        if ( !IsInRange( reading ) )
        {
            Set( Signal::Error );
        }
        else
        {
            static_assert( std::is_same_v<HamJet::Types::HJTypes::Voltage::BaseT, uint16_t>,
                "HJTypes Voltage must be uint16_t based to use an IFilter." );
            auto value = ( _pFilter != nullptr ) ? Voltage( _pFilter->Add( reading ) ) : reading;
            // Check for custom OOR. Note that the Signal type default OOR (-20% / +120%) is always applied!
            if ( IsInRange( oorLow ) && ( value < oorLow ) )
            {
                Set( Signal::OutOfRangeLow );
            }
            else if ( IsInRange( oorHigh ) && ( oorHigh < value ) )
            {
                Set( Signal::OutOfRangeHigh );
            }
            else
            {
                // This supports OOR High and Low if the voltage goes beyond Signal Max and Min (-20% and +120%)
                Set( Convert::ScaleToWithAutoInversion<Signal>( value, min, max ) );
            }
        }
    }
    else
    {
        Set( Signal::Error );
    }
    return Value();
}

Signal GPIUInputOutputManager::AnalogInput::Read( const CurrentUltraLow min, const CurrentUltraLow max,
                                                  const CurrentUltraLow oorLow, const CurrentUltraLow oorHigh )
{
    if ( VoltageBipolarLong voltage{};
         HAL::ReadADC( Input, voltage ) )
    {
        CurrentUltraLow current = Utilities::VoltageTo<CurrentUltraLow>( voltage, CurrentInputRShunt );
        if ( !IsInRange( current ) )
        {
            Set( Signal::Error );
        }
        else
        {
            static_assert( std::is_same_v<HamJet::Types::HJTypes::CurrentUltraLow::BaseT, uint16_t>,
                           "HJTypes CurrentUltraLow must be uint16_t based to use an IFilter." );
            auto value = ( _pFilter != nullptr ) ? CurrentUltraLow( _pFilter->Add( current ) ) : current;
            // Check for custom OOR. Note that the Signal type default OOR (-20% / +120%) is always applied!
            if ( IsInRange( oorLow ) && ( value < oorLow ) )
            {
                Set( Signal::OutOfRangeLow );
            }
            else if ( IsInRange( oorHigh ) && ( oorHigh < value ) )
            {
                Set( Signal::OutOfRangeHigh );
            }
            else
            {
                // This supports OOR High and Low if the voltage goes beyond Signal Max and Min (-20% and +120%)
                Set( Convert::ScaleToWithAutoInversion<Signal>( value, min, max ) );
            }
        }
    }
    else
    {
        Set( Signal::Error );
    }
    return Value();
}
