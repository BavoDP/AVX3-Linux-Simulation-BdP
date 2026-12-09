/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///

#include "JCUControlParameters.h"

#include "MembershipManager.h"
#include "JCUControl.h"

#include "HJNetworkComms/NetworkService.h"
#include "HJDataUtilities/Convert.h"
#include "HamRTime/Patterns/Functor.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Comms::Network;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;

namespace
{
    // Steering Position
    DataItem<bool> steeringNozzleIsFitted( true );

    // ReversePosition
    DataItem<bool> reverseDuctIsFitted( true );

    // Jet Shaft Speed
    DataItem<bool> shaftSpeedInputIsFitted( true );
    DataItem<HamJet::Types::HJTypes::ValidatedUInt8> jetShaftFeatureCount( 0 );

    // Configuration
    DataItem<bool> bearingOilPumpOutputIsFitted( false );
    DataItem<bool> auxiliaryHydraulicPumpInputIsFitted( false );
    DataItem<bool> auxiliaryHydraulicPumpOutputIsFitted( false );
    DataItem<bool> forcedWaterLubricationPumpInputIsFitted( false );
}
// Anonymous namespace

void JCUControlParameters::Init()
{
    if ( JCUControl::NodeRecordExists() )
    {
        static auto newParametersLoadedCallback = NewParametersLoadedCallback( &NewParametersLoaded );
        JetControlParameters::Init( &newParametersLoadedCallback );

        auto& parameters = JCUControl::Parameters();
        auto& propulsionLine = parameters.PropulsionLine;

        // Steering Position
        steeringNozzleIsFitted.Set( propulsionLine.JetAxisController.SteeringPositionIsFitted );
        if ( steeringNozzleIsFitted.Value() )
        {
            _steeringPositionKp.Set( propulsionLine.JetAxisController.SteeringPosition.Kp );
            _steeringPositionKd.Set( propulsionLine.JetAxisController.SteeringPosition.Kd );
            _steeringPositionN.Set( propulsionLine.JetAxisController.SteeringPosition.N );
            _steeringPositionIMax.Set( propulsionLine.JetAxisController.SteeringPosition.IMax );
            _steeringPositionIThreshold.Set( propulsionLine.JetAxisController.SteeringPosition.IThreshold );
            _steeringPositionISlewLimit.Set( propulsionLine.JetAxisController.SteeringPosition.ISlewLimit );
            _steeringPositionErrorThreshold.Set( propulsionLine.JetAxisController.SteeringPosition.ErrorThreshold );
            _steeringOpenLoopCurrent.Set( propulsionLine.JetAxisController.SteeringPosition.OpenLoopCurrent );
            _steeringOpenLoopPulseTime.Set( propulsionLine.JetAxisController.SteeringPosition.OpenLoopPulseTime );
            _steeringGiveUpOnUnachievedPositionTime.Set( propulsionLine.JetAxisController.SteeringPosition.GiveUpOnUnachievedPositionTime );
            _steeringSolenoidPolarityInversion.Set( propulsionLine.JetAxisController.SteeringPosition.SolenoidPolarityInversion );
            _steeringPositionSensorPolarityInversion.Set( propulsionLine.JetAxisController.SteeringPosition.PositionSensorPolarityInversion );
            _steeringStuckTimeout.Set( propulsionLine.JetAxisController.SteeringPosition.StuckTimeout );
        }
        else
        {
            _steeringPositionKp.ResetToDefault();
            _steeringPositionKd.ResetToDefault();
            _steeringPositionN.ResetToDefault();
            _steeringPositionIMax.ResetToDefault();
            _steeringPositionIThreshold.ResetToDefault();
            _steeringPositionISlewLimit.ResetToDefault();
            _steeringPositionErrorThreshold.ResetToDefault();
            _steeringOpenLoopCurrent.ResetToDefault();
            _steeringOpenLoopPulseTime.ResetToDefault();
            _steeringGiveUpOnUnachievedPositionTime.ResetToDefault();
            // MUST set the Defaults if the Steering Nozzle is not fitted
            // This prevents the Steering Solenoid control from driving anywhere, and retains the correct Feedback to
            // allow detection of Steering being 'Not Fitted'...
            _steeringSolenoidPolarityInversion.ResetToDefault();
            _steeringPositionSensorPolarityInversion.ResetToDefault();
            _steeringStuckTimeout.ResetToDefault();
        }
        // ReversePosition
        reverseDuctIsFitted.Set( propulsionLine.JetAxisController.ReversePositionIsFitted );
        if ( reverseDuctIsFitted.Value() )
        {
            _reversePositionKp.Set( propulsionLine.JetAxisController.ReversePosition.Kp );
            _reversePositionKd.Set( propulsionLine.JetAxisController.ReversePosition.Kd );
            _reversePositionN.Set( propulsionLine.JetAxisController.ReversePosition.N );
            _reversePositionIMax.Set( propulsionLine.JetAxisController.ReversePosition.IMax );
            _reversePositionIThreshold.Set( propulsionLine.JetAxisController.ReversePosition.IThreshold );
            _reversePositionISlewLimit.Set( propulsionLine.JetAxisController.ReversePosition.ISlewLimit );
            _reversePositionErrorThreshold.Set( propulsionLine.JetAxisController.ReversePosition.ErrorThreshold );
            _reverseOpenLoopCurrent.Set( propulsionLine.JetAxisController.ReversePosition.OpenLoopCurrent );
            _reverseOpenLoopPulseTime.Set( propulsionLine.JetAxisController.ReversePosition.OpenLoopPulseTime );
            _reverseGiveUpOnUnachievedPositionTime.Set( propulsionLine.JetAxisController.ReversePosition.GiveUpOnUnachievedPositionTime );
            _reverseSolenoidPolarityInversion.Set( propulsionLine.JetAxisController.ReversePosition.SolenoidPolarityInversion );
            _reversePositionSensorPolarityInversion.Set( propulsionLine.JetAxisController.ReversePosition.PositionSensorPolarityInversion );
            _reverseStuckTimeout.Set( propulsionLine.JetAxisController.ReversePosition.StuckTimeout );
        }
        else
        {
            _reversePositionKp.ResetToDefault();
            _reversePositionKd.ResetToDefault();
            _reversePositionN.ResetToDefault();
            _reversePositionIMax.ResetToDefault();
            _reversePositionIThreshold.ResetToDefault();
            _reversePositionISlewLimit.ResetToDefault();
            _reversePositionErrorThreshold.ResetToDefault();
            _reverseOpenLoopCurrent.ResetToDefault();
            _reverseOpenLoopPulseTime.ResetToDefault();
            _reverseGiveUpOnUnachievedPositionTime.ResetToDefault();
            // MUST set the Defaults if the Reverse Duct is not fitted
            // This prevents the Reverse Solenoid control from driving anywhere, and retains the correct Feedback to
            // allow detection of Reverse being 'Not Fitted'...
            _reverseSolenoidPolarityInversion.ResetToDefault();
            _reversePositionSensorPolarityInversion.ResetToDefault();
            _reverseStuckTimeout.ResetToDefault();
        }
        // SteeringCurrent
        if ( propulsionLine.JetAxisController.SteeringCurrentIsFitted )
        {
            _steeringCurrentKp.Set(propulsionLine.JetAxisController.SteeringCurrent.Kp);
            _steeringCurrentKi.Set(propulsionLine.JetAxisController.SteeringCurrent.Ki);
            _steeringCurrentPWMFrequency.Set(propulsionLine.JetAxisController.SteeringCurrent.PWMFrequency);
            _steeringCurrentDitherFrequency.Set(propulsionLine.JetAxisController.SteeringCurrent.DitherFrequency);
            _steeringCurrentDitherAmplitude.Set(propulsionLine.JetAxisController.SteeringCurrent.DitherAmplitude);
        }
        else
        {
            _steeringCurrentKp.ResetToDefault();
            _steeringCurrentKi.ResetToDefault();
            _steeringCurrentPWMFrequency.ResetToDefault();
            _steeringCurrentDitherFrequency.ResetToDefault();
            _steeringCurrentDitherAmplitude.ResetToDefault();
        }

        // ReverseCurrent
        if ( propulsionLine.JetAxisController.ReverseCurrentIsFitted )
        {
            _reverseCurrentKp.Set(propulsionLine.JetAxisController.ReverseCurrent.Kp);
            _reverseCurrentKi.Set(propulsionLine.JetAxisController.ReverseCurrent.Ki);
            _reverseCurrentPWMFrequency.Set(propulsionLine.JetAxisController.ReverseCurrent.PWMFrequency);
            _reverseCurrentDitherFrequency.Set(propulsionLine.JetAxisController.ReverseCurrent.DitherFrequency);
            _reverseCurrentDitherAmplitude.Set(propulsionLine.JetAxisController.ReverseCurrent.DitherAmplitude);
        }
        else
        {
            _reverseCurrentKp.ResetToDefault();
            _reverseCurrentKi.ResetToDefault();
            _reverseCurrentPWMFrequency.ResetToDefault();
            _reverseCurrentDitherFrequency.ResetToDefault();
            _reverseCurrentDitherAmplitude.ResetToDefault();
        }

        // Hydraulic Oil
        if ( propulsionLine.JetOilStatus.HydraulicOilLevelIsFitted )
        {
            _hydraulicOilLevelSignalType.Set( propulsionLine.JetOilStatus.HydraulicOilLevel.SignalType );
            _hydraulicOilLevelInput.Set( propulsionLine.JetOilStatus.HydraulicOilLevel.Input );
        }
        else
        {
            _hydraulicOilLevelSignalType.ResetToDefault();
            _hydraulicOilLevelInput.ResetToDefault();
        }
        if ( propulsionLine.JetOilStatus.HydraulicOilTemperatureIsFitted )
        {
            _hydraulicOilTemperatureSignalType.Set( propulsionLine.JetOilStatus.HydraulicOilTemperature.SignalType );
            _hydraulicOilTemperatureInput.Set( propulsionLine.JetOilStatus.HydraulicOilTemperature.Input );
            _hydraulicOilTemperatureGain.Set( propulsionLine.JetOilStatus.HydraulicOilTemperature.Gain );
            _hydraulicOilTemperatureOffset.Set( propulsionLine.JetOilStatus.HydraulicOilTemperature.Offset );
            _hydraulicOilTemperatureHighLimit.Set( propulsionLine.JetOilStatus.HydraulicOilTemperature.HighLimit );
            _hydraulicOilTemperatureSensorMaximum.Set( propulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMaximum );
            _hydraulicOilTemperatureSensorMinimum.Set( propulsionLine.JetOilStatus.HydraulicOilTemperature.SensorMinimum );
        }
        else
        {
            _hydraulicOilTemperatureSignalType.ResetToDefault();
            _hydraulicOilTemperatureInput.ResetToDefault();
            _hydraulicOilTemperatureGain.ResetToDefault();
            _hydraulicOilTemperatureOffset.ResetToDefault();
            _hydraulicOilTemperatureHighLimit.ResetToDefault();
            _hydraulicOilTemperatureSensorMaximum.ResetToDefault();
            _hydraulicOilTemperatureSensorMinimum.ResetToDefault();
        }

        if ( propulsionLine.JetOilStatus.HydraulicOilPressureIsFitted )
        {
            _hydraulicOilPressureSignalType.Set( propulsionLine.JetOilStatus.HydraulicOilPressure.SignalType );
            _hydraulicOilPressureInput.Set( propulsionLine.JetOilStatus.HydraulicOilPressure.Input );
            _hydraulicOilPressureGain.Set( propulsionLine.JetOilStatus.HydraulicOilPressure.Gain );
            _hydraulicOilPressureOffset.Set( propulsionLine.JetOilStatus.HydraulicOilPressure.Offset );
            _hydraulicOilPressureLowLimit.Set( propulsionLine.JetOilStatus.HydraulicOilPressure.LowLimit );
            _hydraulicOilPressureHighLimit.Set( propulsionLine.JetOilStatus.HydraulicOilPressure.HighLimit );
            _hydraulicOilPressureSensorMaximum.Set( propulsionLine.JetOilStatus.HydraulicOilPressure.SensorMaximum );
            _hydraulicOilPressureSensorMinimum.Set( propulsionLine.JetOilStatus.HydraulicOilPressure.SensorMinimum );
        }
        else
        {
            _hydraulicOilPressureSignalType.ResetToDefault();
            _hydraulicOilPressureInput.ResetToDefault();
            _hydraulicOilPressureGain.ResetToDefault();
            _hydraulicOilPressureOffset.ResetToDefault();
            _hydraulicOilPressureLowLimit.ResetToDefault();
            _hydraulicOilPressureHighLimit.ResetToDefault();
            _hydraulicOilPressureSensorMaximum.ResetToDefault();
            _hydraulicOilPressureSensorMinimum.ResetToDefault();
        }

        // Bearing Oil
        if ( propulsionLine.JetOilStatus.BearingOilLevelIsFitted )
        {
            _bearingOilLevelSignalType.Set( propulsionLine.JetOilStatus.BearingOilLevel.SignalType );
            _bearingOilLevelInput.Set( propulsionLine.JetOilStatus.BearingOilLevel.Input );
        }
        else
        {
            _bearingOilLevelSignalType.ResetToDefault();
            _bearingOilLevelInput.ResetToDefault();
        }

        if ( propulsionLine.JetOilStatus.BearingOilTemperatureIsFitted )
        {
            _bearingOilTemperatureSignalType.Set( propulsionLine.JetOilStatus.BearingOilTemperature.SignalType );
            _bearingOilTemperatureInput.Set( propulsionLine.JetOilStatus.BearingOilTemperature.Input );
            _bearingOilTemperatureGain.Set( propulsionLine.JetOilStatus.BearingOilTemperature.Gain );
            _bearingOilTemperatureOffset.Set( propulsionLine.JetOilStatus.BearingOilTemperature.Offset );
            _bearingOilTemperatureHighLimit.Set( propulsionLine.JetOilStatus.BearingOilTemperature.HighLimit );
            _bearingOilTemperatureSensorMaximum.Set( propulsionLine.JetOilStatus.BearingOilTemperature.SensorMaximum );
            _bearingOilTemperatureSensorMinimum.Set( propulsionLine.JetOilStatus.BearingOilTemperature.SensorMinimum );
        }
        else
        {
            _bearingOilTemperatureSignalType.ResetToDefault();
            _bearingOilTemperatureInput.ResetToDefault();
            _bearingOilTemperatureGain.ResetToDefault();
            _bearingOilTemperatureOffset.ResetToDefault();
            _bearingOilTemperatureHighLimit.ResetToDefault();
            _bearingOilTemperatureSensorMaximum.ResetToDefault();
            _bearingOilTemperatureSensorMinimum.ResetToDefault();
        }

        if ( propulsionLine.JetOilStatus.BearingOilPressureIsFitted )
        {
            _bearingOilPressureSignalType.Set( propulsionLine.JetOilStatus.BearingOilPressure.SignalType );
            _bearingOilPressureInput.Set( propulsionLine.JetOilStatus.BearingOilPressure.Input );
        }
        else
        {
            _bearingOilPressureSignalType.ResetToDefault();
            _bearingOilPressureInput.ResetToDefault();
        }

        // Jet Shaft Speed
        shaftSpeedInputIsFitted.Set( propulsionLine.JetShaftSpeed.ShaftSpeedInputIsFitted );
        if ( shaftSpeedInputIsFitted.Value() )
        {
            jetShaftFeatureCount.Set( propulsionLine.JetShaftSpeed.ShaftSpeedInput.FeatureCount );
        }
        else
        {
            jetShaftFeatureCount.ResetToDefault();
        }

        // Axis Response
        static_assert( MaximumAxisResponseCount >=
                       JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::MaximumSteeringAxisResponseCount,
                       "Insufficient storage allocated for Parameter Vector" );
        _steeringAxisResponse.Reset();
        for ( uint32_t i = 0; i < propulsionLine.JetCharacteristics.SteeringAxisResponseCount; i++ )
        {
            _steeringAxisResponse.Add(
                {
                    propulsionLine.JetCharacteristics.SteeringAxisResponse[i].SensorRatio,
                    propulsionLine.JetCharacteristics.SteeringAxisResponse[i].Extension,
                } );
        }

        static_assert( MaximumAxisResponseCount >=
                       JCUControlNodeRecord::ParametersSection::PropulsionLineSection::JetCharacteristicsSection::MaximumReverseAxisResponseCount,
                       "Insufficient storage allocated for Parameter Vector" );
        _reverseAxisResponse.Reset();
        for ( uint32_t i = 0; i < propulsionLine.JetCharacteristics.ReverseAxisResponseCount; i++ )
        {
            _reverseAxisResponse.Add(
                {
                    propulsionLine.JetCharacteristics.ReverseAxisResponse[i].SensorRatio,
                    propulsionLine.JetCharacteristics.ReverseAxisResponse[i].Extension,
                } );
        }

        // Configuration
        bearingOilPumpOutputIsFitted.Set( JCUControl::Configuration().Local.BearingOilPumpOutputIsFitted );
        auxiliaryHydraulicPumpInputIsFitted.Set( JCUControl::Configuration().Local.AuxiliaryHydraulicPumpInputIsFitted );
        auxiliaryHydraulicPumpOutputIsFitted.Set( JCUControl::Configuration().Local.AuxiliaryHydraulicPumpOutputIsFitted );
        forcedWaterLubricationPumpInputIsFitted.Set( JCUControl::Configuration().Local.ForcedWaterLubricationPumpInputIsFitted );
    }
    else
    {
        // Steering Position
        steeringNozzleIsFitted.ResetToDefault();
        _steeringPositionKp.ResetToDefault();
        _steeringPositionKd.ResetToDefault();
        _steeringPositionN.ResetToDefault();
        _steeringPositionIMax.ResetToDefault();
        _steeringPositionIThreshold.ResetToDefault();
        _steeringPositionISlewLimit.ResetToDefault();
        _steeringPositionErrorThreshold.ResetToDefault();
        _steeringOpenLoopCurrent.ResetToDefault();
        _steeringOpenLoopPulseTime.ResetToDefault();
        _steeringGiveUpOnUnachievedPositionTime.ResetToDefault();
        _steeringSolenoidPolarityInversion.ResetToDefault();
        _steeringPositionSensorPolarityInversion.ResetToDefault();
        _steeringStuckTimeout.ResetToDefault();

        // ReversePosition
        reverseDuctIsFitted.ResetToDefault();
        _reversePositionKp.ResetToDefault();
        _reversePositionKd.ResetToDefault();
        _reversePositionN.ResetToDefault();
        _reversePositionIMax.ResetToDefault();
        _reversePositionIThreshold.ResetToDefault();
        _reversePositionISlewLimit.ResetToDefault();
        _reversePositionErrorThreshold.ResetToDefault();
        _reverseOpenLoopCurrent.ResetToDefault();
        _reverseOpenLoopPulseTime.ResetToDefault();
        _reverseGiveUpOnUnachievedPositionTime.ResetToDefault();
        _reverseSolenoidPolarityInversion.ResetToDefault();
        _reversePositionSensorPolarityInversion.ResetToDefault();
        _reverseStuckTimeout.ResetToDefault();

        // SteeringCurrent
        _steeringCurrentKp.ResetToDefault();
        _steeringCurrentKi.ResetToDefault();
        _steeringCurrentPWMFrequency.ResetToDefault();
        _steeringCurrentDitherFrequency.ResetToDefault();
        _steeringCurrentDitherAmplitude.ResetToDefault();

        // ReverseCurrent
        _reverseCurrentKp.ResetToDefault();
        _reverseCurrentKi.ResetToDefault();
        _reverseCurrentPWMFrequency.ResetToDefault();
        _reverseCurrentDitherFrequency.ResetToDefault();
        _reverseCurrentDitherAmplitude.ResetToDefault();

        // Hydraulic Oil Fault Thresholds
        _hydraulicOilTemperatureHighLimit.ResetToDefault();
        _hydraulicOilPressureLowLimit.ResetToDefault();
        _hydraulicOilPressureHighLimit.ResetToDefault();

        // Hydraulic Oil Sensors
        _hydraulicOilLevelSignalType.ResetToDefault();
        _hydraulicOilLevelInput.ResetToDefault();

        _hydraulicOilTemperatureSignalType.ResetToDefault();
        _hydraulicOilTemperatureInput.ResetToDefault();
        _hydraulicOilTemperatureGain.ResetToDefault();
        _hydraulicOilTemperatureOffset.ResetToDefault();
        _hydraulicOilTemperatureSensorMaximum.ResetToDefault();
        _hydraulicOilTemperatureSensorMinimum.ResetToDefault();

        _hydraulicOilPressureSignalType.ResetToDefault();
        _hydraulicOilPressureInput.ResetToDefault();
        _hydraulicOilPressureGain.ResetToDefault();
        _hydraulicOilPressureOffset.ResetToDefault();
        _hydraulicOilPressureSensorMaximum.ResetToDefault();
        _hydraulicOilPressureSensorMinimum.ResetToDefault();

        // Bearing Oil Sensors
        _bearingOilLevelSignalType.ResetToDefault();
        _bearingOilLevelInput.ResetToDefault();

        _bearingOilTemperatureSignalType.ResetToDefault();
        _bearingOilTemperatureInput.ResetToDefault();
        _bearingOilTemperatureGain.ResetToDefault();
        _bearingOilTemperatureOffset.ResetToDefault();
        _bearingOilTemperatureSensorMaximum.ResetToDefault();
        _bearingOilTemperatureSensorMinimum.ResetToDefault();

        _bearingOilPressureSignalType.ResetToDefault();
        _bearingOilPressureInput.ResetToDefault();

        // Jet Shaft Speed
        shaftSpeedInputIsFitted.ResetToDefault();
        jetShaftFeatureCount.ResetToDefault();

        // Axis Response
        _steeringAxisResponse.Reset();
        _reverseAxisResponse.Reset();

        // Configuration
        bearingOilPumpOutputIsFitted.ResetToDefault();
        auxiliaryHydraulicPumpInputIsFitted.ResetToDefault();
        auxiliaryHydraulicPumpOutputIsFitted.ResetToDefault();
        forcedWaterLubricationPumpInputIsFitted.ResetToDefault();
    }

    NewParametersLoaded();
}

SignalType JetControlParameters::JetPositionSensingSignalType()
{
    // JCU does NOT support other signal type sensors.
    return SignalType::Voltage;
}

bool JetControlParameters::JetPositionSensingPowerIs12V()
{
    // Not configurable for JCU.
    return false;
}

bool JCUControlParameters::ShaftSpeedInputIsFitted()
{
    return shaftSpeedInputIsFitted.Value();
}

HJTypes::ValidatedUInt8 JCUControlParameters::JetShaftFeatureCount()
{
    return jetShaftFeatureCount.Value();
}

bool JetControlParameters::SteeringNozzleIsFitted()
{
    return steeringNozzleIsFitted.Value();
}

bool JetControlParameters::ReverseDuctIsFitted()
{
    return reverseDuctIsFitted.Value();
}

Span<const SensorRatioHydraulicExtensionPair*> JetControlParameters::SteeringAxisResponse()
{
    return _steeringAxisResponse.Values();
}

Span<const SensorRatioHydraulicExtensionPair*> JetControlParameters::ReverseAxisResponse()
{
    return _reverseAxisResponse.Values();
}

bool JCUControlParameters::BearingOilPumpOutputIsFitted()
{
    return bearingOilPumpOutputIsFitted.Value();
}

bool JCUControlParameters::AuxiliaryHydraulicPumpInputIsFitted()
{
    return auxiliaryHydraulicPumpInputIsFitted.Value();
}

bool JCUControlParameters::AuxiliaryHydraulicPumpOutputIsFitted()
{
    return auxiliaryHydraulicPumpOutputIsFitted.Value();
}

bool JCUControlParameters::ForcedWaterLubricationPumpInputIsFitted()
{
    return forcedWaterLubricationPumpInputIsFitted.Value();
}
