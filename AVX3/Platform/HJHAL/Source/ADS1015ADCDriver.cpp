/// Driver for the I2C-based ADS1015 ADC
///

// Includes
#include "HJHAL/ADS1015ADCDriver.h"
#include "HJHAL/uPDriver.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/BitConverter.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/DataHelpers.h"

using namespace HamJet::Drivers;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Class Implementation

/// Available ADC sampling times. These correspond to the ADS1015
/// data rate (SPS) options, rounded to the nearest nano-second:
///
/// 128 SPS  -> 7812500 ns
/// 250 SPS  -> 4000000 ns
/// 490 SPS  -> 2040816 ns
/// 920 SPS  -> 1086957 ns
/// 1600 SPS -> 625000 ns
/// 2400 SPS -> 416667 ns
/// 3300 SPS -> 303030 ns
///
const ADS1015ADCDriver::SampleTimeRegisterMap ADS1015ADCDriver::_sampleTimeRegisterMap[] =
{
    { 7812500, 0 },
    { 4000000, 1 },
    { 2040816, 2 },
    { 1086957, 3 },
    { 625000,  4 },
    { 416667,  5 },
    { 303030,  6 }
};

/// Available ADC full scale ranges, in +/- mV. These correspond to the ADS1015
/// "programmable gain amplifier" options.
///
const ADS1015ADCDriver::FullScaleRangeRegisterMap ADS1015ADCDriver::_fullScaleRangeRegisterMap[] =
{
    { 6144, 0 },
    { 4096, 1 },
    { 2048, 2 },
    { 1024, 3 },
    { 512,  4 },
    { 256,  5 }
};


/// ADS1015ADCDriver Constructor
///
ADS1015ADCDriver::ADS1015ADCDriver( I2CMasterDriver& i2c, uint16_t i2cAddress, uint32_t sampleTime, Voltage fullScaleVoltage ) :
    _i2cDriver( i2c ),
    _I2CAddress( i2cAddress ),
    _config( 0 ),
    _ConversionDelayMicroSeconds( ( sampleTime / 1000 ) + _ConversionTimeHeadroom ),
    _FullScaleVoltage( Convert::TypeTo<VoltageBipolarLong>( fullScaleVoltage ) ),
    _channel( _ChannelCapacity ),
    _retryCount( 0 ),
    _conversionInProgress( false ),
    _pcallback( nullptr ),
    _conversionDelayElapsedCallback( this, &ADS1015ADCDriver::OnConversionDelayElapsed ),
    _conversionDelayTimer( _conversionDelayElapsedCallback )
{
    _TRACE_ASSERT_( SampleTimeRegisterMap::ContainsKey( _sampleTimeRegisterMap, NUM_ELEMS( _sampleTimeRegisterMap ), sampleTime ) );
    _TRACE_ASSERT_( FullScaleRangeRegisterMap::ContainsKey( _fullScaleRangeRegisterMap, NUM_ELEMS( _fullScaleRangeRegisterMap ),
                                                            (uint32_t)fullScaleVoltage.BaseValue() ) );

    uint8_t dr = *( SampleTimeRegisterMap::Find( _sampleTimeRegisterMap, NUM_ELEMS( _sampleTimeRegisterMap ),
                                                 sampleTime ) );
    uint8_t pga = *( FullScaleRangeRegisterMap::Find( _fullScaleRangeRegisterMap, NUM_ELEMS( _fullScaleRangeRegisterMap ),
                                                      (uint32_t)fullScaleVoltage.BaseValue() ) );

    _config = ( ( 0 << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::OS ) ) & ConfigRegisterBitDefinitions::OS ) |
              ( ( 0 << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::MUX ) ) & ConfigRegisterBitDefinitions::MUX ) |
              ( ( pga << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::PGA ) ) & ConfigRegisterBitDefinitions::PGA ) |
              ( ( 1 << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::MODE ) ) & ConfigRegisterBitDefinitions::MODE ) |
              ( ( dr << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::DR ) ) & ConfigRegisterBitDefinitions::DR ) |
              ( ( 0 << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::COMP_MODE ) ) & ConfigRegisterBitDefinitions::COMP_MODE ) |
              ( ( 0 << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::COMP_POL ) ) & ConfigRegisterBitDefinitions::COMP_POL ) |
              ( ( 0 << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::COMP_LAT ) ) & ConfigRegisterBitDefinitions::COMP_LAT ) |
              ( ( 0 << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::COMP_QUE ) ) & ConfigRegisterBitDefinitions::COMP_QUE );
    uint16_t configNetworkOrdered = HostToNetworkOrderShort( _config );
    _status = ( _i2cDriver.Write( _I2CAddress, (uint32_t)RegisterAddress::Config, 1, (uint8_t*)&configNetworkOrdered, sizeof( configNetworkOrdered ) ) ) ? ErrorOK : ErrorDevice;
}

/// Reinitialise driver
/// @see    ADCDriver::Reinitialise()
///
bool ADS1015ADCDriver::Reinitialise()
{
    // There is nothing to initialise
    return true;
}

ErrorNo ADS1015ADCDriver::StartConversion( uint16_t channel )
{
    if ( _conversionInProgress )
    {
        return ErrorAgain;
    }
    if ( channel >= _ChannelCapacity )
    {
        return ErrorIllegal;
    }

    uint16_t readConfig = _config;
    readConfig |= ( ( 1 << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::OS ) ) & ConfigRegisterBitDefinitions::OS ) |
                  ( ( ( channel + 4 ) << BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::MUX ) ) & ConfigRegisterBitDefinitions::MUX );

    uint16_t configNetworkOrdered = HostToNetworkOrderShort( readConfig );
    bool writeSuccessful = _i2cDriver.Write( _I2CAddress, (uint32_t)RegisterAddress::Config, 1,
                                             (uint8_t*)&configNetworkOrdered, sizeof( readConfig ) );
    if ( writeSuccessful )
    {
        _conversionInProgress = true;
    }
    return ( writeSuccessful ) ? ErrorOK : ErrorDevice;
}

ErrorNo ADS1015ADCDriver::ReadConversion( uint16_t channel, uint16_t& reading )
{
    uint16_t config;
    // Check whether the conversion is still in progress
    if ( !_i2cDriver.Read( _I2CAddress, (uint32_t)RegisterAddress::Config, 1, (uint8_t*)&config, sizeof( config ) ) )
    {
        // Read Error
        return ErrorDevice;
    }
    else
    {
        config = NetworkToHostOrderShort( config );
        uint32_t operationalStatus = ( ( config >> BIT_POSN<uint16_t>( ConfigRegisterBitDefinitions::OS ) ) && ConfigRegisterBitDefinitions::OS );
        if ( operationalStatus == 0 )
        {
            // Conversion still in progress!
            // Try again
            return ErrorAgain;
        }
        else
        {
            // Now read the actual register!
            if ( !_i2cDriver.Read( _I2CAddress, (uint32_t)RegisterAddress::Conversion, 1, (uint8_t*)&reading, sizeof( reading ) ) )
            {
                // Read Error
                return ErrorDevice;
            }
            else
            {
                // All good!
                reading = NetworkToHostOrderShort( reading );
                // The reading is left-justified (i.e bits [4:15] in the conversion register
                // so right shift to correct for this
                reading = ( reading >> 4 );
                return ErrorOK;
            }
        }
    }
}

/// @see    ADCDriver::Read()
///
bool ADS1015ADCDriver::Read( uint16_t channel, int32_t& reading )
{
    _status = StartConversion( channel );
    uint16_t rawReading = 0xFFFF;

    if ( _status == ErrorOK )
    {
        // Set result to ErrorAgain until we get a valid reading
        _status = ErrorAgain;

        // Loop until we successfully get a reading or an error occurs
        // (both cases signalled by  result != ErrorInvalid), or until we exceed the MaxRetryCount
        // Note that this loop will never be entered if the last Write failed.
        for ( uint_fast8_t retryCount = 0; ( retryCount < _MaxRetryCount ) && ( _status == ErrorAgain ); retryCount++ )
        {
            // Delay to allow the conversion to occur
            uPDriver::Instance().Delay( _ConversionDelayMicroSeconds );

            // Try and read the conversion
            _status = ReadConversion( channel, rawReading );
        }

        if ( _status == ErrorAgain )
        {
            // Conversion didn't ever complete. Flag this as a device error
            _status = ErrorDevice;
        }
    }

    // By now either the conversion is complete or we've given up retrying,
    // in which case unset the flag so that we can try again later
    _conversionInProgress = false;

    reading = ProcessRawReading( rawReading, channel, _status );

    return ( _status == ErrorOK );
}

/// @see    ADCDriver::Read()
///
bool ADS1015ADCDriver::Read( uint16_t channel, IFunctor2<void, bool, int32_t>& callback )
{
    _status = StartConversion( channel );

    if ( _status == ErrorOK )
    {
        _pcallback = &callback;
        // Start timer. Resolution is in ms, so round up the micro-second conversion delay
        _conversionDelayTimer.StartOneShot( ( _ConversionDelayMicroSeconds + 999 ) / 1000 );
        _channel = channel;
    }
    else
    {
        SetChannelDiagnostics( channel, _status, _status );
        callback( false, _status );
    }

    return ( _status == ErrorOK );
}


void ADS1015ADCDriver::OnConversionDelayElapsed()
{
    // Try and read the conversion
    uint16_t rawReading;
    _status = ReadConversion( _channel, rawReading );

    if ( ( _status == ErrorAgain ) && ( ++_retryCount < _MaxRetryCount ) )
    {
        _conversionDelayTimer.StartOneShot( ( _ConversionDelayMicroSeconds + 999 ) / 1000 );
    }
    else
    {
        // By now either the conversion is complete or we've given up retrying,

        if ( _status == ErrorAgain )
        {
            // Conversion didn't ever complete. Flag this as a device error
            _status = ErrorDevice;
        }

        int32_t reading = ProcessRawReading( rawReading, _channel, _status );

        _conversionInProgress = false;
        _channel = _ChannelCapacity;
        _retryCount = 0;

        if ( _pcallback != nullptr )
        {
            ( *_pcallback )( ( _status == ErrorOK ), reading );
        }
    }
}

int32_t ADS1015ADCDriver::ProcessRawReading( uint16_t rawReading, uint16_t channel, ErrorNo result )
{
    int32_t reading = ( result == ErrorOK ) ? NormaliseToBaseFSD( rawReading, FSD() )
                                            : result;
    SetChannelDiagnostics( channel, reading, _status );
    return reading;
}

/// @see    ADCDriver::ReadBurst()
///
bool ADS1015ADCDriver::ReadBurst( uint16_t channel, int32_t* preadings, uint16_t count )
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

const ADCChannelDiagnostics* ADS1015ADCDriver::ChannelDiagnostics( uint16_t channel ) const
{
    const ADCChannelDiagnostics* pdiagnostics = nullptr;
    if ( channel < _ChannelCapacity )
    {
        pdiagnostics = &( _channelDiagnostics[channel] );
    }
    return pdiagnostics;
}

void ADS1015ADCDriver::SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status )
{
    if ( channel < _ChannelCapacity )
    {
        // If status is not OK, shift the error code so that the reading is > UINT16_MAX
        // to indicate that an incorrect value was read
        _channelDiagnostics[channel].LastReadValue = ( status == ErrorOK ) ? reading : ( reading << 16 );
    }
}
