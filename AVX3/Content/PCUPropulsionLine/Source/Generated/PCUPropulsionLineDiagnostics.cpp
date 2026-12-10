/// Diagnostics Request functions for PCUPropulsionLine.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsGen.py
/// XML Model:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/Diagnostics.cpp.tmpl -o Source/Generated/PCUPropulsionLineDiagnostics.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml ../../Platform/AVX3DiagnosticsDefinition/PCUPropulsionLineDiagnostics.xml ../../Platform/AVX3DiagnosticsDefinition/CommonDiagnostics.xml ../../Platform/AVX3DiagnosticsDefinition/SourceDiagnostics.xml
///
/// $generated
///

// Includes
#include "PCUPropulsionLineDiagnostics.h"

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

#include "PCUmainPowerMonitor.h"
#include "PCUPropulsionLineUnitMonitor.h"
#include "GearboxManager.h"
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
#include "ThrottleManager.h"
#include "DIO.h"
#include "BatteryInputManager.h"
#include "EngineStateManager.h"
#include "PerformanceMonitor.h"
#include "JetSetupShaftEngagementManager.h"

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


AVX3SystemModel::SystemModel* PCUPropulsionLineDiagnostics::_psystemModel = nullptr;

void PCUPropulsionLineDiagnostics::SetSystemModel( AVX3SystemModel::SystemModel& systemModel )
{
    _psystemModel = &(systemModel);

    // PENDING: Retrieve pre-scale value from CommonDiagnostics.xml file.
    // A pre-scale of 1 results in values in microseconds, which convert implicitly to TimeIntervalUltraLow.
    // CommonDiagnostics.xml defines these instead as TimeIntervalVeryLow, which is in a scale of 1/100 ms
    // So these Diagnostics must report times as 10s of microseconds to match.
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime ).SetPrescale( 10 );
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime ).SetPrescale( 10 );
}





bool PCUPropulsionLineDiagnostics::HandleValueDiagnosticRequest( const HJProtocol::ValueDiagnosticParameterPairs& fields,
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
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryAHasFault:
            {
                response.Reading = (uint32_t)AVX3::BatteryInputManager::BatteryAHasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryBHasFault:
            {
                response.Reading = (uint32_t)AVX3::BatteryInputManager::BatteryBHasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryAIsSelected:
            {
                response.Reading = (uint32_t)AVX3::BatteryInputManager::BatteryAIsSelected();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryAIsPreferred:
            {
                response.Reading = (uint32_t)AVX3::BatteryInputManager::BatteryAIsPreferred();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryAFaultCount:
            {
                response.Reading = (uint32_t)AVX3::BatteryInputManager::BatteryAFaultCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryBFaultCount:
            {
                response.Reading = (uint32_t)AVX3::BatteryInputManager::BatteryBFaultCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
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
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusBridgeID::System0).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusBridgeID::System0).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusBridgeID::System0).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusBridgeID::System0).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeBridgedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusBridgeDiagnostics(HamJet::Comms::Network::BusBridgeID::System0).FramesBridged();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BusBridgeUnbridgedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusBridgeDiagnostics(HamJet::Comms::Network::BusBridgeID::System0).FramesUnbridged();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PropulsionLine).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PropulsionLine).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PropulsionLine).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PropulsionLine).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PropulsionLine).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PropulsionLine).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PropulsionLine).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::SystemRing).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::SystemRing).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::SystemRing).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::SystemRing).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::SystemRing).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::SystemRing).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::SystemRing).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel0BusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel0).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel0BusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel0).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel0BusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel0).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel0BusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel0).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel0BusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel0).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel0BusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel0).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel0BusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel0).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel1BusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel1).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel1BusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel1).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel1BusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel1).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel1BusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel1).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel1BusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel1).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel1BusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel1).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroTunnel1BusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::PeerMicroTunnel1).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::BackupMicro).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::BackupMicro).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::BackupMicro).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::BackupMicro).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::BackupMicro).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::BackupMicro).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::BackupMicro).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::LocalMicro).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::LocalMicro).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::LocalMicro).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::LocalMicro).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::LocalMicro).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::LocalMicro).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::LocalMicro).SendQueueDiscarded();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANBusOffCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).BusOffs;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANModeChangeCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).ModeChanges;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANHasFault:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).HasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANDeviceReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).DeviceReceiveErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineCANDeviceTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PropulsionLine).DeviceTransmitErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANBusOffCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).BusOffs;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANModeChangeCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).ModeChanges;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANHasFault:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).HasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANDeviceReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).DeviceReceiveErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SystemRingCANDeviceTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::SystemRing).DeviceTransmitErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkTunnelACANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PeerMicroLinkTunnelA).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkTunnelACANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PeerMicroLinkTunnelA).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkTunnelACANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PeerMicroLinkTunnelA).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkTunnelACANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PeerMicroLinkTunnelA).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkTunnelBCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PeerMicroLinkTunnelB).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkTunnelBCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PeerMicroLinkTunnelB).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkTunnelBCANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PeerMicroLinkTunnelB).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkTunnelBCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::PeerMicroLinkTunnelB).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::BackupMicroLink).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::BackupMicroLink).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkCANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::BackupMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::BackupMicroLink).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::LocalMicroLink).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::LocalMicroLink).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkCANReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::LocalMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::LocalMicroLink).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkNILReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::PeerMicroLink).Received;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkNILSentFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::PeerMicroLink).Sent;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkNILReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::PeerMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkNILSendErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::PeerMicroLink).SendErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkNILReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::BackupMicroLink).Received;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkNILSentFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::BackupMicroLink).Sent;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkNILReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::BackupMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkNILSendErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::BackupMicroLink).SendErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkNILReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::LocalMicroLink).Received;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkNILSentFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::LocalMicroLink).Sent;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkNILReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::LocalMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkNILSendErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::NILPortDiagnostics(HamJet::Drivers::HWMap::NILPort::LocalMicroLink).SendErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkUSARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::PeerMicroLink).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkUSARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::PeerMicroLink).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkUSARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::PeerMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkUSARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::PeerMicroLink).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PeerMicroLinkUSARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::PeerMicroLink).TxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkUSARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::BackupMicroLink).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkUSARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::BackupMicroLink).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkUSARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::BackupMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkUSARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::BackupMicroLink).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BackupMicroLinkUSARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::BackupMicroLink).TxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkUSARTReceivedByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::LocalMicroLink).ReceivedBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkUSARTSentByteCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::LocalMicroLink).SentBytes;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkUSARTReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::LocalMicroLink).ReceiveErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkUSARTReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::LocalMicroLink).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LocalMicroLinkUSARTTransmitOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::USARTPortDiagnostics(HamJet::Drivers::HWMap::USARTPort::LocalMicroLink).TxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PriorityTxMaxClaimedPDUs:
            {
                response.Reading = (uint32_t)HamJet::Comms::ISO11783::PDUPool::PriorityTxPoolsMaxClaimedCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PriorityTxRejectedPDUClaims:
            {
                response.Reading = (uint32_t)HamJet::Comms::ISO11783::PDUPool::PriorityTxRejectedClaimCount();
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
        case (uint32_t)AVX3Types::DiagnosticCode::UnexpectedPropulsionLineBusUnitGUID:
            {
                response.Reading = (uint32_t)AVX3::PCUPropulsionLineUnitMonitor::UnexpectedPropulsionLineBusUnitGUID();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MissingExpectedPropulsionLineBusUnitGUID:
            {
                response.Reading = (uint32_t)AVX3::PCUPropulsionLineUnitMonitor::MissingExpectedPropulsionLineBusUnitGUID();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::UnexpectedLocalBusUnitGUID:
            {
                response.Reading = (uint32_t)AVX3::PCUPropulsionLineUnitMonitor::UnexpectedLocalBusUnitGUID();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MissingExpectedLocalBusUnitGUID:
            {
                response.Reading = (uint32_t)AVX3::PCUPropulsionLineUnitMonitor::MissingExpectedLocalBusUnitGUID();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ThrottleIdleSwitch:
            {
                response.Reading = (uint32_t)HamJet::Types::HJTypes::Discrete::NotFitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SelectedThrottleSurface:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::SelectedThrottleSurface();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PrimaryThrottleVoltageInternal:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::PrimaryThrottleActuatorDiagnostics().VoltageInternal;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SecondaryThrottleVoltageInternal:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::SecondaryThrottleActuatorDiagnostics().VoltageInternal;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PrimaryThrottleCurrentInternal:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::PrimaryThrottleActuatorDiagnostics().CurrentInternal;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SecondaryThrottleCurrentInternal:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::SecondaryThrottleActuatorDiagnostics().CurrentInternal;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PrimaryThrottleFrequencyFeedback:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::PrimaryThrottleActuatorDiagnostics().FrequencyFeedback;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SecondaryThrottleFrequencyFeedback:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::SecondaryThrottleActuatorDiagnostics().FrequencyFeedback;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PrimaryThrottleDutyCycleFeedback:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::PrimaryThrottleActuatorDiagnostics().DutyCycleFeedback;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SecondaryThrottleDutyCycleFeedback:
            {
                response.Reading = (uint32_t)AVX3::ThrottleManager::SecondaryThrottleActuatorDiagnostics().DutyCycleFeedback;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::AuxiliaryRelay1:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastWrite(HamJet::Drivers::HWMap::OutputPin::OutputRELAY1_ON);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::AuxiliaryRelay2:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastWrite(HamJet::Drivers::HWMap::OutputPin::OutputRELAY2_ON);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::IdleSwitch1:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastWrite(HamJet::Drivers::HWMap::OutputPin::OutputT_P_IDLE_SW);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::IdleSwitch2:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastWrite(HamJet::Drivers::HWMap::OutputPin::OutputT_S_IDLE_SW);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PropulsionLineRPM:
            {
                response.Reading = (uint32_t)AVX3::EngineStateManager::ECUBasedEngineRPM();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::GearboxDriveFeedback:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastRead(HamJet::Drivers::HWMap::InputPin::InputGB_DRV_FB);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::GearboxNeutralFeedback:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastRead(HamJet::Drivers::HWMap::InputPin::InputGB_NEUT_FB);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::GearboxBackflushFeedback:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastRead(HamJet::Drivers::HWMap::InputPin::InputGB_BACK_FB);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ShiftInhibit1:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastRead(HamJet::Drivers::HWMap::InputPin::InputSHIFT_INHIBIT1);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ShiftInhibit2:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastRead(HamJet::Drivers::HWMap::InputPin::InputSHIFT_INHIBIT2);
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::JetSetupShaftEngagementState:
            {
                response.Reading = (uint32_t)AVX3::JetSetupShaftEngagementManager::ShaftEngagementState();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::JetSetupShaftEngagementLastError:
            {
                response.Reading = (uint32_t)AVX3::JetSetupShaftEngagementManager::GetLastError();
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

bool PCUPropulsionLineDiagnostics::HandleLevelDiagnosticRequest( const HJProtocol::LevelDiagnosticParameterPairs& fields,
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
        case AVX3Types::DiagnosticCode::PowerInternal5VS:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power5VSDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerCommonThrottle3V3:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power3V3TCDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerGearboxControl5V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power5VGDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerGearboxControl3V3:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power3V3GDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerGearboxInputDrive3V8:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerGearboxInputDrive3V8Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerGearboxInputNeutral3V8:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerGearboxInputNeutral3V8Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerGearboxInputBackflush3V8:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerGearboxInputBackflush3V8Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusA5V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerJetBusA5VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusB5V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerJetBusB5VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInputA3V8:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerInA3V8Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInputB3V8:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerInB3V8Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusA24V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerJetBusA24VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusB24V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerJetBusB24VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusA48V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerJetBusA48VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputPropulsionLineBusB48V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerJetBusB48VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputSystemRingBus24V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerVesselBus24VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputSystemRingBus48V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerVesselBus48VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputGearboxExternal24V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerGearboxExternal24VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputGearboxInternal24V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerGearboxInternal24VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power5VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5VIA:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power5VIADiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5VIB:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power5VIBDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5VM:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power5VMDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal3V3M:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power3V3MDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal3V3:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::Power3V3Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInputA24VRaw:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerInA24VRawDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInputA24V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerInA24VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInputB24VRaw:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerInB24VRawDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInputB24V:
            {
                pdiagnostic = &(AVX3::PCUmainPowerMonitor::PowerInB24VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::GearboxDriveOutputCurrent:
            {
                pdiagnostic = &(AVX3::OutputMonitorManager::DriveCurrentDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::GearboxNeutralOutputCurrent:
            {
                pdiagnostic = &(AVX3::OutputMonitorManager::NeutralCurrentDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::GearboxBackflushOutputCurrent:
            {
                pdiagnostic = &(AVX3::OutputMonitorManager::BackflushCurrentDiagnostic());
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

bool PCUPropulsionLineDiagnostics::HandleLevelDiagnosticRangeRequest( const HJProtocol::LevelDiagnosticRangeParameterPairs& fields,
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

bool PCUPropulsionLineDiagnostics::HandleTextDiagnosticRequest( const HJProtocol::TextDiagnosticParameterPairs& fields,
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

bool PCUPropulsionLineDiagnostics::HandleSourceDiagnosticRequest( const AVX3Protocol::SourceDiagnosticParameterPairs& fields,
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
            case AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::BackupReverseIncDecDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::BackupGearboxDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LocalSteeringIncDecDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LocalReverseIncDecDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LocalThrottleIncDecDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LocalGearboxDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LocalThrottleIncrementDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LocalThrottleDecrementDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::OpenLoopSteeringFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::OpenLoopReverseFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LinearJetSteeringFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::SteeringClosedLoopControlIsOK:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LinearJetReverseFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ReverseClosedLoopControlIsOK:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::JetShaftSpeed:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ThrottleOutput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ThrottleIncrementOutput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ThrottleDecrementOutput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::PhysicalGearboxOutput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ShaftEngagementOutput:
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
            case AVX3Types::DiagnosticCode::RemoteGearboxDemand:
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
            case AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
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
            case AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand, _psystemModel->FindBackupDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::BackupReverseIncDecDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BackupReverseIncDecDemand, _psystemModel->FindBackupDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand, _psystemModel->FindBackupDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::BackupGearboxDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BackupGearboxDemand, _psystemModel->FindBackupDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand, _psystemModel->FindBackupDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand, _psystemModel->FindBackupDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LocalSteeringIncDecDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LocalSteeringIncDecDemand, _psystemModel->FindLocalDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LocalReverseIncDecDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LocalReverseIncDecDemand, _psystemModel->FindLocalDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LocalThrottleIncDecDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LocalThrottleIncDecDemand, _psystemModel->FindLocalDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LocalGearboxDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LocalGearboxDemand, _psystemModel->FindLocalDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LocalThrottleIncrementDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LocalThrottleIncrementDemand, _psystemModel->FindLocalDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LocalThrottleDecrementDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LocalThrottleDecrementDemand, _psystemModel->FindLocalDemandController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::OpenLoopSteeringFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::OpenLoopSteeringFeedback, _psystemModel->FindJetSteering( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::OpenLoopReverseFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::OpenLoopReverseFeedback, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LinearJetSteeringFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LinearJetSteeringFeedback, _psystemModel->FindJetSteering( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::SteeringClosedLoopControlIsOK:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::SteeringClosedLoopControlIsOK, _psystemModel->FindJetSteering( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LinearJetReverseFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LinearJetReverseFeedback, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ReverseClosedLoopControlIsOK:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ReverseClosedLoopControlIsOK, _psystemModel->FindJetReverse( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::JetShaftSpeed:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::JetShaftSpeed, _psystemModel->FindJetSteering( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ThrottleOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ThrottleOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ThrottleIncrementOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ThrottleIncrementOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ThrottleDecrementOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ThrottleDecrementOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::PhysicalGearboxOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::PhysicalGearboxOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ShaftEngagementOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ShaftEngagementOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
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
            case AVX3Types::DiagnosticCode::RemoteGearboxDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::RemoteGearboxDemand, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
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
            case AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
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
    }
    // else neither FailureCode nor DiagnosticCode specified - invalid request - leave sendAck = true
    return sendAck;
}

bool PCUPropulsionLineDiagnostics::IsAVX3SourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode )
{
    switch (diagnosticCode)
    {
    case AVX3Types::DiagnosticCode::BackupSteeringIncDecDemand:
    case AVX3Types::DiagnosticCode::BackupReverseIncDecDemand:
    case AVX3Types::DiagnosticCode::BackupThrottleIncDecDemand:
    case AVX3Types::DiagnosticCode::BackupGearboxDemand:
    case AVX3Types::DiagnosticCode::BackupThrottleIncrementDemand:
    case AVX3Types::DiagnosticCode::BackupThrottleDecrementDemand:
    case AVX3Types::DiagnosticCode::LocalSteeringIncDecDemand:
    case AVX3Types::DiagnosticCode::LocalReverseIncDecDemand:
    case AVX3Types::DiagnosticCode::LocalThrottleIncDecDemand:
    case AVX3Types::DiagnosticCode::LocalGearboxDemand:
    case AVX3Types::DiagnosticCode::LocalThrottleIncrementDemand:
    case AVX3Types::DiagnosticCode::LocalThrottleDecrementDemand:
    case AVX3Types::DiagnosticCode::OpenLoopSteeringFeedback:
    case AVX3Types::DiagnosticCode::OpenLoopReverseFeedback:
    case AVX3Types::DiagnosticCode::LinearJetSteeringFeedback:
    case AVX3Types::DiagnosticCode::SteeringClosedLoopControlIsOK:
    case AVX3Types::DiagnosticCode::LinearJetReverseFeedback:
    case AVX3Types::DiagnosticCode::ReverseClosedLoopControlIsOK:
    case AVX3Types::DiagnosticCode::JetShaftSpeed:
    case AVX3Types::DiagnosticCode::ThrottleOutput:
    case AVX3Types::DiagnosticCode::ThrottleIncrementOutput:
    case AVX3Types::DiagnosticCode::ThrottleDecrementOutput:
    case AVX3Types::DiagnosticCode::PhysicalGearboxOutput:
    case AVX3Types::DiagnosticCode::ShaftEngagementOutput:
    case AVX3Types::DiagnosticCode::RemoteSteeringDemand:
    case AVX3Types::DiagnosticCode::RemoteReverseDemand:
    case AVX3Types::DiagnosticCode::RemoteThrottleDemand:
    case AVX3Types::DiagnosticCode::RemoteGearboxDemand:
    case AVX3Types::DiagnosticCode::RemoteApplySteeringRamp:
    case AVX3Types::DiagnosticCode::RemoteApplyReverseRamp:
    case AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp:
    case AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive:
    case AVX3Types::DiagnosticCode::SyncCount:
        return true;
    default:
        // This isn't an AVX3 source diagnostic that this class handles
        break;
    }
    return false;
}

bool PCUPropulsionLineDiagnostics::IsExternalElectricalSystemSourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    return ( (uint32_t)diagnosticCode >= (uint32_t)AVX3Types::DiagnosticCode::FirstElectricalSystemDiagnosticCode ) &&
           ( (uint32_t)diagnosticCode <= (uint32_t)AVX3Types::DiagnosticCode::LastElectricalSystemDiagnosticCode );
}

bool PCUPropulsionLineDiagnostics::IsXCPESourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    (void)diagnosticCode;
    return false;
}


}
// namespace AVX3
