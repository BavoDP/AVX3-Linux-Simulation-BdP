/// Driver for the SPI base TLE7242 Solenoid Driver IC.
/// It masquerades as a ConstantCurrentDriver.
///
///

// Includes
#include "HJHAL/TLE7242ConstantCurrentDriver.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJHAL/uPDriver.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Math;


// Defines

// SPI message field masks
#define TLE7242MSG_READ                 0
#define TLE7242MSG_WRITE                1
#define TLE7242MSG_READ_WRITE_BITPOSN   31
#define TLE7242_MESSAGE_ID_MASK         0x1F
#define TLE7242_MESSAGE_ID_BITPOSN      26

// SPI Message #0 - IC Version / Manufacturer
#define TLE7242_VERSION_MASK            0xFF
#define TLE7242_VERSION_BITPOSN         8
#define TLE7242_MANUF_ID_MASK           0xFF
#define TLE7242_MANUF_ID_BITPOSN        16
#define IC_MANUFACTURER_ID_INFINEON     0xC1

#define TLE7242_CHANNEL_MASK            0x3
#define TLE7242_CHANNEL_BITPOSN         24
// SPI Message #1 - Main Period Set
#define TLE7242_PWM_DIVIDER_MASK        0x3FFF
#define TLE7242_PWM_DIVIDER_BITPOSN     0
// SPI Message #2 - PWM Offset
#define TLE7242_PHASE_SYNC_MASK         0x1F
#define TLE7242_PHASE_SYNC_BITPOSN      0
// SPI Message #3 - Current Set Point and Dither Amplitude Set
#define TLE7242_CURRENT_SET_MASK        0x7FF
#define TLE7242_CURRENT_SET_BITPOSN     0
#define TLE7242_DITHER_EN_MASK          0x1
#define TLE7242_DITHER_EN_BITPOSN       11
#define TLE7242_DITHER_STEP_SIZE_MASK   0x3FF
#define TLE7242_DITHER_STEP_SIZE_BITPOSN    12
// SPI Message #4 - Dither Period Set
#define TLE7242_DITHER_STEPS_MASK       0x3F
#define TLE7242_DITHER_STEPS_BITPOSN    0
// SPI Message #5 - Control Variable Set (KP and KI)
#define TLE7242_GAIN_MASK               0xFFF
#define TLE7242_GAIN_KI_BITPOSN         0
#define TLE7242_GAIN_KP_BITPOSN         12
// SPI Message #10 - Current Read
#define TLE7242_CURRENT_READ_MASK       0x3FFF
#define TLE7242_CURRENT_READ_BITPOSN    0

// Message identifiers
#define TLE7242MSGID_IC_VERSION         0
#define TLE7242MSGID_MAIN_PERIOD_SET    1
#define TLE7242MSGID_PWM_OFFSET         2
#define TLE7242MSGID_CURRENT_SETPOINT   3
#define TLE7242MSGID_DITHER_PERIOD_SET  4
#define TLE7242MSGID_CONTROL_VAR_SET    5
#define TLE7242MSGID_DYN_THRESH_VAL_SET 6
#define TLE7242MSGID_FAULT_MASK_CONFIG  7
#define TLE7242MSGID_DIAG_CONFIG        8
#define TLE7242MSGID_DIAG_READ          9
#define TLE7242MSGID_CURRENT_READ       10
#define TLE7242MSGID_AUTOZERO_READ      11
#define TLE7242MSGID_DUTY_CYCLE_READ    12


// Macros

#define IS_VALID_MESSAGE_ID( id )           ( (id) <= 12 )
#define IS_VALID_CHANNEL( ch )              ( (ch) <= TLE7242_CHANNEL_MASK )
#define IS_VALID_GAIN( gain )               ( (gain) <= TLE7242_GAIN_MASK )
#define IS_VALID_PHASE_SYNC( phsync )       ( (phsync) <= TLE7242_PHASE_SYNC_MASK )
#define IS_VALID_DITHER_STEP( dithstep )    ( (dithstep) <= TLE7242_DITHER_STEPS_MASK )

#define IS_VALID_SP_CURRENT( spI )          ( (spI) <= TLE7242_CURRENT_SET_MASK )


// Constant data

/// Fixed Phase for each channel (in degrees 0-359)
const uint16_t TLE7242ConstantCurrentDriver::_ChannelPhase[_NumChannels] =
{
    0, 90, 180, 270
};

const ConstantCurrentDriver::ChannelConfig TLE7242ConstantCurrentDriver::_DefaultChannelConfig =
{
    // These values were supplied by CJ by Email (Tue 6/09/2016 07:09).
    //
    // For the Vickers 12V solenoids being used in the RNLI build, Data Sheet with coil
    // specifications says:
    //  R = 1.8 ohms
    //  L = 7.5mH
    // Parameters for these values would be:
    //  Kp = 1827
    //  Ki = 430
    //
    // The Test Boat has Wandfluh 12V solenoids. The Data Sheet shows the following:
    //  R= 7.2 ohms
    //  L = 14mH
    // Giving:
    //  Kp = 2722
    //  Ki = 803
    //
    1827,   // Kp (raw TLE7242 register value)
    430,    // Ki (raw TLE7242 register value)
    4000,   // PWMFrequency (in Hz 50-4000)
    50,     // DitherFrequency (in Hz)
};


// Class Implementation

/// Constructor for the TLE7242 Driver.  Also configures the chip.
TLE7242ConstantCurrentDriver::TLE7242ConstantCurrentDriver( SPIMasterDriver& spi,
                                                            GPIODriver& csPort, uint32_t csPin,
                                                            GPIODriver& enPort, uint32_t enPin,
                                                            GPIODriver& rstPort, uint32_t rstPin,
                                                            GPIODriver& syncPort, uint32_t syncPin,
                                                            uint32_t rSense,
                                                            uint32_t clk ) :
    _spiDriver( spi ),
    _csPortDriver( csPort ),
    _CSPin( csPin ),
    _enPortDriver( enPort ),
    _ENPin( enPin ),
    _rstPortDriver( rstPort ),
    _RSTPin( rstPin ),
    _syncPortDriver( syncPort ),
    _SYNCPin( syncPin ),
    _Rsense( rSense ),
    _Fclk( clk )
{
    // Max voltage across Rsense = 13V (datasheet 4.1.4)
    // Assume min required Rsense current of 3A
    _TRACE_ASSERT_( ( _Rsense > 0 ) && ( ( _Rsense * 3 ) < 13000 ) );
    // Max clock freq range is 20 to 40 MHz (DS 4.2.5)
    _TRACE_ASSERT_( ( _Fclk >= 20000000 ) && ( _Fclk <= 40000000 ) );

    for ( int_fast8_t i = 0; i < _NumChannels; i++ )
    {
        (void)ConfigureChannel( i, &_DefaultChannelConfig );
        _channelRuntime[i] = { 0, 0, false };
    }

    // Calculate Max Current
    // Equation for current is:
    //  Isp[ma] = (Isetpoint / 2^11 ) * (320 / Rsense)
    // Max register value for Isetpoint is 2^11 - 1 so,
    //  IspMax[ma] = 319.84375 / Rsense
    // Rsense is stored as mOhms so
    //  IspMax[ma] = 319843.75 / Rsense[mOhm]
    // For Rsense values above 100mOhm, dropping the 0.75 has no effect as is lost in the division anyway
    uint16_t maxI = (uint16_t)Round( (uint32_t)319844uL, (uint32_t)_Rsense );
    // During testing it was found if setpoint was set too close to max current that the PID controller
    //  would saturate and drive the solenoid at 100% duty.  Presumably because it could not reach its target
    //  due to ADC reaching its limit or because of the auto zero offset.  Testing showed that when target
    //  is 3198mA, actual current read was 3175mA (max ADC could read) but scope showed actual current
    //  to be over 6000mA!
    // To prevent this situation we set max current to 95% of the calculated value to prevent it being set near
    //  the ADC limit.
    _maxCurrent = (uint16_t)( ( (uint32_t)maxI * 95 ) / 100 );

    // Reset & Initialize the device...
    ResetTLE7242();
    _status = InitialiseTLE7242();
}


/// @see ConstantCurrentDriver::ConfigureChannel
///
ErrorNo TLE7242ConstantCurrentDriver::ConfigureChannel( uint16_t channel, const ChannelConfig* pconfig )
{
    _DEBUG_ASSERT_( channel < _NumChannels );

    if ( pconfig == nullptr )
    {
        pconfig = &_DefaultChannelConfig;
    }
    if ( channel < _NumChannels )
    {
        auto& config = _channelConfig[channel];
        config = *( pconfig );
        if ( !IS_VALID_GAIN( config.Kp ) )
        {
            config.Kp = TLE7242_GAIN_MASK;
        }
        if ( !IS_VALID_GAIN( config.Ki ) )
        {
            config.Ki = TLE7242_GAIN_MASK;
        }
        // Channel frequency range from datasheet is 50-4000Hz (DS 4.2.6)
        // Limit to this range
        config.PWMFrequency = Max( _MinPWMFrequency, config.PWMFrequency );
        config.PWMFrequency = Min( config.PWMFrequency, _MaxPWMFrequency );
        // Upper limit for Dither Frequency is (Fpwm / 4) - Limit to this
        config.DitherFrequency = Min( config.DitherFrequency, (uint16_t)(config.PWMFrequency / 4u) );

        return ErrorOK;
    }
    return ErrorInvalidDevice;
}

/// @see ConstantCurrentDriver::SetCurrentDemand
///
ErrorNo TLE7242ConstantCurrentDriver::SetCurrentDemand( uint16_t channel, uint16_t milliAmps )
{
    _DEBUG_ASSERT_( milliAmps <= _maxCurrent );
    _DEBUG_ASSERT_( channel < _NumChannels );

    ErrorNo error = ErrorIllegal;

    if ( milliAmps <= _maxCurrent && channel < _NumChannels )
    {
        // Current Setpoint
        uint32_t msg = CreateMessageHeader( TLE7242MSG_WRITE, TLE7242MSGID_CURRENT_SETPOINT, channel );
        if ( milliAmps > _maxCurrent )
        {
            milliAmps = _maxCurrent;
        }
        uint16_t Isp = SetpointCurrentConversion( milliAmps, _Rsense );
        msg |= Isp;
        // Dithering
        if ( _channelRuntime[channel].DitherEnabled )
        {
            uint16_t ditherStepSize = DitherAmplitudeConversion( _channelRuntime[channel].DitherAmplitude, _Rsense,
                                                                 _channelRuntime[channel].DitherSteps );
            msg |= TLE7242_DITHER_EN_MASK << 11;
            msg |= ( ditherStepSize & TLE7242_DITHER_STEP_SIZE_MASK ) << 12;
        }

        if ( SPIWriteReadTLE7242( msg ) )
        {
            // Success!!! I think...
            error = ErrorOK;
        }
        else
        {
            // Current Set failed!
            error = ErrorDevice;
        }
    }
    _status = error;
    return error;
}

/// @see ConstantCurrentDriver::SetDitherEnabled
/// NOTE: Need to call SetCurrentDemand after changing dithering to apply changes to IC
///
void TLE7242ConstantCurrentDriver::SetDitherEnabled( uint16_t channel, bool enable )
{
    _DEBUG_ASSERT_( channel < _NumChannels );
    if ( channel < _NumChannels )
    {
        _channelRuntime[channel].DitherEnabled = enable;
    }
}

/// @see ConstantCurrentDriver::SetDitherAmplitude
/// NOTE: Need to call SetCurrentDemand after changing dithering to apply changes to IC
///
void TLE7242ConstantCurrentDriver::SetDitherAmplitude( uint16_t channel, uint16_t peakToPeakMilliAmps )
{
    _DEBUG_ASSERT_( channel < _NumChannels );
    if ( channel < _NumChannels )
    {
        // Max possible setting is:
        // MaxDitherAmplitude[mApp] = (19980.46875 * DitherSteps) / Rsense[mOhm]
        uint16_t maxDithAmpl = (uint16_t)( ( ( (uint32_t)_channelRuntime[channel].DitherSteps * 19980 ) + ( _Rsense / 2 ) ) /
                                           _Rsense );
        if ( peakToPeakMilliAmps > maxDithAmpl )
        {
            // Limit to the maximum possible
            peakToPeakMilliAmps = maxDithAmpl;
        }
        _channelRuntime[channel].DitherAmplitude = peakToPeakMilliAmps;
    }
}

/// @see ConstantCurrentDriver::GetChannelProperty
///
ErrorNo TLE7242ConstantCurrentDriver::GetChannelProperty( uint16_t channel, ChannelProperty property, uint16_t& out )
{
    _DEBUG_ASSERT_( channel < _NumChannels );
    // IMPROVEMENT: There is room to make this method of accessing driver info better.
    // There is no way for callers to know if the driver can actually supply the type of info they are asking for.
    // Perhaps hardware map could contain info types supported and create a suitable list?
    ErrorNo error = ErrorNotSupported;
    if ( channel < _NumChannels )
    {
        if ( property == ChannelProperty::MeasuredCurrent )
        {
            error = ReadChannelCurrent( channel, out );
        }
        else if ( property == ChannelProperty::MinimumCurrent )
        {
            out = _MinCurrent;
            error = ErrorOK;
        }
        else if ( property == ChannelProperty::MaximumCurrent )
        {
            out = _maxCurrent;
            error = ErrorOK;
        }
        else if ( property == ChannelProperty::DitherAmplitude )
        {
            out = _channelRuntime[channel].DitherAmplitude;
            error = ErrorOK;
        }
        else if ( property == ChannelProperty::DitherEnabled )
        {
            out = _channelRuntime[channel].DitherEnabled;
            error = ErrorOK;
        }
        else
        {
            // Not supported
        }
    }
    _status = error;
    return error;
}


/// Re-initialise the device.
/// This is exposed as it is necessary to re-initialise the TLE7242 chip after the MUX changes channels
///
ErrorNo TLE7242ConstantCurrentDriver::Reinitialise()
{
    _status = InitialiseTLE7242();
    return _status;
}


void TLE7242ConstantCurrentDriver::ResetTLE7242()
{
    // Reset the IC to ensure all registers are restored to default values
    (void)_rstPortDriver.Write( _RSTPin, false );
    // Note the actual required delay length has been determined empirically - it is not specified in the datasheet!
    uPDriver::GetInstance()->Delay( ResetDelay_us );
    // Take the device out of Reset
    (void)_rstPortDriver.Write( _RSTPin, true );

    // Enable the device so we can write to registers
    (void)_enPortDriver.Write( _ENPin, true );
}

ErrorNo TLE7242ConstantCurrentDriver::InitialiseTLE7242()
{
    // Need a startup delay after taking out of reset and enabling.
    // Note the actual required delay length has been determined empirically - it is not specified in the datasheet!
    uPDriver::GetInstance()->Delay( ReInitialiseDelay_us );

    // Clear the PHASE_SYNC pin in preparation for synchronization later
    (void)_syncPortDriver.Write( _SYNCPin, false );
    // Ensure CS is high
    (void)_csPortDriver.Write( _CSPin, true );
    // Delay to ensure is high for long enough before first chip select
    uPDriver::GetInstance()->Delay( CSDelay_us );

    ErrorNo error = ErrorDevice;
    // According to the Data-sheet (section 5.6 'Serial Peripheral Interface'):
    //  "The response to the first SPI message after a reset is message #0 (IC Version / Manufacturer)."
    // So let's get that out of the way first...
    uint32_t msg = CreateMessageHeader( TLE7242MSG_READ, TLE7242MSGID_IC_VERSION, 0 );
    if ( SPIWriteReadTLE7242( msg, &msg ) )
    {
        if ( ( ( msg >> TLE7242_MANUF_ID_BITPOSN ) & TLE7242_MANUF_ID_MASK ) == IC_MANUFACTURER_ID_INFINEON )
        {
            error = ErrorOK;
        }
    }
    // Initialise each channel
    for ( auto i = 0u; i < _NumChannels && error == ErrorOK; i++ )
    {
        error = InitialiseChannel( i );
    }

    // Strobe PHASE_SYNC pin to synchronize all PWM outputs
    // Experience has shown us a delay is required between initializing and PHASE_SYNC'ing.
    // Note the actual required delay length has been determined empirically - it is not specified in the datasheet!
    uPDriver::GetInstance()->Delay( SYNCDelay_us );
    // Rising edge on PHASE_SYNC pin restarts all PWM periods
    if ( _syncPortDriver.Write( _SYNCPin, true ) )
    {
        // Note the actual required pulse width has been determined empirically - it is not specified in the datasheet!
        uPDriver::GetInstance()->Delay( SYNCPulseWidth_us );
        (void)_syncPortDriver.Write( _SYNCPin, false );
    }
    return error;
}

ErrorNo TLE7242ConstantCurrentDriver::InitialiseChannel( uint16_t channel )
{
    _DEBUG_ASSERT_( IS_VALID_CHANNEL( channel ) );
    if ( !IS_VALID_CHANNEL( channel ) )
    {
        _status = ErrorInvalid;
        return _status;
    }
    const ChannelConfig* pconfig = &_channelConfig[channel];
    TLE7242ChannelRuntime* pruntime = &_channelRuntime[channel];
    uint16_t phase = _ChannelPhase[channel];

    pruntime->DitherEnabled = false;
    pruntime->DitherAmplitude = 0;
    pruntime->DitherSteps = DitherStepsFromFrequency( pconfig->DitherFrequency, pconfig->PWMFrequency );

    // Initialise all registers...
    ErrorNo error = ErrorOK;
    // Main PWM Period
    uint32_t msg = CreateMessageHeader( TLE7242MSG_WRITE, TLE7242MSGID_MAIN_PERIOD_SET, channel );
    msg |= PWMDivFromFrequency( pconfig->PWMFrequency );
    if ( !SPIWriteReadTLE7242( msg ) )
    {
        error = ErrorDevice;
    }
    // PWM Phase Sync Offset
    msg = CreateMessageHeader( TLE7242MSG_WRITE, TLE7242MSGID_PWM_OFFSET, channel );
    msg |= PhaseSyncOffsetFromDegrees( phase );
    if ( ( error == ErrorDevice ) || !SPIWriteReadTLE7242( msg ) )
    {
        error = ErrorDevice;
    }
    // Control Variables
    msg = CreateMessageHeader( TLE7242MSG_WRITE, TLE7242MSGID_CONTROL_VAR_SET, channel );
    msg |= ( pconfig->Kp & TLE7242_GAIN_MASK ) << 12;
    msg |= ( pconfig->Ki & TLE7242_GAIN_MASK );
    if ( ( error == ErrorDevice ) || !SPIWriteReadTLE7242( msg ) )
    {
        error = ErrorDevice;
    }
    // Dither Steps
    msg = CreateMessageHeader( TLE7242MSG_WRITE, TLE7242MSGID_DITHER_PERIOD_SET, channel );
    msg |= pruntime->DitherSteps & TLE7242_DITHER_STEPS_MASK;
    if ( ( error == ErrorDevice ) || !SPIWriteReadTLE7242( msg ) )
    {
        error = ErrorDevice;
    }
    return error;
}


ErrorNo TLE7242ConstantCurrentDriver::ReadChannelCurrent( uint16_t channel, uint16_t& readI )
{
    _DEBUG_ASSERT_( IS_VALID_CHANNEL( channel ) );

    ErrorNo error = ErrorIllegal;
    if ( IS_VALID_CHANNEL( channel ) )
    {
        // Read
        uint32_t msg = CreateMessageHeader( TLE7242MSG_READ, TLE7242MSGID_CURRENT_READ, channel );
        if ( SPIWriteReadTLE7242( msg, &msg ) )
        {
            readI = ReadCurrentConversion( msg & TLE7242_CURRENT_READ_MASK );
            error = ErrorOK;
        }
        else
        {
            error = ErrorDevice;
        }
    }
    _status = error;
    return error;
}


uint32_t TLE7242ConstantCurrentDriver::CreateMessageHeader( uint32_t rw, uint32_t msgId, uint32_t channel ) const
{
    _DEBUG_ASSERT_( IS_VALID_MESSAGE_ID( msgId ) );
    _DEBUG_ASSERT_( IS_VALID_CHANNEL( channel ) );

    uint32_t newMsg = rw << TLE7242MSG_READ_WRITE_BITPOSN;
    newMsg |= ( msgId & TLE7242_MESSAGE_ID_MASK ) << TLE7242_MESSAGE_ID_BITPOSN;
    newMsg |= ( channel & TLE7242_CHANNEL_MASK ) << TLE7242_CHANNEL_BITPOSN;
    return newMsg;
}

bool TLE7242ConstantCurrentDriver::SPIWriteReadTLE7242( uint32_t message, uint32_t* presponse /*=nullptr*/ ) const
{
    // Need to make sure chip is deselected long enough between messages (min of 450ns). Refer DS 5.6.3 and 5.6.14.
    // Delay is here in case this function is called back to back.
    uPDriver::GetInstance()->Delay( CSDelay_us );

    // Select the solenoid driver IC
    if ( _csPortDriver.Write( _CSPin, false ) )
    {
        // T11 and T1(Tlead) delay (refer datasheet figure 17)
        uPDriver::GetInstance()->Delay( CSDelay_us );
        // Send transmit data
        _spiDriver.Tx( message >> 24 );
        _spiDriver.Tx( ( message >> 16 ) & 0xFF );
        _spiDriver.Tx( ( message >> 8 ) & 0xFF );
        _spiDriver.Tx( message & 0xFF );
        // T2(Tlag) delay (refer datasheet figure 17)
        uPDriver::GetInstance()->Delay( CSDelay_us );

        // Need to deselect chip between messages for min of 450ns. Refer DS 5.6.3 and 5.6.14.
        (void)_csPortDriver.Write( _CSPin, true );
        uPDriver::GetInstance()->Delay( CSDelay_us );

        // Reselect the solenoid driver IC
        if ( _csPortDriver.Write( _CSPin, false ) )
        {
            // T11 and T1(Tlead) delay (refer datasheet figure 17)
            uPDriver::GetInstance()->Delay( CSDelay_us );
            // Read back received data
            uint32_t response = _spiDriver.Rx( 0 );
            response <<= 8;
            response |= _spiDriver.Rx( 0 );
            response <<= 8;
            response |= _spiDriver.Rx( 0 );
            response <<= 8;
            response |= _spiDriver.Rx( 0 );
            // T2(Tlag) delay (refer datasheet figure 17)
            uPDriver::GetInstance()->Delay( CSDelay_us );

            (void)_csPortDriver.Write( _CSPin, true );

            if ( presponse != nullptr )
            {
                *presponse = response;
            }
            return ( message & ( TLE7242_MESSAGE_ID_MASK << TLE7242_MESSAGE_ID_BITPOSN ) ) ==
                   ( response & ( TLE7242_MESSAGE_ID_MASK << TLE7242_MESSAGE_ID_BITPOSN ) );
        }
    }
    return false;
}


uint16_t TLE7242ConstantCurrentDriver::SetpointCurrentConversion( uint16_t Ispma, uint16_t rsense ) const
{
    // Equation for set point current is:
    //   Current Set Point = 2^11 * Rsense * Iout[ma] / 320
    // This simplifies to:
    //   Current Set Point = 6.4 * Rsense * Iout[mA]
    //                     = 64 * Rsense * Iout[mA] / 10
    //                     = 64 * Rsense[mOhm] * Iout[mA] / 10000
    // Resolution = 320 / 2^11 / Rsense = 1.5625 mA/bit for 0R1 sense resistor
    // Maximum current that can be set = 3198mA for 0R1 sense resistor
    // Multiply is safe from overflow for all valid current ranges e.g. 100mOhm Rsense ~ 3200mA max current
    //                                                                  200mOhm Rsense ~ 1600mA max current
    //                                                                  50mOhm Rsense ~ 6400mA max current
    uint16_t Isp = (uint16_t)( ( ( (uint32_t)Ispma * 64 * rsense ) + 5000 ) / 10000 );
    if ( Isp > TLE7242_CURRENT_SET_MASK )
    {
        // Limit to the maximum possible
        Isp = TLE7242_CURRENT_SET_MASK;
    }
    return Isp;
}

uint16_t TLE7242ConstantCurrentDriver::DitherAmplitudeConversion( uint16_t peakToPeakMilliAmps, uint16_t rsense, uint16_t ditherSteps ) const
{
    // Equation for Dither Step Size is:
    //   DitherStepSize = (2^15 * Rsense * DitherAmplitude[App]) / (2 * DitherSteps * 320)
    // Simplifies to:
    //   DitherStepSize = (51.2 * Rsense * DitherAmplitude[mApp]) / DitherSteps
    //   DitherStepSize = (512 * Rsense[mOhm] * DitherAmplitude[mApp]) / (10000 * DitherSteps)
    // Multiplication is safe from overflow for all valid current ranges (refer SetpointCurrentConversion)
    uint16_t ditherStepSize = 0;
    if ( ditherSteps > 0 )
    {
        uint32_t div = (uint32_t)ditherSteps * 10000;
        ditherStepSize = (uint16_t)( ( ( 512 * (uint32_t)rsense * (uint32_t)peakToPeakMilliAmps ) + ( div / 2 ) ) / div );
        if ( ditherStepSize > TLE7242_DITHER_STEP_SIZE_MASK )
        {
            // Limit the maximum step size
            ditherStepSize = TLE7242_DITHER_STEP_SIZE_MASK;
        }
    }
    else
    {
        // Dithering used but dither step size not set!
        _DEBUG_ASSERT_( false );
    }
    return ditherStepSize;
}

uint16_t TLE7242ConstantCurrentDriver::ReadCurrentConversion( uint32_t readCurrent ) const
{
    // Equation for read current is:
    //  Iread[mA] = (CurrentRead * 320) / (2^14 * Rsense)
    // This simplifies to:
    //  Iread[mA] = CurrentRead / (51.2 * Rsense)
    //            = (10000 * CurrentRead) / (512 * Rsense[mOhm])
    //  Resolution = 320 / (2^14 * Rsense) = 0.1953125 mA/bit for 0R1 sense resistor
    //  Maximum current that can be read ~ 3200 mA for 0R1 sense resistor
    uint32_t div = 512 * (uint32_t)_Rsense;
    return (uint16_t)( ( ( 10000 * (uint32_t)readCurrent ) + ( div / 2 ) ) / div );
}


uint16_t TLE7242ConstantCurrentDriver::PWMDivFromFrequency( uint16_t frequency ) const
{
    // Equation for PWM divider is:
    //   PWMDiv = Fclk / (Fpwm * 32)
    uint32_t freqDiv = (uint32_t)frequency * 32;
    uint16_t pwmDiv = (uint16_t)( ( _Fclk + ( freqDiv / 2 ) ) / freqDiv );
    // Range for PWM div = 79 to 2^14-1 (DS 1.3.2)
    if ( pwmDiv < 79 )
    {
        // Limit the minimum divider
        pwmDiv = 79;
    }
    else if ( pwmDiv > TLE7242_PWM_DIVIDER_MASK )
    {
        // Limit the maximum divider
        pwmDiv = TLE7242_PWM_DIVIDER_MASK;
    }
    return pwmDiv;
}

uint16_t TLE7242ConstantCurrentDriver::PhaseSyncOffsetFromDegrees( uint16_t phase ) const
{
    // Calculation for Phase Sync Offset is:
    //   Toffset = PhaseSyncOffset / (32 x Fpwm)
    // Substituting Toffset = phase / (Fpwm * 360) and rearranging gives:
    //   PhaseSyncOffset = (32 * phase) / 360  (i.e. independent of Fpwm)
    // No rounding should be used as works perfectly for 45, 90, 180 degrees etc
    //   And ensures that result is never > 31
    if ( phase > 359 )
    {
        // Limit the maximum phase
        phase = 359;
    }
    // No need to check returned phaseSyncOffset range as can never be higher than 0x1F
    return ( 32 * phase ) / 360;
}

uint16_t TLE7242ConstantCurrentDriver::DitherStepsFromFrequency( uint16_t ditherFrequency, uint16_t pwmFrequency ) const
{
    // 0 is default DitherSteps register value
    uint16_t ditherSteps = 0;
    if ( ( ditherFrequency > 0 ) && ( pwmFrequency >= 50 ) && ( pwmFrequency <= 4000 ) )
    {
        // Equation for DitherSteps is:
        //   DitherSteps = Fpwm / (DitherFrequency * 4)
        uint16_t div = ditherFrequency * 4;
        ditherSteps = ( pwmFrequency + ( div / 2 ) ) / div;
        if ( ditherSteps < 1 )
        {
            // Tried to set dither frequency too high - Limit to maximum (minimum steps)
            ditherSteps = 1;
        }
        else if ( ditherSteps > TLE7242_DITHER_STEPS_MASK )
        {
            // Tried to set dither frequency too low - Limit to minimum (maximum steps)
            ditherSteps = TLE7242_DITHER_STEPS_MASK;
        }
    }
    return ditherSteps;
}
