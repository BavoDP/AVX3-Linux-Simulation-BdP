/// Defines the Parameters Interface required by the Jet Control Common library.
///

#pragma once

// Includes
#include "HJTypes/Types.h"
#include "DataItem.h"
#include "HJNetworkComms/NetworkPort.h"
#include "NMEA2000Protocol/Protocol.h"
#include "AVX3Protocol/Protocol.h"
#include "HamRTime/Patterns/Functor.h"
#include "HamRTime/Collections/Span.h"
#include "HamRTime/Collections/ArrayWrapper.h"

// Types
namespace AVX3
{

class JetControlParameters
{
public:

    using NewParametersLoadedCallback = HamJet::RTE::Patterns::Function<void>;

    static void Init( NewParametersLoadedCallback* newParametersLoadedCallback );

    // Jet Position Sensing Parameters
    static HamJet::Types::HJTypes::SignalType JetPositionSensingSignalType();
    static bool JetPositionSensingPowerIs12V();

    // Steering Position
    static bool SteeringNozzleIsFitted();
    static HamJet::Types::HJTypes::Gain SteeringPositionKp();
    static HamJet::Types::HJTypes::Gain SteeringPositionKd();
    static HamJet::Types::HJTypes::ValidatedUInt8 SteeringPositionN();
    static HamJet::Types::HJTypes::Current SteeringPositionIMax();
    static HamJet::Types::HJTypes::Current SteeringPositionIThreshold();
    static HamJet::Types::HJTypes::Current SteeringPositionISlewLimit();
    static HamJet::Types::HJTypes::PercentageLowShort SteeringPositionErrorThreshold();
    static HamJet::Types::HJTypes::PercentageShort SteeringOpenLoopCurrent();
    static HamJet::Types::HJTypes::TimeInterval SteeringOpenLoopPulseTime();
    static HamJet::Types::HJTypes::TimeIntervalShort SteeringGiveUpOnUnachievedPositionTime();
    static HamJet::Types::HJTypes::Discrete SteeringSolenoidPolarityInversion();
    static HamJet::Types::HJTypes::Discrete SteeringPositionSensorPolarityInversion();
    static HamJet::Types::HJTypes::TimeIntervalLowShort SteeringStuckTimeout();

    // ReversePosition
    static bool ReverseDuctIsFitted();
    static HamJet::Types::HJTypes::Gain ReversePositionKp();
    static HamJet::Types::HJTypes::Gain ReversePositionKd();
    static HamJet::Types::HJTypes::ValidatedUInt8 ReversePositionN();
    static HamJet::Types::HJTypes::Current ReversePositionIMax();
    static HamJet::Types::HJTypes::Current ReversePositionIThreshold();
    static HamJet::Types::HJTypes::Current ReversePositionISlewLimit();
    static HamJet::Types::HJTypes::PercentageLowShort ReversePositionErrorThreshold();
    static HamJet::Types::HJTypes::PercentageShort ReverseOpenLoopCurrent();
    static HamJet::Types::HJTypes::TimeInterval ReverseOpenLoopPulseTime();
    static HamJet::Types::HJTypes::TimeIntervalShort ReverseGiveUpOnUnachievedPositionTime();
    static HamJet::Types::HJTypes::Discrete ReverseSolenoidPolarityInversion();
    static HamJet::Types::HJTypes::Discrete ReversePositionSensorPolarityInversion();
    static HamJet::Types::HJTypes::TimeIntervalLowShort ReverseStuckTimeout();


    // SteeringCurrent
    static HamJet::Types::HJTypes::ValidatedUInt16 SteeringCurrentKp();
    static HamJet::Types::HJTypes::ValidatedUInt16 SteeringCurrentKi();
    static HamJet::Types::HJTypes::Frequency SteeringCurrentPWMFrequency();
    static HamJet::Types::HJTypes::Frequency SteeringCurrentDitherFrequency();
    static HamJet::Types::HJTypes::Current SteeringCurrentDitherAmplitude();

    // ReverseCurrent
    static HamJet::Types::HJTypes::ValidatedUInt16 ReverseCurrentKp();
    static HamJet::Types::HJTypes::ValidatedUInt16 ReverseCurrentKi();
    static HamJet::Types::HJTypes::Frequency ReverseCurrentPWMFrequency();
    static HamJet::Types::HJTypes::Frequency ReverseCurrentDitherFrequency();
    static HamJet::Types::HJTypes::Current ReverseCurrentDitherAmplitude();

    // Hydraulic Oil Sensors
    static HamJet::Types::HJTypes::SignalType HydraulicOilLevelSignalType();
    static HamJet::Types::AVX3Types::JetSensorInput HydraulicOilLevelInput();

    static HamJet::Types::HJTypes::SignalType HydraulicOilTemperatureSignalType();
    static HamJet::Types::AVX3Types::JetSensorInput HydraulicOilTemperatureInput();
    static HamJet::Types::HJTypes::TemperatureBipolar HydraulicOilTemperatureOffset();
    static HamJet::Types::HJTypes::GainSuperHighLong HydraulicOilTemperatureGain();
    static HamJet::Types::HJTypes::TemperatureBipolarShortish HydraulicOilTemperatureSensorMaximum();
    static HamJet::Types::HJTypes::TemperatureBipolarShortish HydraulicOilTemperatureSensorMinimum();
    static HamJet::Types::HJTypes::TemperatureBipolarShortish HydraulicOilTemperatureHighLimit();

    static HamJet::Types::HJTypes::SignalType HydraulicOilPressureSignalType();
    static HamJet::Types::AVX3Types::JetSensorInput HydraulicOilPressureInput();
    static HamJet::Types::HJTypes::GainSuperHighLong HydraulicOilPressureGain();
    static HamJet::Types::HJTypes::PressureBipolar HydraulicOilPressureOffset();
    static HamJet::Types::HJTypes::PressureShort HydraulicOilPressureSensorMaximum();
    static HamJet::Types::HJTypes::PressureShort HydraulicOilPressureSensorMinimum();
    static HamJet::Types::HJTypes::PressureShort HydraulicOilPressureLowLimit();
    static HamJet::Types::HJTypes::PressureShort HydraulicOilPressureHighLimit();

    // Bearing Oil Sensors
    static HamJet::Types::HJTypes::SignalType BearingOilLevelSignalType();
    static HamJet::Types::AVX3Types::JetSensorInput BearingOilLevelInput();

    static HamJet::Types::HJTypes::SignalType BearingOilTemperatureSignalType();
    static HamJet::Types::AVX3Types::JetSensorInput BearingOilTemperatureInput();
    static HamJet::Types::HJTypes::TemperatureBipolar BearingOilTemperatureOffset();
    static HamJet::Types::HJTypes::GainSuperHighLong BearingOilTemperatureGain();
    static HamJet::Types::HJTypes::TemperatureBipolarShortish BearingOilTemperatureSensorMaximum();
    static HamJet::Types::HJTypes::TemperatureBipolarShortish BearingOilTemperatureSensorMinimum();
    static HamJet::Types::HJTypes::TemperatureBipolarShortish BearingOilTemperatureHighLimit();

    static HamJet::Types::HJTypes::SignalType BearingOilPressureSignalType();
    static HamJet::Types::AVX3Types::JetSensorInput BearingOilPressureInput();

    static constexpr uint32_t MaximumAxisResponseCount = 15;
    static HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::SensorRatioHydraulicExtensionPair*> SteeringAxisResponse();
    static HamJet::RTE::Collections::Span<const HamJet::Types::HJTypes::SensorRatioHydraulicExtensionPair*> ReverseAxisResponse();

    /// Handle a request for Jet Axis Controller Position Parameters
    ///
    /// @param fields           const reference to the Parameter Pairs defining the request
    /// @param sourceNetwork    the network on which the request was received
    /// @param sourceAddress    the address from which the request was received
    /// @param ack              acknowledgement message that can be filled out by the function
    ///
    /// @return                 whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(ComplexRequest, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetAxisControllerPositionParameters)
    ///
    static bool HandleJetAxisControllerPositionParametersRequest( const HamJet::Protocols::AVX3Protocol::JetAxisControllerPositionParametersParameterPairs& fields,
                                                                  HamJet::Comms::Network::NetworkPortReference sourceNetwork,
                                                                  HamJet::Protocols::ISO11783Protocol::Address sourceAddress,
                                                                  HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );

    /// Handle a command to set the Jet Axis Controller Position Parameters
    ///
    /// The command will override any parameters already loaded from the node-record, but
    /// the commanded parameters are only set "volatile", and will be set to
    /// the values stored in the node records after a power cycle of if a new node record is received.
    ///
    /// @param fields   reference to the Parameter Pairs defining the command
    /// @param ack      acknowledgement message that can be filled out by the function
    ///
    /// @return         whether or not to send the acknowledgement.
    ///
    /// @attribute Handler(ComplexCommand, HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetAxisControllerPositionParameters)
    ///
    static bool HandleJetAxisControllerPositionParametersCommand( const HamJet::Protocols::AVX3Protocol::JetAxisControllerPositionParametersParameterPairs& fields,
                                                                  HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction& ack );


private:
    JetControlParameters() = delete;

protected:

    static NewParametersLoadedCallback* _pnewParametersLoadedCallback;

    // Steering Position
    static DataItem<HamJet::Types::HJTypes::ValidatedUInt8> _steeringPositionN;
    static DataItem<HamJet::Types::HJTypes::Gain> _steeringPositionKp;
    static DataItem<HamJet::Types::HJTypes::Gain> _steeringPositionKd;
    static DataItem<HamJet::Types::HJTypes::Current> _steeringPositionIMax;
    static DataItem<HamJet::Types::HJTypes::Current> _steeringPositionIThreshold;
    static DataItem<HamJet::Types::HJTypes::Current> _steeringPositionISlewLimit;
    static DataItem<HamJet::Types::HJTypes::PercentageLowShort> _steeringPositionErrorThreshold;
    static DataItem<HamJet::Types::HJTypes::PercentageShort> _steeringOpenLoopCurrent;
    static DataItem<HamJet::Types::HJTypes::TimeInterval> _steeringOpenLoopPulseTime;
    static DataItem<HamJet::Types::HJTypes::TimeIntervalShort> _steeringGiveUpOnUnachievedPositionTime;
    static DataItem<HamJet::Types::HJTypes::Discrete> _steeringSolenoidPolarityInversion;
    static DataItem<HamJet::Types::HJTypes::Discrete> _steeringPositionSensorPolarityInversion;
    static DataItem<HamJet::Types::HJTypes::TimeIntervalLowShort> _steeringStuckTimeout;

    // Reverse Position
    static DataItem<HamJet::Types::HJTypes::ValidatedUInt8> _reversePositionN;
    static DataItem<HamJet::Types::HJTypes::Gain> _reversePositionKp;
    static DataItem<HamJet::Types::HJTypes::Gain> _reversePositionKd;
    static DataItem<HamJet::Types::HJTypes::Current> _reversePositionIMax;
    static DataItem<HamJet::Types::HJTypes::Current> _reversePositionIThreshold;
    static DataItem<HamJet::Types::HJTypes::Current> _reversePositionISlewLimit;
    static DataItem<HamJet::Types::HJTypes::PercentageLowShort> _reversePositionErrorThreshold;
    static DataItem<HamJet::Types::HJTypes::PercentageShort> _reverseOpenLoopCurrent;
    static DataItem<HamJet::Types::HJTypes::TimeInterval> _reverseOpenLoopPulseTime;
    static DataItem<HamJet::Types::HJTypes::TimeIntervalShort> _reverseGiveUpOnUnachievedPositionTime;
    static DataItem<HamJet::Types::HJTypes::Discrete> _reverseSolenoidPolarityInversion;
    static DataItem<HamJet::Types::HJTypes::Discrete> _reversePositionSensorPolarityInversion;
    static DataItem<HamJet::Types::HJTypes::TimeIntervalLowShort> _reverseStuckTimeout;

    // SteeringCurrent
    static DataItem<HamJet::Types::HJTypes::ValidatedUInt16> _steeringCurrentKp;
    static DataItem<HamJet::Types::HJTypes::ValidatedUInt16> _steeringCurrentKi;
    static DataItem<HamJet::Types::HJTypes::Frequency> _steeringCurrentPWMFrequency;
    static DataItem<HamJet::Types::HJTypes::Frequency> _steeringCurrentDitherFrequency;
    static DataItem<HamJet::Types::HJTypes::Current> _steeringCurrentDitherAmplitude;

    // ReverseCurrent
    static DataItem<HamJet::Types::HJTypes::ValidatedUInt16> _reverseCurrentKp;
    static DataItem<HamJet::Types::HJTypes::ValidatedUInt16> _reverseCurrentKi;
    static DataItem<HamJet::Types::HJTypes::Frequency> _reverseCurrentPWMFrequency;
    static DataItem<HamJet::Types::HJTypes::Frequency> _reverseCurrentDitherFrequency;
    static DataItem<HamJet::Types::HJTypes::Current> _reverseCurrentDitherAmplitude;

    // Hydraulic Oil
    static DataItem<HamJet::Types::HJTypes::SignalType> _hydraulicOilLevelSignalType;
    static DataItem<HamJet::Types::AVX3Types::JetSensorInput> _hydraulicOilLevelInput;

    static DataItem<HamJet::Types::HJTypes::SignalType> _hydraulicOilTemperatureSignalType;
    static DataItem<HamJet::Types::AVX3Types::JetSensorInput> _hydraulicOilTemperatureInput;
    static DataItem<HamJet::Types::HJTypes::GainSuperHighLong> _hydraulicOilTemperatureGain;
    static DataItem<HamJet::Types::HJTypes::TemperatureBipolar> _hydraulicOilTemperatureOffset;
    static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _hydraulicOilTemperatureSensorMaximum;
    static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _hydraulicOilTemperatureSensorMinimum;
    static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _hydraulicOilTemperatureHighLimit;

    static DataItem<HamJet::Types::HJTypes::SignalType> _hydraulicOilPressureSignalType;
    static DataItem<HamJet::Types::AVX3Types::JetSensorInput> _hydraulicOilPressureInput;
    static DataItem<HamJet::Types::HJTypes::GainSuperHighLong> _hydraulicOilPressureGain;
    static DataItem<HamJet::Types::HJTypes::PressureBipolar> _hydraulicOilPressureOffset;
    static DataItem<HamJet::Types::HJTypes::PressureShort> _hydraulicOilPressureSensorMaximum;
    static DataItem<HamJet::Types::HJTypes::PressureShort> _hydraulicOilPressureSensorMinimum;
    static DataItem<HamJet::Types::HJTypes::PressureShort> _hydraulicOilPressureLowLimit;
    static DataItem<HamJet::Types::HJTypes::PressureShort> _hydraulicOilPressureHighLimit;

    // Bearing Oil
    static DataItem<HamJet::Types::HJTypes::SignalType> _bearingOilLevelSignalType;
    static DataItem<HamJet::Types::AVX3Types::JetSensorInput> _bearingOilLevelInput;

    static DataItem<HamJet::Types::HJTypes::SignalType> _bearingOilTemperatureSignalType;
    static DataItem<HamJet::Types::AVX3Types::JetSensorInput> _bearingOilTemperatureInput;
    static DataItem<HamJet::Types::HJTypes::GainSuperHighLong> _bearingOilTemperatureGain;
    static DataItem<HamJet::Types::HJTypes::TemperatureBipolar> _bearingOilTemperatureOffset;
    static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _bearingOilTemperatureSensorMaximum;
    static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _bearingOilTemperatureSensorMinimum;
    static DataItem<HamJet::Types::HJTypes::TemperatureBipolarShortish> _bearingOilTemperatureHighLimit;

    static DataItem<HamJet::Types::HJTypes::SignalType> _bearingOilPressureSignalType;
    static DataItem<HamJet::Types::AVX3Types::JetSensorInput> _bearingOilPressureInput;

    static inline DataItemVector<HamJet::Types::HJTypes::SensorRatioHydraulicExtensionPair, MaximumAxisResponseCount> _steeringAxisResponse;
    static inline DataItemVector<HamJet::Types::HJTypes::SensorRatioHydraulicExtensionPair, MaximumAxisResponseCount> _reverseAxisResponse;
};

}
// namespace AVX3

// PENDING: CAP Merge:
// These Parameters must exist to satisfy the code-gen Parameters.cpp, even though they are unused.
// Do not use these in trunk, this entire file should be merged from the CAP branch when it's ready.
namespace AVX3
{
    namespace BearingOilLevelParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }

    namespace BearingOilPressureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }

    namespace BearingOilTemperatureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
        HamJet::Types::HJTypes::GainSuperHighLong SensorGain();
        HamJet::Types::HJTypes::TemperatureBipolar SensorOffset();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMaximum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMinimum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish HighLimit();
    }

    namespace HydraulicOilLevelParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
    }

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

    namespace HydraulicOilTemperatureParameters
    {
        HamJet::Types::HJTypes::SignalType SensorSignalType();
        HamJet::Types::AVX3Types::JetSensorInput SensorInput();
        HamJet::Types::HJTypes::GainSuperHighLong SensorGain();
        HamJet::Types::HJTypes::TemperatureBipolar SensorOffset();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMaximum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish SensorMinimum();
        HamJet::Types::HJTypes::TemperatureBipolarShortish HighLimit();
    }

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
    }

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
    }

    namespace JetAxisRampParameters
    {
        HamJet::Types::HJTypes::TimeInterval SteeringRampTime();
        HamJet::Types::HJTypes::TimeInterval ReverseRampTime();
    }

    namespace JetAxisResponseParameters
    {
        // Reverse
        inline constexpr auto MaximumReverseSensorRatioCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Ratio,15>& ReverseSensorRatio();
        inline constexpr auto MaximumReverseExtensionCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Position,15>& ReverseExtension();
    }

    namespace JetAxisResponseParameters
    {
        // Steering
        inline constexpr auto MaximumSteeringSensorRatioCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Ratio,15>& SteeringSensorRatio();
        inline constexpr auto MaximumSteeringExtensionCount = 15;
        const HamJet::RTE::Collections::ArrayWrapper<HamJet::Types::HJTypes::Position,15>& SteeringExtension();
    }

    namespace JetAxisSetupParameters
    {
        // Reverse
        HamJet::Types::HJTypes::Current ReversePlusIdeadband();
        HamJet::Types::HJTypes::Current ReverseMinusIdeadband();
        HamJet::Types::HJTypes::Ratio ReverseLowPoint();
        HamJet::Types::HJTypes::Ratio ReverseCentre();
        HamJet::Types::HJTypes::Ratio ReverseHighPoint();
    }

    namespace JetAxisSetupParameters
    {
        // Steering
        HamJet::Types::HJTypes::Current SteeringPlusIdeadband();
        HamJet::Types::HJTypes::Current SteeringMinusIdeadband();
        HamJet::Types::HJTypes::Ratio SteeringLowPoint();
        HamJet::Types::HJTypes::Ratio SteeringCentre();
        HamJet::Types::HJTypes::Ratio SteeringHighPoint();
    }

    namespace JetInterfaceParameters
    {
        bool ShaftSpeedSensorIsFitted();
        HamJet::Types::HJTypes::ValidatedUInt8 ShaftFeatureCount();
        bool ShaftSpeedSensorPowerIs12V();
        bool AxisPositionSensorPowerIs12V();
    }
}
