/// Manages the Parameters and Configuration from the Node Record for the other classes in this Node.
///
/// @file   VDRIUExternalInterfaceParameters.h
/// @date   06/05/2019
///

#pragma once

// Includes
#include "DataItem.h"
#include "NMEA0183Protocol/Protocol.h"
#include "AVX3Types/Types.h"
#include "NMEA0183Types/Types.h"

// Defines

// Types
namespace AVX3
{
    class VDRIUExternalInterfaceParameters
    {
    public:
        static void Init();

        // Parameter getters.
        static HamJet::Types::NMEA0183Types::TalkerID VoyageDataTalkerID();
        static HamJet::Types::AVX3Types::VoyageDataReportMode ReportMode();
        static HamJet::Types::HJTypes::FrequencyHigh SerialPortBaudRate();

        static HamJet::Types::AVX3Types::VoyageDataSentenceRate AlarmRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate PropulsionRemoteControlRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate RevolutionsPerMinuteRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate RudderOrderAngleRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate RudderSensorAngleRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate TransducerJetBearingOilSwitchTempRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate TransducerJetBearingOilPT100TempRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate TransducerJetHydraulicOilRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate TransducerFeedbackRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate TransducerDemandRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate TimeAndDateRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate ActiveFaultRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate JetSensorDataRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate JetSteeringDemandRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate JetSteeringFeedbackRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate FireFightingRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate StationMappingRate();
        static HamJet::Types::AVX3Types::VoyageDataSentenceRate SystemVersionRate();

        static bool FFSIsFitted( HamJet::Types::HJTypes::PropulsionLineLocation location );

    private:
        // Delete constructor and destructor as this is a static class
        VDRIUExternalInterfaceParameters() = delete;
        ~VDRIUExternalInterfaceParameters() = delete;

        /// @attribute Trigger(NewParametersLoaded, Function)
        ///
        static void NewParametersLoaded();

        static DataItem<HamJet::Types::NMEA0183Types::TalkerID> _talkerID;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataReportMode> _reportMode;
        static DataItem<HamJet::Types::HJTypes::FrequencyHigh> _serialPortBaudRate;

        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _alarmRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _propulsionRemoteControlRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _revolutionsPerMinuteRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _rudderOrderAngleRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _rudderSensorAngleRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _transducerJetBearingOilSwitchTempRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _transducerJetBearingOilPT100TempRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _transducerJetHydraulicOilRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _transducerFeedbackRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _transducerDemandRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _timeAndDateRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _activeFaultRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _jetSensorDataRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _jetSteeringDemandRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _jetSteeringFeedbackRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _fireFightingRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _stationMappingRate;
        static DataItem<HamJet::Types::AVX3Types::VoyageDataSentenceRate> _systemVersionRate;
    };

}