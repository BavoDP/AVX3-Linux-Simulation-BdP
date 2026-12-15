///  PCA9655E GPIO Expander Driver
///
/// @file   PCA9655EGPIODriver.h
/// @date   24/05/2016
///

// Includes
#include <stdint.h>

#include "HJHAL/PCA9655EGPIODriver.h"

#include "HamRTime/Timing/SystemTick.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HamRTime/Diagnostics/Trace.h"

using HamJet::Drivers::PCA9655EGPIODriver;
using namespace HamJet::RTE::Timing;

// Defines

// Class Implementation

/// PCA9655EGPIODriver Constructor
///
PCA9655EGPIODriver::PCA9655EGPIODriver(I2CMasterDriver& i2c, uint16_t i2cAddress, GPIODriver::Config* pconfigs, uint32_t nconfigs)
    : _i2cDriver(i2c), _I2CAddress(i2cAddress),
    _inputState{ InputData{ Command::Input0 },
                 InputData{ Command::Input1 } },
    _writeErrors(0), _readErrors(0)
{
    _TRACE_ASSERT_(pconfigs != nullptr);
    _TRACE_ASSERT_(nconfigs == MaxPinsPerPort);

    // Initialise pins
    uint16_t config16 = 0x0000;
    uint16_t initialState16 = 0x0000;

    for (uint32_t pin = 0; pin < nconfigs; pin++)
    {
        Config config = pconfigs[pin];

        if ((config & Config::Type) == Config::TypeOutput)
        {
            config16 &= ~(1 << pin);

        }
        else if ((config & Config::Type) == Config::TypeInput)
        {
            if ((config & Config::Pull) == Config::PullUp)
            {
                // Setting pin as an input automatically configures it with a pullup
                config16 |= (1 << pin);
            }
            else
            {
                _DEBUG_ASSERT_(false);
            }
        }
        else
        {
            // Unknown/unsupported config
            _DEBUG_ASSERT_(false);
        }

        // Now set-up the Initial State
        if ((config & Config::Initial) == Config::InitialHigh)
        {
            initialState16 |= (1 << pin);
        }
        else if ((config & Config::Initial) == Config::InitialLow)
        {
            initialState16 &= ~(1 << pin);
        }
        else
        {
            // Can't ever happen - 'Initial' is a single bit
            _DEBUG_ASSERT_(false);
        }
    }

    _configuration[0] = config16 & 0x00FF;
    _configuration[1] = config16 >> 8;
    _outputState[0] = initialState16 & 0x00FF;
    _outputState[1] = initialState16 >> 8;

    // Wries to the PCA9655E I/O Expander
    // Do the Output Registers FIRST to avoid glitches on the Pins when we configure them
    if (!_i2cDriver.Write(_I2CAddress, (uint32_t)Command::Output0, 1, _outputState, _NumInternalPorts))
    {
        _writeErrors++;
        _status = ErrorNo::ErrorDevice;
    }
    // Init!
    Reinitialise();
}

bool PCA9655EGPIODriver::Reinitialise()
{
    // Re-set the configuration
    if ( !_i2cDriver.Write( _I2CAddress, (uint32_t) Command::Configuration0, 1, _configuration, _NumInternalPorts ) )
    {
        _writeErrors++;
        _status = ErrorNo::ErrorDevice;
        return false;
    }
    return true;
}

/// @see GPIODriver::Read()
///
bool PCA9655EGPIODriver::Read(uint32_t pin, bool& reading)
{
    // Check if we have a valid pin number, if not - return
    if (pin >= MaxPinsPerPort)
    {
        _DEBUG_ASSERT_(false);
        _status = ErrorNo::ErrorIllegal;
        return false;
    }

    InputData& data = ( pin < 8 ) ? _inputState[0] : _inputState[1];

    uint32_t tickCount = SystemTick::GetTickCount();
    if ( data.ReadIsDue( tickCount ) )
    {
        uint8_t inputStates;
        bool success = _i2cDriver.Read(_I2CAddress, (uint32_t)data.InputCommand, 1, &inputStates, 1);
        // If the read fails, re-try once more after a re-init.
        if ( !success )
        {
            Reinitialise();
            success = _i2cDriver.Read(_I2CAddress, (uint32_t)data.InputCommand, 1, &inputStates, 1);
        }
        data.SetReadResult( success, inputStates, tickCount );
    }

    if ( data.IsValid() )
    {
        reading = ((data.State) >> (pin % 8)) & 1;
        _status = ErrorNo::ErrorOK;
    }
    else
    {
        _readErrors++;
        _status = ErrorNo::ErrorDevice;
    }

    return data.IsValid();

}

/// @see GPIODriver::Write()
///
bool PCA9655EGPIODriver::Write(uint32_t pin, bool active)
{
    return WriteMultiple(&pin, &active, 1);
}

bool PCA9655EGPIODriver::WriteMultiple( const uint32_t* ppins, const bool *pstates, uint32_t count )
{
    bool success = true;
    for ( uint32_t i=0; i < count; i++ )
    {
        uint32_t pin = ppins[i];
        bool active = pstates[i];
        // Check if we have a valid pin number, if not - ignore this pin and return false,
        // but still write the other pins
        if ( pin >= MaxPinsPerPort )
        {
            _DEBUG_ASSERT_(false);
            _status = ErrorNo::ErrorIllegal;
            success = false;
        }
        else
        {
            // Since a write writes to a whole port, we need to update our local copy of
            // the Port's output state. We need a local copy as this device is multiplexed
            // and we can't rely on the other side to have set it up correctly.
            uint8_t* pport = pin < 8 ? &_outputState[0] : &_outputState[1];
            if (active)
            {
                *pport |= (1 << (pin % 8));
            }
            else
            {
                *pport &= ~(1 << (pin % 8));
            }
        }
    }

    if (!_i2cDriver.Write(_I2CAddress, (uint32_t)Command::Output0, 1, _outputState, _NumInternalPorts))
    {
        _writeErrors++;
        _status = ErrorNo::ErrorDevice;
        success = false;
    }
    // PENDING (AX): PCXU and DPIU re-init the device on Mux switched. This is also used in the PCUPropulsionLine.
    //               To minimise the re-testing required, I'm leaving this here unchanged. Look for opportunity to
    //               remove this.
    // PENDING / Update (AX): It looks like the one off re-init might not be enough. If the re-init fails, it will
    //                        leave the device in a faulty state until the next time mux changes. A re-init on read
    //                        failure is added. #10001
    // Reinitialise the device. We are doing this because of the multiplexed PCA9655E devices
    // in AVX3 PCUmain. Only the device that we are in control of is initialised - we don't
    // know if the other device has been initialised.
    // Do this AFTER writing to the Output Registers to avoid glitches on the Pins when we re-configure them.
    // Future solution: reinitialise the device on MUX control change.
    else if (!_i2cDriver.Write(_I2CAddress, (uint32_t)Command::Configuration0, 1, _configuration, _NumInternalPorts))
    {

        _writeErrors++;
        _status = ErrorNo::ErrorDevice;
        success = false;
    }
    else
    {
        // Neither Writing the Output nor the Configuration failed.
    }

    if ( success )
    {
        _status = ErrorNo::ErrorOK;
    }
    return success;
}

/// @see GPIODriver::Toggle()
///
bool PCA9655EGPIODriver::Toggle(uint32_t pin)
{
    // Check if we have a valid pin number, if not - return
    if (pin >= MaxPinsPerPort)
    {
        _DEBUG_ASSERT_(false);
        _status = ErrorNo::ErrorIllegal;
        return false;
    }

    // Since a write writes to a whole port, we need to update our local copy of
    // the Port's output state. We need a local copy as this device is multiplexed
    // and we can't rely on the other side to have set it up correctly.
    uint8_t* pport = pin < 8 ? &_outputState[0] : &_outputState[1];

    *pport ^= (1 << (pin % 8));

    if (!_i2cDriver.Write(_I2CAddress, (uint32_t)Command::Output0, 1, _outputState, _NumInternalPorts))
    {
        _writeErrors++;
        _status = ErrorNo::ErrorDevice;
        return false;
    }
    // Reinitialise the device. We are doing this because of the multiplexed PCA9655E devices
    // in AVX3 PCUmain. Only the device that we are in control of is initialised - we don't
    // know if the other device has been initialised.
    // Do this AFTER writing to the Output Registers to avoid glitches on the Pins when we re-configure them.
    // Future solution: reinitialise the device on MUX control change.
    if (!_i2cDriver.Write(_I2CAddress, (uint32_t)Command::Configuration0, 1, _configuration, _NumInternalPorts))
    {
        _writeErrors++;
        _status = ErrorNo::ErrorDevice;
        return false;
    }
    _status = ErrorNo::ErrorOK;
    return true;
}
