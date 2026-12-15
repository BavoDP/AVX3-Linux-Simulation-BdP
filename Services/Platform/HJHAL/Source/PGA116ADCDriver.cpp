/// Driver for the SPI-based PGA116 mux'ed Programmable Gain Amplifier.
/// It masquerades as an ADC Driver.
///

// Includes
#include "HJHAL/PGA116ADCDriver.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Drivers;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;

namespace
{
    //***** Bit definitions for common Commands *****
    static constexpr uint16_t _NOPCommand = 0x0800;
    static constexpr uint16_t _READCommand = 0x6A00;
    static constexpr uint16_t _WRITECommand = 0x2A00;

    //***** Bit Masks for Device Command construction *****
    // Command definition
    static constexpr uint16_t _DeviceCommandMask = 0xFF00;
    // Gain definition
    static constexpr uint16_t _DeviceGainMask = 0x00F0;
    // Channel definition
    static constexpr uint16_t _DeviceChannelMask = 0x000F;

    // Yes, in HAL we put 'channel' and 'gain' in opposite from what the device actually expects, but it's more logical and human-readable...
    static constexpr uint16_t _HALChannelMask = 0x00F0;
    static constexpr uint16_t _HALGainMask = 0x000F;


    static uint16_t GetDeviceChannelBits( uint16_t channel )
    {
        return ( channel >> BIT_POSN( _HALChannelMask ) ) & _DeviceChannelMask;
    }
    static uint16_t GetDeviceGainBits( uint16_t channel )
    {
        return ( channel << BIT_POSN( _DeviceGainMask ) ) & _DeviceGainMask;
    }

    static uint16_t GetHALChannelID( uint16_t channel )
    {
        return ( channel & _HALChannelMask ) >> BIT_POSN( _HALChannelMask );
    }
    static uint16_t GetHALGainID( uint16_t channel )
    {
        return ( channel & _HALGainMask ) >> BIT_POSN( _HALGainMask );
    }

}
// Anonymous namespace


HWMap::ADCChannel PGA116ADCDriver::MakeChannel( HWMap::ADCChannel adcChannel, HJTypes::Gain gain )
{
    static const HJTypes::Gain Gain1 = Convert::ConstantTo<HJTypes::Gain>( 1 );
    static const HJTypes::Gain Gain2 = Convert::ConstantTo<HJTypes::Gain>( 2 );
    static const HJTypes::Gain Gain4 = Convert::ConstantTo<HJTypes::Gain>( 4 );
    static const HJTypes::Gain Gain8 = Convert::ConstantTo<HJTypes::Gain>( 8 );
    static const HJTypes::Gain Gain16 = Convert::ConstantTo<HJTypes::Gain>( 16 );
    static const HJTypes::Gain Gain32 = Convert::ConstantTo<HJTypes::Gain>( 32 );
    static const HJTypes::Gain Gain64 = Convert::ConstantTo<HJTypes::Gain>( 64 );
    static const HJTypes::Gain Gain128 = Convert::ConstantTo<HJTypes::Gain>( 128 );

    Gain driverChannelGain = Gain::X1;
    if ( gain == Gain1 )
    {
        driverChannelGain = Gain::X1;
    }
    else if ( gain == Gain2 )
    {
        driverChannelGain = Gain::X2;
    }
    else if ( gain == Gain4 )
    {
        driverChannelGain = Gain::X4;
    }
    else if ( gain == Gain8 )
    {
        driverChannelGain = Gain::X8;
    }
    else if ( gain == Gain16 )
    {
        driverChannelGain = Gain::X16;
    }
    else if ( gain == Gain32 )
    {
        driverChannelGain = Gain::X32;
    }
    else if ( gain == Gain64 )
    {
        driverChannelGain = Gain::X64;
    }
    else if ( gain == Gain128 )
    {
        driverChannelGain = Gain::X128;
    }
    else
    {
        // Default to gain of 1.
        _DEBUG_ASSERT_INFO_( false, "The given gain is not supported by the PGA116Driver" );
    }

    return (HWMap::ADCChannel)( (uint32_t)adcChannel + (uint32_t)driverChannelGain );
}

PGA116ADCDriver::PGA116ADCDriver( SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin,
                                  ADCDriver& voutADCDriver, uint16_t voutChannel ) :
    _spiDriver( spi ), _csPortDriver( csPort ), _csPin( csPin ),
    _voutADCDriver( voutADCDriver ), _voutChannel( voutChannel )
{
    // SPI port should be initialised for the PGA116 by the SPI Driver as:
    //      FullDuplex Mode
    //      Data Frame Format = 16-bit
    //      CPOL = '0' (SCK to 0 when Idle)
    //      CPHA = '0' (1st Clock Transition)
    //      Baud Rate = 4.5 MHz

    // Check the device is present and functioning
    if ( SendCommand( _READCommand ) )
    {
        uint16_t read = 0xFFFF;
        if ( ReadResponse( read ) )
        {
            _status = read != 0xFFFF ? ErrorOK : ErrorNoDevice;
        }
        else
        {
            // This can only be caused by a failure to set the CS pin...
            _status = ErrorInternal;
        }
    }
    else
    {
        // This can only be caused by a failure to set the CS pin...
        _status = ErrorInternal;
    }
}

/// Reinitialise driver
/// @see    ADCDriver::Reinitialise()
///
bool PGA116ADCDriver::Reinitialise()
{
    // There is nothing to initialise
    return true;
}

bool PGA116ADCDriver::Read( uint16_t channel, int32_t& reading )
{
    // The 'channel' indicates a Gain + Channel Number combo
    // We have 10 Channels with 8 different Gains - so a combination of 80 "Channel IDs"
    if ( SelectChannel( channel ) )
    {
        _status = _voutADCDriver.Read( _voutChannel, reading ) ? ErrorOK : ErrorDevice;
    }
    else
    {
        reading = _status;
    }

    // Update the channel's diagnostics
    SetChannelDiagnostics( channel, reading, _status );

    return _status == ErrorOK;
}

bool PGA116ADCDriver::ReadBurst( uint16_t channel, int32_t* presults, uint16_t count )
{
    _DEBUG_ASSERT_( count != 0 );

    // The 'channel' indicates a Gain + Channel Number combo
    // We have 10 Channels with 8 different Gains - so a combination of 80 "Channel IDs"
    if ( SelectChannel( channel ) )
    {
        _status = _voutADCDriver.ReadBurst( _voutChannel, presults, count ) ? ErrorOK : ErrorDevice;
    }

    // Update the channel's diagnostics - this is essentially the same behaviour as STM32F[3/4]xxADCDriver::ReadBurst() - it only records the last value read...
    if ( count > 0 )
    {
        SetChannelDiagnostics( channel, presults[count - 1], _status );
    }

    return _status == ErrorOK;
}

bool PGA116ADCDriver::Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback )
{
    // The 'channel' indicates a Gain + Channel Number combo
    // We have 10 Channels with 8 different Gains - so a combination of 80 "Channel IDs"
    if ( SelectChannel( channel ) )
    {
        _status = _voutADCDriver.Read( _voutChannel, callback ) ? ErrorOK : ErrorDevice;
    }
    // Cannot record Channel Diagnostics `LastReadValue` for Asynchronous Read...
    return _status == ErrorOK;
}


VoltageBipolarLong PGA116ADCDriver::FullScaleVoltage( uint_fast16_t channel ) const
{
    const uint_fast16_t channelNum = GetHALChannelID( channel );
    const int32_t gain = 1L << GetHALGainID( channel );

    if ( auto fsv = _voutADCDriver.FullScaleVoltage( _voutChannel );
         IsInRange( fsv ) && ( channelNum < _ChannelCapacity ) )
    {
        // For this driver we have to factor in the channel Gain
        return fsv / gain;
    }
    return VoltageBipolarLong::Error;
}


uint16_t PGA116ADCDriver::MakeWriteCommand( uint16_t channel )
{
    uint16_t channelBits = GetDeviceChannelBits( channel );
    uint16_t gainBits = GetDeviceGainBits( channel );
    return _WRITECommand | gainBits | channelBits;
}


bool PGA116ADCDriver::SelectChannel( uint16_t channel )
{
    // The 'channel' indicates a Gain + Channel Number combo
    // We have 10 Channels with 8 different Gains - so a combination of 80 "Channel IDs"
    uint16_t write = MakeWriteCommand( channel );
    if ( SendCommand( write ) )
    {
        // PENDING: Not sure if the read-back is necessary. It is here to provide the PGA time to switch the mux and settle the reading.
        // We still need to test and determine what the settle time is and build in the correct wait time to make sure the readings are stable.
        // According to the Data Sheet - the worst case Settling Times for 0.1% and 0.01% are 4.8 us and 8 us respectively (for x128 Gain).
        // For x32 Gain (the highest we currently use), they are 2.3 us and 3 us respectively.
        if ( SendCommand( _READCommand ) )
        {
            uint16_t read = 0xFFFF;
            if ( ReadResponse( read ) &&
                 ( ( read & ( _DeviceChannelMask | _DeviceGainMask ) ) == ( write & ( _DeviceChannelMask | _DeviceGainMask ) ) ) )
            {
                _status = ErrorOK;
            }
            else
            {
                _status = ErrorNoDevice;
            }
        }
    }
    else
    {
        // This can only be caused by a failure to set the CS pin...
        _status = ErrorInternal;
    }
    return _status == ErrorOK;
}

bool PGA116ADCDriver::SendCommand( uint16_t command )
{
    bool success = true;
    // Set CS LOW
    if ( _csPortDriver.Write( _csPin, false ) )
    {
        // Send out the 16-bit command IN ONE GO (we have configured the SPI for a 16-bit Xfer with MSBit first).
        _spiDriver.Tx( command );
    }
    else
    {
        success = false;
    }
    // Return CS HIGH
    (void)_csPortDriver.Write( _csPin, true );
    return success;
}

bool PGA116ADCDriver::ReadResponse( uint16_t& response )
{
    bool success = true;
    // Set CS LOW
    if ( _csPortDriver.Write( _csPin, false ) )
    {
        // Read out the 16-bit response IN ONE GO (we have configured the SPI for a 16-bit Xfer with MSBit first).
        response = _spiDriver.Rx();
    }
    else
    {
        success = false;
    }
    // Return CS HIGH
    (void)_csPortDriver.Write( _csPin, true );
    return success;
}

const ADCChannelDiagnostics* PGA116ADCDriver::ChannelDiagnostics( uint16_t channel ) const
{
    const ADCChannelDiagnostics* pdiagnostics = nullptr;
    if ( auto channelIndex = GetDeviceChannelBits( channel );
         channelIndex < _ChannelCapacity )
    {
        pdiagnostics = &( _channelDiagnostics[channelIndex] );
    }
    return pdiagnostics;
}

void PGA116ADCDriver::SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status )
{
    // If the channel does not exist, should not attempt update
    if ( auto channelIndex = GetDeviceChannelBits( channel );
         channelIndex < _ChannelCapacity )
    {
        // If the driver status is not OK, set an obvious error value
        _channelDiagnostics[channelIndex].LastReadValue = status == ErrorOK ? reading
                                                                            : INT32_MAX;
    }
}
