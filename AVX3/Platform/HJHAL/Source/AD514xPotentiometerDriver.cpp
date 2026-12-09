/// Analog Devices AD514x Potentiometer Driver.
///
/// SPI/I2C controlled single/dual-channel 256-position non-volatile digital potentiometer.
///

// Includes
#include <stdint.h>

#include "HJHAL/AD514xPotentiometerDriver.h"

#include "HamRTime/Diagnostics/Debug.h"


// Defines

// Types

namespace
{
    //*******************  Bit Masks for Command construction  ********************
    // Control definition
    static constexpr uint16_t CONTROL_MASK = 0xF000u;
    // Address definition
    static constexpr uint16_t ADDRESS_MASK = 0x0F00;
    // Data definition
    static constexpr uint16_t DATA_MASK = 0x00FFu;

    //*******************  Bit definitions for common commands  ********************
    enum AD51xxControl : uint16_t
    {
        AD51xxControlNoOp = 0,
        AD51xxControlWriteRDAC = 1,
        AD51xxControlWriteInputRegister = 2,
        AD51xxControlRead = 3,
        AD51xxControlLinearRDACIncDec = 4,
        AD51xxControl6dBRDACIncDec = 5,
        AD51xxControlInputRegisterToRDAC = 6,
        AD51xxControlCopy = 7,
        AD51xxControlWriteEEPROM = 8,
        AD51xxControlScale = 9,
        // Not specified = 10,
        AD51xxControlReset = 11,
        AD51xxControlShutdown = 12,
        AD51xxControlWriteControlRegister = 13
    };

    enum AD51xxAddress : uint16_t
    {
        AD51xxAddressRDAC1 = 0x00,
        AD51xxAddressEEPROM1 = 0x00,
        AD51xxAddressRDAC2 = 0x01,
        AD51xxAddressEEPROM2 = 0x02,
        AD51xxAddressAll = 0x0F
    };
    // This is not very clear from the Datashit - in fact the Datashit is quite spectacular in its un-helpfulness.
    // But I have proven this from guessed interpretation (see Table 11 of AD5142 Datashit) and experimentation...
    // To read EEPROM for channel 1 - use A1:A0 = 0:0
    // To read EEPROM for channel 2 - use A1:A0 = 1:0
    static constexpr AD51xxAddress eepromReadAddress[] = { AD51xxAddressEEPROM1, AD51xxAddressEEPROM2 };

    enum AD51xxRead : uint16_t
    {
        AD51xxReadInputRegister = 0,
        AD51xxReadEEPROM,
        AD51xxReadControlRegister,
        AD51xxReadRDAC
    };

    enum AD51xxCopy : uint16_t
    {
        AD51xxCopyEEPROMtoRDAC = 0,
        AD51xxCopyRDACtoEEPROM
    };

    enum AD51xxScale : uint16_t
    {
        AD51xxScaleBottom = 0,
        AD51xxScaleTop
    };

    enum AD51xxTopScaleMode : uint16_t
    {
        AD51xxTopScaleModeNormal = 0,
        AD51xxTopScaleModeShutdown
    };

    enum AD51xxBottomScaleMode : uint16_t
    {
        AD51xxBottomScaleModeExit = 0,
        AD51xxBottomScaleModeEnter
    };

    enum AD51xxShutdownMode : uint16_t
    {
        AD51xxShutdownModeNormal = 0,
        AD51xxShutdownModeShutdown
    };
    //******************************* END *****************************************
}
// namespace


// Class Implementation
using namespace HamJet::Drivers;

/// AD514xPotentiometerDriver SPI Constructor
///
AD514xPotentiometerDriver::AD514xPotentiometerDriver( enum Device device, SPIMasterDriver& spi, GPIODriver& csPort, uint_fast8_t csPin ) :
    _pspi( &spi ), _pcsPort( &csPort ), _pi2c( nullptr ),
    _I2CAddress( 0 ), _CSPin( csPin ),
    _disabledChannels( 0 ), _Device( device )
{
    if ( ChannelCapacity() <= _MaximumChannelCapacity )
    {
        // Don't perform a reset as that will glitch the output
        // Also don't bother trying to read and store any state as these are Output devices and are therefore most likely Mux'ed
        // If we need to read anything (e.g. to save wear 'n' tear on the EEPROM) we will do it as required...

        _status = ErrorOK;
    }
    else
    {
        // Invalid Device configuraion - this will disable all calls to the Driver
        _status = ErrorInvalidDevice;
    }
}

/// AD514xPotentiometerDriver I2C Constructor
///
AD514xPotentiometerDriver::AD514xPotentiometerDriver( enum Device device, I2CMasterDriver& i2c, uint16_t i2cAddress ) :
    _pspi( nullptr ), _pcsPort( nullptr ), _pi2c( &i2c ),
    _I2CAddress( i2cAddress ), _CSPin( 0 ),
    _disabledChannels( 0 ), _Device( device )
{
    // Only the AD5141 supports I2C communication
    if ( ( device == Device::AD5141 ) && ( ChannelCapacity() <= _MaximumChannelCapacity ))
    {
        // Don't perform a reset as that will glitch the output
        // Also don't bother trying to read and store any state as these are Output devices and are therefore most likely Mux'ed
        // If we need to read anything (e.g. to save wear 'n' tear on the EEPROM) we will do it as required...

        _status = ErrorOK;
    }
    else
    {
        // Invalid Device configuraion - this will disable all calls to the Driver
        _status = ErrorInvalidDevice;
    }
}

/// Enable the selected Potentiometer channel. Disabled channels are equivalent to 0 (i.e - steady inactive state).
///
bool AD514xPotentiometerDriver::Enable( uint16_t channel, bool enable )
{
    _DEBUG_ASSERT_( channel < ChannelCapacity() );
    if ( (channel < ChannelCapacity()) && (_status != ErrorInvalidDevice) )
    {
        _disabledChannels = ( _disabledChannels & ~( 1 << channel ) ) | ( !enable << channel );
        if ( !enable )
        {
            return Set( channel, 0 );
        }
        return true;
    }
    return false;
}

bool AD514xPotentiometerDriver::Set( uint16_t channel, uint16_t value )
{
    _DEBUG_ASSERT_( channel < ChannelCapacity() );
    if ( (channel < ChannelCapacity()) && (_status != ErrorInvalidDevice) )
    {
        // ALWAYS write the value to the RDAC if the channel is Enabled. According to the Datashit:
        // "The RDAC register is a standard logic register; there is no restriction on the number of changes allowed."
        if ( ( _disabledChannels & ( 1 << channel ) ) == 0 )
        {
            uint16_t denormalisedValue = DenormaliseFromBaseFSD( value );

            return Write( ( ( AD51xxControlWriteRDAC << BIT_POSN( CONTROL_MASK ) ) & CONTROL_MASK ) |
                          ( ( channel << BIT_POSN( ADDRESS_MASK ) ) & ADDRESS_MASK ) |
                          ( ( denormalisedValue << BIT_POSN( DATA_MASK ) ) & DATA_MASK ) );
        }
        else
        {
            // Do nothing, channel is disabled - failure
        }
    }
    return false;
}

bool AD514xPotentiometerDriver::Commit( uint16_t channel, uint16_t value )
{
    _DEBUG_ASSERT_( channel < ChannelCapacity() );
    if ( (channel < ChannelCapacity()) && (_status != ErrorInvalidDevice) )
    {
        // ALWAYS write the value to the RDAC if the channel is Enabled. According to the Datashit:
        // "The RDAC register is a standard logic register; there is no restriction on the number of changes allowed"
        if ( ( _disabledChannels & ( 1 << channel ) ) == 0 )
        {
            if ( Set( channel, value ) )
            {
                uint16_t denormalisedValue = DenormaliseFromBaseFSD( value );
                uint16_t currentValue;

                // Read the current EEPROM value and see if we need to update it...
                if ( Read( ( ( AD51xxControlRead << BIT_POSN( CONTROL_MASK ) ) & CONTROL_MASK ) |
                           ( ( eepromReadAddress[channel] << BIT_POSN( ADDRESS_MASK ) ) & ADDRESS_MASK ) |
                           ( ( AD51xxReadEEPROM << BIT_POSN( DATA_MASK ) ) & DATA_MASK ),
                           currentValue ) )
                {
                    // Only copy to the EEPROM if we're changing the EEPROM - to save wear and tear...
                    if ( currentValue != denormalisedValue )
                    {
                        return Write( ( ( AD51xxControlCopy << BIT_POSN( CONTROL_MASK ) ) & CONTROL_MASK ) |
                                      ( ( channel << BIT_POSN( ADDRESS_MASK ) ) & ADDRESS_MASK ) |
                                      ( ( AD51xxCopyRDACtoEEPROM << BIT_POSN( DATA_MASK ) ) & DATA_MASK ) );
                        // NOTE that according to the Datashit:
                        // "The storing off EEPROM data takes approximately 15 ms; during this time, the device is locked and does not acknowledge
                        // any new command"
                    }
                    else
                    {
                        // Do nothing, value is already set - success!
                        return true;
                    }
                }
                else
                {
                    // Couldn't read from the device - failure
                }
            }
            else
            {
                // Failed to set the RDAC - failure
            }
        }
        else
        {
            // Do nothing, channel is disabled - failure
        }
    }
    return false;
}

void AD514xPotentiometerDriver::Flush()
{
    // Driver currently doesn't need flushing, commands are sent when set.
}


bool AD514xPotentiometerDriver::Write( uint16_t command )
{
    bool success = false;

    if ( _pspi != nullptr )
    {
        // Select the chip (/SYNC = Low)
        if ( _pcsPort->Write( _CSPin, false ) )
        {
            // Send out the 16-bit command data 8 bits at a time.
            for ( uint32_t mask = 0xFF00; mask != 0; mask >>= 8 )
            {
                _pspi->Tx( ( command & mask ) >> BIT_POSN( mask ) );
            }
            success = true;
        }
        // Deselect the chip (/SYNC = High)
        (void)_pcsPort->Write( _CSPin, true );
        // This can only fail by failing to control the SYNC (CS)...
        _status = success ? ErrorOK : ErrorNoDevice;
    }
    else if ( _pi2c != nullptr )
    {
        uint32_t controlPlusAddressBits = ( ( command >> 8 ) & 0xFFuL );
        uint8_t dataBits = ( command & 0xFFuL );
        success = _pi2c->Write( _I2CAddress, controlPlusAddressBits, 1, &dataBits, 1 );
        _status = success ? ErrorOK : ErrorDevice;
    }
    else
    {
        _status = ErrorInvalid;
    }
    return success;
}

bool AD514xPotentiometerDriver::Read( uint16_t command, uint16_t& response )
{
    // Pretend to be a non-functional SPI/I2C Bus on failure...
    response = 0xFFFF;
    bool success = false;

    if ( _pspi != nullptr )
    {
        // Select the chip (/SYNC = Low)
        if ( _pcsPort->Write( _CSPin, false ) )
        {
            // Send out the 16-bit command data 8 bits at a time
            for ( uint32_t mask = 0xFF00; mask != 0; mask >>= 8 )
            {
                _pspi->Tx( ( command & mask ) >> BIT_POSN( mask ) );
            }
        }
        // Deselect the chip (/SYNC = High)
        if ( _pcsPort->Write( _CSPin, true ) )
        {
            // Select the chip (/SYNC = Low)
            if ( _pcsPort->Write( _CSPin, false ) )
            {
                // Read back the 16-bit response data 8 bits at a time
                for ( uint32_t mask = 0xFF00; mask != 0; mask >>= 8 )
                {
                    response = (response & ~mask ) | (_pspi->Rx() << BIT_POSN( mask ));
                }
                success = true;
            }
            // Deselect the chip (/SYNC = High)
            (void)_pcsPort->Write( _CSPin, true );
        }
        // This can only fail by failing to control the SYNC (CS)...
        _status = success ? ErrorOK : ErrorNoDevice;
    }
    else if ( _pi2c != nullptr )
    {
        uint8_t rxData[2];
        // Swap the Byte Order
        command = ((command >> 8) & 0xFF) | ((command << 8) & 0xFF00);
        if ( _pi2c->Read( _I2CAddress, command, 2, rxData, 2 ) )
        {
            // Answer actually comes back as Little-Endian (or maybe just as 8-bit - the Datashit is unclear...)
            response = (((uint16_t)rxData[1] << 8) & 0xFF00) | ((uint16_t)rxData[0] & 0xFF);
            success = true;
        }
        _status = success ? ErrorOK : ErrorDevice;
    }
    else
    {
        _status = ErrorInvalid;
    }
    return success;
}
