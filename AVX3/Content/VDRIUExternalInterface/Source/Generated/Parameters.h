/// Parameter access for Node.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterGen.py
/// XML Model:
///     BuildTools/CodeGen/ParameterGen/Source/ParameterCodeModel.py
/// Generator Command Line:
///     -a VDRIUExternalInterface -t ../Common//Templates/Parameters.h.tmpl -o Source/Generated/Parameters.h -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/NMEA0183Types/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml -p ../../Platform/AVX3Protocol/Definitions/Protocol.xml ../..//Platform/AVX3ParameterDefinitions/NodeParameterPGs.xml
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

        // VDRIUExternalInterface
    namespace VoyageDataRecorderInterfaceParameters
    {
        HamJet::Types::HJTypes::FrequencyHigh BaudRate();
        HamJet::Types::NMEA0183Types::TalkerID TalkerIdentifier();
        HamJet::Types::AVX3Types::VoyageDataReportMode ReportMode();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate ALRAlarmRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate PRCPropulsionRemoteControlRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate RPMRevolutionPerMinuteRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate RORRudderOrderAngleRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate RSARudderSensorAngleRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRJetBearingOilSwitchTempRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRJetBearingOilPT100TempRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRJetHydraulicOilRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRFeedbackRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate XDRDemandRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate ZDATimeAndDateRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate FLTActiveFaultRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate JSNJetSensorDataRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate RRCJetSteeringDemandRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate RSXJetSteeringFeedbackRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate FFIFireFightingRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate SMPStationMappingRate();
        HamJet::Types::AVX3Types::VoyageDataSentenceRate SVRSystemVersionRate();
         ();
    }

}
