/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// @file   VDRIUExternalInterfaceParameters.cpp
/// @date   06/05/2019
///

#include "VDRIUExternalInterfaceParameters.h"
#include "VDRIUExternalInterface.h"

#include "HJDataUtilities/Convert.h"

using namespace AVX3;
using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;

DataItem<NMEA0183Types::TalkerID> VDRIUExternalInterfaceParameters::_talkerID = NMEA0183Types::TalkerID::CWFHamiltonCoSpecific;
DataItem<AVX3Types::VoyageDataReportMode> VDRIUExternalInterfaceParameters::_reportMode = AVX3Types::VoyageDataReportMode::Both;
DataItem<HJTypes::FrequencyHigh> VDRIUExternalInterfaceParameters::_serialPortBaudRate = Convert::IntegerTo<HJTypes::FrequencyHigh>( 38400 );

DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_alarmRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_propulsionRemoteControlRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_revolutionsPerMinuteRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_rudderOrderAngleRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_rudderSensorAngleRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_transducerJetBearingOilSwitchTempRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_transducerJetBearingOilPT100TempRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_transducerJetHydraulicOilRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_transducerFeedbackRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_transducerDemandRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_timeAndDateRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_activeFaultRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_jetSensorDataRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_jetSteeringDemandRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_jetSteeringFeedbackRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_fireFightingRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_stationMappingRate = AVX3Types::VoyageDataSentenceRate::Off;
DataItem<AVX3Types::VoyageDataSentenceRate> VDRIUExternalInterfaceParameters::_systemVersionRate = AVX3Types::VoyageDataSentenceRate::Off;

PropulsionLineSpecificDataItem<bool> fifiIsFitted{ false };

void VDRIUExternalInterfaceParameters::Init()
{
    if ( VDRIUExternalInterface::NodeRecordExists() )
    {
        // Load parameters
        _talkerID.Set( VDRIUExternalInterface::Parameters().VoyageDataRecorderInterface.TalkerIdentifier, HamJet::Types::IsValid );
        _reportMode.Set( VDRIUExternalInterface::Parameters().VoyageDataRecorderInterface.ReportMode );
        _serialPortBaudRate.Set( VDRIUExternalInterface::Parameters().VoyageDataRecorderInterface.BaudRate );

        _alarmRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.ALRAlarm );
        _propulsionRemoteControlRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.PRCPropulsionRemoteControl );
        _revolutionsPerMinuteRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.RPMRevolutionPerMinute );
        _rudderOrderAngleRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.RORRudderOrderAngle );
        _rudderSensorAngleRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.RSARudderSensorAngle );
        _transducerJetBearingOilSwitchTempRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.XDRJetBearingOilSwitchTemp );
        _transducerJetBearingOilPT100TempRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.XDRJetBearingOilPT100Temp );
        _transducerJetHydraulicOilRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.XDRJetHydraulicOil );
        _transducerFeedbackRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.XDRFeedback );
        _transducerDemandRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.XDRDemand );
        _timeAndDateRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.ZDATimeAndDate );
        _activeFaultRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.FLTActiveFault );
        _jetSensorDataRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.JSNJetSensorData );
        _jetSteeringDemandRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.RRCJetSteeringDemand );
        _jetSteeringFeedbackRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.RSXJetSteeringFeedback );
        _fireFightingRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.FFIFireFighting );
        _stationMappingRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.SMPStationMapping );
        _systemVersionRate.Set( VDRIUExternalInterface::Parameters().SentenceRates.SVRSystemVersion );

        // Populate Propulsion Line Specific Data Items
        for ( uint_fast8_t i = 0; i < VDRIUExternalInterface::Binding().PropulsionLineCount; i++ )
        {
            const auto& propulsionLineData = VDRIUExternalInterface::Binding().PropulsionLine[i];
            if ( const auto& location = propulsionLineData.Location;
                 IsValid( location ) )
            {
                fifiIsFitted[location].Set( propulsionLineData.FFSIsFitted );
    }
        }
    }
    else
    {
        // Reset parameters to defaults
        _talkerID.ResetToDefault();
        _reportMode.ResetToDefault();
        _serialPortBaudRate.ResetToDefault();

        _alarmRate.ResetToDefault();
        _propulsionRemoteControlRate.ResetToDefault();
        _revolutionsPerMinuteRate.ResetToDefault();
        _rudderOrderAngleRate.ResetToDefault();
        _rudderSensorAngleRate.ResetToDefault();
        _transducerJetBearingOilSwitchTempRate.ResetToDefault();
        _transducerJetBearingOilPT100TempRate.ResetToDefault();
        _transducerJetHydraulicOilRate.ResetToDefault();
        _transducerFeedbackRate.ResetToDefault();
        _transducerDemandRate.ResetToDefault();
        _timeAndDateRate.ResetToDefault();
        _activeFaultRate.ResetToDefault();
        _jetSensorDataRate.ResetToDefault();
        _jetSteeringDemandRate.ResetToDefault();
        _jetSteeringFeedbackRate.ResetToDefault();
        _fireFightingRate.ResetToDefault();
        _stationMappingRate.ResetToDefault();
        _systemVersionRate.ResetToDefault();

        fifiIsFitted.ForAll( [] ( auto& data ) { data.ResetToDefault(); } );
    }
    // NOTE: Dependent classes expect this to be called EVEN if
    // the parameters are all left at their default values.
    NewParametersLoaded();
}

HamJet::Types::NMEA0183Types::TalkerID VDRIUExternalInterfaceParameters::VoyageDataTalkerID()
{
    return _talkerID.Value();
}

AVX3Types::VoyageDataReportMode VDRIUExternalInterfaceParameters::ReportMode()
{
    return _reportMode.Value();
}

HJTypes::FrequencyHigh VDRIUExternalInterfaceParameters::SerialPortBaudRate()
{
    return _serialPortBaudRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::AlarmRate()
{
    return _alarmRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::PropulsionRemoteControlRate()
{
    return _propulsionRemoteControlRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::RevolutionsPerMinuteRate()
{
    return _revolutionsPerMinuteRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::RudderOrderAngleRate()
{
    return _rudderOrderAngleRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::RudderSensorAngleRate()
{
    return _rudderSensorAngleRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::TransducerJetBearingOilSwitchTempRate()
{
    return _transducerJetBearingOilSwitchTempRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::TransducerJetBearingOilPT100TempRate()
{
    return _transducerJetBearingOilPT100TempRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::TransducerJetHydraulicOilRate()
{
    return _transducerJetHydraulicOilRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::TransducerFeedbackRate()
{
    return _transducerFeedbackRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::TransducerDemandRate()
{
    return _transducerDemandRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::TimeAndDateRate()
{
    return _timeAndDateRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::ActiveFaultRate()
{
    return _activeFaultRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::JetSensorDataRate()
{
    return _jetSensorDataRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::JetSteeringDemandRate()
{
    return _jetSteeringDemandRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::JetSteeringFeedbackRate()
{
    return _jetSteeringFeedbackRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::FireFightingRate()
{
    return _fireFightingRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::StationMappingRate()
{
    return _stationMappingRate.Value();
}

AVX3Types::VoyageDataSentenceRate VDRIUExternalInterfaceParameters::SystemVersionRate()
{
    return _systemVersionRate.Value();
}

bool VDRIUExternalInterfaceParameters::FFSIsFitted( HJTypes::PropulsionLineLocation location )
{
    if ( !IsValid( location ) )
    {
        return false;
    }
    return fifiIsFitted[location].Value();
}