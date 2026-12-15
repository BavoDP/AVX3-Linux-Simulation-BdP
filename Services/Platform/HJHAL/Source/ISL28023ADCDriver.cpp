/// Driver for the I2C-based ISL28023 output monitor
/// It masquerades as an ADC Driver.
///

// Includes
#include "HJHAL/ISL28023ADCDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/BitConverter.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Collections;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;


// Local data
/// ISL28023 Register numbers
///
enum
{
    READ_VBUS = 0x8B,
    READ_VSENSE = 0xD6,
    READ_VBUS_AUX = 0xE1,
    READ_VSENSE_AUX = 0xE0,
    READ_TEMP = 0x8D,
    SET_DPM_MODE = 0xD2,
    OVER_VOLTAGE_THRESHOLD_REGISTER = 0xDA,
    UNDER_VOLTAGE_THRESHOLD_REGISTER = 0xDB,
    CONFIGURE_INTERRUPTS_REGISTER = 0xDD,
    FORCE_FEEDTHROUGH_ALERT_REGISTER = 0xDE,
    SMBALERT_MASK_REGISTER = 0x1B,
    SMBALERT2_MASK_REGISTER = 0xDF,
    STATUS_VOUT_REGISTER = 0x7A,
    CONFIGURE_EXTERNAL_CLOCK = 0xE5,

};


// Constant data
const ISL28023ADCDriver::RegisterAddressMap ISL28023ADCDriver::RegisterMap[] =
{
    // Channel                   RegisterIndex, IsSigned, ScalingMultiplier, ScalingDivisor, FullScaleV
    // 16-bit unsigned value; 1mV / bit
    { Channel::READ_VBUS,       { READ_VBUS,       false,   1,  1, VoltageBipolarLong::FromConstant( 65.535f ) } },
    // 16-bit signed value; 2.5uV / bit, scaled to 1 uV / bit - NOTE that the scaling means this can go ABOVE the nominal signed FSD of 32767!
    // Also, as a natively 16-bit channel the FSV is relative to ADCDriver::BaseFSD and not BaseFSD / 2.
    { Channel::READ_VSENSE,     { READ_VSENSE,     true,    5,  2, VoltageBipolarLong::FromConstant( 0.065535f ) } },
    // 16-bit unsigned value; 100uV / bit, scaled to 1 mV / bit.  Range is 0 to Vcc.
    { Channel::READ_VBUS_AUX,   { READ_VBUS_AUX,   false,   1, 10, VoltageBipolarLong::FromConstant( 65.535f ) } },
    // 16-bit signed value; 2.5uV / bit, scaled to 1 uV / bit - NOTE that the scaling means this can go ABOVE the nominal signed FSD of 32767!
    // Also, as a natively 16-bit channel the FSV is relative to ADCDriver::BaseFSD and not BaseFSD / 2.
    { Channel::READ_VSENSE_AUX, { READ_VSENSE_AUX, true,    5,  2, VoltageBipolarLong::FromConstant( 0.065535f ) } },
    // 16-bit signed value; 0.016 degrees C / bit, scaled to 0.1 degrees C / bit
    { Channel::READ_TEMP,       { READ_TEMP,       true,    4, 25, VoltageBipolarLong::NotFitted } },
};


// Class Implementation

/// ISL28023ADCDriver Constructor
///
ISL28023ADCDriver::ISL28023ADCDriver( I2CMasterDriver& i2c, uint16_t i2cAddress, Alert alert1Config, Alert alert2Config,
                                      bool selectOverTemp, VbusThresholdRange60V voltageRange,
                                      uint8_t overThresholdPercent, uint8_t underVThresholdPercent,
                                      AlertFilterTime overVoltageFilterTime, AlertFilterTime underVoltageFilterTime ) :
    _i2cDriver( i2c ), _I2CAddress( i2cAddress ), _retryCount( 0 ), _channel( UINT16_MAX ), _pcallback( nullptr ),
    _readConfigCallback( this, &ISL28023ADCDriver::ReadConfig ),
    _readFinishedCallback( this, &ISL28023ADCDriver::ReadFinished ),
    _writeConfigureExternalClockRegister( this, &ISL28023ADCDriver::WriteConfigureExternalClockRegister ),
    _writeForceFeedthroughAlertRegister( this, &ISL28023ADCDriver::WriteForceFeedthroughAlertRegister ),
    _writeOverVoltageThresholdRegister( this, &ISL28023ADCDriver::WriteOverVoltageThresholdRegister ),
    _writeUnderVoltageThresholdRegister( this, &ISL28023ADCDriver::WriteUnderVoltageThresholdRegister ),
    _writeConfigureInterruptsRegister( this, &ISL28023ADCDriver::WriteConfigureInterruptsRegister ),
    _writeAlertMaskRegister( this, &ISL28023ADCDriver::WriteAlertMaskRegister ),
    _writeAlert2MaskRegister( this, &ISL28023ADCDriver::WriteAlert2MaskRegister ),
    _writeConfigFinishedCallback( this, &ISL28023ADCDriver::WriteConfigFinished )
{
    // Note that IOUT_CAL_GAIN is not used since it is just an integer multiplier and with
    // the sense resistors and current range, the rounding error is excessive.
    //
    // For example, for a resolution of 1 mA / bit for a maximum current value of 32.768 A,
    // the gain works out to be:
    //  1 mA / bit resolution ==> 32.768 A max reading
    //  Gain = 0.00512 / (0.001 * Rs) = 5.12 / Rs = 5120 / Rs [mOhm]
    //  Gain = 5120 / Rs        Rs is in milli-ohms
    //
    // For 22 mOhm shunt resistor, the multiplier is:
    //  5120 / 22 = 232.72 = 233
    //  Error at top of range will be (233 - 5120/22) * 32768 = 8936 mA
    //
    // For 3 mOhm shunt resistor, value is:
    //  5120 / 3 = 1706.667 = 1707
    //  Error at top of range will be (1707 - 5120/3) * 32768 = 10922.67 mA
    //
    // Based upon this error and the fact that the READ_VBUS_AUX returns the
    // raw ADC value which requires conversion anyway, the calibration value
    // should be skipped and the scaling done internally.


    // 0xD2 - DPM Mode Configuration Register
    // 76543210
    // x
    //  0           0 = ADC Enabled
    //   0          0 = Normal state
    //    0         0 = Idle mode after trigger measurement
    //     1        1 = continuous conversion mode
    //      111     7 = convert all inputs (vbus, shunt voltage, and temperature)
    //--------------
    // 00001111 = 0x0F
    // bit 3 = 1 ==> Continuous mode; 2:0 = 111 ==> perform all measurements
    _dpmModeConfigRegister = 0x0F;

    // CONFIGURE_EXTERNAL_CLOCK Register
    // 76543210
    // 0            0 = External Clock Disabled
    //  c           1 = SMBAlert2 Output Enable
    //   0          N/A
    //    0         N/A
    //     0000     0 = External Clock Divider = 0
    //--------------
    // 0c00 0000
    _externalclockConfigRegister = 0;
    _externalclockConfigRegister |= alert2Config & OutputEnable ? 1 << 6 : 0;
    _DEBUG_ASSERT_( ( alert1Config & OutputEnable ) == 0 );

    // FORCE_FEEDTHROUGH_ALERT_REGISTER Register
    // 76543210
    // 0000         N/A
    //     c        1 = A2POL Active High
    //      c       1 = A1POL Active High
    //       0      1 = Force A2
    //        0     1 = Force A1
    //--------------
    _forceFeedthroughAlertRegister = 0;
    _forceFeedthroughAlertRegister |= alert2Config & ActiveHigh ? 1 << 3 : 0;
    _forceFeedthroughAlertRegister |= alert1Config & ActiveHigh ? 1 << 2 : 0;

    // OVER_VOLTAGE_THRESHOLD_REGISTER
    //
    // 000000            N/A
    //       0           0 = Over Voltage selected
    //        001        001 = 24V range
    //           111111  111111 = 125% of full scale range
    //--------------
    _overVoltageThresholdRegister[0] = 0x00;
    _overVoltageThresholdRegister[1] = 0x00;

    _overVoltageThresholdRegister[0] |= (uint8_t)( ( selectOverTemp ? 1 : 0 ) << 1 );
    _overVoltageThresholdRegister[0] |= (uint8_t)( ( voltageRange & 0x04 ) >> 2 );
    _overVoltageThresholdRegister[1] |= (uint8_t)( ( voltageRange & 0x03 ) << 6 );
    _overVoltageThresholdRegister[1] |= (uint8_t)( ( ( (uint16_t)overThresholdPercent * _VoltageFullScaleFactor ) / _OverVoltageFullScaleMax ) & 0x3F );

    // UNDER_VOLTAGE_THRESHOLD_REGISTER
    //
    // 00            N/A
    //   110000      110000 = 18V which is 75% of 24Vbus
    //--------------
    _underVoltageThresholdRegister = (uint8_t)( ( ( (uint16_t)underVThresholdPercent * _VoltageFullScaleFactor ) / _UnderVoltageFullScaleMax ) & 0x3F );


    // CONFIGURE_INTERRUPTS_REGISTER
    //
    // 0                  N/A
    //  000               Alert2_FeedThr
    //     000            Alert1_FeedThr
    //        00          OC_FIL
    //          00        OV_FIL
    //            11      11 = 8uS Filter time UV_FIL
    //              0     0 = Disabled OC_EN
    //               0    0 = Disabled OV_EN
    //                1   1 = Enabled UV_EN
    //--------------

    _interruptConfigRegister[0] = 0x00;
    _interruptConfigRegister[1] = 0x00;

    _interruptConfigRegister[0] |= ( alert2Config & OVOTPassThrough ) ? 1 << 6 : 0;
    _interruptConfigRegister[0] |= ( alert2Config & UVPassThrough ) ? 1 << 5 : 0;

    _interruptConfigRegister[0] |= ( alert1Config & OVOTPassThrough ) ? 1 << 3 : 0;
    _interruptConfigRegister[0] |= ( alert1Config & UVPassThrough ) ? 1 << 2 : 0;

    _interruptConfigRegister[1] |= ( ( (uint8_t)overVoltageFilterTime & 0x03 ) ) << 5;
    _interruptConfigRegister[1] |= ( ( (uint8_t)underVoltageFilterTime & 0x03 ) ) << 3;

    _interruptConfigRegister[1] |= ( ( alert2Config & OverVoltage ) || ( alert1Config & OverVoltage ) ) ? 1 << 1 : 0;
    _interruptConfigRegister[1] |= ( ( alert2Config & UnderVoltage ) || ( alert1Config & UnderVoltage ) ) ? 1 << 0 : 0;

    // STATUS_VOUT_REGISTER
    //
    // 0          N/A
    //  0         Over voltage warning
    //   0        Under voltage warning
    //    00000   N/A
    //--------------
    _alertStatusVoltageRegister = 0x00;
    _alertStatusVoltageRegister |= ( alert1Config & UnderVoltage ) ? 1 << 5 : 0;
    _alertStatusVoltageRegister |= ( alert1Config & OverVoltage ) ? 1 << 6 : 0;

    _alert2StatusVoltageRegister = 0x00;
    _alert2StatusVoltageRegister |= ( alert2Config & UnderVoltage ) ? 1 << 5 : 0;
    _alert2StatusVoltageRegister |= ( alert2Config & OverVoltage ) ? 1 << 6 : 0;

    // IMPORTANT:
    // Experience has taught us that the ISL28023 devices cannot be initialised at power up.
    // The i2c write commands return failure. At this point it is not known if that is a
    // characteristic of the device or auxiliary circuitry.
    // Hence ensure _status is set to NotInitialised for now, initialisation is redone on a Read
    // when necessary.

    _status = ErrorNotInitialised;
}

/// @see    ADCDriver::Read()
///
bool ISL28023ADCDriver::Read( uint16_t channel, int32_t& reading )
{
    const RegisterInfo* pregisterInfo = RegisterAddressMap::Find( RegisterMap, NUM_ELEMS( RegisterMap ), (Channel)channel );
    uint8_t data[2];
    bool done;

    if ( pregisterInfo == nullptr )
    {
        _status = ErrorInvalid;
        return false;
    }
    else
    {
        // have valid register mapping
    }

    if ( _retryCount >= _MaxRetryCount )
    {
        // we gave up due to failure all other times we've tried, but we will give it one more go
        // and I'm sure it will be different this time
        _retryCount = _MaxRetryCount - 1;
    }

    // check if chip has been reset due to loss in supply voltage
    for ( reading = ErrorUnknown, done = false; ( !done ) && ( _retryCount < _MaxRetryCount ); _retryCount++ )
    {
        if ( _i2cDriver.Read( _I2CAddress, SET_DPM_MODE, 1, data, 1 ) )
        {
            if ( data[0] != _dpmModeConfigRegister )
            {
                Reinitialise();

                // Note that conversion time can take up to 2.048 seconds from
                // reinitialisation, so the next value read may return the default
                // value which is typically 0.  To avoid blocking here, we return failure
                // and let the application retry at a later time.
                reading = (ErrorNo)ErrorDefaulted;
            }
            else
            {
                // configuration is correct
                reading = (ErrorNo)ErrorOK;
            }

            _status = ErrorOK;
            _retryCount = 0;
            done = true;
        }
        else
        {
            // Unable to read configuration
            reading = (ErrorNo)ErrorDevice;
        }
    }

    if ( reading != ErrorOK )
    {
        // failed or reinitialised
        _status = (ErrorNo)reading;
        return false;
    }
    else
    {
        // successful read
    }

    // read requested channel
    for ( reading = ErrorDevice, done = false; ( !done ) && ( _retryCount < _MaxRetryCount ); _retryCount++ )
    {
        if ( _i2cDriver.Read( _I2CAddress, pregisterInfo->RegisterIndex, 1, data, sizeof( data ) ) )
        {
            // Can't use BitConverter::ToUInt16(data) here as data is stored as big endian
            reading = (int32_t)( ( data[1] | ( data[0] << 8 ) ) );

            // If the channel is signed we have to take care of it here
            if ( pregisterInfo->IsSigned )
            {
                reading = SIGN_EXTEND_INT32( reading, 16 );
            }
            else
            {
                // This channel is unsigned so the native 16 bit is fine (bit 17 and up are always 0)
            }

            // Scale channel
            reading *= pregisterInfo->ScalingMultiplier;
            reading /= pregisterInfo->ScalingDivisor;

            _status = ErrorOK;
            done = true;

            if ( channel < (uint32_t)Channel::Count )
            {
                _channelDiagnostics[channel].LastReadValue = reading;
            }
        }
        else
        {
            reading = ErrorDevice;
            if ( channel < (uint32_t)Channel::Count )
            {
                // Shift the error code so that the reading is > INT16_MAX to indicate that an incorrect
                // value was read
                _channelDiagnostics[channel].LastReadValue = ( reading << 16 );
            }
        }
    }

    if ( !done )
    {
        _status = (ErrorNo)reading;
    }
    return done;
}

/// @see    ADCDriver::ReadBurst()
///
bool ISL28023ADCDriver::ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count )
{
    if ( preadings == nullptr )
    {
        _DEBUG_ASSERT_( false );
        return false;
    }

    // Make sure count is not something stupid.
    _DEBUG_ASSERT_( count != 0 );
    // Don't bother checking 'channel' - Read() will do it...

    bool success = true;
    for ( uint32_t i = 0; i < count && success; i++ )
    {
        success = Read( channel, *preadings++ );
    }
    return success;
}

/// Reinitialise the device.
/// This is necessary if the output that the chip is monitoring is temporarily shorted which will cause the chip to reset.
/// @see    ADCDriver::Reinitialise()
///
bool ISL28023ADCDriver::Reinitialise()
{
    bool writeSuccess;

    writeSuccess = _i2cDriver.Write( _I2CAddress, SET_DPM_MODE, 1,
                                       &_dpmModeConfigRegister, sizeof( _dpmModeConfigRegister ) );

    writeSuccess &= _i2cDriver.Write( _I2CAddress, CONFIGURE_EXTERNAL_CLOCK, 1,
                                        &_externalclockConfigRegister, sizeof( _externalclockConfigRegister ) );

    writeSuccess &= _i2cDriver.Write( _I2CAddress, FORCE_FEEDTHROUGH_ALERT_REGISTER, 1,
                                        &_forceFeedthroughAlertRegister, sizeof( _forceFeedthroughAlertRegister ) );

    writeSuccess &= _i2cDriver.Write( _I2CAddress, OVER_VOLTAGE_THRESHOLD_REGISTER, 1,
                                        &_overVoltageThresholdRegister[0], sizeof( _overVoltageThresholdRegister ) );

    writeSuccess &= _i2cDriver.Write( _I2CAddress, UNDER_VOLTAGE_THRESHOLD_REGISTER, 1,
                                        &_underVoltageThresholdRegister, sizeof( _underVoltageThresholdRegister ) );

    writeSuccess &= _i2cDriver.Write( _I2CAddress, CONFIGURE_INTERRUPTS_REGISTER, 1,
                                        &_interruptConfigRegister[0], sizeof( _interruptConfigRegister ) );

    uint8_t setMaskData[] = { (uint8_t)STATUS_VOUT_REGISTER , _alertStatusVoltageRegister };
    writeSuccess &= _i2cDriver.Write( _I2CAddress, SMBALERT_MASK_REGISTER, 1,
                                        &setMaskData[0], sizeof( setMaskData ) );

    setMaskData[1] = _alert2StatusVoltageRegister;
    writeSuccess &= _i2cDriver.Write( _I2CAddress, SMBALERT2_MASK_REGISTER, 1,
                                        &setMaskData[0], sizeof( setMaskData ) );

    return writeSuccess;
}

/// @see    ADCDriver::Read()
///
bool ISL28023ADCDriver::Read( uint16_t channel, IFunctor2<void, bool, int32_t>& callback )
{
    _pcallback = &callback;

    if ( RegisterAddressMap::Find( RegisterMap, NUM_ELEMS( RegisterMap ), (Channel)channel ) == nullptr )
    {
        _status = ErrorInvalid;
        return false;
    }
    else
    {
        // have valid register mapping
        _channel = channel;
    }

    if ( _i2cDriver.Read( _I2CAddress, SET_DPM_MODE, 1, 1, &_readConfigCallback ) )
    {
        // Successfully started the read process, the callback will be executed on completion of
        // the I2C read.
        return true;
    }
    else
    {
        // Bus is busy
        callback( false, 0 );
        _pcallback = nullptr;
        return false;
    }
}


VoltageBipolarLong ISL28023ADCDriver::FullScaleVoltage( uint_fast16_t channel ) const
{
    const RegisterInfo* pregisterInfo = RegisterAddressMap::Find( RegisterMap, NUM_ELEMS( RegisterMap ), (Channel)channel );
    if ( pregisterInfo == nullptr )
    {
        return VoltageBipolarLong::Error;
    }
    // Got a valid register mapping
    return pregisterInfo->FullScaleV;
}


void ISL28023ADCDriver::ReadConfig( uint8_t* pdata, uint32_t dataLength )
{
    const RegisterInfo* pregisterInfo = RegisterAddressMap::Find( RegisterMap, NUM_ELEMS( RegisterMap ), (Channel)_channel );
    if ( pdata != nullptr )
    {
        if ( ( dataLength == 1 ) && ( *pdata == _dpmModeConfigRegister ) )
        {
            // Configuration is correct
            _status = ErrorOK;

            // Start read of data
            // Data received from device is always 2
            if ( _i2cDriver.Read( _I2CAddress, pregisterInfo->RegisterIndex, 1, 2, &_readFinishedCallback ) )
            {
                // Started i2c read successfully
            }
            else
            {
                // Failed to start the next read
                if ( _pcallback != nullptr )
                {
                    ( *_pcallback )( false, ErrorDevice );
                    _pcallback = nullptr;
                }
                if ( _channel < (uint32_t)Channel::Count )
                {
                    // Shift the error code so that the reading is > INT16_MAX to indicate that an incorrect
                    // value was read
                    _channelDiagnostics[_channel].LastReadValue = ( ErrorDevice << 16 );
                }

                _status = ErrorDevice;
            }
        }
        else
        {
            // Configuration is incorrect, therefore the ADC read is considered a failure.
            if ( _channel < (uint32_t)Channel::Count )
            {
                // Shift the error code so that the reading is > INT16_MAX to indicate that an incorrect
                // value was read
                _channelDiagnostics[_channel].LastReadValue = ( ErrorDefaulted << 16 );
            }
            _status = ErrorDefaulted;
            if ( _pcallback != nullptr )
            {
                ( *_pcallback )( false, ErrorDefaulted );
                _pcallback = nullptr;
            }

            // Start the asynchronous Initialise() process by writing to the Set DPM Mode register
            // with a callback to WriteConfigureExternalClockRegister() to be executed upon completion.
            _i2cDriver.Write( _I2CAddress, SET_DPM_MODE, 1,
                                &_dpmModeConfigRegister, sizeof( _dpmModeConfigRegister ), &_writeConfigureExternalClockRegister );
        }
    }
    else
    {
        // Unable to read configuration
        if ( _channel < (uint32_t)Channel::Count )
        {
            // Shift the error code so that the reading is > INT16_MAX to indicate that an incorrect
            // value was read
            _channelDiagnostics[_channel].LastReadValue = ( ErrorDevice << 16 );
        }
        _status = ErrorDevice;
        if ( _pcallback != nullptr )
        {
            ( *_pcallback )( false, ErrorDevice );
            _pcallback = nullptr;
        }
    }
}

void ISL28023ADCDriver::ReadFinished( uint8_t* pdata, uint32_t dataLength )
{
    int32_t reading = 0;
    const RegisterInfo* pregisterInfo = RegisterAddressMap::Find( RegisterMap, NUM_ELEMS( RegisterMap ), (Channel)_channel );
    if ( pdata != nullptr )
    {
        // Can't use BitConverter::ToUInt16(data) here as data is stored as big endian
        reading = NetworkToHostOrderShort( *reinterpret_cast<uint16_t*>( pdata ) );

        // If the channel is signed we have to take care of it here
        if ( pregisterInfo->IsSigned )
        {
            reading = SIGN_EXTEND_INT32( reading, 16 );
        }
        else
        {
            // This channel is unsigned so the native 16 bit is fine (bit 17 and up are always 0)
        }

        // Scale channel
        reading *= pregisterInfo->ScalingMultiplier;
        reading /= pregisterInfo->ScalingDivisor;

        _status = ErrorOK;

        if ( _channel < (uint32_t)Channel::Count )
        {
            _channelDiagnostics[_channel].LastReadValue = reading;
        }

        // Pass the reading back to the caller through a callback
        if ( _pcallback != nullptr )
        {
            ( *_pcallback )( true, reading );
        }
    }
    else
    {
        // Something went wrong
        reading = ErrorDevice;
        _status = ErrorDevice;

        if ( _channel < (uint32_t)Channel::Count )
        {
            // Shift the error code so that the reading is > INT16_MAX to indicate that an incorrect
            // value was read
            _channelDiagnostics[_channel].LastReadValue = ( reading << 16 );
        }

        if ( _pcallback != nullptr )
        {
            ( *_pcallback )( false, reading );
        }
    }
    _pcallback = nullptr;
}

void ISL28023ADCDriver::WriteConfigureExternalClockRegister( bool success )
{
    if ( success )
    {
        // Write to configure external clock register.
        // Calls WriteForceFeedthroughAlertRegister() on completion
        _i2cDriver.Write( _I2CAddress, CONFIGURE_EXTERNAL_CLOCK, 1,
                            &_externalclockConfigRegister, sizeof( _externalclockConfigRegister ), &_writeForceFeedthroughAlertRegister );
    }
    else
    {
        // Write failed
        _status = ErrorDevice;
    }
}

void ISL28023ADCDriver::WriteForceFeedthroughAlertRegister( bool success )
{
    if ( success )
    {
        // Write to force feed-through alert register.
        // Calls WriteOverVoltageThresholdRegister() on completion
        _i2cDriver.Write( _I2CAddress, FORCE_FEEDTHROUGH_ALERT_REGISTER, 1,
                            &_forceFeedthroughAlertRegister, sizeof( _forceFeedthroughAlertRegister ), &_writeOverVoltageThresholdRegister );
    }
    else
    {
        // Write failed
        _status = ErrorDevice;
    }
}

void ISL28023ADCDriver::WriteOverVoltageThresholdRegister( bool success )
{
    if ( success )
    {
        // Write to configure external clock register.
        // Calls WriteUnderVoltageThresholdRegister() on completion
        _i2cDriver.Write( _I2CAddress, OVER_VOLTAGE_THRESHOLD_REGISTER, 1,
                            &_overVoltageThresholdRegister[0], sizeof( _overVoltageThresholdRegister ), &_writeUnderVoltageThresholdRegister );
    }
    else
    {
        // Write failed
        _status = ErrorDevice;
    }
}

void ISL28023ADCDriver::WriteUnderVoltageThresholdRegister( bool success )
{
    if ( success )
    {
        // Write to configure external clock register.
        // Calls WriteConfigureInterruptsRegister() on completion
        _i2cDriver.Write( _I2CAddress, UNDER_VOLTAGE_THRESHOLD_REGISTER, 1,
                            &_underVoltageThresholdRegister, sizeof( _underVoltageThresholdRegister ), &_writeConfigureInterruptsRegister );
    }
    else
    {
        // Write failed
        _status = ErrorDevice;
    }
}

void ISL28023ADCDriver::WriteConfigureInterruptsRegister( bool success )
{
    if ( success )
    {
        // Write to configure external clock register.
        // Calls WriteAlertMaskRegister() on completion
        _i2cDriver.Write( _I2CAddress, CONFIGURE_INTERRUPTS_REGISTER, 1,
                            &_interruptConfigRegister[0], sizeof( _interruptConfigRegister ), &_writeAlertMaskRegister );
    }
    else
    {
        // Write failed
        _status = ErrorDevice;
    }
}

void ISL28023ADCDriver::WriteAlertMaskRegister( bool success )
{
    if ( success )
    {
        // Write to configure external clock register.
        // Calls WriteAlert2MaskRegister() on completion
        uint8_t setMaskData[] = { (uint8_t)STATUS_VOUT_REGISTER , _alertStatusVoltageRegister };
        _i2cDriver.Write( _I2CAddress, SMBALERT_MASK_REGISTER, 1,
                            &setMaskData[0], sizeof( setMaskData ), &_writeAlert2MaskRegister );
    }
    else
    {
        // Write failed
        _status = ErrorDevice;
    }
}

void ISL28023ADCDriver::WriteAlert2MaskRegister( bool success )
{
    if ( success )
    {
        // Write to configure external clock register.
        // Calls WriteConfigFinished() on completion
        uint8_t setMaskData[] = { (uint8_t)STATUS_VOUT_REGISTER , _alert2StatusVoltageRegister };
        _i2cDriver.Write( _I2CAddress, SMBALERT2_MASK_REGISTER, 1,
                            &setMaskData[0], sizeof( setMaskData ), &_writeConfigFinishedCallback );
    }
    else
    {
        // Write failed
        _status = ErrorDevice;
    }
}

void ISL28023ADCDriver::WriteConfigFinished( bool success )
{
    if ( success )
    {
        _status = ErrorOK;
    }
    else
    {
        // Something went wrong
        _status = ErrorDevice;
    }
}

const ADCChannelDiagnostics* ISL28023ADCDriver::ChannelDiagnostics( uint16_t channel ) const
{
    const ADCChannelDiagnostics* pdiagnostics = nullptr;
    if ( channel < (uint32_t)Channel::Count )
    {
        pdiagnostics = &( _channelDiagnostics[channel] );
    }
    return pdiagnostics;
}
