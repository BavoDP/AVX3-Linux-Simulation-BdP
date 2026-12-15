/// Driver for the I2C-based PCA9532PW PWM/GPIO Expander chip.
/// It masquerades as BOTH a GPIO Driver AND a PWM Driver.
/// It is initialized like a GPIO Driver.
///
/// @file   PCA9532PWMGPIODriver.cpp
/// @date   11/09/2017
///

// Includes
#include <stdint.h>

#include "HJHAL/PCA9532PWMGPIODriver.h"

#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Debug.h"

#include "HJDataUtilities/BitArithmetic.h"

using HamJet::Drivers::PCA9532PWMGPIODriver;
using namespace HamJet::RTE::Timing;


// Defines
#define LEDx_SELECTOR_WIDTH_IN_BITS  (BIT_POSN((LEDSelector::Mask + 1)))


// Class Implementation

/// PCA9532PWMGPIODriver Constructor
///
PCA9532PWMGPIODriver::PCA9532PWMGPIODriver( HamJet::Drivers::I2CMasterDriver& i2c, uint16_t i2cAddress,const GPIODriver::Config* pconfigs, uint32_t nconfigs )
    : _i2cDriver( i2c ), _I2CAddress( i2cAddress ),
    _pinConfig( 0uL ), _pwmData( 0uL), _ledSelectors( 0uL ), _lastInputReadTicks( 0uL ), _inputDataIsValid( false ),
    _writeErrors( 0 ), _readErrors( 0 )
{
    _DEBUG_ASSERT_( pconfigs != nullptr );
    _DEBUG_ASSERT_( nconfigs == MaxPinsPerPort );

    if ( (pconfigs == nullptr) || (nconfigs != MaxPinsPerPort) )
    {
        return;
    }

    // Initialize PWM0 and PWM1 to MAX Frequency (152 Hz) and OFF
    // (This means setting PWM0/1 to '0' and PSC0/1 to '0')
    (void)WritePWMSetupToI2C( _pwmData );

    // Initialize Pins and store for later use
    for (int_fast8_t i = (MaxPinsPerPort - 1); i >= 0; i--)
    {
        _pinConfig <<= LEDx_SELECTOR_WIDTH_IN_BITS;
        _ledSelectors <<= LEDx_SELECTOR_WIDTH_IN_BITS;

        switch (pconfigs[i] & Config::Type)
        {
        case Config::TypeInput:
            // No Pull-Up/Pull-Down available...
            _DEBUG_ASSERT_( (pconfigs[i] & Config::Pull) == Config::PullNone );
            // Record as "Input"
            _pinConfig |= LEDSelector::Input;
            // Output = High-Z (LED off)
            _ledSelectors |= LEDSelector::HighZ;
            break;

        case Config::TypeOutput:
            // Only Open-Drain available...
            _DEBUG_ASSERT_( (pconfigs[i] & Config::Mode) == Config::ModeOpenDrain );
            // Record as "Output"
            _pinConfig |= LEDSelector::Output;
            if ((pconfigs[i] & Config::Initial) == Config::InitialLow)
            {
                // Output = Set LOW (LED on) - effectively pull LOW
                _ledSelectors |= LEDSelector::OutputLOW;
            }
            else
            {
                // Output = High-Z (LED off) - effectively Float HIGH
                _ledSelectors |= LEDSelector::HighZ;
            }
            break;

        case Config::TypeAlternate:
            // Alternate0 = PWM0 / Alternate1 = PWM1
            if ( (pconfigs[i] & Config::Alternate) == Config::Alternate0 )
            {
                // Output = Blink at PWM0 rate
                _pinConfig |= LEDSelector::BlinkPWM0;
                _ledSelectors |= LEDSelector::HighZ;
            }
            else if ( (pconfigs[i] & Config::Alternate) == Config::Alternate1 )
            {
                // Output = Blink at PWM1 rate
                _pinConfig |= LEDSelector::BlinkPWM1;
                _ledSelectors |= LEDSelector::HighZ;
            }
            else
            {
                // Unsupported...
                _DEBUG_ASSERT_(false);
            }
            break;

        default:
            {
                // Unsupported Type...
                _DEBUG_ASSERT_(false);
            }
        }
    }
    // Make it so...
    (void)WriteLEDSelectorsToI2C( _ledSelectors, true );
}


/// @see PWMDriver::Enable()
///
bool PCA9532PWMGPIODriver::Enable( uint16_t channel, bool enable )
{
    // Sanity check - Abort if non-existent Pin (this may be a programming error)
    if ( channel >= MaxPinsPerPort )
    {
        return false;
    }

    bool success = false;
    // Make a copy of the 'LS0-LS3' 32-bit word
    uint32_t newLEDSelectors = _ledSelectors;

    if ( ((_pinConfig >> (channel * LEDx_SELECTOR_WIDTH_IN_BITS)) & LEDSelector::Mask) == LEDSelector::BlinkPWM0 )
    {
        newLEDSelectors &= ~( LEDSelector::Mask << (channel * LEDx_SELECTOR_WIDTH_IN_BITS) );
        // Set the new value for the LEDx - 'High-Z' if OFF, and 'Blink @ PWM0' if ON
        newLEDSelectors |= enable ? ( LEDSelector::BlinkPWM0 << (channel * LEDx_SELECTOR_WIDTH_IN_BITS) ) : ( LEDSelector::HighZ << (channel * LEDx_SELECTOR_WIDTH_IN_BITS) );
        success = true;
    }
    else if ( ((_pinConfig >> (channel * LEDx_SELECTOR_WIDTH_IN_BITS)) & LEDSelector::Mask) == LEDSelector::BlinkPWM1 )
    {
        newLEDSelectors &= ~( LEDSelector::Mask << (channel * LEDx_SELECTOR_WIDTH_IN_BITS) );
        // Set the new value for the LEDx - 'High-Z' if OFF, and 'Blink @ PWM1' if ON
        newLEDSelectors |= enable ? ( LEDSelector::BlinkPWM1 << (channel * LEDx_SELECTOR_WIDTH_IN_BITS) ) : ( LEDSelector::HighZ << (channel * LEDx_SELECTOR_WIDTH_IN_BITS) );
        success = true;
    }
    else
    {
        // Not a PWM Pin - change nothing and return 'Error'...
    }

    if ( newLEDSelectors != _ledSelectors )
    {
        // This will get written on the next Flush()
        _ledSelectors = newLEDSelectors;
    }
    return success;
}

/// @see PWMDriver::SetFrequency()
///
bool PCA9532PWMGPIODriver::SetFrequency( uint32_t hertz )
{
    static_assert( MinFrequencyLimit != 0, "PCA9532PWMGPIODriver::SetFrequency() is no longer protected against divide-by-zero" );

    bool success = false;
    // This also protects against divide-by-zero (thanks to the static_assert() above)
    if ( (MinFrequencyLimit <= hertz) && (hertz <= MaxFrequencyLimit) )
    {
        // Convert from Frequency to Prescaler to get the desired Period
        // From the PCA9532 Data Sheet - "The period of BLINK0 = (PSCx + 1) / 152."
        uint32_t prescaler = (MaxFrequencyLimit / hertz) - 1;
        // Write BOTH Prescalers - PWMDriver API forces same Freq for all PWMs
        // This will get written on the next Flush()
        _pwmData = (_pwmData & ~_PWMDataPSCxMask) | (prescaler << _PWMDataPSC1BitPosition) | (prescaler << _PWMDataPSC0BitPosition);

        success = true;
    }
    else
    {
        // Invalid Frequency - Error!
    }
    return success;
}

/// @see PWMDriver::SetDutyCycle()
///
bool PCA9532PWMGPIODriver::SetDutyCycle( uint16_t channel, uint16_t dutyCycle )
{
    // Sanity check - Abort if non-existent Pin (this may be a programming error)
    if ( channel >= MaxPinsPerPort )
    {
        return false;
    }

    bool success = false;
    // De-normalise the Duty Cycle from generic PWM (0 - 0xFFFF) to specific device (0 - 0xFF)
    uint32_t scaledDutyCycle = (dutyCycle == BaseFSD) ? (uint32_t)FSD() : ((uint32_t)dutyCycle * ((uint32_t)FSD() + 1uL)) / (uint32_t)BaseFSD;

    // Determine which PWMx to change by the Pin index
    // This will get written on the next Flush()
    // NOTE that this will change ALL other Pins on the same PWM (PWM0 or PWM1)
    // 'Tis just the way 'tis...
    if ( ((_pinConfig >> (channel * LEDx_SELECTOR_WIDTH_IN_BITS)) & LEDSelector::Mask) == LEDSelector::BlinkPWM0 )
    {
        _pwmData = (_pwmData & ~_PWMDataPWM0Mask) | (scaledDutyCycle << _PWMDataPWM0BitPosition);
        success = true;
    }
    else if ( ((_pinConfig >> (channel * LEDx_SELECTOR_WIDTH_IN_BITS)) & LEDSelector::Mask) == LEDSelector::BlinkPWM1 )
    {
        _pwmData = (_pwmData & ~_PWMDataPWM1Mask) | (scaledDutyCycle << _PWMDataPWM1BitPosition);
        success = true;
    }
    else
    {
        // Not a PWM Pin - change nothing and return 'Error'...
    }
    return success;
}

/// @see PWMDriver::Flush()
///
bool PCA9532PWMGPIODriver::Flush()
{
    bool success = true;
    success = WritePWMSetupToI2C( _pwmData ) && success;
    success = WriteLEDSelectorsToI2C( _ledSelectors, false ) && success;
    return success;
}


/// @see GPIODriver::Read()
///
bool PCA9532PWMGPIODriver::Read( uint32_t pin, bool& reading )
{
    // Sanity check - Abort if non-existent Pin (this may be a programming error)
    if ( pin >= MaxPinsPerPort )
    {
        return false;
    }

    _inputDataIsValid = _inputDataIsValid && ((SystemTick::GetTickCount() - _lastInputReadTicks) <= _StaleInputDataTicks);
    if ( !_inputDataIsValid  )
    {
        uint16_t inputs;

        // Attempt to read the INPUT0 and INPUT1 Registers
        // NOTE that ALL pins are readable - regardless of their configuration...
        if ( ReadInputsFromI2C( inputs ) )
        {
            _inputs = inputs;
            _inputDataIsValid = true;
            _lastInputReadTicks = SystemTick::GetTickCount();
        }
    }
    if ( _inputDataIsValid )
    {
        reading = ( (_inputs >> pin) & 1 ) == 1;
    }
    return _inputDataIsValid;
}

/// @see    GPIODriver::Write()
///
bool PCA9532PWMGPIODriver::Write( uint32_t pin, bool active )
{
    return WriteMultiple(&pin, &active, 1);
}

bool PCA9532PWMGPIODriver::WriteMultiple( const uint32_t* ppins, const bool* pstates, uint32_t count )
{
    // Make a copy of the 'LS0-LS3' 32-bit word
    uint32_t newLEDSelectors = _ledSelectors;
    bool success = true;
    for ( uint32_t i=0; i<count; i++ )
    {
        const uint32_t pin = ppins[i];
        const bool active = pstates[i];
        if ( ( pin < MaxPinsPerPort ) &&
                ( ( _pinConfig >> ( pin * LEDx_SELECTOR_WIDTH_IN_BITS ) ) & LEDSelector::Mask ) == LEDSelector::Output )
        {
            newLEDSelectors &= ~( LEDSelector::Mask << ( pin * LEDx_SELECTOR_WIDTH_IN_BITS ) );
            // Set the new value for the LEDx - 'High-Z' (Float HIGH) if ON, and 'Output LOW' (Pull LOW) if OFF
            newLEDSelectors |= active ? ( LEDSelector::HighZ << ( pin * LEDx_SELECTOR_WIDTH_IN_BITS ) ) : ( LEDSelector::OutputLOW << ( pin * LEDx_SELECTOR_WIDTH_IN_BITS ) );
        }
        else
        {
            // Not a valid Output Pin - Ignore it (still set the rest of the pins) and return false...
            success = false;
        }
    }

    if (newLEDSelectors != _ledSelectors)
    {
        // Attempt to make it so...
        if ( WriteLEDSelectorsToI2C( newLEDSelectors, true ) )
        {
            _ledSelectors = newLEDSelectors;
        }
        else
        {
            success = false;
        }
    }
    return success;
}


/// @see    GPIODriver::Toggle()
///
bool PCA9532PWMGPIODriver::Toggle( uint32_t pin )
{
    // Sanity check - Abort if non-existent Pin (this may be a programming error)
    if ( pin >= MaxPinsPerPort )
    {
        return false;
    }

    bool success = false;
    // Make a copy of the 'LS0-LS3' 32-bit word
    uint32_t newLEDSelectors = _ledSelectors;

    if ( ((_pinConfig >> (pin * LEDx_SELECTOR_WIDTH_IN_BITS)) & LEDSelector::Mask) == LEDSelector::Output )
    {
        // If the Output Pin is currently set to 'Output LOW' - then the new state will be 'Active' (High-Z or "Float HIGH")
        bool makeActive = ( (newLEDSelectors >> (pin * LEDx_SELECTOR_WIDTH_IN_BITS)) & LEDSelector::Mask ) == LEDSelector::OutputLOW;

        newLEDSelectors &= ~( LEDSelector::Mask << (pin * LEDx_SELECTOR_WIDTH_IN_BITS) );
        // Set the new value for the LEDx - 'High-Z' (Float HIGH) if ON, and 'Output LOW' (Pull LOW) if OFF
        newLEDSelectors |= makeActive ? ( LEDSelector::HighZ << (pin * LEDx_SELECTOR_WIDTH_IN_BITS) ) : ( LEDSelector::OutputLOW << (pin * LEDx_SELECTOR_WIDTH_IN_BITS) );

        // GPIODriver's have no Flush() - we need to write this NOW!
        // By definition - this MUST have changed the LED Selectors (you're TOGGLING it FFS)...
        // Attempt to make it so...
        success = WriteLEDSelectorsToI2C( newLEDSelectors, true );
        if ( success )
        {
            _ledSelectors = newLEDSelectors;
        }
    }
    else
    {
        // Not an Output Pin - change nothing and return 'Error'...
    }
    return success;
}


bool PCA9532PWMGPIODriver::WritePWMSetupToI2C( uint32_t pwmData )
{
    bool success = false;
    uint32_t retries = _I2CRetryCount;
    do
    {
        success = _i2cDriver.Write( _I2CAddress, Registers::PSC0 + Registers::AutoInc, 1, (uint8_t*)&pwmData, 4 );
    } while ( !success && (--retries != 0) );

    if ( !success )
    {
        _writeErrors++;
    }
    // These are ALWAYS PWMDriver operations...
    PWMDriver::_status = success ? ErrorNo::ErrorOK : ErrorNo::ErrorDevice;
    return success;
}

bool PCA9532PWMGPIODriver::WriteLEDSelectorsToI2C( uint32_t ledSelectorsData, bool gpioOperation )
{
    bool success = false;
    uint32_t retries = _I2CRetryCount;
    do
    {
        success = _i2cDriver.Write( _I2CAddress, Registers::LS0 + Registers::AutoInc, 1, (uint8_t*)&ledSelectorsData, 4 );
    } while ( !success && (--retries != 0) );

    if ( !success )
    {
        _writeErrors++;
    }
    if ( gpioOperation )
    {
        GPIODriver::_status = success ? ErrorNo::ErrorOK : ErrorNo::ErrorDevice;
    }
    else
    {
        PWMDriver::_status = success ? ErrorNo::ErrorOK : ErrorNo::ErrorDevice;
    }
    return success;
}


bool PCA9532PWMGPIODriver::ReadInputsFromI2C( uint16_t& data )
{
    bool success = false;
    uint32_t retries = _I2CRetryCount;
    do
    {
        // From the PCA9532 Datasheet:
        // "When Auto-Increment flag is set (AI = 1) and a read sequence is initiated, the sequence
        // must start by reading a register different from the INPUT0 register"
        // (B3 B2 B1 B0 != 0 0 0 0).
        // Therefore, manually read the two bytes rather than using AutoInc.
        success = _i2cDriver.Read( _I2CAddress, Registers::INPUT0, 1, reinterpret_cast<uint8_t*>( &data ), 1 );
        success = success && _i2cDriver.Read( _I2CAddress, Registers::INPUT1, 1, reinterpret_cast<uint8_t*>( &data ) + 1, 1 );
    } while ( !success && (--retries != 0) );

    if ( !success )
    {
        _readErrors++;
    }
    // These are ALWAYS GPIODriver operations...
    GPIODriver::_status = success ? ErrorNo::ErrorOK : ErrorNo::ErrorDevice;
    return success;
}
