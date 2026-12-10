/// Diagnostics Request functions for SDUConsole.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsGen.py
/// XML Model:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/Diagnostics.cpp.tmpl -o Source/Generated/SDUConsoleDiagnostics.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml ../..//Platform/AVX3DiagnosticsDefinition/SDUConsoleDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/CommonDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/SourceDiagnostics.xml
///
/// $generated
///

// Includes
#include "SDUConsoleDiagnostics.h"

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

#include "SDUmainPowerMonitor.h"
#include "MainTask.h"
#include "CommandTask.h"
#include "HJHAL/uPDriver.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Memory/SystemHeap.h"
#include "HJDataLinkComms/CANFramePool.h"
#include "HJDataLinkComms/DatablockPool.h"
#include "ISO11783Comms/PDUPool.h"
#include "Generated/HWMap.h"
#include "Generated/NetworkMap.h"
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


AVX3SystemModel::SystemModel* SDUConsoleDiagnostics::_psystemModel = nullptr;

void SDUConsoleDiagnostics::SetSystemModel( AVX3SystemModel::SystemModel& systemModel )
{
    _psystemModel = &(systemModel);

    // PENDING: Retrieve pre-scale value from CommonDiagnostics.xml file.
    // A pre-scale of 1 results in values in microseconds, which convert implicitly to TimeIntervalUltraLow.
    // CommonDiagnostics.xml defines these instead as TimeIntervalVeryLow, which is in a scale of 1/100 ms
    // So these Diagnostics must report times as 10s of microseconds to match.
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime ).SetPrescale( 10 );
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime ).SetPrescale( 10 );
}





bool SDUConsoleDiagnostics::HandleValueDiagnosticRequest( const HJProtocol::ValueDiagnosticParameterPairs& fields,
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
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::COMMicro).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::COMMicro).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::COMMicro).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::COMMicro).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::COMMicro).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::COMMicro).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::COMMicro).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::APIMicro).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::APIMicro).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::APIMicro).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::APIMicro).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::APIMicro).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::APIMicro).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::APIMicro).SendQueueDiscarded();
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
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::COMMicroLink).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::COMMicroLink).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkCANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::COMMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::COMMicroLink).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::APIMicroLink).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::APIMicroLink).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkCANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::APIMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::APIMicroLink).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkNILReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::COMMicroLink).Received;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkNILSentFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::COMMicroLink).Sent;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkNILReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::COMMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkNILSendErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::COMMicroLink).SendErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkNILReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::APIMicroLink).Received;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkNILSentFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::APIMicroLink).Sent;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkNILReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::APIMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkNILSendErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::APIMicroLink).SendErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkUSARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::COMMicroLink).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkUSARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::COMMicroLink).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkUSARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::COMMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkUSARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::COMMicroLink).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::COMMicroLinkUSARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::COMMicroLink).TxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkUSARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::APIMicroLink).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkUSARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::APIMicroLink).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkUSARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::APIMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkUSARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::APIMicroLink).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::APIMicroLinkUSARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::APIMicroLink).TxOverruns;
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

bool SDUConsoleDiagnostics::HandleLevelDiagnosticRequest( const HJProtocol::LevelDiagnosticParameterPairs& fields,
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
                pdiagnostic = &(AVX3::SDUmainPowerMonitor::Power48VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5V:
            {
                pdiagnostic = &(AVX3::SDUmainPowerMonitor::Power5VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5VS:
            {
                pdiagnostic = &(AVX3::SDUmainPowerMonitor::Power5VSDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal3V3:
            {
                pdiagnostic = &(AVX3::SDUmainPowerMonitor::Power3V3Diagnostic());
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

bool SDUConsoleDiagnostics::HandleLevelDiagnosticRangeRequest( const HJProtocol::LevelDiagnosticRangeParameterPairs& fields,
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

bool SDUConsoleDiagnostics::HandleTextDiagnosticRequest( const HJProtocol::TextDiagnosticParameterPairs& fields,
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

bool SDUConsoleDiagnostics::HandleSourceDiagnosticRequest( const AVX3Protocol::SourceDiagnosticParameterPairs& fields,
                                                                      NetworkPortReference sourceNetwork, ISO11783Protocol::Address sourceAddress,
                                                                      NMEA2000Protocol::AcknowledgeGroupFunction& ack )
{
    bool sendAck = true;
    if (fields.Failure.IsRelevant())
    {
        AVX3Types::DiagnosticCode diagnosticCode = AVX3Types::DiagnosticCode::None;

        // PENDING: Get InstanceCode
        AVX3Types::InstanceCode instanceCode = (AVX3Types::InstanceCode)0;
        uint16_t reading = UINT16_MAX;
        HJTypes::FailureCode failureCode = fields.Failure.GetValue();

        // Host the FailureCodeVisitor in the SystemModel to see if there is a source with the matching failure code
        FailureCodeVisitor visitor( fields.Failure.GetValue() );
        _psystemModel->Host( visitor );

        const IModelItem* psource = visitor.Source();

        if (psource != nullptr)
        {
            // Update the diagnostic code and reading if we have found a match
            diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());

            switch (diagnosticCode)
            {
            case AVX3Types::DiagnosticCode::PropulsionLineMode:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::NavigationUpAvailability:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::NavigationDownAvailability:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::NavigationSelectAvailability:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::SoftButtonAvailability:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::IndicatedNotification:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::IndicatedNotificationSubCode:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::NotificationSequenceNumber:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::AlarmPresent:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::WarningPresent:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::CautionPresent:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::AreaIlluminationLevel:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            default:
                // The visitor has found a source in the system model that isn't specified
                // in SourceDiagnostics.xml
                break;
            }
        }

        // We're sending the Response - DON'T send the Ack
        sendAck = false;
        AVX3Protocol::SourceDiagnostic response( diagnosticCode, static_cast<uint16_t>(instanceCode), reading, failureCode );
        NetworkService::Send( &response, sourceNetwork, sourceAddress );
    }
    else if (fields.Diagnostic.IsRelevant())
    {
        AVX3Types::DiagnosticCode diagnosticCode = fields.Diagnostic.GetValue();
        if ( IsAVX3SourceDiagnostic( diagnosticCode ) && _psystemModel != nullptr )
        {
            uint_fast8_t locationIndex = UINT8_MAX;
            uint_fast8_t areaIndex = UINT8_MAX;
            uint_fast8_t controlStationIndex = UINT8_MAX;
            uint_fast8_t operatingPositionIndex = UINT8_MAX;
            uint_fast8_t controlSetIndex = UINT8_MAX;
            uint_fast8_t displayControllerIndex = UINT8_MAX;
            uint_fast8_t remoteControllerIndex = UINT8_MAX;
            uint_fast8_t index = 0;

            if (fields.Instance.IsRelevant())
            {
                AVX3Types::Utilities::UnpackInstanceCode( static_cast<AVX3Types::InstanceCode>(fields.Instance.GetValue()), locationIndex,
                                                          areaIndex, controlStationIndex, operatingPositionIndex, controlSetIndex,
                                                          displayControllerIndex, remoteControllerIndex, index );
            }


            AVX3Protocol::SourceDiagnostic response( fields.Diagnostic.GetValue(), fields.Instance.GetValue(),
                                                     UINT16_MAX, HJTypes::FailureCode::NoFailure );
            const IModelItem* psource = nullptr;

            switch (diagnosticCode)
            {
            case AVX3Types::DiagnosticCode::PropulsionLineMode:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::PropulsionLineMode, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::NavigationUpAvailability:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::NavigationUpAvailability, _psystemModel->LocalDisplayController(), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::NavigationDownAvailability:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::NavigationDownAvailability, _psystemModel->LocalDisplayController(), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::NavigationSelectAvailability:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::NavigationSelectAvailability, _psystemModel->LocalDisplayController(), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::SoftButtonAvailability:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::SoftButtonAvailability, _psystemModel->LocalDisplayController(), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::IndicatedNotification:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::IndicatedNotification, _psystemModel->LocalDisplayController(), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::IndicatedNotificationSubCode:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::IndicatedNotificationSubCode, _psystemModel->LocalDisplayController(), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::NotificationSequenceNumber:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::NotificationSequenceNumber, _psystemModel->LocalDisplayController(), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::AlarmPresent:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::AlarmPresent, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::WarningPresent:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::WarningPresent, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::CautionPresent:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::CautionPresent, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::AreaIlluminationLevel:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::AreaIlluminationLevel, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            default:
                break;
            }

            if (!sendAck)
            {
                // Send response direct to the Requestor
                NetworkService::Send( &response, sourceNetwork, sourceAddress );
            }
        }
    }
    // else neither FailureCode nor DiagnosticCode specified - invalid request - leave sendAck = true
    return sendAck;
}

bool SDUConsoleDiagnostics::IsAVX3SourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode )
{
    switch (diagnosticCode)
    {
    case AVX3Types::DiagnosticCode::PropulsionLineMode:
    case AVX3Types::DiagnosticCode::NavigationUpAvailability:
    case AVX3Types::DiagnosticCode::NavigationDownAvailability:
    case AVX3Types::DiagnosticCode::NavigationSelectAvailability:
    case AVX3Types::DiagnosticCode::SoftButtonAvailability:
    case AVX3Types::DiagnosticCode::IndicatedNotification:
    case AVX3Types::DiagnosticCode::IndicatedNotificationSubCode:
    case AVX3Types::DiagnosticCode::NotificationSequenceNumber:
    case AVX3Types::DiagnosticCode::AlarmPresent:
    case AVX3Types::DiagnosticCode::WarningPresent:
    case AVX3Types::DiagnosticCode::CautionPresent:
    case AVX3Types::DiagnosticCode::AreaIlluminationLevel:
        return true;
    default:
        // This isn't an AVX3 source diagnostic that this class handles
        break;
    }
    return false;
}

bool SDUConsoleDiagnostics::IsExternalElectricalSystemSourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    return ( (uint32_t)diagnosticCode >= (uint32_t)AVX3Types::DiagnosticCode::FirstElectricalSystemDiagnosticCode ) &&
           ( (uint32_t)diagnosticCode <= (uint32_t)AVX3Types::DiagnosticCode::LastElectricalSystemDiagnosticCode );
}

bool SDUConsoleDiagnostics::IsXCPESourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    (void)diagnosticCode;
    return false;
}


}
// namespace AVX3
