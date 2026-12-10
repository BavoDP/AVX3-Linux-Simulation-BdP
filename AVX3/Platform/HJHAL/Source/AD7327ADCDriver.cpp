/// Driver for the SPI-based AD7327 ADC.
///

// Includes
#include "HJHAL/AD7327ADCDriver.h"
#include "HJHAL/uPDriver.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/Convert.h"
#include "HJDataUtilities/DataHelpers.h"

#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using namespace HamJet::Drivers;
using namespace HamJet::Types;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Constant Data
namespace
{
    enum class ChannelRange : uint8_t
    {
        // Two bits per channel
        // These run contiguously from 0-3 - we might take advantage of that and use it as an index in some places...
        PlusOrMinusTenOrTwelveVolts = 0x0,
        PlusOrMinusFiveOrSixVolts = 0x1,
        PlusOrMinusTwoVFiveOrThreeVolts = 0x2,
        ZeroToTenOrTwelveVolts = 0x3
    };

    // ...like here - Order must match the ChannelRange so we can use it as an index
    const VoltageBipolarLong StandardRangeFSVs[] = { VoltageBipolarLong::FromConstant( 10 ), VoltageBipolarLong::FromConstant( 5 ),
                                                     VoltageBipolarLong::FromConstant( 2.5f ), VoltageBipolarLong::FromConstant( 10 ) };
    const VoltageBipolarLong ExtendedRangeFSVs[] = { VoltageBipolarLong::FromConstant( 12 ), VoltageBipolarLong::FromConstant( 6 ),
                                                     VoltageBipolarLong::FromConstant( 3 ), VoltageBipolarLong::FromConstant( 12 ) };

    struct RangeMap
    {
        Voltage Maximum;
        ChannelRange Range;
    };
    // Used to match a requested range to one the device supports - MUST be organized in ascending order.
    // NOTE that we don't bother with `ZeroToTenOrTwelveVolts` as that is just the unipolar equivalent of `PlusOrMinusTenOrTwelveVolts`.
    // The maximum is the same for both of them and that's all we really care about - we'll choose the right one depending
    // on whether or not the channel needs to be bipolar.
    // NOTE also that `PlusOrMinusTenOrTwelveVolts` is the default power-on state for the device for ALL channels.
    const RangeMap StandardRanges[] = { { Voltage::FromConstant( 2.5 ), ChannelRange::PlusOrMinusTwoVFiveOrThreeVolts },
                                        { Voltage::FromConstant( 5 ), ChannelRange::PlusOrMinusFiveOrSixVolts },
                                        { Voltage::FromConstant( 10 ), ChannelRange::PlusOrMinusTenOrTwelveVolts } };
    const RangeMap ExtendedRanges[] = { { Voltage::FromConstant( 3 ), ChannelRange::PlusOrMinusTwoVFiveOrThreeVolts },
                                        { Voltage::FromConstant( 6 ), ChannelRange::PlusOrMinusFiveOrSixVolts },
                                        { Voltage::FromConstant( 12 ), ChannelRange::PlusOrMinusTenOrTwelveVolts } };
}


// Class Implementation

/// AD7327ADCDriver Constructor
///
AD7327ADCDriver::AD7327ADCDriver( SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin,
                                  Voltage fullScaleVoltage /*= Voltage::FromConstant( 10 )*/ ) :
    _SPIDriver( spi ), _CSPortDriver( csPort ), _CSPin( csPin ),
    // If a 3 V reference is applied to the REFIN / OUT pin, the AD7327 can accept a true bipolar +/-12 V analog input.
    _UsingExtendedRanges( fullScaleVoltage == Voltage::FromConstant( 12 ) ),
    // This is the default start-up state of the device...
    _channelRanges{ (uint8_t)ChannelRange::PlusOrMinusTenOrTwelveVolts, (uint8_t)ChannelRange::PlusOrMinusTenOrTwelveVolts,
                    (uint8_t)ChannelRange::PlusOrMinusTenOrTwelveVolts, (uint8_t)ChannelRange::PlusOrMinusTenOrTwelveVolts,
                    (uint8_t)ChannelRange::PlusOrMinusTenOrTwelveVolts, (uint8_t)ChannelRange::PlusOrMinusTenOrTwelveVolts,
                    (uint8_t)ChannelRange::PlusOrMinusTenOrTwelveVolts, (uint8_t)ChannelRange::PlusOrMinusTenOrTwelveVolts }
{
    _DEBUG_ASSERT_INFO_( ( fullScaleVoltage == Voltage::FromConstant( 10 ) ) ||
                         ( fullScaleVoltage == Voltage::FromConstant( 12 ) ), "ERROR: Illegal Full-Scale Voltage specified for AD7327!" );

    // SPI port should be initialised for the AD7327 by the SPI Driver as:
    //      FullDuplex Mode
    //      Data Frame Format = 8-bit
    //      CPOL = SCK to 0 when Idle
    //      CPHA = 2nd Clock Transition
    //      Baud Rate = 250KHz

    (void)Reinitialise();

    // All good
    _status = ErrorOK;
}

/// Reinitialise driver
/// @see ADCDriver::Reinitialise()
///
bool AD7327ADCDriver::Reinitialise()
{
    bool result = true;
    // Configure the Range Registers
    constexpr RangeRegister RangeRegisters[] = { RangeRegister::RR1, RangeRegister::RR2 };
    for ( auto rangeRegister : RangeRegisters )
    {
        uint16_t config = MakeRangeRegisterCommand( rangeRegister, _channelRanges );
        bool success = false;
        // There is no way to tell if this was successful or not. What we get back is actually another reading of the last channel
        // we happened to read; and there is no way to read back the Range Register we've just set.
        // We have to assume it succeeded...
        (void)WriteCommand( config, success );
        result = result && success;
    }
    if ( result )
    {
        // From the datasheet: "During the control register write, the conversion result from the first initial conversion is invalid."
        // Also, when changing between 2's complement (bipolar) and straight binary (unipolar) it takes a read for the change to take.
        // And we can't detect it from the channel number...
        int32_t throwaway = 0;
        (void)Read( 0, throwaway );
    }
    return result;
}

bool AD7327ADCDriver::Read( uint16_t channel, int32_t& reading )
{
    if ( channel >= _ChannelCapacity )
    {
        return false;
    }

    // Allow ONE Retry if we get a Device-related Error - we expect the first read to fail when reading a
    // new channel for the first time...
    constexpr uint_fast8_t maxRetries = 1;
    // We expect the first read to fail when reading a new channel for the first time - and according to
    // the AD7327 Data Sheet we need a 16 us Delay for a conversion to complete
    constexpr uint16_t retryDelay = 16;

    // We need to apply different reading and normalisation for the unsigned channel.
    // See the AD7327 Data Sheet: https://www.analog.com/media/en/technical-documentation/data-sheets/ad7327.pdf
    //  - Page 18 - Table 7 and Figures 27 + 28
    const bool isUnipolarRange = ( _channelRanges[channel] == (uint8_t)ChannelRange::ZeroToTenOrTwelveVolts );
    uint_fast8_t retries = 0;
    uint16_t command = MakeReadCommand( channel, _UsingExtendedRanges, isUnipolarRange );
    do
    {
        bool success = false;
        uint16_t response = WriteCommand( command, success );

        // ALL paths through this code should set '_status' - the do/while loop depends on it!
        if ( !success )
        {
            // Couldn't communicate with the device
            reading = 0;
            _status = ErrorNoDevice;
            uPDriver::Instance().Delay( retryDelay );
        }
        else
        {
            uint16_t fromChannel = ( ( response & 0xE000 ) >> 13 );
            int32_t value = isUnipolarRange ? (int32_t)( response & 0x1FFF )
                                            : SIGN_EXTEND_INT32( response & 0x1FFF, 13 );
            if ( fromChannel != channel )
            {
                reading = ErrorDevice;
                _status = ErrorDevice;
                uPDriver::Instance().Delay( retryDelay );
            }
            else
            {
                if ( isUnipolarRange )
                {
                    // The Unipolar range goes 0 - 0x1FFF (+8191) instead of 0x1000 (-4096) - 0x0FFF (+4095)
                    // BUT... we still normalise it to the bipolar range of 0 - +32767 so that we get the
                    // exact same readings as the same bipolar range (but with more resolution)...
                    reading = NormaliseToBaseFSD( value, ( FSD() * 2 ) + 1, IsBipolar() );
                }
                else
                {
                    // Bipolar range - normalised to a range of -32767 - +32767
                    reading = NormaliseToBaseFSD( value, FSD(), IsBipolar() );
                }
                // All good
                _status = ErrorOK;
            }
        }
        // Allow ONE Retry if we get a Device-related Error - we expect the first read to fail when reading a
        // new channel for the first time...
    } while ( ( ( _status == ErrorNoDevice ) || ( _status == ErrorDevice ) ) && ( ++retries <= maxRetries ) );

    // Update the channel's diagnostics
    SetChannelDiagnostics( channel, reading, _status );

    return _status == ErrorOK;
}

VoltageBipolarLong AD7327ADCDriver::FullScaleVoltage( uint_fast16_t channel ) const
{
    if ( channel >= _ChannelCapacity )
    {
        return VoltageBipolarLong::Error;
    }
    return _UsingExtendedRanges ? ExtendedRangeFSVs[ _channelRanges[channel] ]
                                : StandardRangeFSVs[ _channelRanges[channel] ];
}

int32_t AD7327ADCDriver::DenormaliseADCReading( uint16_t channel, int32_t reading ) const
{
    if ( _channelRanges[channel] == (uint8_t) ChannelRange::ZeroToTenOrTwelveVolts )
    {
        // The Unipolar range goes 0 - 0x1FFF (+8191) instead of 0x1000 (-4096) - 0x0FFF (+4095)
        return ADCDriver::DenormaliseADCReading( reading, ( FSD() * 2 ) + 1, IsBipolar() );
    }
    else
    {
        // Bipolar range - denormalised to a range of -4096 - +4095
        return ADCDriver::DenormaliseADCReading( reading, FSD(), IsBipolar() );
    }
}

bool AD7327ADCDriver::ReadBurst( uint16_t channel, int32_t* presults, uint16_t count )
{
    // Burst Read is not supported in this driver
    (void)channel;
    (void)presults;
    (void)count;
    _DEBUG_ASSERT_( false );
    _status = ErrorNotSupported;
    return false;
}

bool AD7327ADCDriver::Read( uint16_t channel, HamJet::RTE::Patterns::IFunctor2<void, bool, int32_t>& callback )
{
    // Async Read is not supported in this driver
    (void)channel;
    (void)callback;
    _DEBUG_ASSERT_( false );
    _status = ErrorNotSupported;
    return false;
}


bool AD7327ADCDriver::ConfigureInput( uint16_t channel, Voltage maxVoltage, bool isBipolar )
{
    if ( channel < _ChannelCapacity )
    {
        const auto& rangeMap = _UsingExtendedRanges ? ExtendedRanges : StandardRanges;
        bool found = false;
        for ( uint_fast8_t i = 0; i < NUM_ELEMS( StandardRanges ) && !found; i++ )
        {
            if ( maxVoltage <= rangeMap[i].Maximum )
            {
                const auto range = ( rangeMap[i].Range == ChannelRange::PlusOrMinusTenOrTwelveVolts ) && !isBipolar ? ChannelRange::ZeroToTenOrTwelveVolts
                                                                                                                    : rangeMap[i].Range;
                _channelRanges[channel] = (uint8_t)range;
                found = true;
            }
        }
        if ( found )
        {
            // Range Register 1 = Channels 0-3 / Range Register 2 = Channels 4-7
            uint16_t config = MakeRangeRegisterCommand( channel < 4 ? RangeRegister::RR1 : RangeRegister::RR2,
                                                        _channelRanges );
            bool success = false;
            // There is no way to tell if this was successful or not. What we get back is actually another reading of the last channel
            // we happened to read; and there is no way to read back the Range Register we've just set.
            // We have to assume it succeeded...
            (void)WriteCommand( config, success );

            if ( success )
            {
                // From the datasheet: "During the control register write, the conversion result from the first initial conversion is invalid."
                // Also, when changing between 2's complement (bipolar) and straight binary (unipolar) it takes a read for the change to take.
                // And we can't detect it from the channel number...
                int32_t throwaway = 0;
                (void)Read( channel, throwaway );
            }
            return success;
        }
    }
    return false;
}


uint16_t AD7327ADCDriver::MakeReadCommand( uint16_t channel, bool useExternalReference, bool usingUnipolarRange )
{
    _DEBUG_ASSERT_( channel < _ChannelCapacity );

    // MSB is Write: 0 for ignore, 1 for actually do something
    // The next two are Register selection, 0b00 for Control Register:
    constexpr uint16_t WriteToControlRegister = ( ( 0x1 << 15 ) | ( 0x0 << 13 ) );
    // 3 bits for Address:
    const uint16_t readFromChannelAddress = ( channel & 0x7 ) << 10;
    // 2 bits for Mode:
    constexpr uint16_t InSingleEndedInputMode = ( 0x0 << 8 );
    // 2 bits for Power Management:
    constexpr uint16_t DefaultPowerManagement = ( 0x0 << 6 );
    // 1 bit for encoding:
    constexpr uint16_t ResultInTwosComplement = ( 0x0 << 5 );
    constexpr uint16_t ResultInStraightBinary = ( 0x1 << 5 );
    // 1 bit for internal/external reference:
    constexpr uint16_t UsingExternalReference = ( 0x0 << 4 );
    constexpr uint16_t UsingInternalReference = ( 0x1 << 4 );
    // 2 bits for the Sequencer (only relevant when writing to the Sequence Register):
    constexpr uint16_t UnusedChannelSequencer = ( 0x0 << 2 );
    // The last 2 bits are always zero:
    constexpr uint16_t EnsureLastIsAlwaysZero = 0xFFFC;

    return ( ( WriteToControlRegister |
               readFromChannelAddress |
               InSingleEndedInputMode |
               DefaultPowerManagement |
               // For the Unipolar Range (0 - 10/12 V) we read "Straight Binary" (0x0 - 0x1FFF) instead of 2's complement (0x1000 - 0x0FFF)
               ( usingUnipolarRange ? ResultInStraightBinary : ResultInTwosComplement ) |
               ( useExternalReference ? UsingExternalReference : UsingInternalReference ) |
               UnusedChannelSequencer ) &
             EnsureLastIsAlwaysZero );
}

uint16_t AD7327ADCDriver::MakeRangeRegisterCommand( RangeRegister rangeRegister, const uint8_t( &channelRanges )[_ChannelCapacity] )
{
    _DEBUG_ASSERT_( ( rangeRegister == RangeRegister::RR1 ) || ( rangeRegister == RangeRegister::RR2 ) );
    if ( !( ( rangeRegister == RangeRegister::RR1 ) || ( rangeRegister == RangeRegister::RR2 ) ) )
    {
        // It is safe to write all zeros, as long as the first bit is zero it will be ignored
        constexpr uint16_t NullCommand = 0x0000;
        return NullCommand;
    }
    // Exactly which channels are being set depends on the register selection
    // Range Register 1 = Channels 0-3 / Range Register 2 = Channels 4-7
    uint_fast8_t channel = rangeRegister == RangeRegister::RR1 ? 0
                                                               : 4;
    // MSB is Write: 0 for ignore, 1 for actually do something
    // The next two are Register selection, 0b01 for Register 1, 0b10 for Register 2:
    uint16_t command = ( ( 0x1 << 15 ) | ( (uint16_t)rangeRegister << 13 ) );
    // Two bits per channel:
    // Channel 0 or 4
    command |= (uint16_t)channelRanges[channel++] << 11;
    // Channel 1 or 5
    command |= (uint16_t)channelRanges[channel++] << 9;
    // Channel 2 or 6
    command |= (uint16_t)channelRanges[channel++] << 7;
    // Channel 3 or 7
    command |= (uint16_t)channelRanges[channel++] << 5;

    // The last 5 bits are always zero:
    constexpr uint16_t EnsureLastIsAlwaysZero = 0xFFE0;
    return ( command & EnsureLastIsAlwaysZero );
}

uint16_t AD7327ADCDriver::WriteCommand( uint16_t command, bool& success )
{
    uint16_t response = 0;
    // Try to assert the CS, and if we succeed, send the command...
    if ( _CSPortDriver.Write( _CSPin, false ) )
    {
        success = true;
        // Send out the 16-bit command 8 bits at a time.
        for ( uint32_t mask = 0xFF00; mask != 0; mask >>= 8 )
        {
            response = ( response << 8 ) | ( _SPIDriver.TxRx( ( command & mask ) >> BIT_POSN( mask ) ) );
        }
    }
    else
    {
        success = false;
    }
    // ALWAYS leave CS set high
    (void)_CSPortDriver.Write( _CSPin, true );
    return response;
}

const ADCChannelDiagnostics* AD7327ADCDriver::ChannelDiagnostics( uint16_t channel ) const
{
    const ADCChannelDiagnostics* pdiagnostics = nullptr;
    if ( channel < _ChannelCapacity )
    {
        pdiagnostics = &( _channelDiagnostics[channel] );
    }
    return pdiagnostics;
}

void AD7327ADCDriver::SetChannelDiagnostics( uint16_t channel, int32_t reading, ErrorNo status )
{
    if ( channel < _ChannelCapacity )
    {
        // If status is not OK, shift the error code so that the reading is > UINT16_MAX
        // to indicate that an incorrect value was read
        _channelDiagnostics[channel].LastReadValue = ( status == ErrorOK ) ? reading : ( status << 16 );
    }
}
