/// Linux implementation of AAC Driver.
///

#pragma once

// Includes
#include "HJHAL/AACDriver.h"
#include "HJHAL/Extensions/LinuxAACDataHandler.h"

#include "HJDataUtilities/Convert.h"


// Types

namespace HamJet::Drivers
{
    class LinuxAACDriver : public AACDriver
    {
    public:
        LinuxAACDriver( uint16_t port, LinuxAACDataHandler& dataHandler );

        /// @see    AACDriver::Enable()
        bool Enable( uint16_t channel, bool enable ) override;

        /// @see    AACDriver::Flush()
        void Flush() override;

        /// @see    AACDriver::ConfigureOutput()
        bool ConfigureOutput( uint16_t channel,
                              HamJet::Types::HJTypes::Voltage& maxVoltage, bool isBipolar ) override;

        /// @see    AACDriver::ConfigureOutput()
        bool ConfigureOutput( uint16_t channel,
                              HamJet::Types::HJTypes::CurrentUltraLow& minCurrent,
                              HamJet::Types::HJTypes::CurrentUltraLow& maxCurrent ) override;

        // Mirror the AD575xAACDriver for now...
        HamJet::Types::HJTypes::Voltage MaximumVoltage() const override { return _TwelveVolts; }
        HamJet::Types::HJTypes::CurrentUltraLow MaximumCurrent() const override { return _TwentyFourMilliAmps; }

    private:
        // Mirror the AD575xAACDriver for now...
        // Constants for the Ranges - done here to:
        //  - avoid the possibility of typo errors
        //  - guarantee that the ConstantTo function will be optimised away (as opposed to relying on a compiler optimisation)
        //  - safeguard (somewhat) that only constexprs can ever be used in the functions
        static constexpr auto _TwoVoltsFive = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 2.5 );
        static constexpr auto _FiveVolts = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 5 );
        static constexpr auto _SixVolts = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 6 );
        static constexpr auto _TenVolts = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 10 );
        static constexpr auto _TwelveVolts = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::Voltage>( 12 );
        static constexpr auto _ZeroMilliAmps = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0 );
        static constexpr auto _FourMilliAmps = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.004 );
        static constexpr auto _TwentyMilliAmps = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.020 );
        static constexpr auto _TwentyFourMilliAmps = HamJet::Data::Utilities::Convert::ConstantTo<HamJet::Types::HJTypes::CurrentUltraLow>( 0.024 );

        enum class AACMode : uint16_t
        {
            // Mirror the AD575xAACDriver for now...
            Output4to20mA = 0x0000,
            Output0to20mA = 0x0001,
            Output0to24mA = 0x0002,
            // Not supporting current over-range nor internal current sense resistor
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

            Unconfigured = 0xFFFF
        };

        uint16_t _port;
        AACMode _mode = AACMode::Unconfigured;
        bool _enabled = false;

        LinuxAACDataHandler& _dataHandler;
    };

}
// namespace HamJet::Drivers
