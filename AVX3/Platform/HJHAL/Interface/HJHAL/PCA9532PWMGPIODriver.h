/// Driver for the I2C-based PCA9532PW PWM/GPIO Expander chip.
/// It masquerades as BOTH a GPIO Driver AND a PWM Driver.
/// It is initialized like a GPIO Driver.
///
/// @file   PCA9532PWMGPIODriver.h
/// @date   11/09/2017
///

#ifndef __PCA9532PWMGPIODRIVER_H__
#define __PCA9532PWMGPIODRIVER_H__

// Includes
#include <stdint.h>

#include "HamRTime/Diagnostics/Debug.h"

#include "HJHAL/PWMDriver.h"
#include "HJHAL/GPIODriver.h"
#include "HJHAL/I2CMasterDriver.h"


// Types

namespace HamJet {
namespace Drivers
{
    /// Interface to the PWM and GPIO implementations.
    ///
    class PCA9532PWMGPIODriver : public PWMDriver, public GPIODriver
    {
    public:
        /// PCA9532PWMGPIODriver Constructor.
        /// It is initialized like a GPIO Driver.
        /// Supported Pin Configs are:
        /// - Input : Pull-None ONLY
        /// - Output : Open-Drain ONLY
        /// - Alternate Function 0 : Connects the Pin to PWM0
        /// - Alternate Function 1 : Connects the Pin to PWM1
        ///
        /// Initial configuration is both PWMs at MAX Frequency (152 Hz) and OFF (Duty Cycle = 0%)
        ///
        /// @param  i2c         I2C peripheral device driver
        /// @param  i2cAddress  I2C Address of the PCA9532PWM device
        /// @param  pconfigs    Array of specific pin configurations to use
        /// @param  nconfigs    Number of elements in pconfigs (must match MaxPinsPerPort)
        ///
        PCA9532PWMGPIODriver( I2CMasterDriver& i2c, uint16_t i2cAddress, const GPIODriver::Config* pconfigs, uint32_t nconfigs );


        // PWMDriver Interface

        /// NOTE that only PWM-enabled Pins can be Enabled/Disabled.
        /// @see PWMDriver::Enable()
        bool Enable( uint16_t channel, bool enable ) override;
        /// NOTE that this changes the Frequency for BOTH PWMs on the device.
        /// @see PWMDriver::SetFrequency()
        bool SetFrequency( uint32_t hertz ) override;
        /// NOTE that this changes the Duty Cycle for ALL Pins sharing this PWM.
        /// @see PWMDriver::SetDutyCycle()
        bool SetDutyCycle( uint16_t channel, uint16_t dutyCycle ) override;
        /// @see PWMDriver::Flush()
        bool Flush() override;

        /// This is an 8-bit PWM.
        uint16_t FSD() const override { return 0x00FF; }
        /// Each driver defines the maximum value
        uint32_t MaxFrequency() const override { return MaxFrequencyLimit; }
        /// Device is limited to 152 Hz - See Data Sheet
        static const uint32_t MaxFrequencyLimit = 152;


        // GPIODriver Interface

        /// @see GPIODriver::Reinitialise
        ///
        bool Reinitialise() override
        {
            _DEBUG_ASSERT_INFO_( false, "Not implemented!" );
            return false;
        }

        /// ALL Pins can be read at any time - regardless of configuration.
        /// @see GPIODriver::Read()
        bool Read( uint32_t pin, bool& reading ) override;
        /// NOTE that only Output-enabled Pins can be written.
        /// @see GPIODriver::Write()
        bool Write( uint32_t pin, bool active ) override;
        /// NOTE that only Output-enabled Pins can be written.
        /// @see GPIODriver::Write()
        // Optimised in this implementation:
        bool WriteMultiple( const uint32_t* ppins, const bool *pstates, uint32_t count ) override;
        /// NOTE that only Output-enabled Pins can be toggled.
        /// @see GPIODriver::Toggle()
        bool Toggle( uint32_t pin ) override;

        uint32_t PortCapacity() const override { return MaxPorts; }
        uint32_t PinCapacity() const override { return MaxPinsPerPort; }

        /// Max number of GPIO Ports (effectively the maximum number of these Drivers that can
        /// exist simultaneously).
        /// For PCA9532 this is infinite.
        static const uint32_t MaxPorts = UINT32_MAX;
        /// Max number of GPIO Pins per Port.
        /// PCA9532 consists of a 16-bit Port.
        static const uint32_t MaxPinsPerPort = 16;

        // I2C Error counters
        uint16_t WriteErrors() { return _writeErrors; }
        uint16_t ReadErrors()  { return _readErrors; }

    private:
        /// List of PCA9532 Register Addresses - see the Data Sheet
        /// Names come directly from the Data Sheet (hence the SHOUTY_CASE)
        enum Registers : uint32_t
        {
            INPUT0  = 0x00,     // Read-only Input Register 0
            INPUT1  = 0x01,     // Read-only Input Register 1
            PSC0    = 0x02,     // Read/Write Frequency Prescaler 0
            PWM0    = 0x03,     // Read/Write PWM Register 0
            PSC1    = 0x04,     // Read/Write Frequency Prescaler 1
            PWM1    = 0x05,     // Read/Write PWM Register 1
            LS0     = 0x06,     // Read/Write LED0 to LED3 Selector
            LS1     = 0x07,     // Read/Write LED4 to LED7 Selector
            LS2     = 0x08,     // Read/Write LED8 to LED11 Selector
            LS3     = 0x09,     // Read/Write LED12 to LED15 Selector
            AutoInc = 0x10      // "Auto-Increment" Flag
        };

        /// List of LSx Register LEDx Selector Values - see the Data Sheet
        enum LEDSelector : uint32_t
        {
            HighZ = 0x0,        // Output is set high-impedance (LED off; default)
            Input = HighZ,      // Used to indicate the Pin is an 'Input'
            OutputLOW = 0x1,    // Output is set LOW (LED on)
            Output = OutputLOW, // Used to indicate the Pin is an 'Output'
            BlinkPWM0 = 0x2,    // Output blinks at PWM0 rate
            BlinkPWM1 = 0x3,    // Output blinks at PWM1 rate
            Mask = 0x3
        };

        bool WritePWMSetupToI2C( uint32_t pwmData );
        bool WriteLEDSelectorsToI2C( uint32_t ledSelectorsData, bool gpioOperation );
        bool ReadInputsFromI2C( uint16_t& data );

        /// Reference to I2C Driver to use
        I2CMasterDriver& _i2cDriver;
        /// Address of I2C Device
        const uint16_t _I2CAddress;

        /// Base config of LED0-15 - set-up in Constructor from GPIODriver::Config data and used
        /// in determining what to write to LS0-LS3
        uint32_t _pinConfig;
        /// Current values for PSCx + PWMx Registers - used to set PWM Frequency and Duty Cycle
        /// Bytes are (MSByte->LSByte) 0x-PWM1-PSC1-PWM0-PSC0
        uint32_t _pwmData;
        /// Current state of LED0-15 in LS0-LS3 Registers - used when enabling/disabling PWM
        /// Outputs and Writing/Toggling GP Outputs
        /// Bytes are (MSByte->LSByte) 0x-LS3-LS2-LS1-LS0
        uint32_t _ledSelectors;
        /// Last read state of the INPUT0 (LSByte) and INPUT1 (MSByte)
        uint16_t _inputs;
        /// Tick count at the last read of the Inputs - used to save multiple I2C transactions
        /// when reading multiple pins in rapid succession
        uint32_t _lastInputReadTicks;
        bool _inputDataIsValid;

        // I2C Error counters
        uint16_t _writeErrors;
        uint16_t _readErrors;

        // Bit-Masks and Bit-Positions for the PCA9532 Internal Registers
        static const uint32_t _PWMDataPSC0BitPosition = 0;
        static const uint32_t _PWMDataPWM0BitPosition = 8;
        static const uint32_t _PWMDataPSC1BitPosition = 16;
        static const uint32_t _PWMDataPWM1BitPosition = 24;
        static const uint32_t _PWMDataPSCxMask = 0x00FF00FF;
        static const uint32_t _PWMDataPWM0Mask = 0x0000FF00;
        static const uint32_t _PWMDataPWM1Mask = 0xFF000000;

        /// Number of times to retry a single I2C Read or Write operation before failing and
        /// counting it as an 'error'.
        /// This is really only required for Multi-Master I2C, and a 4-byte Write operation
        /// takes about 130 us - so allowing 3 retries means we should not be blocking for
        /// longer than 0.5 ms - which is deemed acceptable.
        static const uint32_t _I2CRetryCount = 3;

        /// How long the INPUT data is considered valid for before a GPIO 'Read' will trigger
        /// a new I2C read operation. Used to minimise the time consumed with I2C time when
        /// reading multiple pins in quick succession.
        /// Unit is 'System Ticks'.
        static const uint32_t _StaleInputDataTicks = 5;
    };

} // namespace Drivers
} // namespace HamJet


#endif // __PCA9532PWMGPIODRIVER_H__
