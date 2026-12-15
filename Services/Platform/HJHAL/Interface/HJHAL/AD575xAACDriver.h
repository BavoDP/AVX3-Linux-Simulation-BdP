/// Analog Devices AD575x AAC Driver.
///
/// Designed for the AD5750 and AD5751 devices.
/// SPI controlled single channel voltage or current analogue-to-analogue converter.
///

#pragma once

// Includes
#include "HJHAL/AACDriver.h"
#include "HJHAL/SPIMasterDriver.h"
#include "HJHAL/GPIODriver.h"

#include "HJDataUtilities/Convert.h"


// Types

namespace HamJet::Drivers
{
    class AD575xAACDriver : public AACDriver
    {
    public:
        enum Config : uint16_t
        {
            // Only supporting common configurations between the AD5750 and AD5751

            Output4to20mA = 0x0000,
            Output0to20mA = 0x0001,
            Output0to24mA = 0x0002,
            // Not supporting current over-range

            Output0to5V = 0x0005,
            Output0to10V = 0x0006,
            OutputPlusMinus5V = 0x0007,
            OutputPlusMinus10V = 0x0008,
            Output0to6V = 0x0009,
            Output0to12V = 0x000A,
            OutputPlusMinus6V = 0x000B,
            OutputPlusMinus12V = 0x000C,
            OutputPlusMinus2V5 = 0x000D,
            Output0to40V = 0x000E,
            Output0to44V = 0x000F,

            Output = 0x000F,

            InitialDisabled = 0x0000,
            InitialEnabled = 0x0010,
            Initial = 0x0010,

            CurrentSenseExternal = 0x0000,
            CurrentSenseInternal = 0x0020,
            CurrentSense = 0x0020,

            UnconfiguredFlag = 0x8000,
            // This is equivalent to the default state of the device
            Unconfigured = UnconfiguredFlag + Output4to20mA + CurrentSenseExternal + InitialDisabled
        };

        // PENDING:(WLF:) I think we should stop configuring these on construction, and should
        // force use of ConfigureOutput() instead...
        /// Initialises the driver
        AD575xAACDriver( uint8_t address, SPIMasterDriver& spi, GPIODriver& csPort, uint32_t csPin, enum Config config );

        bool Enable( uint16_t channel, bool enable ) override;
        void Flush() override;
        bool ConfigureOutput( uint16_t channel, HamJet::Types::HJTypes::Voltage& maxVoltage,
                                                bool isBipolar ) override;
        bool ConfigureOutput( uint16_t channel, HamJet::Types::HJTypes::CurrentUltraLow& minCurrent,
                                                HamJet::Types::HJTypes::CurrentUltraLow& maxCurrent ) override;
        // The device is capable of up to 44 V, but I think we've only powered it for up to 12...
        HamJet::Types::HJTypes::Voltage MaximumVoltage() const override { return _TwelveVolts; }
        HamJet::Types::HJTypes::CurrentUltraLow MaximumCurrent() const override { return _TwentyFourMilliAmps; }

        static const uint32_t ChannelCapacity = 1;

    private:
        // Constants for the Ranges - done here to:
        //  - avoid the possibility of typo errors
        //  - guarantee that the FromConstant functions will be optimised away (as opposed to relying on a compiler optimisation)
        //  - safeguard (somewhat) that only constexpr values can ever be used in the functions
        static constexpr auto _TwoVoltsFive =        HamJet::Types::HJTypes::Voltage::FromConstant( 2.5 );
        static constexpr auto _FiveVolts =           HamJet::Types::HJTypes::Voltage::FromConstant( 5 );
        static constexpr auto _SixVolts =            HamJet::Types::HJTypes::Voltage::FromConstant( 6 );
        static constexpr auto _TenVolts =            HamJet::Types::HJTypes::Voltage::FromConstant( 10 );
        static constexpr auto _TwelveVolts =         HamJet::Types::HJTypes::Voltage::FromConstant( 12 );
        static constexpr auto _ZeroMilliAmps =       HamJet::Types::HJTypes::CurrentUltraLow::FromConstant( 0 );
        static constexpr auto _FourMilliAmps =       HamJet::Types::HJTypes::CurrentUltraLow::FromConstant( 0.004 );
        static constexpr auto _TwentyMilliAmps =     HamJet::Types::HJTypes::CurrentUltraLow::FromConstant( 0.020 );
        static constexpr auto _TwentyFourMilliAmps = HamJet::Types::HJTypes::CurrentUltraLow::FromConstant( 0.024 );

        enum Config _config;
        bool _outputIsEnabled;
        const uint8_t _address;
        SPIMasterDriver& _spi;
        GPIODriver& _csPort;
        const uint32_t _csPin;

        // Re-configure the driver for the specified configuration
        void Reconfigure( uint16_t channel, enum Config newConfig );
        // Configure the hardware to match the internal driver state
        void Configure();

        void LoadAndCheck( uint16_t data );
        uint16_t TxRx( uint16_t data );
    };

}
// namespace HamJet::Drivers
