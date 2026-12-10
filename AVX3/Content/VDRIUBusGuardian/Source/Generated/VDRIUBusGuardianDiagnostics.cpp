/// Diagnostics Request functions for VDRIUBusGuardian.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsGen.py
/// XML Model:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/Diagnostics.cpp.tmpl -o Source/Generated/VDRIUBusGuardianDiagnostics.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml ../../Platform/AVX3DiagnosticsDefinition/VDRIUBusGuardianDiagnostics.xml ../../Platform/AVX3DiagnosticsDefinition/ACUmainDiagnostics.xml ../../Platform/AVX3DiagnosticsDefinition/CommonDiagnostics.xml ../../Platform/AVX3DiagnosticsDefinition/SourceDiagnostics.xml
///
/// $generated
///

// Includes
#include "VDRIUBusGuardianDiagnostics.h"

#include "AVX3Protocol/Protocol.h"
#include "AVX3Types/Types.h"
#include "AVX3Types/Utilities.h"
#include "HamRTime/Math/Math.h"
#include "HamRTime/OSAL.h"
#include "HJDataUtilities/Convert.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJProtocol/Protocol.h"
#include "HJTypes/Types.h"
#include "SystemModelBase/IModelItem.h"
#include "SystemModelBase/FailureCodeVisitor.h"

#include "ACUmainPowerMonitor.h"
#include "MainTask.h"
#include "CommandTask.h"
#include "HJHAL/uPDriver.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Memory/SystemHeap.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/DatablockPool.h"
#include "ISO11783Comms/PDUPool.h"
#include "Generated/NetworkMap.h"
#include "Generated/HWMap.h"
#include "HJFileSystem/FileSystemManager.h"
#include "PerformanceMonitor.h"

using namespace HamJet::Types;
using namespace HamJet::Data::Utilities;
using namespace HamJet::Protocols;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::Comms;
using namespace HamJet::Comms::Network;
using namespace HamJet::RTE::Diagnostics;
namespace AVX3SystemModel = HamJet::Models::SystemModels::AVX3;
using namespace HamJet::Models::System;

// Defines & Macros

// Types

// Class Implementation

namespace AVX3
{



void VDRIUBusGuardianDiagnostics::SetSystemModel( AVX3SystemModel::SystemModel& systemModel )
{
    (void)systemModel;

    // PENDING: Retrieve pre-scale value from CommonDiagnostics.xml file.
    // A pre-scale of 1 results in values in microseconds, which convert implicitly to TimeIntervalUltraLow.
    // CommonDiagnostics.xml defines these instead as TimeIntervalVeryLow, which is in a scale of 1/100 ms
    // So these Diagnostics must report times as 10s of microseconds to match.
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime ).SetPrescale( 10 );
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime ).SetPrescale( 10 );
}





bool VDRIUBusGuardianDiagnostics::HandleValueDiagnosticRequest( const HJProtocol::ValueDiagnosticParameterPairs& fields,
                                                                     NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                     NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;
    bool isInstanceBased = false;

    if ( fields.Diagnostic.IsRelevant() )
    {
        HJProtocol::ValueDiagnostic response( fields.Diagnostic.GetValue(), UINT32_MAX, HJTypes::FailureCode::NoFailure, fields.Instance.GetValue() );

        switch ( (uint32_t) fields.Diagnostic.GetValue() )
        {
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetworkFetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork).PDUsFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetworkSentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork).PDUsSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetworkUnfetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork).PDUsUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetworkUnsentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork).PDUsUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusBridgeID::System).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusBridgeID::System).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusBridgeID::System).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusBridgeID::System).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeBridgedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusBridgeDiagnostics(HamJet::Comms::Network::BusBridgeID::System).FramesBridged();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeUnbridgedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusBridgeDiagnostics(HamJet::Comms::Network::BusBridgeID::System).FramesUnbridged();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::Cross).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::Cross).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::Cross).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::Cross).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::Cross).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::Cross).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::Cross).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::ACMicro).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::ACMicro).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::ACMicro).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::ACMicro).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::ACMicro).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::ACMicro).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::ACMicro).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANBusOffCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).BusOffs;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANModeChangeCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).ModeChanges;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANHasFault:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).HasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANDeviceReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).DeviceReceiveErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANDeviceTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::Cross).DeviceTransmitErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::ACMicroLink).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::ACMicroLink).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkCANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::ACMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::ACMicroLink).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkNILReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::ACMicroLink).Received;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkNILSentFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::ACMicroLink).Sent;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkNILReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::ACMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkNILSendErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::ACMicroLink).SendErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkUSARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::ACMicroLink).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkUSARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::ACMicroLink).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkUSARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::ACMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkUSARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::ACMicroLink).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ACMicroLinkUSARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::ACMicroLink).TxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADC1FSD:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::ADC1).FSD();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADC1Status:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::ADC1).Status();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADC2FSD:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::ADC2).FSD();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADC2Status:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::ADC2).Status();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADC1_VTSLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADC1_VTS).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADC1_VREFINTLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADC1_VREFINT).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_48VLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_48V).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_5VLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_5V).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainJobSlowestRunTime:
            {
                response.Reading = (uint32_t)AVX3::MainTask::SlowestRunTime();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CommandJobSlowestRunTime:
            {
                response.Reading = (uint32_t)AVX3::CommandTask::SlowestRunTime();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::FileSystemBlockCapacity:
            {
                response.Reading = (uint32_t)HamJet::DataAccess::FileSystemManager::BlockCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::FileSystemUnallocatedBlocks:
            {
                response.Reading = (uint32_t)HamJet::DataAccess::FileSystemManager::FreeBlockCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::FileSystemBlockByteSize:
            {
                response.Reading = (uint32_t)HamJet::DataAccess::FileSystemManager::BlockSize();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::FileSystemDeviceFailureCount:
            {
                response.Reading = (uint32_t)HamJet::DataAccess::FileSystemManager::DeviceFailureCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LastResetType:
            {
                response.Reading = (uint32_t)HamJet::Drivers::uPDriver::GetInstance()->LastReset;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::AssertionReference:
            {
                response.Reading = (uint32_t)HamJet::RTE::Diagnostics::Trace::AssertionReference();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::AssertionLine:
            {
                response.Reading = (uint32_t)HamJet::RTE::Diagnostics::Trace::AssertionLine();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ConfigurableFaultStatusRegister:
            {
                response.Reading = (uint32_t)HamJet::RTE::Diagnostics::Trace::ConfigurableFaultStatusRegister();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::AbortLinkReference:
            {
                response.Reading = (uint32_t)HamJet::RTE::Diagnostics::Trace::AbortLinkReference();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MaxClaimedRXCANFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::DataLink::RXCANFramePool::MaxClaimedCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MaxClaimedTXCANFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::DataLink::TXCANFramePool::MaxClaimedCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MaxClaimedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::ISO11783::PDUPool::MaxClaimedCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MaxClaimedFastPacketDatablocks:
            {
                response.Reading = (uint32_t)HamJet::Comms::DataLink::FastPacketDatablockPool::MaxClaimedCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MaxClaimedConnectedModeDatablocks:
            {
                response.Reading = (uint32_t)HamJet::Comms::DataLink::ConnectedModeDatablockPool::MaxClaimedCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::RejectedRXCANFrameClaims:
            {
                response.Reading = (uint32_t)HamJet::Comms::DataLink::RXCANFramePool::RejectedClaimCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::RejectedTXCANFrameClaims:
            {
                response.Reading = (uint32_t)HamJet::Comms::DataLink::TXCANFramePool::RejectedClaimCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::RejectedPDUClaims:
            {
                response.Reading = (uint32_t)HamJet::Comms::ISO11783::PDUPool::RejectedClaimCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::RejectedFastPacketDatablockClaims:
            {
                response.Reading = (uint32_t)HamJet::Comms::DataLink::FastPacketDatablockPool::RejectedClaimCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::RejectedConnectedModeDatablockClaims:
            {
                response.Reading = (uint32_t)HamJet::Comms::DataLink::ConnectedModeDatablockPool::RejectedClaimCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::HeapMemoryFree:
            {
                response.Reading = (uint32_t)HamJet::RTE::Memory::SystemHeap::BytesFree();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::IdleThreadStackFree:
            {
                response.Reading = (uint32_t)HamJet::RTE::OSAL::IdleThreadStackFree();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ProcessStackFree:
            {
                response.Reading = (uint32_t)HamJet::RTE::OSAL::ProcessStackFree();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainThreadStackFree:
            {
                response.Reading = (uint32_t)AVX3::MainThreadStackFree();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CommandThreadStackFree:
            {
                response.Reading = (uint32_t)AVX3::CommandThreadStackFree();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        default:
            {
                // Leave the ack as whatever the default was - other handlers may want to set
                // something specific...
            }
            break;
        }

        // The field is non-instance based, but FST has requested an instance code greater than 0, i.e., it has been
        // *instanced* in a new package version. We should only respond with the first instance.
        if ( !isInstanceBased &&
             IsInRange( fields.Instance.GetValue() ) &&
             fields.Instance.IsRelevant() &&
             ( fields.Instance.GetValue() > 0 ) )
        {
            sendAck = true;
        }

        if ( !sendAck )
        {
            // Send response direct to the Requestor
            NetworkService::Send( &response, sourceNetwork, sourceAddress );
        }
    }
    return sendAck;
}

bool VDRIUBusGuardianDiagnostics::HandleLevelDiagnosticRequest( const HJProtocol::LevelDiagnosticParameterPairs& fields,
                                                                     NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                     NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;
    bool isInstanceBased = false;

    if ( fields.Diagnostic.IsRelevant() )
    {
        HJProtocol::LevelDiagnostic response( fields.Diagnostic.GetValue(), UINT16_MAX, UINT16_MAX, HJTypes::FailureCode::NoFailure, fields.Instance.GetValue() );
        const LevelDiagnostic* pdiagnostic = nullptr;
        switch ( static_cast<AVX3Types::DiagnosticCode>( fields.Diagnostic.GetValue() ) )
        {
        case AVX3Types::DiagnosticCode::PowerInput48V:
            {
                pdiagnostic = &(AVX3::ACUmainPowerMonitor::Power48VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5V:
            {
                pdiagnostic = &(AVX3::ACUmainPowerMonitor::Power5VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal3V3:
            {
                pdiagnostic = &(AVX3::ACUmainPowerMonitor::Power3V3Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::MainTaskRunTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime ));
            }
            break;
        case AVX3Types::DiagnosticCode::CommandTaskRunTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime ));
            }
            break;
        case AVX3Types::DiagnosticCode::FileSaveTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::FileSaveTime ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor0:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic0 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor1:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic1 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor2:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic2 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor3:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic3 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor4:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic4 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor5:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic5 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor6:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic6 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor7:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic7 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor8:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic8 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor9:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic9 ));
            }
            break;
        case AVX3Types::DiagnosticCode::ErrorPollTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::ErrorPoll ));
            }
            break;
        case AVX3Types::DiagnosticCode::FaultPollTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::FaultPoll ));
            }
            break;
        case AVX3Types::DiagnosticCode::MicroprocessorTemperature:
            {
                pdiagnostic = &(AVX3::PowerMonitor::MicroprocessorTemperatureDiagnostic());
            }
            break;
        default:
            {
                // Leave the ack as whatever the default was - other handlers may want to set
                // something specific...
            }
            break;
        }

        // The field is non-instance based, but FST has requested an instance code greater than 0, i.e., it has been
        // *instanced* in a new package version. We should only respond with the first instance.
        if ( !isInstanceBased &&
             IsInRange( fields.Instance.GetValue() ) &&
             fields.Instance.IsRelevant() &&
             ( fields.Instance.GetValue() > 0 ) )
        {
            sendAck = true;
            pdiagnostic = nullptr;
        }

        if ( pdiagnostic != nullptr )
        {
            response.Reading = static_cast<uint16_t>( pdiagnostic->CurrentValue() );
            response.Average = static_cast<uint16_t>( pdiagnostic->Average() );
            // Send response direct to the Requestor
            NetworkService::Send( &response, sourceNetwork, sourceAddress );
            // We're sending the Response - DON'T send the Ack
            sendAck = false;
        }
    }
    return sendAck;
}

bool VDRIUBusGuardianDiagnostics::HandleLevelDiagnosticRangeRequest( const HJProtocol::LevelDiagnosticRangeParameterPairs& fields,
                                                                          NetworkPortReference sourceNetwork,
                                                                          ISO11783Protocol::Address sourceAddress,
                                                                          NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.Diagnostic.IsRelevant() )
    {
        HJProtocol::LevelDiagnosticRange response( fields.Diagnostic.GetValue(), UINT16_MAX,
                                                   0, UINT16_MAX, UINT16_MAX, UINT16_MAX, UINT16_MAX,
                                                   UINT16_MAX );
        const LevelDiagnostic* pdiagnostic = nullptr;
        switch ( static_cast<AVX3Types::DiagnosticCode>( fields.Diagnostic.GetValue() ) )
        {
        case AVX3Types::DiagnosticCode::MainTaskRunTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime ));
            }
            break;
        case AVX3Types::DiagnosticCode::CommandTaskRunTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime ));
            }
            break;
        case AVX3Types::DiagnosticCode::FileSaveTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::FileSaveTime ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor0:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic0 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor1:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic1 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor2:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic2 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor3:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic3 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor4:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic4 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor5:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic5 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor6:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic6 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor7:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic7 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor8:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic8 ));
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor9:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::GenericSlot::Generic9 ));
            }
            break;
        case AVX3Types::DiagnosticCode::ErrorPollTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::ErrorPoll ));
            }
            break;
        case AVX3Types::DiagnosticCode::FaultPollTime:
            {
                pdiagnostic = &(AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::FaultPoll ));
            }
            break;
        default:
            {
                // Leave the ack as whatever the default was - other handlers may want to set
                // something specific...
            }
            break;
        }
        if ( pdiagnostic != nullptr )
        {
            response.Reading = static_cast<uint16_t>( pdiagnostic->CurrentValue() );
            response.Count =   static_cast<uint16_t>( pdiagnostic->Count() );
            response.Maximum = static_cast<uint16_t>( pdiagnostic->Maximum() );
            response.Average = static_cast<uint16_t>( pdiagnostic->Average() );
            response.Minimum = static_cast<uint16_t>( pdiagnostic->Minimum() );
            response.StandardDeviation = static_cast<uint16_t>( pdiagnostic->StandardDeviation() );
            // PENDING:(WLF:) For now - NOTHING Fails. Feel free to implement it...
            response.FailureCount = 0u;

            // Send response direct to the Requestor
            NetworkService::Send( &response, sourceNetwork, sourceAddress );
            // We're sending the Response - DON'T send the Ack
            sendAck = false;
        }
    }
    return sendAck;
}

bool VDRIUBusGuardianDiagnostics::HandleTextDiagnosticRequest( const HJProtocol::TextDiagnosticParameterPairs& fields,
                                                                    NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                    NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;

    if ( fields.Diagnostic.IsRelevant() )
    {
        const char* pdiagnostic = nullptr;
        // Define a buffer for storing the diagnostic text
        // This is done here as it needs to remain in scope until the
        // diagnostic is sent
        uint8_t text[HJProtocol::TextDiagnostic::TextCapacity] = {};

        switch ( static_cast<AVX3Types::DiagnosticCode>( fields.Diagnostic.GetValue() ) )
        {
        case AVX3Types::DiagnosticCode::MainJobSlowestDescription:
            {
                pdiagnostic = AVX3::MainTask::SlowestDescription();
            }
            break;
        case AVX3Types::DiagnosticCode::CommandJobSlowestDescription:
            {
                pdiagnostic = AVX3::CommandTask::SlowestDescription();
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor0Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic0 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor1Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic1 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor2Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic2 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor3Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic3 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor4Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic4 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor5Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic5 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor6Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic6 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor7Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic7 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor8Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic8 );
            }
            break;
        case AVX3Types::DiagnosticCode::PerformanceMonitor9Description:
            {
                pdiagnostic = AVX3::PerformanceMonitor::Description( AVX3::PerformanceMonitor::GenericSlot::Generic9 );
            }
            break;
        case AVX3Types::DiagnosticCode::NodeRecordContent:
            {
                pdiagnostic = AVX3::Node::NodeRecordContentFailedCheckDescription();
            }
            break;
        default:
            {
                // Leave the ack as whatever the default was - other handlers may want to set
                // something specific...
            }
            break;
        }

        if ( pdiagnostic != nullptr )
        {
            HJProtocol::TextDiagnostic response( fields.Diagnostic.GetValue(), HJTypes::FailureCode::Failure, nullptr );

            // Text diagnostic INCLUDES the null terminator
            const size_t ndiagnostic = strlen( pdiagnostic ) + 1;

            if ( ndiagnostic < HJProtocol::TextDiagnostic::TextCapacity )
            {
                memcpy( text, pdiagnostic, ndiagnostic );

                response.Text.Set( text, ndiagnostic );
                response.Failure = HJTypes::FailureCode::NoFailure;
            }

            // Send response direct to the Requestor
            NetworkService::Send( &response, sourceNetwork, sourceAddress );

            // We're sending the Response - DON'T send the Ack
            sendAck = false;
        }
    }
    return sendAck;
}


bool VDRIUBusGuardianDiagnostics::IsAVX3SourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode )
{
    (void)diagnosticCode;
    return false;
}

bool VDRIUBusGuardianDiagnostics::IsExternalElectricalSystemSourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    return ( (uint32_t)diagnosticCode >= (uint32_t)AVX3Types::DiagnosticCode::FirstElectricalSystemDiagnosticCode ) &&
           ( (uint32_t)diagnosticCode <= (uint32_t)AVX3Types::DiagnosticCode::LastElectricalSystemDiagnosticCode );
}

bool VDRIUBusGuardianDiagnostics::IsXCPESourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    (void)diagnosticCode;
    return false;
}


}
// namespace AVX3
