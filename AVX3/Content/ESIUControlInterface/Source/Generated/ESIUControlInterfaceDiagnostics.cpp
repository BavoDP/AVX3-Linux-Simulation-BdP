/// Diagnostics Request functions for ESIUControlInterface.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsGen.py
/// XML Model:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/Diagnostics.cpp.tmpl -o Source/Generated/ESIUControlInterfaceDiagnostics.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml,../../Platform/XCTypes/Definitions/Types.xml ../..//Platform/AVX3DiagnosticsDefinition/ESIUControlInterfaceDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/EIUethDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/CommonDiagnostics.xml ../..//Platform/AVX3DiagnosticsDefinition/SourceDiagnostics.xml
///
/// $generated
///

// Includes
#include "ESIUControlInterfaceDiagnostics.h"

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

#include "CorvusESSModelManager.h"
#include "DanfossECSModelManager.h"
#include "HJECSModelManager.h"
#include "ElectricalSystemManager.h"
#include "EIUethPowerMonitor.h"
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
#include "HJInternetComms/InternetStack.h"
#include "HJInternetComms/Diagnostics.h"
#include "PerformanceMonitor.h"
#include "ElectricalSystemDirector.h"
#include "ESIUControlInterfaceParameters.h"
#include "ElectricalSystemSourceIdentifiers.h"
#include "EthernetMuxManager.h"
#include "ChargeControllerDirector.h"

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


AVX3SystemModel::SystemModel* ESIUControlInterfaceDiagnostics::_psystemModel = nullptr;
DanfossECS::DanfossECSModel* ESIUControlInterfaceDiagnostics::_pdanfossECSModel = nullptr;
CorvusESS::CorvusESSModel* ESIUControlInterfaceDiagnostics::_pcorvusESSModel = nullptr;
HJECS::Client::HJECSModel* ESIUControlInterfaceDiagnostics::_phJECSModel = nullptr;
XCPElectricalSystemModel::ElectricalSystemModel* ESIUControlInterfaceDiagnostics::_pxcpElectricalSystemModel = nullptr;

void ESIUControlInterfaceDiagnostics::SetSystemModel( AVX3SystemModel::SystemModel& systemModel )
{
    _psystemModel = &(systemModel);

    // PENDING: Retrieve pre-scale value from CommonDiagnostics.xml file.
    // A pre-scale of 1 results in values in microseconds, which convert implicitly to TimeIntervalUltraLow.
    // CommonDiagnostics.xml defines these instead as TimeIntervalVeryLow, which is in a scale of 1/100 ms
    // So these Diagnostics must report times as 10s of microseconds to match.
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime ).SetPrescale( 10 );
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime ).SetPrescale( 10 );
}

void ESIUControlInterfaceDiagnostics::SetDanfossECSModel( DanfossECS::DanfossECSModel& model )
{
    _pdanfossECSModel = &(model);
}

void ESIUControlInterfaceDiagnostics::SetCorvusESSModel( CorvusESS::CorvusESSModel& model )
{
    _pcorvusESSModel = &(model);
}

void ESIUControlInterfaceDiagnostics::SetHJECSModel( HJECS::Client::HJECSModel& model )
{
    _phJECSModel = &(model);
}

void ESIUControlInterfaceDiagnostics::SetXCPElectricalSystemModel( XCPElectricalSystemModel::ElectricalSystemModel& model )
{
    _pxcpElectricalSystemModel = &(model);
}

bool ESIUControlInterfaceDiagnostics::HandleValueDiagnosticRequest( const HJProtocol::ValueDiagnosticParameterPairs& fields,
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
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork0FetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::ExternalNetwork0).PDUsFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork0SentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::ExternalNetwork0).PDUsSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork0UnfetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::ExternalNetwork0).PDUsUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork0UnsentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::ExternalNetwork0).PDUsUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork0SendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::NMEA2000).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork0SendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::NMEA2000).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork0SendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::NMEA2000).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork0CANTermination:
            {
                response.Reading = (uint32_t)AVX3::ESIUControlInterfaceParameters::CAN1Termination();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork1FetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::ExternalNetwork1).PDUsFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork1SentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::ExternalNetwork1).PDUsSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork1UnfetchedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::ExternalNetwork1).PDUsUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork1UnsentPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::NetworkPortDiagnostics(HamJet::Comms::Network::NetworkPortID::ExternalNetwork1).PDUsUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork1SendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::NMEA2000B).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork1SendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::NMEA2000B).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ExternalNetwork1SendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::NMEA2000B).SendQueueDiscarded();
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
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetInterfaceFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Internet::InternetStack::NetworkInterfaceDiagnostics(HamJet::Comms::Internet::IPNetworkInterfaceID::Ethernet).FetchedFrames();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetInterfaceSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Internet::InternetStack::NetworkInterfaceDiagnostics(HamJet::Comms::Internet::IPNetworkInterfaceID::Ethernet).SentFrames();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetInterfaceUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Internet::InternetStack::NetworkInterfaceDiagnostics(HamJet::Comms::Internet::IPNetworkInterfaceID::Ethernet).UnfetchedFrames();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetInterfaceUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Internet::InternetStack::NetworkInterfaceDiagnostics(HamJet::Comms::Internet::IPNetworkInterfaceID::Ethernet).UnsentFrames();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetInterfaceIPAddress:
            {
                response.Reading = (uint32_t)HamJet::Comms::Internet::InternetStack::NetworkInterfaceDiagnostics(HamJet::Comms::Internet::IPNetworkInterfaceID::Ethernet).IPAddress();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetInterfaceGatewayIPAddress:
            {
                response.Reading = (uint32_t)HamJet::Comms::Internet::InternetStack::NetworkInterfaceDiagnostics(HamJet::Comms::Internet::IPNetworkInterfaceID::Ethernet).GatewayIPAddress();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetInterfaceNetworkMask:
            {
                response.Reading = (uint32_t)HamJet::Comms::Internet::InternetStack::NetworkInterfaceDiagnostics(HamJet::Comms::Internet::IPNetworkInterfaceID::Ethernet).NetworkMask();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientHasConnectionFault:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->HasConnectionFault();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientHasInternalFault:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->HasInternalFault();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientLastCycleRequestErrors:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->LastCycleRequestErrors();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientUnexpectedADUs:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->UnexpectedADUs();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientExceptionCount:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->ExceptionCount();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientInterReadDelay:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->InterReadDelay();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientCycleReadCount:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->CycleReadCount();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientLastException:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->LastException();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientServerIPAddress:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->ServerIPAddress();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ECSModbusTCPClientServerPort:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->ServerPort();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientHasConnectionFault:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->HasConnectionFault();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientHasInternalFault:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->HasInternalFault();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientLastCycleRequestErrors:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->LastCycleRequestErrors();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientUnexpectedADUs:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->UnexpectedADUs();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientExceptionCount:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->ExceptionCount();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientInterReadDelay:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->InterReadDelay();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientCycleReadCount:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->CycleReadCount();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientLastException:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->LastException();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientServerIPAddress:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->ServerIPAddress();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BSCModbusTCPClientServerPort:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->ServerPort();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHReceivedWithErrors:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).FramesWithErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHBusErrors:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).BusErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHLinkUps:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).LinkUps;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHRemoteFaults:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).RemoteFaults;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHPHYCommsErrors:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).PHYCommsErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHStatus:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).Status();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHMACAddressHigh:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).MACAddressHigh();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHMACAddressLow:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).MACAddressLow();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHAutoNegotiationAdvertismentRegister:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).AutoNegotiationAdvertismentRegister();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ETHAutoNegotiationLinkPartnerAbilityRegister:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::EthernetPortDiagnostics(HamJet::Drivers::HWMap::EthernetPort::ETH).AutoNegotiationLinkPartnerAbilityRegister();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANBusOffCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).BusOffs;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANModeChangeCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).ModeChanges;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANHasFault:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).HasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANDeviceReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).DeviceReceiveErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000ACANDeviceTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_A).DeviceTransmitErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANBusOffCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).BusOffs;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANModeChangeCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).ModeChanges;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANHasFault:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).HasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANDeviceReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).DeviceReceiveErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::NMEA2000BCANDeviceTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::NMEA_B).DeviceTransmitErrors();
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
        case (uint32_t)AVX3Types::DiagnosticCode::ModuleManualEnableRequestCount:
            {
                response.Reading = (uint32_t)ElectricalSystemDirector::Diagnostics().ModuleManualEnableRequestCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ModuleManualDisableRequestCount:
            {
                response.Reading = (uint32_t)ElectricalSystemDirector::Diagnostics().ModuleManualDisableRequestCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetMuxHolderUnitGUID:
            {
                response.Reading = (uint32_t)AVX3::EthernetMuxManager::Diagnostics().MuxHolderUnitGUID();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetMuxHolderIPAddress:
            {
                response.Reading = (uint32_t)AVX3::EthernetMuxManager::Diagnostics().MuxHolderIPAddressAsUInt32();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::EthernetMuxIsFitted:
            {
                response.Reading = (uint32_t)AVX3::EthernetMuxManager::Diagnostics().MuxIsFitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::HasEthernetMux:
            {
                response.Reading = (uint32_t)AVX3::EthernetMuxManager::Diagnostics().HasMux;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::WantsEthernetMux:
            {
                response.Reading = (uint32_t)AVX3::EthernetMuxManager::Diagnostics().WantMux;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::TotalSeenRedundantPeerCount:
            {
                response.Reading = (uint32_t)AVX3::EthernetMuxManager::TotalPeerCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CurrentlySeenRedundantPeerCount:
            {
                response.Reading = (uint32_t)AVX3::EthernetMuxManager::CurrentPeerCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LockPermission:
            {
                response.Reading = (uint32_t)AVX3::ChargeControllerDirector::Diagnostics().LockPermissionIsGranted();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ChargePermission:
            {
                response.Reading = (uint32_t)AVX3::ChargeControllerDirector::Diagnostics().ChargePermissionIsGranted();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ChargeState:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ChargeControllerDirector::GetInletDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->ChargeState();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::InletStatusFlags:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ChargeControllerDirector::GetInletDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->InletStatus().Value();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PreChargeState:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ChargeControllerDirector::GetInletDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->PreChargeState();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::DisconnectorState:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ChargeControllerDirector::GetInletDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    response.Reading = (uint32_t)parentLocation->DisconnectorState();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                }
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
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_5V_ELastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_5V_E).LastReadValue;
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

bool ESIUControlInterfaceDiagnostics::HandleLevelDiagnosticRequest( const HJProtocol::LevelDiagnosticParameterPairs& fields,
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
        case AVX3Types::DiagnosticCode::ECSModbusTCPClientCycleTime:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ElectricalSystemDirector::ECSClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    pdiagnostic = &(parentLocation->CycleTime());
                }
            }
            break;
        case AVX3Types::DiagnosticCode::BSCModbusTCPClientCycleTime:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::CorvusESSModelManager::Instance().ClientDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    pdiagnostic = &(parentLocation->CycleTime());
                }
            }
            break;
        case AVX3Types::DiagnosticCode::InletVoltageDemand:
            {
                pdiagnostic = &(AVX3::ChargeControllerDirector::Diagnostics().InletVoltageDemandDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::ChargeCurrentDemand:
            {
                pdiagnostic = &(AVX3::ChargeControllerDirector::Diagnostics().ChargeCurrentDemandDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::TotalChargePower:
            {
                pdiagnostic = &(AVX3::ChargeControllerDirector::Diagnostics().TotalChargePowerDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::ActualInletVoltage:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ChargeControllerDirector::GetInletDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    pdiagnostic = &(parentLocation->ActualInletVoltageDiagnostic());
                }
            }
            break;
        case AVX3Types::DiagnosticCode::ActualChargeCurrent:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ChargeControllerDirector::GetInletDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    pdiagnostic = &(parentLocation->ActualChargeCurrentDiagnostic());
                }
            }
            break;
        case AVX3Types::DiagnosticCode::InletTemperatureHighSide:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ChargeControllerDirector::GetInletDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    pdiagnostic = &(parentLocation->TemperatureMeasurementHighSideDiagnostic());
                }
            }
            break;
        case AVX3Types::DiagnosticCode::InletTemperatureLowSide:
            {
                isInstanceBased = true;
                const auto* parentLocation = AVX3::ChargeControllerDirector::GetInletDiagnostics( fields.Instance.GetValue() );
                if ( parentLocation != nullptr )
                {
                    pdiagnostic = &(parentLocation->TemperatureMeasurementLowSideDiagnostic());
                }
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5V:
            {
                pdiagnostic = &(AVX3::EIUethPowerMonitor::Power5VEDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal3V3:
            {
                pdiagnostic = &(AVX3::EIUethPowerMonitor::Power3V3Diagnostic());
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

bool ESIUControlInterfaceDiagnostics::HandleLevelDiagnosticRangeRequest( const HJProtocol::LevelDiagnosticRangeParameterPairs& fields,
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

bool ESIUControlInterfaceDiagnostics::HandleTextDiagnosticRequest( const HJProtocol::TextDiagnosticParameterPairs& fields,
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
        case AVX3Types::DiagnosticCode::TCPStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::TCPStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::UDPStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::UDPStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::ICMPStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::ICMPStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::IPStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::IPStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::IPFRAGStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::IPFRAGStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::ARPStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::ARPStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::InternetLinkStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::LinkStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::InternetHeapStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::HeapStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::RawPCBMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::RawPCBMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::UDPPCBMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::UDPPCBMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::TCPPCBMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::TCPPCBMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::TCPPCBListenMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::TCPPCBListenMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::TCPSegmentationMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::TCPSegmentationMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::TCPReassemblyMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::TCPReassemblyMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::FragmentedPBUFMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::FragmentedPBUFMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::TimeoutMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::TimeoutMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::PBUFMemoryStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::PBUFMemoryStatistics();
            }
            break;
        case AVX3Types::DiagnosticCode::PBUFPoolStatistics:
            {
                pdiagnostic = HamJet::Comms::Internet::Diagnostics::PBUFPoolStatistics();
            }
            break;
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

bool ESIUControlInterfaceDiagnostics::HandleSourceDiagnosticRequest( const AVX3Protocol::SourceDiagnosticParameterPairs& fields,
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
            case AVX3Types::DiagnosticCode::SyncCount:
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
            case AVX3Types::DiagnosticCode::SyncCount:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::SyncCount, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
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
        if ( IsExternalElectricalSystemSourceDiagnostic( diagnosticCode ) )
        {

            if (fields.Instance.IsRelevant())
            {
                HJTypes::ElectricalSystemModelType systemModel = HJTypes::ElectricalSystemModelType::NotFitted;
                HJTypes::ExternalElectricalSystemFunctionIndex index = HJTypes::ExternalElectricalSystemFunctionIndex::NotFitted;
                HJTypes::ExternalElectricalSystemFunctionSubSection subSection = HJTypes::ExternalElectricalSystemFunctionSubSection::NotFitted;

                AVX3Types::Utilities::UnpackElectricalSystemInstanceCode( static_cast<AVX3Types::ElectricalSystemInstanceCode>(fields.Instance.GetValue()),
                                                                          systemModel, index, subSection );
                auto registerIdentifier = ElectricalSystemSourceIdentifiers::Identifier( subSection, diagnosticCode );

                AVX3Protocol::SourceDiagnostic response( fields.Diagnostic.GetValue(), fields.Instance.GetValue(),
                                                         UINT16_MAX, HJTypes::FailureCode::NoFailure );
                const IModelItem* psource = nullptr;

                switch( systemModel )
                {
                    case HJTypes::ElectricalSystemModelType::DanfossECS:
                        if ( _pdanfossECSModel != nullptr )
                        {
                            const ISystemFunction* psourceOwner = nullptr;
                            psource = _pdanfossECSModel->FindModelItem( index, static_cast<HJTypes::DiagnosticCode>( registerIdentifier ) );
                        }
                        break;
                    case HJTypes::ElectricalSystemModelType::CorvusESS:
                        if ( _pcorvusESSModel != nullptr )
                        {
                            const ISystemFunction* psourceOwner = nullptr;
                            psource = _pcorvusESSModel->FindModelItem( index, static_cast<HJTypes::DiagnosticCode>( registerIdentifier ) );
                        }
                        break;
                    default:
                        // We don't support this model type
                        // Leave psource as nullptr
                        break;
                }

                if ( psource != nullptr )
                {
                    response.Reading = psource->DiagnosticValue();
                    response.Failure = psource->Failure();
                    // We're sending the Response - DON'T send the Ack
                    sendAck = false;
                    // Send response direct to the Requestor
                    NetworkService::Send( &response, sourceNetwork, sourceAddress );
                }
            }
        }
        if ( IsXCPESourceDiagnostic( diagnosticCode ) && _pxcpElectricalSystemModel != nullptr )
        {
            HJTypes::ElectricalSystemFunction systemFunction = HJTypes::ElectricalSystemFunction::Invalid;
            uint_fast8_t systemIndex = UINT8_MAX;
            uint_fast8_t subsystemIndex = UINT8_MAX;

            if (fields.Instance.IsRelevant())
            {
                AVX3Types::Utilities::UnpackXCPElectricalSystemInstanceCode( static_cast<AVX3Types::XCPElectricalSystemInstanceCode>(fields.Instance.GetValue()),
                                                                             systemIndex, subsystemIndex, systemFunction );
            }

            AVX3Protocol::SourceDiagnostic response( fields.Diagnostic.GetValue(), fields.Instance.GetValue(),
                                                     UINT16_MAX, HJTypes::FailureCode::NoFailure );
            const IModelItem* psource = nullptr;

            switch (fields.Diagnostic.GetValue())
            {
            case AVX3Types::DiagnosticCode::XCPElectricMachineRPMFeedback:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPElectricMachineRPMFeedback), _pxcpElectricalSystemModel->FindElectricPropulsionLine(systemIndex) );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPElectricMachineModeFeedback:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPElectricMachineModeFeedback), _pxcpElectricalSystemModel->FindElectricPropulsionLine(systemIndex) );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsActive:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsActive), _pxcpElectricalSystemModel->FindElectricPropulsionLine(systemIndex) );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsActive:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsActive), _pxcpElectricalSystemModel->FindElectricPropulsionLine(systemIndex) );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsAvailable:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsAvailable), _pxcpElectricalSystemModel->FindElectricPropulsionLine(systemIndex) );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsAvailable:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsAvailable), _pxcpElectricalSystemModel->FindElectricPropulsionLine(systemIndex) );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPElectricMachineGearboxInterlock:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPElectricMachineGearboxInterlock), _pxcpElectricalSystemModel->FindElectricPropulsionLine(systemIndex) );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStatus:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStatus), _pxcpElectricalSystemModel->EnergyStorageSystem() );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStateOfCharge:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStateOfCharge), _pxcpElectricalSystemModel->EnergyStorageSystem() );
                }
                break;
            case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemDischargePower:
                {
                    psource = _pxcpElectricalSystemModel->FindModelItem( static_cast<HJTypes::DiagnosticCode>(AVX3Types::DiagnosticCode::XCPEnergyStorageSystemDischargePower), _pxcpElectricalSystemModel->EnergyStorageSystem() );
                }
                break;
            default:
                break;
            }

            if ( psource != nullptr )
            {
                response.Reading = psource->DiagnosticValue();
                response.Failure = psource->Failure();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
                // Send response direct to the Requestor
                NetworkService::Send( &response, sourceNetwork, sourceAddress );
            }
        }
    }
    // else neither FailureCode nor DiagnosticCode specified - invalid request - leave sendAck = true
    return sendAck;
}

bool ESIUControlInterfaceDiagnostics::IsAVX3SourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode )
{
    switch (diagnosticCode)
    {
    case AVX3Types::DiagnosticCode::SyncCount:
        return true;
    default:
        // This isn't an AVX3 source diagnostic that this class handles
        break;
    }
    return false;
}

bool ESIUControlInterfaceDiagnostics::IsExternalElectricalSystemSourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    return ( (uint32_t)diagnosticCode >= (uint32_t)AVX3Types::DiagnosticCode::FirstElectricalSystemDiagnosticCode ) &&
           ( (uint32_t)diagnosticCode <= (uint32_t)AVX3Types::DiagnosticCode::LastElectricalSystemDiagnosticCode );
}

bool ESIUControlInterfaceDiagnostics::IsXCPESourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    switch (diagnosticCode)
    {
    case AVX3Types::DiagnosticCode::XCPElectricMachineRPMFeedback:
    case AVX3Types::DiagnosticCode::XCPElectricMachineModeFeedback:
    case AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsActive:
    case AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsActive:
    case AVX3Types::DiagnosticCode::XCPElectricMachinePTIModeIsAvailable:
    case AVX3Types::DiagnosticCode::XCPElectricMachinePTOModeIsAvailable:
    case AVX3Types::DiagnosticCode::XCPElectricMachineGearboxInterlock:
    case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStatus:
    case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemStateOfCharge:
    case AVX3Types::DiagnosticCode::XCPEnergyStorageSystemDischargePower:
        return true;
    default:
        // This isn't a Danfoss ECS source diagnostic that this class handles
        break;
    }
    return false;
}


}
// namespace AVX3
