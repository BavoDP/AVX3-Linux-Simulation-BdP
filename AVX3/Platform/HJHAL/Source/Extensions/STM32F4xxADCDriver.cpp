/// STM32F4xx implementation of ADC Driver.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F4xxADCDriver.h"
#include "HJHAL/Extensions/STM32F4xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F4xx.h"

#include "HJHAL/Extensions/STM32F4xxuPClockDriver.h"

#include "HamRTime/Monitor/ConcurrentTrap.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/DataHelpers.h"

using HamJet::Drivers::STM32F4xxADCDriver;

// Defines
// Un-define Rowley's Port mapping as it interferes with our nice Port enum
#undef ADC1
#undef ADC2
#undef ADC3



/// Available ADC sampling time (these correspond to the STM32
/// ADC_SMPRn:SMPRc[2:0] values) options:
///      3, 15, 28, 56, 84, 112, 144, 480 cycles
/// Total Conversion Time = Sampling Time + 12 cycles, therefore actual
/// sampling time options:
///      15, 27, 40, 68, 96, 124, 156, 492 cycles
///
/// E.g. ADCCLK = 12 MHz, Sampling Time = 480 cycles:
/// Tconv    = 480 + 12
///          = 492 cycles
///          = 41 usec
const STM32F4xxADCDriver::SampleTimeRegisterMap STM32F4xxADCDriver::_sampleTimeRegisterMap[] =
{
    { 15, 0 },
    { 27, 1 },
    { 40, 2 },
    { 68, 3 },
    { 96, 4 },
    { 124, 5 },
    { 156, 6 },
    { 492, 7 }
};

/// STM32F4xxADCDriver Constructor
///
STM32F4xxADCDriver::STM32F4xxADCDriver( enum Port port, uint32_t sampleTime ) :
    _adcBase( *(struct ADCRegisters*)port )
{
    // This peripheral was reset during the startup procedure

    uPClockDriver* rcc = STM32F4xxuPClockDriver::GetInstance();
    // = ((sampleTime / 1,000,000,000) * CLK) + 0.5; dividing by 1,000,000,000 because sampleTime is in ns; adding 0.5 is to get correct rounding
    // = ((sampleTime * CLK) + (1,000,000,000 / 2)) / 1,000,000,000; doing in this order avoids intermediate variable overflow/truncation loss
    uint16_t cyclesPerSample = (uint16_t)( ( ( (uint64_t)sampleTime * (uint64_t)rcc->GetClock( STM32F4xxuPClockDriver::ClockId::ADCCLK ) ) + ( 1'000'000'000uLL / 2 ) ) /
                                           1'000'000'000uLL );

    uint32_t bit = 0;
    switch ( port )
    {
    case Port::ADC1:
        bit = RCC_APB2ENR_ADC1EN;
        break;
    case Port::ADC2:
        bit = RCC_APB2ENR_ADC2EN;
        break;
    case Port::ADC3:
        bit = RCC_APB2ENR_ADC3EN;
        break;
    default:
        break;
    }
    // Enable ADC clock
    RCC->APB2ENR |= bit;

    _TRACE_ASSERT_( SampleTimeRegisterMap::ContainsKey( _sampleTimeRegisterMap, NUM_ELEMS( _sampleTimeRegisterMap ), cyclesPerSample ) );

    // ADC Configuration

    // Overrun interrupt = DISABLED
    // Data resolution = 12-BIT
    // Analog watchdogs = DISABLED
    // Discontinuous mode = DISABLED
    // Auto-injected group conversion = DISABLED
    // Scan mode = DISABLED
    // JEOCIE interrupt = DISABLED
    // AWDIE interrupt = DISABLED
    // EOCIE interrupt = DISABLED
    _adcBase.CR1 = 0x00000000;

    // Trigger detection = DISABLED
    // Data alignment = RIGHT
    // Direct Memory Access = DISABLED
    // SINGLE CONVERSION MODE
    // ADC = DISABLED, set this bit at the end
    _adcBase.CR2 = 0x00000000;

    // Sample time = USER CONFIGURED
    uint8_t preScale = *( SampleTimeRegisterMap::Find( _sampleTimeRegisterMap, NUM_ELEMS( _sampleTimeRegisterMap ), cyclesPerSample ) );
    _adcBase.SMPR2 = ( ( preScale << BIT_POSN( ADC_SMPR2_SMP0 ) ) & ADC_SMPR2_SMP0 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP1 ) ) & ADC_SMPR2_SMP1 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP2 ) ) & ADC_SMPR2_SMP2 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP3 ) ) & ADC_SMPR2_SMP3 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP4 ) ) & ADC_SMPR2_SMP4 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP5 ) ) & ADC_SMPR2_SMP5 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP6 ) ) & ADC_SMPR2_SMP6 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP7 ) ) & ADC_SMPR2_SMP7 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP8 ) ) & ADC_SMPR2_SMP8 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP9 ) ) & ADC_SMPR2_SMP9 );
    _adcBase.SMPR1 = ( ( preScale << BIT_POSN( ADC_SMPR1_SMP10 ) ) & ADC_SMPR1_SMP10 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP11 ) ) & ADC_SMPR1_SMP11 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP12 ) ) & ADC_SMPR1_SMP12 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP13 ) ) & ADC_SMPR1_SMP13 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP14 ) ) & ADC_SMPR1_SMP14 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP15 ) ) & ADC_SMPR1_SMP15 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP16 ) ) & ADC_SMPR1_SMP16 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP17 ) ) & ADC_SMPR1_SMP17 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP18 ) ) & ADC_SMPR1_SMP18 );

    // Regular channel sequence length = 1
    _adcBase.SQR1 = 0x00000000;
    _adcBase.SQR2 = 0x00000000;
    _adcBase.SQR3 = 0x00000000;

    // Injected channel sequence length = 1
    _adcBase.JSQR = 0x00000000;

    // Enable Internal Reference Voltage channel and Temperature Sensor channel.
    // Don't enable VBAT because on the F469 only ONE of VBAT and Temperature can be used,
    // and Temperature has been deemed to be more useful, given on all our boards VBAT
    // is connected to VDD.
    ADC->CCR |= ( ADC_CCR_TSVREFE );

    // Enable ADCx
    _adcBase.CR2 |= ADC_CR2_ADON;

    // All good - and for this Driver it is ALWAYS all good...
    _status = ErrorOK;
}

/// Reinitialise driver
/// @see    ADCDriver::Reinitialise()
///
bool STM32F4xxADCDriver::Reinitialise()
{
    // There is nothing to initialise
    return true;
}

/// Take a single reading from a single channel with the ADC Device.
/// @see    ADCDriver::Read()
///
bool STM32F4xxADCDriver::Read( uint16_t channel, int32_t& reading )
{
    // Don't bother checking 'Status()' - it's ALWAYS 'ErrorOK' for this Driver
    _DEBUG_ASSERT_( ( channel & 0x7F ) < _ChannelCapacity );

    // This is not re-entrant for each group (in the HAL, mark ADC inputs
    // you're reading in the Control thread as "regular", and mark inputs
    // you're reading in the Command thread as "injected" - or vice versa).
    bool success = false;
    if ( ( channel & 0x80 ) == 0 )
    {
        // Regular channel
        // This section is not re-entrant
        RTE::Monitor::ConcurrentTrap trap( _regularTrapFlag );

        // Set Regular Sequence length to 1 with SQR3:SQ1 as the desired channel
        _adcBase.SQR1 = 0;
        _adcBase.SQR3 = ( channel << BIT_POSN( ADC_SQR3_SQ1 ) );
        // Start by software the ADC Conversion
        _adcBase.CR2 |= ADC_CR2_SWSTART;

        // Wait for the conversion to complete...
        // PENDING: NCF: what should our catch all loop limit be?
        uint32_t i = 10000;
        while ( ( ( _adcBase.SR & ADC_SR_EOC ) == 0 ) && ( --i != 0 ) )
        {
        }
        // The conversion didn't complete in a reasonable time
        _DEBUG_ASSERT_( i != 0 );
        if ( i != 0 )
        {
            success = true;
        }

        reading = NormaliseReading( channel, _adcBase.DR );
    }
    else
    {
        // Injected channel
        // This section is not re-entrant
        RTE::Monitor::ConcurrentTrap trap( _injectedTrapFlag );

        // Set Injected Sequence length to 1 with JSQR:JSQ1 as the desired channel
        _adcBase.JSQR = ( channel & 0x7F ) << BIT_POSN( ADC_JSQR_JSQ1 );
        // Start by software the ADC1 Conversion
        _adcBase.CR2 |= ADC_CR2_JSWSTART;

        // Wait for the conversion to complete...
        // PENDING: NCF: what should our catch all loop limit be?
        uint32_t i = 1000;
        while ( ( _adcBase.SR & ADC_SR_JEOC ) == 0 && --i != 0 )
        {
        }
        // The conversion didn't complete in a reasonable time
        _DEBUG_ASSERT_( i != 0 );
        if ( i != 0 )
        {
            success = true;
        }

        reading = NormaliseReading( channel, _adcBase.JDR1 );
    }

    SetChannelDiagnostics( channel, reading, _status );
    return success;
}


/// Take multiple readings from a single ADC channel with the ADC Device.
/// @see    ADCDriver::ReadBurst()
///
bool STM32F4xxADCDriver::ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count )
{
    // Make sure count is not something stupid
    _DEBUG_ASSERT_( count != 0 );
    // Don't bother checking 'channel' - Read() will do it...

    bool success = true;
    for ( uint32_t i = 0; i < count && success; i++ )
    {
        success = Read( channel, *preadings++ );
    }
    return success;
}


HamJet::Types::HJTypes::Voltage STM32F4xxADCDriver::MaximumVoltage() const
{
    // NOTE that for this "Internal" ADC this will come from the parent uP - and gets returned as the FSV for ALL channels
    return uPDriver::Instance().InternalADCReference();
}


int32_t STM32F4xxADCDriver::NormaliseReading(uint16_t channel, uint16_t adcValue)
{
    int32_t temp = (int32_t)adcValue;

    if ( channel == _ChannelVrefint )
    {
        // For the Vrefint Channel - we essentially return it as VDDA / 2 (i.e. we pretend
        // to have a 1.65V reference for a 3.3V VDDA)
        // This makes maths easier for those trying to calculate the 3.3V VDDA...
        // Refer to the F3 Reference Manual (Sect 15.3.32 Monitoring the internal voltage reference) and Datasheet
        // for more details.
        // Make sure you use the F3 Reference as the F4 one is... lacking in this area (WALOS).
        // The F3 and F4 Data-sheets specify the respective locations of the VREFINT_CAL register.
        temp = ( *(VREFINT_CAL_REGISTER)*FSD() ) / ( temp * 2 );
    }
    // This is a 12-bit unsigned ADC - normalise to 16-bit...
    return NormaliseToBaseFSD( temp, FSD() );
}

/// Asynchronous read is not supported in this driver.
bool STM32F4xxADCDriver::Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback )
{
    (void)channel;
    (void)callback;
    _DEBUG_ASSERT_( false );
    return false;
}

const HamJet::Drivers::ADCChannelDiagnostics* STM32F4xxADCDriver::ChannelDiagnostics( uint16_t channel ) const
{
    const ADCChannelDiagnostics* pdiagnostics = nullptr;
    const auto channelIndex = ( channel & 0x7F );

    if ( channelIndex < _ChannelCapacity )
    {
        pdiagnostics = &( _channelDiagnostics[channelIndex] );
    }
    return pdiagnostics;
}

void STM32F4xxADCDriver::SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status )
{
    // Don't bother checking _status, for this driver it's always ErrorOK

    const auto channelIndex = ( channel & 0x7F );
    if ( channelIndex < _ChannelCapacity )
    {
        _channelDiagnostics[channelIndex].LastReadValue = reading;
    }
}
