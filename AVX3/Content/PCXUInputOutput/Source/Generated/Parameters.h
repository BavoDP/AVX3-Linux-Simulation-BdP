/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a PCXUInputOutput -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
///
/// $generated
///

#pragma once

#include "HJTypes/Types.h"
#include "AVX3Types/Types.h"
#include "XCTypes/Types.h"
#include "NMEA0183Types/Types.h"
#include "HamRTime/Collections/ArrayWrapper.h"

namespace AVX3
{

        // PCXUInputOutput
    namespace ExtendedAnalogIOConfigParameters
    {
        inline constexpr auto MaximumOutputTypeCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::AnalogIOType,2>& OutputType();
        inline constexpr auto MaximumOutputVoltageMinimumCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Voltage,2>& OutputVoltageMinimum();
        inline constexpr auto MaximumOutputVoltageMaximumCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Voltage,2>& OutputVoltageMaximum();
        inline constexpr auto MaximumOutputCurrentMinimumCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow,2>& OutputCurrentMinimum();
        inline constexpr auto MaximumOutputCurrentMaximumCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow,2>& OutputCurrentMaximum();
        inline constexpr auto MaximumOutputFrequencyVoltageCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Voltage,2>& OutputFrequencyVoltage();
        inline constexpr auto MaximumOutputFrequencyDutyCycleCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,2>& OutputFrequencyDutyCycle();
        inline constexpr auto MaximumOutputFrequencyMinimumCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Frequency,2>& OutputFrequencyMinimum();
        inline constexpr auto MaximumOutputFrequencyMaximumCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Frequency,2>& OutputFrequencyMaximum();
        inline constexpr auto MaximumOutputPWMVoltageCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Voltage,2>& OutputPWMVoltage();
        inline constexpr auto MaximumOutputPWMFrequencyCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Frequency,2>& OutputPWMFrequency();
        inline constexpr auto MaximumOutputPWMMinimumCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,2>& OutputPWMMinimum();
        inline constexpr auto MaximumOutputPWMMaximumCount = 2;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::PercentageUnipolar,2>& OutputPWMMaximum();
        inline constexpr auto MaximumInputTypeCount = 4;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::AnalogIOType,4>& InputType();
        inline constexpr auto MaximumInputVoltageMinimumCount = 4;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Voltage,4>& InputVoltageMinimum();
        inline constexpr auto MaximumInputVoltageMaximumCount = 4;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Voltage,4>& InputVoltageMaximum();
        inline constexpr auto MaximumInputCurrentMinimumCount = 4;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow,4>& InputCurrentMinimum();
        inline constexpr auto MaximumInputCurrentMaximumCount = 4;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::CurrentUltraLow,4>& InputCurrentMaximum();
         ();
    }

}
