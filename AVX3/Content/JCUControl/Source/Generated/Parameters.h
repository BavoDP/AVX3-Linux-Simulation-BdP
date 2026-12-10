/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a JCUControl -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

        // JCUControl
    // Bearing Oil Level Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace BearingOilLevelParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }
    */

    // Bearing Oil Pressure Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace BearingOilPressureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }
    */

    // Bearing Oil Temperature Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace BearingOilTemperatureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
        HamJet::Types::HJTypes::GainSuperHighLong SensorGain();
        HamJet::Types::HJTypes::TemperatureBipolar SensorOffset();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMaximum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMinimum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish HighLimit();
         ();
    }
    */

    // Hydraulic Oil Level Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace HydraulicOilLevelParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }
    */

    // Hydraulic Oil Pressure Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace HydraulicOilPressureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
        HamJet::Types::HJTypes::GainSuperHighLong SensorGain();
        HamJet::Types::HJTypes::PressureBipolar SensorOffset();
        HamJet::Types::HJTypes::PressureShort SensorMaximum();
        HamJet::Types::HJTypes::PressureShort SensorMinimum();
        HamJet::Types::HJTypes::PressureShort LowLimit();
        HamJet::Types::HJTypes::PressureShort HighLimit();
    }
    */

    // Hydraulic Oil Temperature Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace HydraulicOilTemperatureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
        HamJet::Types::HJTypes::GainSuperHighLong SensorGain();
        HamJet::Types::HJTypes::TemperatureBipolar SensorOffset();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMaximum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMinimum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish HighLimit();
         ();
    }
    */

    // Jet Axis Position Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisPositionParameters
    {
        // Reverse
        HamJet::Types::HJTypes::Gain ReversePositionKp();
        HamJet::Types::HJTypes::Gain ReversePositionKd();
        HamJet::Types::HJTypes::ValidatedUInt8 ReversePositionN();
        HamJet::Types::HJTypes::Current ReversePositionIMax();
        HamJet::Types::HJTypes::Current ReversePositionIThreshold();
        HamJet::Types::HJTypes::Current ReversePositionISlewLimit();
        HamJet::Types::HJTypes::PercentageLowShort ReversePositionErrorThreshold();
        HamJet::Types::HJTypes::PercentageShort ReverseOpenLoopCurrent();
        HamJet::Types::HJTypes::TimeInterval ReverseOpenLoopPulseTime();
        HamJet::Types::HJTypes::TimeIntervalShort ReverseGiveUpOnUnachievedPositionTime();
        HamJet::Types::HJTypes::Discrete ReverseSolenoidPolarityInversion();
        HamJet::Types::HJTypes::Discrete ReversePositionSensorPolarityInversion();
        HamJet::Types::HJTypes::TimeIntervalLowShort ReverseStuckTimeout();
        HamJet::Types::HJTypes::ValidatedUInt16 ReverseCurrentKp();
        HamJet::Types::HJTypes::ValidatedUInt16 ReverseCurrentKi();
        HamJet::Types::HJTypes::Frequency ReverseCurrentPWMFrequency();
        HamJet::Types::HJTypes::Frequency ReverseCurrentDitherFrequency();
        HamJet::Types::HJTypes::Current ReverseCurrentDitherAmplitude();
         Reverse();
    }
    */

    // Jet Axis Position Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisPositionParameters
    {
        // Steering
        HamJet::Types::HJTypes::Gain SteeringPositionKp();
        HamJet::Types::HJTypes::Gain SteeringPositionKd();
        HamJet::Types::HJTypes::ValidatedUInt8 SteeringPositionN();
        HamJet::Types::HJTypes::Current SteeringPositionIMax();
        HamJet::Types::HJTypes::Current SteeringPositionIThreshold();
        HamJet::Types::HJTypes::Current SteeringPositionISlewLimit();
        HamJet::Types::HJTypes::PercentageLowShort SteeringPositionErrorThreshold();
        HamJet::Types::HJTypes::PercentageShort SteeringOpenLoopCurrent();
        HamJet::Types::HJTypes::TimeInterval SteeringOpenLoopPulseTime();
        HamJet::Types::HJTypes::TimeIntervalShort SteeringGiveUpOnUnachievedPositionTime();
        HamJet::Types::HJTypes::Discrete SteeringSolenoidPolarityInversion();
        HamJet::Types::HJTypes::Discrete SteeringPositionSensorPolarityInversion();
        HamJet::Types::HJTypes::TimeIntervalLowShort SteeringStuckTimeout();
        HamJet::Types::HJTypes::ValidatedUInt16 SteeringCurrentKp();
        HamJet::Types::HJTypes::ValidatedUInt16 SteeringCurrentKi();
        HamJet::Types::HJTypes::Frequency SteeringCurrentPWMFrequency();
        HamJet::Types::HJTypes::Frequency SteeringCurrentDitherFrequency();
        HamJet::Types::HJTypes::Current SteeringCurrentDitherAmplitude();
         Steering();
    }
    */

    // Jet Axis Ramp Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisRampParameters
    {
        HamJet::Types::HJTypes::TimeInterval SteeringRampTime();
        HamJet::Types::HJTypes::TimeInterval ReverseRampTime();
    }
    */

    // Jet Axis Response Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisResponseParameters
    {
        // Reverse
        inline constexpr auto MaximumReverseSensorRatioCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Ratio,15>& ReverseSensorRatio();
        inline constexpr auto MaximumReverseExtensionCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Position,15>& ReverseExtension();
         Reverse();
    }
    */

    // Jet Axis Response Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisResponseParameters
    {
        // Steering
        inline constexpr auto MaximumSteeringSensorRatioCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Ratio,15>& SteeringSensorRatio();
        inline constexpr auto MaximumSteeringExtensionCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Position,15>& SteeringExtension();
         Steering();
    }
    */

    // Jet Axis End Stops Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisEndStopsParameters
    {
        // Reverse
        HamJet::Types::HJTypes::Ratio ReverseLowPoint();
        HamJet::Types::HJTypes::Ratio ReverseHighPoint();
        HamJet::Types::HJTypes::Ratio ReverseCentre();
    }
    */

    // Jet Axis End Stops Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisEndStopsParameters
    {
        // Steering
        HamJet::Types::HJTypes::Ratio SteeringLowPoint();
        HamJet::Types::HJTypes::Ratio SteeringHighPoint();
        HamJet::Types::HJTypes::Ratio SteeringCentre();
    }
    */

    // Jet Axis IDeadband Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisIDeadbandParameters
    {
        // Reverse
        HamJet::Types::HJTypes::Current ReversePlusIdeadband();
        HamJet::Types::HJTypes::Current ReverseMinusIdeadband();
    }
    */

    // Jet Axis IDeadband Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetAxisIDeadbandParameters
    {
        // Steering
        HamJet::Types::HJTypes::Current SteeringPlusIdeadband();
        HamJet::Types::HJTypes::Current SteeringMinusIdeadband();
    }
    */

    // Jet Interface Parameters exist here but are exposed via the JetControlParameters like so...
    /*
    namespace JetInterfaceParameters
    {
        bool ShaftSpeedSensorIsFitted();
        HamJet::Types::HJTypes::ValidatedUInt8 ShaftFeatureCount();
        bool ShaftSpeedSensorPowerIs12V();
        bool AxisPositionSensorPowerIs12V();
         ();
    }
    */

}
