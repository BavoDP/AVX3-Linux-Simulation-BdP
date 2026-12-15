///  PCA9655E GPIO Expander Driver
///
/// @file   PCA9655EGPIODriver.h
/// @date   24/05/2016
///

#pragma once

// Includes
#include <stdint.h>

#include "HJHAL/GPIODriver.h"
#include "HJHAL/I2CMasterDriver.h"

// Types

namespace HamJet::Drivers
{
    /// Interface to the GPIO implementation.
    ///
    class PCA9655EGPIODriver : public GPIODriver
    {
    public:
        /// PCA9655EGPIODriver Constructor
        ///
        /// @param  i2c         I2C peripheral device driver
        /// @param  i2cAddress  I2C Address of the PCA9655E device
        /// @param  pconfigs    Array of specific pin configurations to use
        /// @param  nconfigs    Number of elements in pconfigs
        ///
        PCA9655EGPIODriver(I2CMasterDriver& i2c, uint16_t i2cAddress, GPIODriver::Config* pconfigs, uint32_t nconfigs);

        bool Reinitialise() override;

        bool Read(uint32_t pin, bool& reading) override;
        bool Write(uint32_t pin, bool active) override;
        // Optimised in this implementation:
        bool WriteMultiple( const uint32_t* ppins, const bool *pstates, uint32_t count ) override;
        bool Toggle(uint32_t pin) override;

        uint32_t PortCapacity() const override { return MaxPorts; }
        uint32_t PinCapacity() const override { return MaxPinsPerPort; }

        /// Max number of GPIO Ports (effectively the maximum number of these Drivers that can
        /// exist simultaneously).
        /// For PCA9655E this is infinite.
        static const uint32_t MaxPorts = UINT32_MAX;
        /// Max number of GPIO Pins per Port.
        /// PCA9655E consists of 2 x 8-pin Ports that we present as a single 16-bit Port.
        static const uint32_t MaxPinsPerPort = 16;

        // I2C Error counters
        uint16_t WriteErrors() { return _writeErrors; }
        uint16_t ReadErrors()  { return _readErrors; }

    private:
        // _DataReadTicks is how frequently a new I2C read operation will occur. Used to minimise the
        // time consumed with I2C time when reading multiple pins in quick succession.
        // _DataExpiryTicks is how long the INPUT data remains valid _without_ a successful I2C read being
        // performed. Generally, _DataReadTicks will need to be much less than _DataExpiryTicks to allow some
        // retries at the I2C level before the data actually goes invalid.
        // The _DataExpiryTicks was introduced in response to http://hamctl/trac/ticket/10142, where a device
        // failure would cause a mux switch and it takes some time for the I2C driver to recover the bus and
        // begin performing successful reads and writes.
        // Units are 'System Ticks' (i.e. milliseconds).
        static constexpr uint32_t _DataExpiryTicks = 200;
        static constexpr uint32_t _DataReadTicks = 5;

        enum class Command : uint8_t
        {
            Input0 = 0,
            Input1 = 1,
            Output0 = 2,
            Output1 = 3,
            PolarityInversion0 = 4,
            PolarityInversion1 = 5,
            Configuration0 = 6,
            Configuration1 = 7
        };

        struct InputData
        {
            explicit InputData( Command inputCommand ) : InputCommand( inputCommand ) {}

            const Command InputCommand;
            uint8_t State = 0;

            bool IsValid() const { return _isValid; }

            bool ReadIsDue( uint32_t tickCount )
            {
                // Check Expiry. Latch _isValid to false in the expiry case.
                _isValid = _isValid && ((tickCount - _lastReadSuccess) <= _DataExpiryTicks);

                // Return true when we are Due to read the inputs again
                return ((tickCount - _lastReadAttempt) > _DataReadTicks);
            }

            void SetReadResult( bool readSuccess, uint8_t state, uint32_t tickCount )
            {
                if ( readSuccess )
                {
                    State = state;
                    _lastReadSuccess = tickCount;
                    _isValid = true;
                }
                _lastReadAttempt = tickCount;
            }

            private:
                bool _isValid = false;
                /// Tick count at the last read of the Inputs - used to save multiple I2C transactions
                /// when reading multiple pins in rapid succession
                uint32_t _lastReadSuccess = 0;
                uint32_t _lastReadAttempt = 0;
        };

        I2CMasterDriver& _i2cDriver;
        const uint16_t _I2CAddress;

        /// PCA9655E consists of 2 x 8-pin Ports that we present as a single 16-bit Port
        static const uint32_t _NumInternalPorts = 2;

        uint8_t _configuration[_NumInternalPorts];
        uint8_t _outputState[_NumInternalPorts];
        InputData _inputState[_NumInternalPorts];

        // I2C Error counters
        uint16_t _writeErrors;
        uint16_t _readErrors;

    };

}
// namespace HamJet::Drivers
