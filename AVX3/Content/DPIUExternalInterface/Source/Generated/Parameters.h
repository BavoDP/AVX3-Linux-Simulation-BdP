/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a DPIUExternalInterface -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

        // DPIUExternalInterface
    namespace DPInterfaceCalibrationParameters
    {
        HamJet::Types::HJTypes::Signal AzimuthFeedbackLowPoint();
        HamJet::Types::HJTypes::Signal AzimuthFeedbackCentre();
        HamJet::Types::HJTypes::Signal AzimuthFeedbackHighPoint();
        HamJet::Types::HJTypes::Signal MagnitudeFeedbackLowPoint();
        HamJet::Types::HJTypes::Signal MagnitudeFeedbackHighPoint();
        HamJet::Types::HJTypes::Signal AzimuthInputLowPoint();
        HamJet::Types::HJTypes::Signal AzimuthInputCentre();
        HamJet::Types::HJTypes::Signal AzimuthInputHighPoint();
        HamJet::Types::HJTypes::Signal MagnitudeInputLowPoint();
        HamJet::Types::HJTypes::Signal MagnitudeInputHighPoint();
    }

    namespace DPIUIOConfigParameters
    {
        HamJet::Types::HJTypes::ValidatedUInt4 AzimuthFeedbackAOUT();
        HamJet::Types::HJTypes::AnalogIOType AzimuthFeedbackType();
        HamJet::Types::HJTypes::Voltage AzimuthFeedbackVoltageMinimum();
        HamJet::Types::HJTypes::Voltage AzimuthFeedbackVoltageMaximum();
        HamJet::Types::HJTypes::CurrentUltraLow AzimuthFeedbackCurrentMinimum();
        HamJet::Types::HJTypes::CurrentUltraLow AzimuthFeedbackCurrentMaximum();
        HamJet::Types::HJTypes::ValidatedUInt4 MagnitudeFeedbackAOUT();
        HamJet::Types::HJTypes::AnalogIOType MagnitudeFeedbackType();
        HamJet::Types::HJTypes::Voltage MagnitudeFeedbackVoltageMinimum();
        HamJet::Types::HJTypes::Voltage MagnitudeFeedbackVoltageMaximum();
        HamJet::Types::HJTypes::CurrentUltraLow MagnitudeFeedbackCurrentMinimum();
        HamJet::Types::HJTypes::CurrentUltraLow MagnitudeFeedbackCurrentMaximum();
        HamJet::Types::HJTypes::ValidatedUInt4 AzimuthDemandAIN();
        HamJet::Types::HJTypes::AnalogIOType AzimuthDemandType();
        HamJet::Types::HJTypes::Voltage AzimuthDemandVoltageMinimum();
        HamJet::Types::HJTypes::Voltage AzimuthDemandVoltageMaximum();
        HamJet::Types::HJTypes::Voltage AzimuthDemandVoltageOutOfRangeLowLimit();
        HamJet::Types::HJTypes::Voltage AzimuthDemandVoltageOutOfRangeHighLimit();
        HamJet::Types::HJTypes::CurrentUltraLow AzimuthDemandCurrentMinimum();
        HamJet::Types::HJTypes::CurrentUltraLow AzimuthDemandCurrentMaximum();
        HamJet::Types::HJTypes::CurrentUltraLow AzimuthDemandCurrentOutOfRangeLowLimit();
        HamJet::Types::HJTypes::CurrentUltraLow AzimuthDemandCurrentOutOfRangeHighLimit();
        HamJet::Types::HJTypes::ValidatedUInt4 MagnitudeDemandAIN();
        HamJet::Types::HJTypes::AnalogIOType MagnitudeDemandType();
        HamJet::Types::HJTypes::Voltage MagnitudeDemandVoltageMinimum();
        HamJet::Types::HJTypes::Voltage MagnitudeDemandVoltageMaximum();
        HamJet::Types::HJTypes::Voltage MagnitudeDemandVoltageOutOfRangeLowLimit();
        HamJet::Types::HJTypes::Voltage MagnitudeDemandVoltageOutOfRangeHighLimit();
        HamJet::Types::HJTypes::CurrentUltraLow MagnitudeDemandCurrentMinimum();
        HamJet::Types::HJTypes::CurrentUltraLow MagnitudeDemandCurrentMaximum();
        HamJet::Types::HJTypes::CurrentUltraLow MagnitudeDemandCurrentOutOfRangeLowLimit();
        HamJet::Types::HJTypes::CurrentUltraLow MagnitudeDemandCurrentOutOfRangeHighLimit();
        HamJet::Types::HJTypes::ValidatedUInt4 EnableInputDIO();
        HamJet::Types::HJTypes::ValidatedUInt4 AllowedOutputDIO();
        HamJet::Types::HJTypes::ValidatedUInt4 AvailableOutputDIO();
        HamJet::Types::HJTypes::ValidatedUInt4 ReadyOutputDIO();
        HamJet::Types::HJTypes::ValidatedUInt4 InputPowerSourceRelay();
         ();
    }

}
