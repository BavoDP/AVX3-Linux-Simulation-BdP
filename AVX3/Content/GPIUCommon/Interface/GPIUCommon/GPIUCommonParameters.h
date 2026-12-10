/// Defines the Parameters Interface required by the generic GPIU Common library.
///
/// The actual implementation is made by the specific Node App.
///

#pragma once

// Includes
#include "HJTypes/Types.h"


// Types
namespace AVX3
{

    class GPIUCommonParameters
    {
    public:

        // Analog Outputs
        static constexpr int AnalogOutputCapacity = 2;
        static HamJet::Types::HJTypes::AnalogIOType AnalogOutputType( uint_fast8_t index );

        static HamJet::Types::HJTypes::Voltage AnalogOutMinimumVoltage( uint_fast8_t index );
        static HamJet::Types::HJTypes::Voltage AnalogOutMaximumVoltage( uint_fast8_t index );

        static HamJet::Types::HJTypes::CurrentUltraLow AnalogOutMinimumCurrent( uint_fast8_t index );
        static HamJet::Types::HJTypes::CurrentUltraLow AnalogOutMaximumCurrent( uint_fast8_t index );

        static HamJet::Types::HJTypes::PercentageUnipolar AnalogOutMinimumDutyCycle( uint_fast8_t index );
        static HamJet::Types::HJTypes::PercentageUnipolar AnalogOutMaximumDutyCycle( uint_fast8_t index );

        static HamJet::Types::HJTypes::Frequency AnalogOutMinimumFrequency( uint_fast8_t index );
        static HamJet::Types::HJTypes::Frequency AnalogOutMaximumFrequency( uint_fast8_t index );

        // Analog Inputs
        static constexpr int AnalogInputCapacity = 4;
        static HamJet::Types::HJTypes::AnalogIOType AnalogInputType( uint_fast8_t index );

        static HamJet::Types::HJTypes::Voltage AnalogInMinimumVoltage( uint_fast8_t index );
        static HamJet::Types::HJTypes::Voltage AnalogInMaximumVoltage( uint_fast8_t index );
        static HamJet::Types::HJTypes::Voltage AnalogInOORLowVoltage( uint_fast8_t index );
        static HamJet::Types::HJTypes::Voltage AnalogInOORHighVoltage( uint_fast8_t index );

        static HamJet::Types::HJTypes::CurrentUltraLow AnalogInMinimumCurrent( uint_fast8_t index );
        static HamJet::Types::HJTypes::CurrentUltraLow AnalogInMaximumCurrent( uint_fast8_t index );
        static HamJet::Types::HJTypes::CurrentUltraLow AnalogInOORLowCurrent( uint_fast8_t index );
        static HamJet::Types::HJTypes::CurrentUltraLow AnalogInOORHighCurrent( uint_fast8_t index );

        // Helpers
        static bool AnalogInputAIsUsed();
        static bool AnalogInputBIsUsed();
        static bool AnalogOutputAIsUsed();
        static bool AnalogOutputBIsUsed();

    private:
        /// Private / deleted constructor / destructor as this is a static class
        GPIUCommonParameters() = delete;
        ~GPIUCommonParameters() = delete;

    };

}
