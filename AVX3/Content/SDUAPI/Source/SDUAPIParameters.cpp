/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// @file   SDUAPIParameters.cpp
/// @date   11/12/17
///

#include "SDUAPIParameters.h"
#include "SDUAPI.h"

using namespace AVX3;
using namespace HamJet::Types;

DataItem<HJTypes::AutopilotInputType> SDUAPIParameters::_inputType( HJTypes::AutopilotInputType::NotFitted );
DataItem<HJTypes::TimeIntervalShort> SDUAPIParameters::_bangBangInputSlewRate( HJTypes::TimeIntervalShort::NotFitted );
DataItem<HJTypes::VoltageBipolar> SDUAPIParameters::_analogInputPort( HJTypes::VoltageBipolar::NotFitted );
DataItem<HJTypes::VoltageBipolar> SDUAPIParameters::_analogInputMid( HJTypes::VoltageBipolar::NotFitted );
DataItem<HJTypes::VoltageBipolar> SDUAPIParameters::_analogInputStarboard( HJTypes::VoltageBipolar::NotFitted );

DataItem<HJTypes::AutopilotFeedbackType> SDUAPIParameters::_feedbackType( HJTypes::AutopilotFeedbackType::NotFitted );
DataItem<HJTypes::VoltageBipolar> SDUAPIParameters::_feedbackVoltagePort( HJTypes::VoltageBipolar::NotFitted );
DataItem<HJTypes::VoltageBipolar> SDUAPIParameters::_feedbackVoltageMid( HJTypes::VoltageBipolar::NotFitted );
DataItem<HJTypes::VoltageBipolar> SDUAPIParameters::_feedbackVoltageStarboard( HJTypes::VoltageBipolar::NotFitted );
DataItem<HJTypes::PercentageUnipolar> SDUAPIParameters::_feedbackOutputMonitorTolerance( HJTypes::PercentageUnipolar::NotFitted );

DataItem<HJTypes::Frequency> SDUAPIParameters::_feedbackFrequencyPort( HJTypes::Frequency::NotFitted );
DataItem<HJTypes::Frequency> SDUAPIParameters::_feedbackFrequencyMid( HJTypes::Frequency::NotFitted );
DataItem<HJTypes::Frequency> SDUAPIParameters::_feedbackFrequencyStarboard( HJTypes::Frequency::NotFitted );
DataItem<HJTypes::PercentageUnipolar> SDUAPIParameters::_feedbackDutyCyclePort( HJTypes::PercentageUnipolar::NotFitted );
DataItem<HJTypes::PercentageUnipolar> SDUAPIParameters::_feedbackDutyCycleMid( HJTypes::PercentageUnipolar::NotFitted );
DataItem<HJTypes::PercentageUnipolar> SDUAPIParameters::_feedbackDutyCycleStarboard( HJTypes::PercentageUnipolar::NotFitted );

DataItem<HJTypes::CurrentUltraLow> SDUAPIParameters::_feedbackCurrentPort( HJTypes::CurrentUltraLow::NotFitted );
DataItem<HJTypes::CurrentUltraLow> SDUAPIParameters::_feedbackCurrentMid( HJTypes::CurrentUltraLow::NotFitted );
DataItem<HJTypes::CurrentUltraLow> SDUAPIParameters::_feedbackCurrentStarboard( HJTypes::CurrentUltraLow::NotFitted );

DataItem<bool> SDUAPIParameters::_autopilotIsFitted( false );
DataItem<HJTypes::AnalogOutputSource> SDUAPIParameters::_autopilotFeedbackSource( HJTypes::AnalogOutputSource::NotFitted );

DataItem<bool> SDUAPIParameters::_isProvidingExtendedVesselIO( false );

void SDUAPIParameters::Init()
{
    if ( SDUAPI::NodeRecordExists() )
    {
        _inputType.Set( SDUAPI::Parameters().AutopilotInput.Type );
        _bangBangInputSlewRate.Set( SDUAPI::Parameters().AutopilotInput.BangBangInputSlewRate );
        _analogInputPort.Set( SDUAPI::Parameters().AutopilotInput.AnalogInputPort );
        _analogInputMid.Set( SDUAPI::Parameters().AutopilotInput.AnalogInputMid );
        _analogInputStarboard.Set( SDUAPI::Parameters().AutopilotInput.AnalogInputStarboard );

        _feedbackType.Set( SDUAPI::Parameters().AutopilotFeedback.Type );
        _feedbackVoltagePort.Set( SDUAPI::Parameters().AutopilotFeedback.VoltagePort );
        _feedbackVoltageMid.Set( SDUAPI::Parameters().AutopilotFeedback.VoltageMid );
        _feedbackVoltageStarboard.Set( SDUAPI::Parameters().AutopilotFeedback.VoltageStarboard );
        _feedbackFrequencyPort.Set( SDUAPI::Parameters().AutopilotFeedback.FrequencyPort );
        _feedbackFrequencyMid.Set( SDUAPI::Parameters().AutopilotFeedback.FrequencyMid );
        _feedbackFrequencyStarboard.Set( SDUAPI::Parameters().AutopilotFeedback.FrequencyStarboard );
        _feedbackDutyCyclePort.Set( SDUAPI::Parameters().AutopilotFeedback.DutyCyclePort );
        _feedbackDutyCycleMid.Set( SDUAPI::Parameters().AutopilotFeedback.DutyCycleMid );
        _feedbackDutyCycleStarboard.Set( SDUAPI::Parameters().AutopilotFeedback.DutyCycleStarboard );
        _feedbackCurrentPort.Set( SDUAPI::Parameters().AutopilotFeedback.CurrentPort );
        _feedbackCurrentMid.Set( SDUAPI::Parameters().AutopilotFeedback.CurrentMid );
        _feedbackCurrentStarboard.Set( SDUAPI::Parameters().AutopilotFeedback.CurrentStarboard );
        _feedbackOutputMonitorTolerance.Set( SDUAPI::Parameters().AutopilotFeedback.OutputMonitorTolerance );

        _autopilotIsFitted.Set( SDUAPI::Configuration().Local.AutopilotIsFitted );
        _autopilotFeedbackSource.Set( SDUAPI::Parameters().AutopilotFeedback.Source );

        _isProvidingExtendedVesselIO.Set( SDUAPI::Configuration().Local.IsProvidingExtendedVesselIO );
    }
    else
    {
        _inputType.ResetToDefault();
        _bangBangInputSlewRate.ResetToDefault();
        _analogInputPort.ResetToDefault();
        _analogInputMid.ResetToDefault();
        _analogInputStarboard.ResetToDefault();

        _feedbackType.ResetToDefault();
        _feedbackVoltagePort.ResetToDefault();
        _feedbackVoltageMid.ResetToDefault();
        _feedbackVoltageStarboard.ResetToDefault();
        _feedbackFrequencyPort.ResetToDefault();
        _feedbackFrequencyMid.ResetToDefault();
        _feedbackFrequencyStarboard.ResetToDefault();
        _feedbackDutyCyclePort.ResetToDefault();
        _feedbackDutyCycleMid.ResetToDefault();
        _feedbackDutyCycleStarboard.ResetToDefault();
        _feedbackCurrentPort.ResetToDefault();
        _feedbackCurrentMid.ResetToDefault();
        _feedbackCurrentStarboard.ResetToDefault();
        _feedbackOutputMonitorTolerance.ResetToDefault();

        _autopilotIsFitted.ResetToDefault();
        _autopilotFeedbackSource.ResetToDefault();

        _isProvidingExtendedVesselIO.ResetToDefault();
    }
    NewParametersLoaded();
}

HJTypes::AutopilotInputType SDUAPIParameters::InputType()
{
    return _inputType.Value();
}

HJTypes::TimeIntervalShort SDUAPIParameters::BangBangInputSlewRate()
{
    return _bangBangInputSlewRate.Value();
}

HJTypes::VoltageBipolar SDUAPIParameters::AnalogInputPort()
{
    return _analogInputPort.Value();
}

HJTypes::VoltageBipolar SDUAPIParameters::AnalogInputMid()
{
    return _analogInputMid.Value();
}

HJTypes::VoltageBipolar SDUAPIParameters::AnalogInputStarboard()
{
    return _analogInputStarboard.Value();
}

HJTypes::AutopilotFeedbackType SDUAPIParameters::FeedbackType()
{
    return _feedbackType.Value();
}

HJTypes::VoltageBipolar SDUAPIParameters::FeedbackVoltagePort()
{
    return _feedbackVoltagePort.Value();
}

HJTypes::VoltageBipolar SDUAPIParameters::FeedbackVoltageMid()
{
    return _feedbackVoltageMid.Value();
}

HJTypes::VoltageBipolar SDUAPIParameters::FeedbackVoltageStarboard()
{
    return _feedbackVoltageStarboard.Value();
}

HJTypes::Frequency SDUAPIParameters::FeedbackFrequencyPort()
{
    return _feedbackFrequencyPort.Value();
}

HJTypes::Frequency SDUAPIParameters::FeedbackFrequencyMid()
{
    return _feedbackFrequencyMid.Value();
}

HJTypes::Frequency SDUAPIParameters::FeedbackFrequencyStarboard()
{
    return _feedbackFrequencyStarboard.Value();
}

HJTypes::PercentageUnipolar SDUAPIParameters::FeedbackDutyCyclePort()
{
    return _feedbackDutyCyclePort.Value();
}

HJTypes::PercentageUnipolar SDUAPIParameters::FeedbackDutyCycleMid()
{
    return _feedbackDutyCycleMid.Value();
}

HJTypes::PercentageUnipolar SDUAPIParameters::FeedbackDutyCycleStarboard()
{
    return _feedbackDutyCycleStarboard.Value();
}

HJTypes::CurrentUltraLow SDUAPIParameters::FeedbackCurrentPort()
{
    return _feedbackCurrentPort.Value();
}

HJTypes::CurrentUltraLow SDUAPIParameters::FeedbackCurrentMid()
{
    return _feedbackCurrentMid.Value();
}

HJTypes::CurrentUltraLow SDUAPIParameters::FeedbackCurrentStarboard()
{
    return _feedbackCurrentStarboard.Value();
}

HJTypes::PercentageUnipolar SDUAPIParameters::FeedbackOutputMonitorTolerance()
{
    return _feedbackOutputMonitorTolerance.Value();
}

bool SDUAPIParameters::AutopilotIsFitted()
{
    return _autopilotIsFitted.Value();
}

HJTypes::AnalogOutputSource SDUAPIParameters::AutopilotFeedbackSource()
{
    return _autopilotFeedbackSource.Value();
}

bool SDUAPIParameters::IsProvidingExtendedVesselIO()
{
    return _isProvidingExtendedVesselIO.Value();
}
