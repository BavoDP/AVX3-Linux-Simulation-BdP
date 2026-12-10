/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a SDUAPI -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

        // SDUAPI
    namespace AnalogueOutputParameters
    {
        HamJet::Types::HJTypes::AutopilotFeedbackType Type();
        HamJet::Types::HJTypes::VoltageBipolar VoltagePort();
        HamJet::Types::HJTypes::VoltageBipolar VoltageMid();
        HamJet::Types::HJTypes::VoltageBipolar VoltageStarboard();
        HamJet::Types::HJTypes::Frequency FrequencyPort();
        HamJet::Types::HJTypes::Frequency FrequencyMid();
        HamJet::Types::HJTypes::Frequency FrequencyStarboard();
        HamJet::Types::HJTypes::PercentageUnipolar DutyCyclePort();
        HamJet::Types::HJTypes::PercentageUnipolar DutyCycleMid();
        HamJet::Types::HJTypes::PercentageUnipolar DutyCycleStarboard();
        HamJet::Types::HJTypes::CurrentUltraLow CurrentPort();
        HamJet::Types::HJTypes::CurrentUltraLow CurrentMid();
        HamJet::Types::HJTypes::CurrentUltraLow CurrentStarboard();
        HamJet::Types::HJTypes::PercentageUnipolar OutputMonitorTolerance();
        HamJet::Types::HJTypes::AnalogOutputSource Source();
         ();
    }

    namespace AutopilotInterfaceParameters
    {
        HamJet::Types::HJTypes::AutopilotInputType Type();
        HamJet::Types::HJTypes::TimeIntervalShort BangBangInputSlewRate();
        HamJet::Types::HJTypes::VoltageBipolar AnalogueInputPort();
        HamJet::Types::HJTypes::VoltageBipolar AnalogueInputMid();
        HamJet::Types::HJTypes::VoltageBipolar AnalogueInputStarboard();
         ();
    }

}
