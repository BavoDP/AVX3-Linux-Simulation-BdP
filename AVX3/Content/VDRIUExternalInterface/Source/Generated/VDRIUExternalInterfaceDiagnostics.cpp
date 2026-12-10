/// Diagnostics Request functions for VDRIUExternalInterface.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsGen.py
/// XML Model:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/Diagnostics.cpp.tmpl -o Source/Generated/VDRIUExternalInterfaceDiagnostics.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml ../..//Platform/AVX3DiagnosticsDefinition/VDRIUExternalInterfaceDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/ACUacDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/CommonDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/SourceDiagnostics.xml
///
/// $generated
///

// Includes
#include "VDRIUExternalInterfaceDiagnostics.h"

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

#include "ACUacPowerMonitor.h"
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


AVX3SystemModel::SystemModel* VDRIUExternalInterfaceDiagnostics::_psystemModel = nullptr;

void VDRIUExternalInterfaceDiagnostics::SetSystemModel( AVX3SystemModel::SystemModel& systemModel )
{
    _psystemModel = &(systemModel);

    // PENDING: Retrieve pre-scale value from CommonDiagnostics.xml file.
    // A pre-scale of 1 results in values in microseconds, which convert implicitly to TimeIntervalUltraLow.
    // CommonDiagnostics.xml defines these instead as TimeIntervalVeryLow, which is in a scale of 1/100 ms
    // So these Diagnostics must report times as 10s of microseconds to match.
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime ).SetPrescale( 10 );
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime ).SetPrescale( 10 );
}





bool VDRIUExternalInterfaceDiagnostics::HandleValueDiagnosticRequest( const HJProtocol::ValueDiagnosticParameterPairs& fields,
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
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetwork0FetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork0).PDUsFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetwork0SentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork0).PDUsSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetwork0UnfetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork0).PDUsUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetwork0UnsentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork0).PDUsUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetwork1FetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork1).PDUsFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetwork1SentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork1).PDUsSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetwork1UnfetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork1).PDUsUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemNetwork1UnsentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::SystemNetwork1).PDUsUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::MainAMicro).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::MainAMicro).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::MainAMicro).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::MainAMicro).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::MainAMicro).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::MainAMicro).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::MainAMicro).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::MainBMicro).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::MainBMicro).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::MainBMicro).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::MainBMicro).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::MainBMicro).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::MainBMicro).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::MainBMicro).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial1USARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_1).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial1USARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_1).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial1USARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_1).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial1USARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_1).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial1USARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_1).TxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial2USARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_2).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial2USARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_2).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial2USARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_2).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial2USARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_2).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalSerial2USARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::SER_2).TxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::MainAMicroLink).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::MainAMicroLink).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkCANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::MainAMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::MainAMicroLink).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::MainBMicroLink).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::MainBMicroLink).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkCANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::MainBMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::MainBMicroLink).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkNILReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::MainAMicroLink).Received;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkNILSentFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::MainAMicroLink).Sent;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkNILReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::MainAMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkNILSendErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::MainAMicroLink).SendErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkNILReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::MainBMicroLink).Received;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkNILSentFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::MainBMicroLink).Sent;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkNILReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::MainBMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkNILSendErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::MainBMicroLink).SendErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkUSARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainAMicroLink).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkUSARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainAMicroLink).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkUSARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainAMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkUSARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainAMicroLink).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainAMicroLinkUSARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainAMicroLink).TxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkUSARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainBMicroLink).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkUSARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainBMicroLink).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkUSARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainBMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkUSARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainBMicroLink).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MainBMicroLinkUSARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::MainBMicroLink).TxOverruns;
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
        case (uint32_t)AVX3Types::DiagnosticCode::MON_SERFSD:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::MON_SER).FSD();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MON_SERStatus:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::MON_SER).Status();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MON_NMEA2KFSD:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::MON_NMEA2K).FSD();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MON_NMEA2KStatus:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::MON_NMEA2K).Status();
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
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_48V_CLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_48V_C).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_5V_CLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_5V_C).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_NMEA2K_VBUS_12V_N2LastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_NMEA2K_VBUS_12V_N2  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_NMEA2K_VSENSE_12V_N2LastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_NMEA2K_VSENSE_12V_N2  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_NMEA2K_VBUS_12V_NLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_NMEA2K_VBUS_12V_N  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_NMEA2K_VBUS_5V_NLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_NMEA2K_VBUS_5V_N  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_NMEA2K_TEMPLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_NMEA2K_TEMP  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_SER_VBUS_12V_S2LastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_SER_VBUS_12V_S2  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_SER_VSENSE_12V_S2LastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_SER_VSENSE_12V_S2  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_SER_VBUS_12V_SLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_SER_VBUS_12V_S  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_SER_VBUS_5V_SLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_SER_VBUS_5V_S  ).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_SER_TEMPLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_SER_TEMP  ).LastReadValue;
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

bool VDRIUExternalInterfaceDiagnostics::HandleLevelDiagnosticRequest( const HJProtocol::LevelDiagnosticParameterPairs& fields,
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
                pdiagnostic = &(AVX3::ACUacPowerMonitor::Power48VCDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5V:
            {
                pdiagnostic = &(AVX3::ACUacPowerMonitor::Power5VCDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal3V3:
            {
                pdiagnostic = &(AVX3::ACUacPowerMonitor::Power3V3Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerExternalCAN12V:
            {
                pdiagnostic = &(AVX3::ACUacPowerMonitor::PowerExternalCAN12VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerExternalCAN12VI:
            {
                pdiagnostic = &(AVX3::ACUacPowerMonitor::PowerExternalCAN12VIDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerExternalCAN5V:
            {
                pdiagnostic = &(AVX3::ACUacPowerMonitor::PowerExternalCAN5VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerExternalSerial12V:
            {
                pdiagnostic = &(AVX3::ACUacPowerMonitor::PowerExternalSerial12VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerExternalSerial12VI:
            {
                pdiagnostic = &(AVX3::ACUacPowerMonitor::PowerExternalSerial12VIDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerExternalSerial5V:
            {
                pdiagnostic = &(AVX3::ACUacPowerMonitor::PowerExternalSerial5VDiagnostic());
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

bool VDRIUExternalInterfaceDiagnostics::HandleLevelDiagnosticRangeRequest( const HJProtocol::LevelDiagnosticRangeParameterPairs& fields,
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

bool VDRIUExternalInterfaceDiagnostics::HandleTextDiagnosticRequest( const HJProtocol::TextDiagnosticParameterPairs& fields,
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

bool VDRIUExternalInterfaceDiagnostics::HandleSourceDiagnosticRequest( const AVX3Protocol::SourceDiagnosticParameterPairs& fields,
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
            case AVX3Types::DiagnosticCode::IndicationOpenLoopSteeringFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::IndicationOpenLoopReverseFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::IndicationSteeringFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::IndicationReverseFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::IndicationShaftSpeedFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::SupplyAVoltage:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::SupplyBVoltage:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::HydraulicOilLevel:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::HydraulicOilPressure:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::HydraulicOilTemperature:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::HydraulicOilLevelOK:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::HydraulicOilPressureOK:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::HydraulicOilTemperatureOK:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::RemoteSteeringDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::RemoteReverseDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::RemoteThrottleDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::RemoteApplySteeringRamp:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::RemoteApplyReverseRamp:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp:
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
            case AVX3Types::DiagnosticCode::ControlMethod:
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
            case AVX3Types::DiagnosticCode::IndicationOpenLoopSteeringFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::IndicationOpenLoopSteeringFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::IndicationOpenLoopReverseFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::IndicationOpenLoopReverseFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::IndicationSteeringFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::IndicationSteeringFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::IndicationReverseFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::IndicationReverseFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::IndicationShaftSpeedFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::IndicationShaftSpeedFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::SupplyAVoltage:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::SupplyAVoltage, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::SupplyBVoltage:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::SupplyBVoltage, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::HydraulicOilLevel:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::HydraulicOilLevel, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::HydraulicOilPressure:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::HydraulicOilPressure, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::HydraulicOilTemperature:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::HydraulicOilTemperature, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::HydraulicOilLevelOK:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::HydraulicOilLevelOK, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::HydraulicOilPressureOK:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::HydraulicOilPressureOK, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::HydraulicOilTemperatureOK:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::HydraulicOilTemperatureOK, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::RemoteSteeringDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::RemoteSteeringDemand, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::RemoteReverseDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::RemoteReverseDemand, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::RemoteThrottleDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::RemoteThrottleDemand, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::RemoteApplySteeringRamp:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::RemoteApplySteeringRamp, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::RemoteApplyReverseRamp:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::RemoteApplyReverseRamp, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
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
            case AVX3Types::DiagnosticCode::ControlMethod:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlMethod, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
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

bool VDRIUExternalInterfaceDiagnostics::IsAVX3SourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode )
{
    switch (diagnosticCode)
    {
    case AVX3Types::DiagnosticCode::PropulsionLineMode:
    case AVX3Types::DiagnosticCode::IndicationOpenLoopSteeringFeedback:
    case AVX3Types::DiagnosticCode::IndicationOpenLoopReverseFeedback:
    case AVX3Types::DiagnosticCode::IndicationSteeringFeedback:
    case AVX3Types::DiagnosticCode::IndicationReverseFeedback:
    case AVX3Types::DiagnosticCode::IndicationShaftSpeedFeedback:
    case AVX3Types::DiagnosticCode::SupplyAVoltage:
    case AVX3Types::DiagnosticCode::SupplyBVoltage:
    case AVX3Types::DiagnosticCode::HydraulicOilLevel:
    case AVX3Types::DiagnosticCode::HydraulicOilPressure:
    case AVX3Types::DiagnosticCode::HydraulicOilTemperature:
    case AVX3Types::DiagnosticCode::HydraulicOilLevelOK:
    case AVX3Types::DiagnosticCode::HydraulicOilPressureOK:
    case AVX3Types::DiagnosticCode::HydraulicOilTemperatureOK:
    case AVX3Types::DiagnosticCode::RemoteSteeringDemand:
    case AVX3Types::DiagnosticCode::RemoteReverseDemand:
    case AVX3Types::DiagnosticCode::RemoteThrottleDemand:
    case AVX3Types::DiagnosticCode::RemoteApplySteeringRamp:
    case AVX3Types::DiagnosticCode::RemoteApplyReverseRamp:
    case AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp:
    case AVX3Types::DiagnosticCode::AlarmPresent:
    case AVX3Types::DiagnosticCode::WarningPresent:
    case AVX3Types::DiagnosticCode::CautionPresent:
    case AVX3Types::DiagnosticCode::ControlMethod:
        return true;
    default:
        // This isn't an AVX3 source diagnostic that this class handles
        break;
    }
    return false;
}

bool VDRIUExternalInterfaceDiagnostics::IsExternalElectricalSystemSourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    return ( (uint32_t)diagnosticCode >= (uint32_t)AVX3Types::DiagnosticCode::FirstElectricalSystemDiagnosticCode ) &&
           ( (uint32_t)diagnosticCode <= (uint32_t)AVX3Types::DiagnosticCode::LastElectricalSystemDiagnosticCode );
}

bool VDRIUExternalInterfaceDiagnostics::IsXCPESourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    (void)diagnosticCode;
    return false;
}


}
// namespace AVX3
