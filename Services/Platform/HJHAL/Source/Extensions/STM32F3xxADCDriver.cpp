/// STM32F3xx implementation of ADC Driver.
///

// Includes
#include <stdint.h>

#include "HJHAL/Extensions/STM32F3xxADCDriver.h"
#include "HJHAL/Extensions/STM32F3xxuPDriver.h"
// Our own wrapper that provides access to Rowley-Associates-supplied uP Definition
#include "HJ_STM32F3xx.h"

#include "HJHAL/Extensions/STM32F3xxuPClockDriver.h"

#include "HamRTime/Monitor/ConcurrentTrap.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataUtilities/DataHelpers.h"
#include "HJDataUtilities/BitArithmetic.h"

using HamJet::Drivers::STM32F3xxADCDriver;


/// Available ADC sampling time (these correspond to the STM32
/// ADCx_SMPRn:SMPRc[2:0] values) options:
///      1.5, 2.5, 4.5, 7.5, 19.5, 61.5, 181.5, 601.5 cycles
/// Total Conversion Time = Sampling Time + 12.5 cycles, therefore actual
/// sampling time options:
///      14, 15, 17, 20, 32, 74, 194, 614 cycles
///
/// E.g. ADCCLK = 12 MHz, Sampling Time = 601.5 cycles:
/// Tconv    = 601.5 + 12.5
///          = 614 cycles
///          = 51.17 usec
const STM32F3xxADCDriver::SampleTimeRegisterMap STM32F3xxADCDriver::_sampleTimeRegisterMap[] =
{
    { 14, 0 },
    { 15, 1 },
    { 17, 2 },
    { 20, 3 },
    { 32, 4 },
    { 74, 5 },
    { 194, 6 },
    { 614, 7 }
};

/// STM32F3xxADCDriver Constructor
///
STM32F3xxADCDriver::STM32F3xxADCDriver( enum Port port, uint32_t sampleTime ) :
    _adcBase( *(struct ADCRegisters*)port )
{
    uint16_t cyclesPerSample = 0;

    // This peripheral was reset during the startup procedure

    uPClockDriver* rcc = STM32F3xxuPClockDriver::GetInstance();

    if ( ( &_adcBase == ADC1 ) || ( &_adcBase == ADC2 ) )
    {
        RCC->AHBENR |= RCC_AHBENR_ADC12EN;
        ADC1_2_COMMON->CCR |= ( ADC12_CCR_VREFEN | ADC12_CCR_TSEN );
        // = ((sampleTime / 1,000,000,000) * CLK) + 0.5; dividing by 1,000,000,000 because sampleTime is in ns; adding 0.5 is to get correct rounding
        // = ((sampleTime * CLK) + (1,000,000,000 / 2) / 1,000,000,000; doing in this order avoids intermediate variable overflow/truncation loss
        cyclesPerSample = (uint16_t)( ( ( (uint64_t)sampleTime * (uint64_t)rcc->GetClock( STM32F3xxuPClockDriver::ClockId::ADC12 ) ) + ( 1'000'000'000uLL / 2 ) ) /
                                      1'000'000'000uLL );
    }
    else if ( ( &_adcBase == ADC3 ) || ( &_adcBase == ADC4 ) )
    {
        RCC->AHBENR |= RCC_AHBENR_ADC34EN;
        //ADC3_4_COMMON->CCR |= ADC34_CCR_VREFEN;
        // = ((sampleTime / 1,000,000,000) * CLK) + 0.5; dividing by 1,000,000,000 because sampleTime is in ns; adding 0.5 is to get correct rounding
        // = ((sampleTime * CLK) + (1,000,000,000 / 2) / 1,000,000,000; doing in this order avoids intermediate variable overflow/truncation loss
        cyclesPerSample = (uint16_t)( ( ( (uint64_t)sampleTime * (uint64_t)rcc->GetClock( STM32F3xxuPClockDriver::ClockId::ADC34 ) ) + ( 1'000'000'000uLL / 2 ) ) /
                                      1'000'000'000uLL );
    }
    else
    {
        _TRACE_ASSERT_( false );
    }

    _TRACE_ASSERT_( SampleTimeRegisterMap::ContainsKey( _sampleTimeRegisterMap, NUM_ELEMS( _sampleTimeRegisterMap ), cyclesPerSample ) );

    // ADC Configuration

    // Interrupts = DISABLED
    _adcBase.IER = 0;

    // ADC voltage regulator enable sequence:
    // ADC voltage regulator = INTERMEDIATE STAGE
    _adcBase.CR = 0;
    // ADC calibration process = NOT STARTED
    // ADC voltage regulator = ENABLED
    // Current conversions = NOT STOPPED
    // Current conversions = NOT STARTED
    // Command ADC to disable = NO
    // Command ADC to enable = NO
    _adcBase.CR = ( 0x01 << BIT_POSN( ADC_CR_ADVREGEN ) ) & ADC_CR_ADVREGEN;
    // Delay 10us
    STM32F3xxuPDriver::GetInstance()->Delay( 10 );

    // Analog watchdogs = DISABLED
    // Auto-injected group conversion = OFF
    // Discontinuous mode = DISABLED
    // Auto conversion delay = OFF
    // SINGLE CONVERSION MODE
    // Overrun mode = PRESERVE OLD
    // Hardware trigger detection = DISABLED
    // Data alignment = RIGHT
    // Data resolution = 12-BIT
    // Direct Memory Access = DISABLED
    _adcBase.CFGR = 0;

    // Sample time = USER CONFIGURED
    uint8_t preScale = *( SampleTimeRegisterMap::Find( _sampleTimeRegisterMap, NUM_ELEMS( _sampleTimeRegisterMap ), cyclesPerSample ) );
    _adcBase.SMPR1 = ( ( preScale << BIT_POSN( ADC_SMPR1_SMP1 ) ) & ADC_SMPR1_SMP1 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP2 ) ) & ADC_SMPR1_SMP2 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP3 ) ) & ADC_SMPR1_SMP3 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP4 ) ) & ADC_SMPR1_SMP4 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP5 ) ) & ADC_SMPR1_SMP5 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP6 ) ) & ADC_SMPR1_SMP6 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP7 ) ) & ADC_SMPR1_SMP7 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP8 ) ) & ADC_SMPR1_SMP8 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR1_SMP9 ) ) & ADC_SMPR1_SMP9 );
    _adcBase.SMPR2 = ( ( preScale << BIT_POSN( ADC_SMPR2_SMP10 ) ) & ADC_SMPR2_SMP10 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP11 ) ) & ADC_SMPR2_SMP11 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP12 ) ) & ADC_SMPR2_SMP12 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP13 ) ) & ADC_SMPR2_SMP13 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP14 ) ) & ADC_SMPR2_SMP14 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP15 ) ) & ADC_SMPR2_SMP15 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP16 ) ) & ADC_SMPR2_SMP16 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP17 ) ) & ADC_SMPR2_SMP17 ) |
                     ( ( preScale << BIT_POSN( ADC_SMPR2_SMP18 ) ) & ADC_SMPR2_SMP18 );

    // Calibrate
    _adcBase.CR |= ADC_CR_ADCAL;
    // PENDING: NCF: what should our catch all loop limit be?
    uint32_t i = 10000;
    while ( ( ( _adcBase.CR & ADC_CR_ADCAL ) != 0 ) && ( --i != 0 ) )
    {
    }
    _DEBUG_ASSERT_( i != 0 );

    // Regular channel sequence length = 1
    _adcBase.SQR1 = 0;
    _adcBase.SQR2 = 0;
    _adcBase.SQR3 = 0;
    _adcBase.SQR4 = 0;

    // Injected channel sequence length = 1
    _adcBase.JSQR = 0;

    // Enable ADCx
    _adcBase.CR |= ADC_CR_ADEN;

    // All good - and for this Driver it is ALWAYS all good...
    _status = ErrorOK;
}

/// Reinitialise driver
/// @see    ADCDriver::Reinitialise()
///
bool STM32F3xxADCDriver::Reinitialise()
{
    // There is nothing to initialise
    return true;
}

/// Take a single reading from a single channel with the ADC Device.
/// @see    ADCDriver::Read()
///
bool STM32F3xxADCDriver::Read( uint16_t channel, int32_t& reading )
{
    // Don't bother checking '_status' - it's ALWAYS 'ErrorOK' for this Driver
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

        // Set Regular Sequence length to 1 with SQR1:SQ1 as the desired channel
        _adcBase.SQR1 = 0;
        _adcBase.SQR1 = ( channel << BIT_POSN( ADC_SQR1_SQ1 ) );
        // Start by software the ADC Conversion
        _adcBase.CR |= ADC_CR_ADSTART;

        // Wait for the conversion to complete...
        // PENDING: NCF: what should our catch all loop limit be?
        uint32_t i = 10000;
        while ( ( ( _adcBase.ISR & ADC_ISR_EOC ) == 0 ) && ( --i != 0 ) )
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
        _adcBase.CR |= ( 1 << BIT_POSN( ADC_CR_JADSTART ) );

        // Wait for the conversion to complete...
        // PENDING: NCF: what should our catch all loop limit be?
        uint32_t i = 1000;
        while ( ( _adcBase.CR & ADC_CR_JADSTART ) == 0 && --i != 0 )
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
bool STM32F3xxADCDriver::ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count )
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


HamJet::Types::HJTypes::Voltage STM32F3xxADCDriver::MaximumVoltage() const
{
    // NOTE that for this "Internal" ADC this will come from the parent uP - and gets returned as the FSV for ALL channels
    return uPDriver::Instance().InternalADCReference();
}


int32_t STM32F3xxADCDriver::NormaliseReading( uint16_t channel, uint16_t adcValue )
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
bool STM32F3xxADCDriver::Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback )
{
    (void)channel;
    (void)callback;
    _DEBUG_ASSERT_( false );
    return false;
}

const HamJet::Drivers::ADCChannelDiagnostics* STM32F3xxADCDriver::ChannelDiagnostics( uint16_t channel ) const
{
    const ADCChannelDiagnostics* pdiagnostics = nullptr;
    const auto channelIndex = ( channel & 0x7F );

    if ( channelIndex < _ChannelCapacity )
    {
        pdiagnostics = &( _channelDiagnostics[channelIndex] );
    }
    return pdiagnostics;
}

void STM32F3xxADCDriver::SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status )
{
    // Don't bother checking _status, for this driver it's always ErrorOK

    const auto channelIndex = ( channel & 0x7F );
    if ( channelIndex < _ChannelCapacity )
    {
        _channelDiagnostics[channelIndex].LastReadValue = reading;
    }
}
