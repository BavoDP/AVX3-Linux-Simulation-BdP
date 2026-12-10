/// Analog Devices AD575x AAC Driver.
///
/// Designed for the AD5750 and AD5751 devices.
/// SPI controlled single channel voltage or current analogue-to-analogue converter.
///

// Includes
#include <stdint.h>

#include "HJHAL/AD575xAACDriver.h"

#include "HJDataUtilities/BitArithmetic.h"
#include "HJDataUtilities/Convert.h"

#include "HamRTime/Diagnostics/Debug.h"

using namespace HamJet::Types::HJTypes;
using namespace HamJet::Data::Utilities;


// Defines

/********************  Bit definition for common registers  ********************/
#define ADDRESS                              ((uint16_t)0xE000)            /*!< Address */
#define A2                                   ((uint16_t)0x8000)            /*!< Address bit 2 */
#define A1                                   ((uint16_t)0x4000)            /*!< Address bit 1 */
#define A0                                   ((uint16_t)0x2000)            /*!< Address bit 0 */
#define READ                                 ((uint16_t)0x1000)            /*!< Read / !Write */
#define OUTPUT_CONFIG                        ((uint16_t)0x0780)            /*!< Output configuration */
#define R3                                   ((uint16_t)0x0400)            /*!< Output configuration bit 3 */
#define R2                                   ((uint16_t)0x0200)            /*!< Output configuration bit 2 */
#define R1                                   ((uint16_t)0x0100)            /*!< Output configuration bit 1 */
#define R0                                   ((uint16_t)0x0080)            /*!< Output configuration bit 0 */
#define CLRSEL                               ((uint16_t)0x0040)            /*!< Clear mode */
#define OUTEN                                ((uint16_t)0x0020)            /*!< Output enable */

/********************  Bit definition for control register  ********************/
#define CONTROL_CLEAR                        ((uint16_t)0x0010)            /*!< Software clear */
#define CONTROL_RST                          ((uint16_t)0x0008)            /*!< Internal / External current sense resistor */
#define CONTROL_RESET                        ((uint16_t)0x0004)            /*!< Reset to power-on state */

/********************  Bit definition for status register  ********************/
#define STATUS_RST                           ((uint16_t)0x0010)            /*!< Software clear */
#define STATUS_PEC_ERROR                     ((uint16_t)0x0008)            /*!< Communications CRC error */
#define STATUS_OVER_TEMP                     ((uint16_t)0x0004)            /*!< AD5751 core over temperature */
#define STATUS_IOUT_FAULT                    ((uint16_t)0x0002)            /*!< Open circuit on IOUT */
#define STATUS_VOUT_FAULT                    ((uint16_t)0x0001)            /*!< Short circuit on VOUT */

/********************  Bit definition for unused register  ********************/
#define D12                                  ((uint16_t)0x1000)            /*!< Always 1 in a read operation */
#define D11                                  ((uint16_t)0x0800)            /*!< Always 0 in a read operation */


// Class Implementation
using namespace HamJet::Drivers;

// "If a constexpr static data member (since C++11) is odr-used,
//  a definition at namespace scope is still required, but it cannot have an initializer.
//  This definition is deprecated for constexpr data members (since C++17)."
constexpr Voltage AD575xAACDriver::_TwoVoltsFive;
constexpr Voltage AD575xAACDriver::_FiveVolts;
constexpr Voltage AD575xAACDriver::_SixVolts;
constexpr Voltage AD575xAACDriver::_TenVolts;
constexpr Voltage AD575xAACDriver::_TwelveVolts;
constexpr CurrentUltraLow AD575xAACDriver::_ZeroMilliAmps;
constexpr CurrentUltraLow AD575xAACDriver::_FourMilliAmps;
constexpr CurrentUltraLow AD575xAACDriver::_TwentyMilliAmps;
constexpr CurrentUltraLow AD575xAACDriver::_TwentyFourMilliAmps;


// PENDING:(WLF:) I think we should stop configuring these on construction, and should
// force use of ConfigureOutput() instead...
/// AD5751AACDriver Constructor
///
AD575xAACDriver::AD575xAACDriver( uint8_t address, SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin, enum Config config ) :
    _config( static_cast<Config>( config & ~( Config::Initial ) ) ),
    _outputIsEnabled( false ),
    _address( address ),
    _spi( spi ),
    _csPort( csPort ),
    _csPin( csPin )
{
    _DEBUG_ASSERT_( _address < 8 );

    // Make sure no-one has tried to mix 'Unconfigured' with anything else...
    if ( ( config & Config::UnconfiguredFlag ) != 0 )
    {
        _config = Config::Unconfigured;
    }
    _outputIsEnabled = ( ( config & Initial ) == InitialEnabled );
    Configure();
}

bool AD575xAACDriver::Enable( uint16_t channel, bool enable )
{
    _DEBUG_ASSERT_( channel < ChannelCapacity );
    if ( channel < ChannelCapacity )
    {
        // Only allow 'enable' IF we have a valid Config...
        _outputIsEnabled = ( ( _config & Config::UnconfiguredFlag ) == 0 ) ? enable : false;
    }
    Configure();
    return ( _status == ErrorOK );
}

void AD575xAACDriver::Flush()
{
    // Driver currently doesn't need flushing, register is
    // set on demand.
}


bool AD575xAACDriver::ConfigureOutput( uint16_t channel, Voltage& maxVoltage, bool isBipolar )
{
    _DEBUG_ASSERT_( channel < ChannelCapacity );
    if ( channel >= ChannelCapacity )
    {
        maxVoltage = Voltage::Error;
        return false;
    }

    Config newConfig = Config::Unconfigured;

    if ( !HamJet::Types::IsInRange( maxVoltage ) )
    {
        maxVoltage = Voltage::Error;
    }
    // +/-2.5 V Range
    else if ( maxVoltage <= _TwoVoltsFive && isBipolar )
    {
        maxVoltage = _TwoVoltsFive;
        newConfig = OutputPlusMinus2V5;
    }
    // 0-5 V or +/-5 V Range
    else if ( maxVoltage <= _FiveVolts )
    {
        maxVoltage = _FiveVolts;
        newConfig = isBipolar ? Config::OutputPlusMinus5V : Config::Output0to5V;
    }
    // 0-6 V or +/-6 V Range
    else if ( maxVoltage <= _SixVolts )
    {
        maxVoltage = _SixVolts;
        newConfig = isBipolar ? Config::OutputPlusMinus6V : Config::Output0to6V;
    }
    // 0-10 V or +/-10 V Range
    else if ( maxVoltage <= _TenVolts )
    {
        maxVoltage = _TenVolts;
        newConfig = isBipolar ? Config::OutputPlusMinus10V : Config::Output0to10V;
    }
    // 0-12 V or +/-12 V Range
    else if ( maxVoltage <= _TwelveVolts )
    {
        maxVoltage = _TwelveVolts;
        newConfig = isBipolar ? Config::OutputPlusMinus12V : Config::Output0to12V;
    }
    else
    {
        maxVoltage = Voltage::Error;
    }
    // Invalid configs will disable the device (and keep it that way)
    Reconfigure( channel, newConfig );
    return ( _status == ErrorOK );
}

bool AD575xAACDriver::ConfigureOutput( uint16_t channel, CurrentUltraLow& minCurrent, CurrentUltraLow& maxCurrent )
{
    _DEBUG_ASSERT_( channel < ChannelCapacity );
    if ( channel >= ChannelCapacity )
    {
        minCurrent = maxCurrent = CurrentUltraLow::Error;
        return false;
    }

    Config newConfig = Config::Unconfigured;

    // For now we ALWAYS use the Internal Sense Resistor - if we ever need to support an External
    // one, that should probably be done through the HAL at construction

    if ( !HamJet::Types::IsInRange( minCurrent ) ||
         !HamJet::Types::IsInRange( maxCurrent ) ||
         ( minCurrent >= maxCurrent ) )
    {
        minCurrent = maxCurrent = CurrentUltraLow::Error;
    }
    // 23/11/2018: CJ says that MECS encountered issues where they required 4-23mA to get full throttle.
    // It is unclear whether this was down to the ECU or the MECS current control circuitry.
    // Using the 4-20mA as specified for now, but be aware that this may not be sufficient.
    else if ( maxCurrent <= _TwentyMilliAmps )
    {
        maxCurrent = _TwentyMilliAmps;
        // 4-20 mA Range
        if ( _FourMilliAmps <= minCurrent )
        {
            minCurrent = _FourMilliAmps;
            newConfig = static_cast<Config>( Config::Output4to20mA + Config::CurrentSenseInternal );
        }
        // 0-20 mA Range
        else
        {
            minCurrent = _ZeroMilliAmps;
            newConfig = static_cast<Config>( Config::Output0to20mA + Config::CurrentSenseInternal );
        }
    }
    // 0-24 mA Range
    else if ( maxCurrent <= _TwentyFourMilliAmps )
    {
        maxCurrent = _TwentyFourMilliAmps;
        minCurrent = _ZeroMilliAmps;
        newConfig = static_cast<Config>( Config::Output0to24mA + Config::CurrentSenseInternal );
    }
    else
    {
        minCurrent = maxCurrent = CurrentUltraLow::Error;
    }
    // Invalid configs will disable the device (and keep it that way)
    Reconfigure( channel, newConfig );
    return HamJet::Types::IsInRange( maxCurrent ) && ( _status == ErrorOK );
}


void AD575xAACDriver::Reconfigure( uint16_t channel, enum Config newConfig )
{
    if ( _config != newConfig )
    {
        // From the Datasheet: "It is recommended that the output be disabled when changing the ranges"
        // Therefore - Disable the output with the existing config:
        bool outputWasEnabled = _outputIsEnabled;
        Enable( channel, false );
        // Then set the new config and re-enable if required:
        _config = static_cast<Config>( _config & ~( Config::UnconfiguredFlag + Config::CurrentSense + Config::Output ) );
        _config = static_cast<Config>( _config | ( newConfig & ( Config::UnconfiguredFlag + Config::CurrentSense + Config::Output ) ) );
        Enable( channel, outputWasEnabled );
    }
}

void AD575xAACDriver::Configure()
{
    constexpr uint32_t AddressBitPosn = BIT_POSN( ADDRESS );
    constexpr uint32_t OutputBitPosn = BIT_POSN( OUTPUT_CONFIG );
    constexpr uint32_t OutputEnableBitPosn = BIT_POSN( OUTEN );
    constexpr uint32_t RsetBitPosn = BIT_POSN( CONTROL_RST );

    // This will update Status
    // NOTE that '_outputIsEnabled' can never be 'true' if we're "Unconfigured"...
    LoadAndCheck( ( ( _address << AddressBitPosn ) & ADDRESS ) |
                  ( ( ( _config & Output ) << OutputBitPosn ) & OUTPUT_CONFIG ) |
                  ( ( ( _outputIsEnabled ? 1 : 0 ) << OutputEnableBitPosn ) & OUTEN ) |
                  ( ( ( ( _config & Config::CurrentSense ) == CurrentSenseInternal ? 1 : 0 ) << RsetBitPosn ) & CONTROL_RST ) );
}

void AD575xAACDriver::LoadAndCheck( uint16_t data )
{
    uint16_t deviceStatus = TxRx( data | READ );

    if ( ( deviceStatus & ( STATUS_PEC_ERROR | STATUS_OVER_TEMP | STATUS_IOUT_FAULT | STATUS_VOUT_FAULT ) ) != 0 )
    {
        _status = ErrorDevice;
    }
    else if ( ( ( deviceStatus & D11 ) != 0 ) || ( ( deviceStatus & D12 ) != D12 ) )
    {
        // D11 should always be 0 and D12 should always be 1. If not then we did not read the device successfully
        _status = ErrorInternal;
    }
    else if ( ( _config & Config::UnconfiguredFlag ) != 0 )
    {
        _status = ErrorNotInitialised;
    }
    else
    {
        _status = ErrorOK;
    }
}

uint16_t AD575xAACDriver::TxRx( uint16_t data )
{
    uint16_t response = 0;

    // Select the chip (/SYNC = Low)
    _csPort.Write( _csPin, false );

    // Send out the 16-bit register 8 bits at a time.
    for ( uint16_t mask = 0xFF00; mask != 0; mask >>= 8 )
    {
        uint8_t rx = _spi.TxRx( ( data & mask ) >> BIT_POSN( mask ) );
        response |= (uint16_t)( (uint16_t)rx << BIT_POSN( mask ) );
    }

    // Deselect the chip (/SYNC = High)
    _csPort.Write( _csPin, true );

    return response;
}
