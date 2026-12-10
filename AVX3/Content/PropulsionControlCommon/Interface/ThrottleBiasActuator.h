/// Throttle Bias Actuator manages a single throttle bias potentiometer
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "HJHAL/HAL.h"


// Defines & Macros

// Types
namespace AVX3
{
    class ThrottleBiasActuator
    {
    public:
        ThrottleBiasActuator( HamJet::Drivers::HWMap::PotentiometerChannel biasPotentiometerChannel,
                              HamJet::Types::HJTypes::Voltage biasVREF,
                              HamJet::Types::HJTypes::Voltage biasDiodeV,
                              HamJet::Types::HJTypes::Resistance biasPotentiometerWiperR,
                              HamJet::Types::HJTypes::Discrete biasPotentiometerInversion );

        ThrottleBiasActuator( HamJet::Drivers::HWMap::PotentiometerChannel biasPotentiometerChannel,
                              HamJet::Drivers::HWMap::PotentiometerChannel biasModePotentiometerChannel,
                              HamJet::Types::HJTypes::Discrete biasPotentiometerInversion,
                              HamJet::Types::HJTypes::Voltage voltageModeSettableMax,
                              HamJet::Types::HJTypes::CurrentUltraLow currentModeSettableMax,
                              uint16_t voltageModePotValue,
                              uint16_t currentModePotValue,
                              HamJet::Types::HJTypes::CurrentUltraLow currentModeMin );

        bool SetThrottleBias( HamJet::Types::HJTypes::Voltage targetBiasVoltage,
                              HamJet::Types::HJTypes::ResistanceHigh inputImpedance );
        bool SetThrottleBias( HamJet::Types::HJTypes::CurrentUltraLow targetBiasCurrent );

    private:
        static const bool _Trace = true;

        // NOTE:- This function assumes both Parameters have been checked for validity, AND that targetBiasVoltage is 'In-Range'
        uint32_t CalculatePotentiometerValue( HamJet::Types::HJTypes::Voltage targetBiasVoltage,
                                              HamJet::Types::HJTypes::ResistanceHigh inputImpedance );

        // This will try to set the Bias Potentiometer
        // returns true is successful otherwise false
        //
        bool SetPotentiometer( uint16_t targetPotentiometerValue );

        bool SetBiasMode( uint16_t mode );

        static constexpr uint_fast8_t _SetPotentiometerMaxRetries = 3;

        // Variables used by all implementations
        const HamJet::Drivers::HWMap::PotentiometerChannel _BiasPotentiometerChannel;
        const HamJet::Types::HJTypes::Discrete _BiasPotentiometerInversion;

        // Variables used by Single potentiometer implementation
        const HamJet::Types::HJTypes::Voltage _BiasVREF;
        const HamJet::Types::HJTypes::Voltage _BiasDiodeV;
        const HamJet::Types::HJTypes::Resistance _BiasPotentiometerWiperR;

        // Variables used by dual potentiometer implementation
        const HamJet::Drivers::HWMap::PotentiometerChannel _BiasModePotentiometerChannel;
        const uint16_t _VoltageModePotValue;
        const uint16_t _CurrentModePotValue;
        const HamJet::Types::HJTypes::CurrentUltraLow _CurrentModeMin;
        const HamJet::Types::HJTypes::Voltage _VoltageModeSettableMax;
        const uint32_t  _CurrentModeScaleFactor;
    };
}
