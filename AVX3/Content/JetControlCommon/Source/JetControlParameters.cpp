/// Manages the Parameters Common to all Jet Controllers (JCU and CCU).
///

#include "JetControlParameters.h"

#include "MembershipManager.h"
#include "HJNetworkComms/NetworkService.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Protocols;
using namespace HamJet::Comms::Network;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::RTE::Patterns;

JetControlParameters::NewParametersLoadedCallback* JetControlParameters::_pnewParametersLoadedCallback = nullptr;

// Steering Position
DataItem<Gain> JetControlParameters::_steeringPositionKp( Gain::NotFitted );
DataItem<Gain> JetControlParameters::_steeringPositionKd( Gain::NotFitted );
DataItem<ValidatedUInt8> JetControlParameters::_steeringPositionN( ValidatedUInt8::NotFitted );
DataItem<Current> JetControlParameters::_steeringPositionIMax( Current::NotFitted );
DataItem<Current> JetControlParameters::_steeringPositionIThreshold( Current::NotFitted );
DataItem<Current> JetControlParameters::_steeringPositionISlewLimit( Current::NotFitted );
DataItem<PercentageLowShort> JetControlParameters::_steeringPositionErrorThreshold( PercentageLowShort::NotFitted );
DataItem<PercentageShort> JetControlParameters::_steeringOpenLoopCurrent( PercentageShort::NotFitted );
DataItem<TimeInterval> JetControlParameters::_steeringOpenLoopPulseTime( TimeInterval::NotFitted );
DataItem<TimeIntervalShort> JetControlParameters::_steeringGiveUpOnUnachievedPositionTime( TimeIntervalShort::NotFitted );
DataItem<Discrete> JetControlParameters::_steeringSolenoidPolarityInversion( Discrete::NotFitted );
//NOTE: This defaults to Discrete::Off so that Field Support can detect the difference between Steering/Reverse/Both JCUs.
// This is ONLY the FEEDBACK, so control of the hydraulic is still disabled and they can't be moved until the Solenoid
// Polarity Inversion is correctly set by a Node Record...
DataItem<Discrete> JetControlParameters::_steeringPositionSensorPolarityInversion( Discrete::Off );
DataItem<TimeIntervalLowShort> JetControlParameters::_steeringStuckTimeout( TimeIntervalLowShort::NotFitted );


// Reverse Position
DataItem<Gain> JetControlParameters::_reversePositionKp( Gain::NotFitted );
DataItem<Gain> JetControlParameters::_reversePositionKd( Gain::NotFitted );
DataItem<ValidatedUInt8> JetControlParameters::_reversePositionN( ValidatedUInt8::NotFitted );
DataItem<Current> JetControlParameters::_reversePositionIMax( Current::NotFitted );
DataItem<Current> JetControlParameters::_reversePositionIThreshold( Current::NotFitted );
DataItem<Current> JetControlParameters::_reversePositionISlewLimit( Current::NotFitted );
DataItem<PercentageLowShort> JetControlParameters::_reversePositionErrorThreshold( PercentageLowShort::NotFitted );
DataItem<PercentageShort> JetControlParameters::_reverseOpenLoopCurrent( PercentageShort::NotFitted );
DataItem<TimeInterval> JetControlParameters::_reverseOpenLoopPulseTime( TimeInterval::NotFitted );
DataItem<TimeIntervalShort> JetControlParameters::_reverseGiveUpOnUnachievedPositionTime( TimeIntervalShort::NotFitted );
DataItem<Discrete> JetControlParameters::_reverseSolenoidPolarityInversion( Discrete::NotFitted );
//NOTE: This defaults to Discrete::Off so that Field Support can detect the difference between Steering/Reverse/Both JCUs.
// This is ONLY the FEEDBACK, so control of the hydraulic is still disabled and they can't be moved until the Solenoid
// Polarity Inversion is correctly set by a Node Record...
DataItem<Discrete> JetControlParameters::_reversePositionSensorPolarityInversion( Discrete::Off );
DataItem<TimeIntervalLowShort> JetControlParameters::_reverseStuckTimeout( TimeIntervalLowShort::NotFitted );

// SteeringCurrent
DataItem<ValidatedUInt16> JetControlParameters::_steeringCurrentKp( ValidatedUInt16::NotFitted );
DataItem<ValidatedUInt16> JetControlParameters::_steeringCurrentKi( ValidatedUInt16::NotFitted );
DataItem<Frequency> JetControlParameters::_steeringCurrentPWMFrequency( Frequency::NotFitted );
DataItem<Frequency> JetControlParameters::_steeringCurrentDitherFrequency( Frequency::NotFitted );
DataItem<Current> JetControlParameters::_steeringCurrentDitherAmplitude( Current::NotFitted );

// ReverseCurrent
DataItem<ValidatedUInt16> JetControlParameters::_reverseCurrentKp( ValidatedUInt16::NotFitted );
DataItem<ValidatedUInt16> JetControlParameters::_reverseCurrentKi( ValidatedUInt16::NotFitted );
DataItem<Frequency> JetControlParameters::_reverseCurrentPWMFrequency( Frequency::NotFitted );
DataItem<Frequency> JetControlParameters::_reverseCurrentDitherFrequency( Frequency::NotFitted );
DataItem<Current> JetControlParameters::_reverseCurrentDitherAmplitude( Current::NotFitted );

// Hydraulic Oil
DataItem<SignalType> JetControlParameters::_hydraulicOilLevelSignalType( SignalType::NotFitted );
DataItem<JetSensorInput> JetControlParameters::_hydraulicOilLevelInput( JetSensorInput::NotFitted );

DataItem<SignalType> JetControlParameters::_hydraulicOilTemperatureSignalType( SignalType::NotFitted );
DataItem<JetSensorInput> JetControlParameters::_hydraulicOilTemperatureInput( JetSensorInput::NotFitted );
DataItem<GainSuperHighLong> JetControlParameters::_hydraulicOilTemperatureGain( GainSuperHighLong::NotFitted );
DataItem<TemperatureBipolar> JetControlParameters::_hydraulicOilTemperatureOffset( TemperatureBipolar::NotFitted );
DataItem<TemperatureBipolarShortish> JetControlParameters::_hydraulicOilTemperatureSensorMaximum( TemperatureBipolarShortish::NotFitted );
DataItem<TemperatureBipolarShortish> JetControlParameters::_hydraulicOilTemperatureSensorMinimum( TemperatureBipolarShortish::NotFitted );
DataItem<TemperatureBipolarShortish> JetControlParameters::_hydraulicOilTemperatureHighLimit( TemperatureBipolarShortish::NotFitted );

DataItem<SignalType> JetControlParameters::_hydraulicOilPressureSignalType( SignalType::NotFitted );
DataItem<JetSensorInput> JetControlParameters::_hydraulicOilPressureInput( JetSensorInput::NotFitted );
DataItem<GainSuperHighLong> JetControlParameters::_hydraulicOilPressureGain( GainSuperHighLong::NotFitted );
DataItem<PressureBipolar> JetControlParameters::_hydraulicOilPressureOffset( PressureBipolar::NotFitted );
DataItem<PressureShort> JetControlParameters::_hydraulicOilPressureSensorMaximum( PressureShort::NotFitted );
DataItem<PressureShort> JetControlParameters::_hydraulicOilPressureSensorMinimum( PressureShort::NotFitted );
DataItem<PressureShort> JetControlParameters::_hydraulicOilPressureLowLimit( PressureShort::NotFitted );
DataItem<PressureShort> JetControlParameters::_hydraulicOilPressureHighLimit( PressureShort::NotFitted );

// Bearing Oil
DataItem<SignalType> JetControlParameters::_bearingOilLevelSignalType( SignalType::NotFitted );
DataItem<JetSensorInput> JetControlParameters::_bearingOilLevelInput( JetSensorInput::NotFitted );

DataItem<SignalType> JetControlParameters::_bearingOilTemperatureSignalType( SignalType::NotFitted );
DataItem<JetSensorInput> JetControlParameters::_bearingOilTemperatureInput( JetSensorInput::NotFitted );
DataItem<GainSuperHighLong> JetControlParameters::_bearingOilTemperatureGain( GainSuperHighLong::NotFitted );
DataItem<TemperatureBipolar> JetControlParameters::_bearingOilTemperatureOffset( TemperatureBipolar::NotFitted );
DataItem<TemperatureBipolarShortish> JetControlParameters::_bearingOilTemperatureSensorMaximum( TemperatureBipolarShortish::NotFitted );
DataItem<TemperatureBipolarShortish> JetControlParameters::_bearingOilTemperatureSensorMinimum( TemperatureBipolarShortish::NotFitted );
DataItem<TemperatureBipolarShortish> JetControlParameters::_bearingOilTemperatureHighLimit( TemperatureBipolarShortish::NotFitted );

DataItem<SignalType> JetControlParameters::_bearingOilPressureSignalType( SignalType::NotFitted );
DataItem<JetSensorInput> JetControlParameters::_bearingOilPressureInput( JetSensorInput::NotFitted );

void JetControlParameters::Init( NewParametersLoadedCallback* newParametersLoadedCallback )
{
    _pnewParametersLoadedCallback = newParametersLoadedCallback;
}

Gain JetControlParameters::SteeringPositionKp()
{
    return _steeringPositionKp.Value();
}

Gain JetControlParameters::SteeringPositionKd()
{
    return _steeringPositionKd.Value();
}

ValidatedUInt8 JetControlParameters::SteeringPositionN()
{
    return _steeringPositionN.Value();
}

Current JetControlParameters::SteeringPositionIMax()
{
    return _steeringPositionIMax.Value();
}

Current JetControlParameters::SteeringPositionIThreshold()
{
    return _steeringPositionIThreshold.Value();
}

Current JetControlParameters::SteeringPositionISlewLimit()
{
    return _steeringPositionISlewLimit.Value();
}

PercentageLowShort JetControlParameters::SteeringPositionErrorThreshold()
{
    return _steeringPositionErrorThreshold.Value();
}

PercentageShort JetControlParameters::SteeringOpenLoopCurrent()
{
    return _steeringOpenLoopCurrent.Value();
}

TimeInterval JetControlParameters::SteeringOpenLoopPulseTime()
{
    return _steeringOpenLoopPulseTime.Value();
}

TimeIntervalShort JetControlParameters::SteeringGiveUpOnUnachievedPositionTime()
{
    return _steeringGiveUpOnUnachievedPositionTime.Value();
}

Discrete JetControlParameters::SteeringSolenoidPolarityInversion()
{
    return _steeringSolenoidPolarityInversion.Value();
}

Discrete JetControlParameters::SteeringPositionSensorPolarityInversion()
{
    return _steeringPositionSensorPolarityInversion.Value();
}

TimeIntervalLowShort JetControlParameters::SteeringStuckTimeout()
{
    return _steeringStuckTimeout.Value();
}

Gain JetControlParameters::ReversePositionKp()
{
    return _reversePositionKp.Value();
}

Gain JetControlParameters::ReversePositionKd()
{
    return _reversePositionKd.Value();
}

ValidatedUInt8 JetControlParameters::ReversePositionN()
{
    return _reversePositionN.Value();
}

Current JetControlParameters::ReversePositionIMax()
{
    return _reversePositionIMax.Value();
}

Current JetControlParameters::ReversePositionIThreshold()
{
    return _reversePositionIThreshold.Value();
}

Current JetControlParameters::ReversePositionISlewLimit()
{
    return _reversePositionISlewLimit.Value();
}

PercentageLowShort JetControlParameters::ReversePositionErrorThreshold()
{
    return _reversePositionErrorThreshold.Value();
}

PercentageShort JetControlParameters::ReverseOpenLoopCurrent()
{
    return _reverseOpenLoopCurrent.Value();
}

TimeInterval JetControlParameters::ReverseOpenLoopPulseTime()
{
    return _reverseOpenLoopPulseTime.Value();
}

TimeIntervalShort JetControlParameters::ReverseGiveUpOnUnachievedPositionTime()
{
    return _reverseGiveUpOnUnachievedPositionTime.Value();
}

Discrete JetControlParameters::ReverseSolenoidPolarityInversion()
{
    return _reverseSolenoidPolarityInversion.Value();
}

Discrete JetControlParameters::ReversePositionSensorPolarityInversion()
{
    return _reversePositionSensorPolarityInversion.Value();
}

TimeIntervalLowShort JetControlParameters::ReverseStuckTimeout()
{
    return _reverseStuckTimeout.Value();
}

ValidatedUInt16 JetControlParameters::SteeringCurrentKp()
{
    return _steeringCurrentKp.Value();
}

ValidatedUInt16 JetControlParameters::SteeringCurrentKi()
{
    return _steeringCurrentKi.Value();
}

Frequency JetControlParameters::SteeringCurrentPWMFrequency()
{
    return _steeringCurrentPWMFrequency.Value();
}

Frequency JetControlParameters::SteeringCurrentDitherFrequency()
{
    return _steeringCurrentDitherFrequency.Value();
}

Current JetControlParameters::SteeringCurrentDitherAmplitude()
{
    return _steeringCurrentDitherAmplitude.Value();
}

ValidatedUInt16 JetControlParameters::ReverseCurrentKp()
{
    return _reverseCurrentKp.Value();
}

ValidatedUInt16 JetControlParameters::ReverseCurrentKi()
{
    return _reverseCurrentKi.Value();
}

Frequency JetControlParameters::ReverseCurrentPWMFrequency()
{
    return _reverseCurrentPWMFrequency.Value();
}

Frequency JetControlParameters::ReverseCurrentDitherFrequency()
{
    return _reverseCurrentDitherFrequency.Value();
}

Current JetControlParameters::ReverseCurrentDitherAmplitude()
{
    return _reverseCurrentDitherAmplitude.Value();
}

TemperatureBipolarShortish JetControlParameters::HydraulicOilTemperatureHighLimit()
{
    return _hydraulicOilTemperatureHighLimit.Value();
}

PressureShort JetControlParameters::HydraulicOilPressureLowLimit()
{
    return _hydraulicOilPressureLowLimit.Value();
}

PressureShort JetControlParameters::HydraulicOilPressureHighLimit()
{
    return _hydraulicOilPressureHighLimit.Value();
}

SignalType JetControlParameters::HydraulicOilLevelSignalType()
{
    return _hydraulicOilLevelSignalType.Value();
}

JetSensorInput JetControlParameters::HydraulicOilLevelInput()
{
    return _hydraulicOilLevelInput.Value();
}

SignalType JetControlParameters::HydraulicOilTemperatureSignalType()
{
    return _hydraulicOilTemperatureSignalType.Value();
}

JetSensorInput JetControlParameters::HydraulicOilTemperatureInput()
{
    return _hydraulicOilTemperatureInput.Value();
}

GainSuperHighLong JetControlParameters::HydraulicOilTemperatureGain()
{
    return _hydraulicOilTemperatureGain.Value();
}

TemperatureBipolar JetControlParameters::HydraulicOilTemperatureOffset()
{
    return _hydraulicOilTemperatureOffset.Value();
}

TemperatureBipolarShortish JetControlParameters::HydraulicOilTemperatureSensorMaximum()
{
    return _hydraulicOilTemperatureSensorMaximum.Value();
}

TemperatureBipolarShortish JetControlParameters::HydraulicOilTemperatureSensorMinimum()
{
    return _hydraulicOilTemperatureSensorMinimum.Value();
}

SignalType JetControlParameters::HydraulicOilPressureSignalType()
{
    return _hydraulicOilPressureSignalType.Value();
}

JetSensorInput JetControlParameters::HydraulicOilPressureInput()
{
    return _hydraulicOilPressureInput.Value();
}

GainSuperHighLong JetControlParameters::HydraulicOilPressureGain()
{
    return _hydraulicOilPressureGain.Value();
}

PressureBipolar JetControlParameters::HydraulicOilPressureOffset()
{
    return _hydraulicOilPressureOffset.Value();
}

PressureShort JetControlParameters::HydraulicOilPressureSensorMaximum()
{
    return _hydraulicOilPressureSensorMaximum.Value();
}

PressureShort JetControlParameters::HydraulicOilPressureSensorMinimum()
{
    return _hydraulicOilPressureSensorMinimum.Value();
}

SignalType JetControlParameters::BearingOilLevelSignalType()
{
    return _bearingOilLevelSignalType.Value();
}

JetSensorInput JetControlParameters::BearingOilLevelInput()
{
    return _bearingOilLevelInput.Value();
}

SignalType JetControlParameters::BearingOilTemperatureSignalType()
{
    return _bearingOilTemperatureSignalType.Value();
}

JetSensorInput JetControlParameters::BearingOilTemperatureInput()
{
    return _bearingOilTemperatureInput.Value();
}

GainSuperHighLong JetControlParameters::BearingOilTemperatureGain()
{
    return _bearingOilTemperatureGain.Value();
}

TemperatureBipolar JetControlParameters::BearingOilTemperatureOffset()
{
    return _bearingOilTemperatureOffset.Value();
}

TemperatureBipolarShortish JetControlParameters::BearingOilTemperatureSensorMaximum()
{
    return _bearingOilTemperatureSensorMaximum.Value();
}

TemperatureBipolarShortish JetControlParameters::BearingOilTemperatureSensorMinimum()
{
    return _bearingOilTemperatureSensorMinimum.Value();
}

TemperatureBipolarShortish JetControlParameters::BearingOilTemperatureHighLimit()
{
    return _bearingOilTemperatureHighLimit.Value();
}

SignalType JetControlParameters::BearingOilPressureSignalType()
{
    return _bearingOilPressureSignalType.Value();
}

JetSensorInput JetControlParameters::BearingOilPressureInput()
{
    return _bearingOilPressureInput.Value();
}


bool JetControlParameters::HandleJetAxisControllerPositionParametersRequest( const AVX3Protocol::JetAxisControllerPositionParametersParameterPairs& fields,
                                                                             NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                             NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if (fields.Axis.IsRelevant())
    {
        bool validSurface = false;
        AVX3Protocol::JetAxisControllerPositionParameters response;
        if ( fields.Axis.GetValue() == JetAxis::Steering )
        {
            validSurface = true;
            response.Axis = JetAxis::Steering;
            response.N = SteeringPositionN();
            response.Kp = SteeringPositionKp();
            response.Kd = SteeringPositionKd();
            response.IMax = SteeringPositionIMax();
            response.IThreshold = SteeringPositionIThreshold();
            response.ISlewLimit = SteeringPositionISlewLimit();
            response.ErrorThreshold = SteeringPositionErrorThreshold();
            response.OpenLoopCurrent = SteeringOpenLoopCurrent();
            response.OpenLoopPulseTime = SteeringOpenLoopPulseTime();
        }
        else if ( fields.Axis.GetValue() == JetAxis::Reverse )
        {
            validSurface = true;
            response.Axis = JetAxis::Reverse;
            response.N = ReversePositionN();
            response.Kp = ReversePositionKp();
            response.Kd = ReversePositionKd();
            response.IMax = ReversePositionIMax();
            response.IThreshold = ReversePositionIThreshold();
            response.ISlewLimit = ReversePositionISlewLimit();
            response.ErrorThreshold = ReversePositionErrorThreshold();
            response.OpenLoopCurrent = ReverseOpenLoopCurrent();
            response.OpenLoopPulseTime = ReverseOpenLoopPulseTime();
        }
        else
        {
            // Not a valid surface
        }

        if ( validSurface )
        {
            NetworkService::Send( &response, sourceNetwork, sourceAddress );
            // We've sent the Response - DON'T send the Ack
            sendAck = false;
        }
        else
        {
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
    }
    else
    {
        // Leave the ack as whatever the default was - other handlers may want to set
        // something specific...
    }

    return sendAck;
}

bool JetControlParameters::HandleJetAxisControllerPositionParametersCommand( const AVX3Protocol::JetAxisControllerPositionParametersParameterPairs& fields,
                                                                             NMEA2000Protocol::AcknowledgeGroupFunction & ack )
{
    if ( ! MembershipManager::IsOverridden() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::AccessDenied;
    }
    else if ( !fields.Axis.IsRelevant() )
    {
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorIncompleteParameters;
    }
    else
    {
        // All good! Do that thang...
        // Assume success...
        ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::NoErrorAckOK;

        if ( fields.Axis.GetValue() == JetAxis::Steering )
        {
            if ( fields.N.IsRelevant() )
            {
                _steeringPositionN.Set( fields.N.GetValue() );
            }
            if ( fields.Kp.IsRelevant() )
            {
                _steeringPositionKp.Set( fields.Kp.GetValue() );
            }
            if ( fields.Kd.IsRelevant() )
            {
                _steeringPositionKd.Set( fields.Kd.GetValue() );
            }
            if ( fields.IMax.IsRelevant() )
            {
                _steeringPositionIMax.Set( fields.IMax.GetValue() );
            }
            if ( fields.IThreshold.IsRelevant() )
            {
                _steeringPositionIThreshold.Set( fields.IThreshold.GetValue() );
            }
            if ( fields.ErrorThreshold.IsRelevant() )
            {
                _steeringPositionErrorThreshold.Set( fields.ErrorThreshold.GetValue() );
            }
            if ( fields.OpenLoopCurrent.IsRelevant() )
            {
                _steeringOpenLoopCurrent.Set( fields.OpenLoopCurrent.GetValue() );
            }
            if ( fields.OpenLoopPulseTime.IsRelevant() )
            {
                _steeringOpenLoopPulseTime.Set( fields.OpenLoopPulseTime.GetValue() );
            }
            if ( fields.ISlewLimit.IsRelevant() )
            {
                _steeringPositionISlewLimit.Set( fields.ISlewLimit.GetValue() );
            }
            HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Temporary %s Parameters Loaded", __FUNCTION__,
                                                            HJTypes::ToString( fields.Axis.GetValue() ) );

            if ( _pnewParametersLoadedCallback != nullptr )
            {
                ( *_pnewParametersLoadedCallback )();
            }
        }
        else if ( fields.Axis.GetValue() == JetAxis::Reverse )
        {
            if ( fields.N.IsRelevant() )
            {
                _reversePositionN.Set( fields.N.GetValue() );
            }
            if ( fields.Kp.IsRelevant() )
            {
                _reversePositionKp.Set( fields.Kp.GetValue() );
            }
            if ( fields.Kd.IsRelevant() )
            {
                _reversePositionKd.Set( fields.Kd.GetValue() );
            }
            if ( fields.IMax.IsRelevant() )
            {
                _reversePositionIMax.Set( fields.IMax.GetValue() );
            }
            if ( fields.IThreshold.IsRelevant() )
            {
                _reversePositionIThreshold.Set( fields.IThreshold.GetValue() );
            }
            if ( fields.ErrorThreshold.IsRelevant() )
            {
                _reversePositionErrorThreshold.Set( fields.ErrorThreshold.GetValue() );
            }
            if ( fields.OpenLoopCurrent.IsRelevant() )
            {
                _reverseOpenLoopCurrent.Set( fields.OpenLoopCurrent.GetValue() );
            }
            if ( fields.OpenLoopPulseTime.IsRelevant() )
            {
                _reverseOpenLoopPulseTime.Set( fields.OpenLoopPulseTime.GetValue() );
            }
            if ( fields.ISlewLimit.IsRelevant() )
            {
                _reversePositionISlewLimit.Set( fields.ISlewLimit.GetValue() );
            }
            HamJet::RTE::Diagnostics::Trace::WriteLine( "%s: Temporary %s Parameters Loaded", __FUNCTION__,
                                                            HJTypes::ToString( fields.Axis.GetValue() ) );

            if ( _pnewParametersLoadedCallback != nullptr )
            {
                ( *_pnewParametersLoadedCallback )();
            }
        }
        else
        {
            // Unknown Surface!!! Do NOTHING...
            ack.PGNErrorCode = NMEA2000Types::ErrorCodesAcknowledgement::HJErrorInvalidParameter;
        }
    }
    // This is a Command - we ALWAYS send an Ack
    return true;
}
