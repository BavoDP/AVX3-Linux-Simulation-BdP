/// Diagnostics Request functions for CCUControl.
///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsGen.py
/// XML Model:
///     BuildTools/CodeGen/DiagnosticsGen/Source/DiagnosticsCodeModel.py
/// Generator Command Line:
///     -t ../Common/Templates/Diagnostics.cpp.tmpl -o Source/Generated/CCUControlDiagnostics.cpp -d ../../Platform/AVX3Types/Definitions/Types.xml,../../Platform/HJTypes/Definitions/Types.xml ../../Platform/AVX3DiagnosticsDefinition/CCUControlDiagnostics.xml ../../Platform/AVX3DiagnosticsDefinition/CommonDiagnostics.xml ../../Platform/AVX3DiagnosticsDefinition/SourceDiagnostics.xml
///
/// $generated
///

// Includes
#include "CCUControlDiagnostics.h"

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

#include "CCUmainPowerMonitor.h"
#include "CCUControlUnitMonitor.h"
#include "JetAxesManager.h"
#include "JetShaftSpeedMonitor.h"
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
#include "ThrottleManager.h"
#include "DIO.h"
#include "GearboxManager.h"
#include "JetOilMonitor.h"
#include "CCUBatteryInputManager.h"
#include "EngineStateManager.h"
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


AVX3SystemModel::SystemModel* CCUControlDiagnostics::_psystemModel = nullptr;

void CCUControlDiagnostics::SetSystemModel( AVX3SystemModel::SystemModel& systemModel )
{
    _psystemModel = &(systemModel);

    // PENDING: Retrieve pre-scale value from CommonDiagnostics.xml file.
    // A pre-scale of 1 results in values in microseconds, which convert implicitly to TimeIntervalUltraLow.
    // CommonDiagnostics.xml defines these instead as TimeIntervalVeryLow, which is in a scale of 1/100 ms
    // So these Diagnostics must report times as 10s of microseconds to match.
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::MainTaskRunTime ).SetPrescale( 10 );
    AVX3::PerformanceMonitor::Diagnostic( AVX3::PerformanceMonitor::DedicatedSlot::CommandTaskRunTime ).SetPrescale( 10 );
}





bool CCUControlDiagnostics::HandleValueDiagnosticRequest( const HJProtocol::ValueDiagnosticParameterPairs& fields,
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
                response.Reading = (uint32_t)AVX3::CCUBatteryInputManager::BatteryAHasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryBHasFault:
            {
                response.Reading = (uint32_t)AVX3::CCUBatteryInputManager::BatteryBHasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryAIsSelected:
            {
                response.Reading = (uint32_t)AVX3::CCUBatteryInputManager::BatteryAIsSelected();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryAIsPreferred:
            {
                response.Reading = (uint32_t)AVX3::CCUBatteryInputManager::BatteryAIsPreferred();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryAFaultCount:
            {
                response.Reading = (uint32_t)AVX3::CCUBatteryInputManager::BatteryAFaultCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::BatteryBFaultCount:
            {
                response.Reading = (uint32_t)AVX3::CCUBatteryInputManager::BatteryBFaultCount();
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
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusFetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::StationBus).FramesFetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusSentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::StationBus).FramesSent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusUnfetchedFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::StationBus).FramesUnfetched();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusUnsentFrames:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::CANFrameBufferPortDiagnostics(HamJet::Comms::Network::BusPortID::StationBus).FramesUnsent();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusSendQueueCount:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::StationBus).SendQueueCount();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusSendQueueMax:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::StationBus).SendQueueMaximum();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossBusSendQueueDiscarded:
            {
                response.Reading = (uint32_t)HamJet::Comms::Network::NetworkStack::BusPortDiagnostics(HamJet::Comms::Network::BusPortID::StationBus).SendQueueDiscarded();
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
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANReceivedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).ReceivedAndQueued;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANTransmittedFrameCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).Transmitted;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).TransmitErrors;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANReceiveOverrunCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).RxOverruns;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANBusOffCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).BusOffs;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANModeChangeCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).ModeChanges;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANHasFault:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).HasFault();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANDeviceReceiveErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).DeviceReceiveErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::CrossCANDeviceTransmitErrorCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::CANPortDiagnostics(HamJet::Drivers::HWMap::CANPort::CrossBus).DeviceTransmitErrors();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::RingBusBroken:
            {
                response.Reading = (uint32_t)( HamJet::Drivers::HAL::RingPortDiagnostics(HamJet::Drivers::HWMap::RingPort::CrossBus).Status() == HamJet::Drivers::RingDriver::RingStatus::Broken );
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::RingBusBrokenCount:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::RingPortDiagnostics(HamJet::Drivers::HWMap::RingPort::CrossBus).RingBrokenCount;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::RingBusStatus:
            {
                response.Reading = (uint32_t)( HamJet::Drivers::HAL::RingPortDiagnostics(HamJet::Drivers::HWMap::RingPort::CrossBus).Status() );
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
        case (uint32_t)AVX3Types::DiagnosticCode::PWRStationAFSD:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::PWRStationA).FSD();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PWRStationAStatus:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::PWRStationA).Status();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PWRStationBFSD:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::PWRStationB).FSD();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::PWRStationBStatus:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::PWRStationB).Status();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SNSFSD:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::SNS).FSD();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SNSStatus:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCPortDiagnostics(HamJet::Drivers::HWMap::ADCPort::SNS).Status();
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
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_24VLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_24V).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_13V2_JLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_13V2_J).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_9V_STRLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_9V_STR).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_9V_REVLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_9V_REV).LastReadValue;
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
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_5V_JLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_5V_J).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_3V3_JLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_3V3_J).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_3V3_EGLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_3V3_EG).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_VOUTLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_VOUT).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCMON_POS_PWRLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCMON_POS_PWR).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSTRLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSTR).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCREVLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCREV).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCPWR_STATION_A_VBUS_48V_SSLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCPWR_STATION_A_VBUS_48V_SS).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCPWR_STATION_A_VSENSE_48V_SSLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCPWR_STATION_A_VSENSE_48V_SS).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCPWR_STATION_A_VBUS_5V_SSLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCPWR_STATION_A_VBUS_5V_SS).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCPWR_STATION_A_TEMPLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCPWR_STATION_A_TEMP).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCPWR_STATION_B_VBUS_48V_SSLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCPWR_STATION_B_VBUS_48V_SS).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCPWR_STATION_B_VSENSE_48V_SSLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCPWR_STATION_B_VSENSE_48V_SS).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCPWR_STATION_B_VBUS_5V_SSLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCPWR_STATION_B_VBUS_5V_SS).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCPWR_STATION_B_TEMPLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCPWR_STATION_B_TEMP).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_PWR_MON_ALastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_PWR_MON_A).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_FILT_ALastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_FILT_A).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_PWR_MON_BLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_PWR_MON_B).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_FILT_BLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_FILT_B).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_PWR_MON_CLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_PWR_MON_C).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_FILT_CLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_FILT_C).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_PWR_MON_DLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_PWR_MON_D).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_FILT_DLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_FILT_D).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_PT100_ALastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_PT100_A).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCSNS_PT100_BLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCSNS_PT100_B).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCT_P_MON_REFLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCT_P_MON_REF).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ADCT_S_MON_REFLastReadValue:
            {
                response.Reading = (uint32_t)HamJet::Drivers::HAL::ADCChannelDiagnostics(HamJet::Drivers::HWMap::ADCChannel::ADCT_S_MON_REF).LastReadValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ReverseFailedFlags:
            {
                response.Reading = (uint32_t)AVX3::JetAxesManager::Reverse.FailedFaults().Value();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ReverseDegradedFlags:
            {
                response.Reading = (uint32_t)AVX3::JetAxesManager::Reverse.DegradedFaults().Value();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::ReverseSensor:
            {
                response.Reading = (uint32_t)AVX3::JetAxesManager::Reverse.SensorValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LinearReverseControllerOutput:
            {
                response.Reading = (uint32_t)AVX3::JetAxesManager::Reverse.AxisOutput;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SteeringFailedFlags:
            {
                response.Reading = (uint32_t)AVX3::JetAxesManager::Steering.FailedFaults().Value();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SteeringDegradedFlags:
            {
                response.Reading = (uint32_t)AVX3::JetAxesManager::Steering.DegradedFaults().Value();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::SteeringSensor:
            {
                response.Reading = (uint32_t)AVX3::JetAxesManager::Steering.SensorValue;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::LinearSteeringControllerOutput:
            {
                response.Reading = (uint32_t)AVX3::JetAxesManager::Steering.AxisOutput;
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::UnexpectedCrossBusUnitGUID:
            {
                response.Reading = (uint32_t)AVX3::CCUControlUnitMonitor::UnexpectedCrossBusUnitGUID();
                // We're sending the Response - DON'T send the Ack
                sendAck = false;
            }
            break;
        case (uint32_t)AVX3Types::DiagnosticCode::MissingExpectedCrossBusUnitGUID:
            {
                response.Reading = (uint32_t)AVX3::CCUControlUnitMonitor::MissingExpectedCrossBusUnitGUID();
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
        case (uint32_t)AVX3Types::DiagnosticCode::IdleSwitch1:
            {
                response.Reading = (uint32_t)AVX3::DIO::LastWrite(HamJet::Drivers::HWMap::OutputPin::OutputTH_IDLE_SW);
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

bool CCUControlDiagnostics::HandleLevelDiagnosticRequest( const HJProtocol::LevelDiagnosticParameterPairs& fields,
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
        case AVX3Types::DiagnosticCode::PowerInputAV:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerInAVDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInputBV:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerInBVDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerStationA48V:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerStationA48VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerStationB48V:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerStationB48VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal24V:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::Power24VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal5V:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::Power5VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerInternal3V3:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::Power3V3Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputSensorA:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerSensorADiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputSensorB:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerSensorBDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputSensorC:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerSensorCDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerOutputSensorD:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerSensorDDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerPosition:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerPositionDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerSteering9V:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerSteering9VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerReverse9V:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerReverse9VDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerGearboxInputDrive3V8:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerGearboxInputDrive3V8Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerGearboxInputNeutral3V8:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerGearboxInputNeutral3V8Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerGearboxInputBackflush3V8:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerGearboxInputBackflush3V8Diagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerPrimaryThrottleRef:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerPrimaryThrottleRefDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::PowerSecondaryThrottleRef:
            {
                pdiagnostic = &(AVX3::CCUmainPowerMonitor::PowerSecondaryThrottleRefDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::RingBusMessageOrbitTime:
            {
                pdiagnostic = &(HamJet::Drivers::HAL::RingPortDiagnostics(HamJet::Drivers::HWMap::RingPort::CrossBus).CANMessageOrbitTimeDiagnostic.MessageOrbitTime);
            }
            break;
        case AVX3Types::DiagnosticCode::JetShaftSpeed:
            {
                pdiagnostic = &(AVX3::JetShaftSpeedMonitor::RPMDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::HydraulicOilLevel:
            {
                pdiagnostic = &(AVX3::JetOilMonitor::HydraulicOilLevelDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::HydraulicOilPressure:
            {
                pdiagnostic = &(AVX3::JetOilMonitor::HydraulicOilPressureDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::HydraulicOilTemperature:
            {
                pdiagnostic = &(AVX3::JetOilMonitor::HydraulicOilTemperatureDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::BearingOilLevel:
            {
                pdiagnostic = &(AVX3::JetOilMonitor::BearingOilLevelDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::BearingOilPressure:
            {
                pdiagnostic = &(AVX3::JetOilMonitor::BearingOilPressureDiagnostic());
            }
            break;
        case AVX3Types::DiagnosticCode::BearingOilTemperature:
            {
                pdiagnostic = &(AVX3::JetOilMonitor::BearingOilTemperatureDiagnostic());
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

bool CCUControlDiagnostics::HandleLevelDiagnosticRangeRequest( const HJProtocol::LevelDiagnosticRangeParameterPairs& fields,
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
        case AVX3Types::DiagnosticCode::RingBusMessageOrbitTime:
            {
                pdiagnostic = &(HamJet::Drivers::HAL::RingPortDiagnostics(HamJet::Drivers::HWMap::RingPort::CrossBus).CANMessageOrbitTimeDiagnostic.MessageOrbitTime);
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

bool CCUControlDiagnostics::HandleTextDiagnosticRequest( const HJProtocol::TextDiagnosticParameterPairs& fields,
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

bool CCUControlDiagnostics::HandleSourceDiagnosticRequest( const AVX3Protocol::SourceDiagnosticParameterPairs& fields,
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
            case AVX3Types::DiagnosticCode::IlluminationInput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::AlarmAcknowledgement:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::TakeControlInput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::SteeringInput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ThrottleInput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ReverseInput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::PropulsionLineMode:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::EmergencyDisengageActive:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlShaftEngagementFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlGearboxFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlSteeringFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlReverseFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlThrottleFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlGearShiftInhibited:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlForcedNeutral:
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
            case AVX3Types::DiagnosticCode::LinearSteeringOutput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::SteeringIncDecOutput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ForceOpenLoopSteeringInBackup:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::LinearReverseOutput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ReverseIncDecOutput:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ForceOpenLoopReverseInBackup:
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
            case AVX3Types::DiagnosticCode::AutopilotActivated:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::AutopilotSteeringInput:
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
            case AVX3Types::DiagnosticCode::BowThrusterActivateDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::BowThrusterThrustXDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::BowThrusterThrustYDemand:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::SyncCount:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlTransferLocked:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::AutopilotState:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::AutopilotSteeringFeedback:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlMode:
               // Update the diagnostic code and reading if we have found a match
               diagnosticCode = static_cast<AVX3Types::DiagnosticCode>(psource->ID());
               reading = psource->DiagnosticValue();
            break;
            case AVX3Types::DiagnosticCode::ControlAction:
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
            case AVX3Types::DiagnosticCode::IlluminationInput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::IlluminationInput, _psystemModel->FindOperatingPosition( areaIndex, controlStationIndex, operatingPositionIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::AlarmAcknowledgement:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::AlarmAcknowledgement, _psystemModel->FindOperatingPosition( areaIndex, controlStationIndex, operatingPositionIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::TakeControlInput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::TakeControlInput, _psystemModel->FindStandardControlSet( areaIndex, controlStationIndex, operatingPositionIndex, controlSetIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::SteeringInput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::SteeringInput, _psystemModel->FindStandardControlSet( areaIndex, controlStationIndex, operatingPositionIndex, controlSetIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ThrottleInput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ThrottleInput, _psystemModel->FindStandardControlSet( areaIndex, controlStationIndex, operatingPositionIndex, controlSetIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ReverseInput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ReverseInput, _psystemModel->FindStandardControlSet( areaIndex, controlStationIndex, operatingPositionIndex, controlSetIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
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
            case AVX3Types::DiagnosticCode::EmergencyDisengageActive:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::EmergencyDisengageActive, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlShaftEngagementFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlShaftEngagementFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlGearboxFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlGearboxFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlSteeringFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlSteeringFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlReverseFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlReverseFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlThrottleFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlThrottleFeedback, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlGearShiftInhibited:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlGearShiftInhibited, _psystemModel->FindPropulsionLine( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlForcedNeutral:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlForcedNeutral, _psystemModel->FindPropulsionLine( locationIndex ), index );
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
            case AVX3Types::DiagnosticCode::LinearSteeringOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LinearSteeringOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::SteeringIncDecOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::SteeringIncDecOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ForceOpenLoopSteeringInBackup:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ForceOpenLoopSteeringInBackup, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::LinearReverseOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::LinearReverseOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ReverseIncDecOutput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ReverseIncDecOutput, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ForceOpenLoopReverseInBackup:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ForceOpenLoopReverseInBackup, _psystemModel->FindPropulsionOutputController( locationIndex ), index );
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
            case AVX3Types::DiagnosticCode::AutopilotActivated:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::AutopilotActivated, _psystemModel->FindAutopilot(0), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::AutopilotSteeringInput:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::AutopilotSteeringInput, _psystemModel->FindAutopilot(0), index );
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
            case AVX3Types::DiagnosticCode::BowThrusterActivateDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BowThrusterActivateDemand, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::BowThrusterThrustXDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BowThrusterThrustXDemand, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::BowThrusterThrustYDemand:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::BowThrusterThrustYDemand, _psystemModel->FindRemoteDemandController( remoteControllerIndex ), index );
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
            case AVX3Types::DiagnosticCode::ControlTransferLocked:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlTransferLocked, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::AutopilotState:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::AutopilotState, _psystemModel->FindAutopilotController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::AutopilotSteeringFeedback:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::AutopilotSteeringFeedback, _psystemModel->FindAutopilotController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlMode:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlMode, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
                    if (psource != nullptr)
                    {
                        response.Reading = psource->DiagnosticValue();
                        response.Failure = psource->Failure();
                        // We're sending the Response - DON'T send the Ack
                        sendAck = false;
                    }
                }
                break;
            case AVX3Types::DiagnosticCode::ControlAction:
                {
                    psource = _psystemModel->FindSource( AVX3Types::DiagnosticCode::ControlAction, _psystemModel->FindRemoteController( remoteControllerIndex ), index );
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

bool CCUControlDiagnostics::IsAVX3SourceDiagnostic( HamJet::Types::AVX3Types::DiagnosticCode diagnosticCode )
{
    switch (diagnosticCode)
    {
    case AVX3Types::DiagnosticCode::IlluminationInput:
    case AVX3Types::DiagnosticCode::AlarmAcknowledgement:
    case AVX3Types::DiagnosticCode::TakeControlInput:
    case AVX3Types::DiagnosticCode::SteeringInput:
    case AVX3Types::DiagnosticCode::ThrottleInput:
    case AVX3Types::DiagnosticCode::ReverseInput:
    case AVX3Types::DiagnosticCode::PropulsionLineMode:
    case AVX3Types::DiagnosticCode::EmergencyDisengageActive:
    case AVX3Types::DiagnosticCode::ControlShaftEngagementFeedback:
    case AVX3Types::DiagnosticCode::ControlGearboxFeedback:
    case AVX3Types::DiagnosticCode::ControlSteeringFeedback:
    case AVX3Types::DiagnosticCode::ControlReverseFeedback:
    case AVX3Types::DiagnosticCode::ControlThrottleFeedback:
    case AVX3Types::DiagnosticCode::ControlGearShiftInhibited:
    case AVX3Types::DiagnosticCode::ControlForcedNeutral:
    case AVX3Types::DiagnosticCode::IndicationSteeringFeedback:
    case AVX3Types::DiagnosticCode::IndicationReverseFeedback:
    case AVX3Types::DiagnosticCode::IndicationShaftSpeedFeedback:
    case AVX3Types::DiagnosticCode::OpenLoopSteeringFeedback:
    case AVX3Types::DiagnosticCode::OpenLoopReverseFeedback:
    case AVX3Types::DiagnosticCode::LinearJetSteeringFeedback:
    case AVX3Types::DiagnosticCode::SteeringClosedLoopControlIsOK:
    case AVX3Types::DiagnosticCode::LinearJetReverseFeedback:
    case AVX3Types::DiagnosticCode::ReverseClosedLoopControlIsOK:
    case AVX3Types::DiagnosticCode::JetShaftSpeed:
    case AVX3Types::DiagnosticCode::LinearSteeringOutput:
    case AVX3Types::DiagnosticCode::SteeringIncDecOutput:
    case AVX3Types::DiagnosticCode::ForceOpenLoopSteeringInBackup:
    case AVX3Types::DiagnosticCode::LinearReverseOutput:
    case AVX3Types::DiagnosticCode::ReverseIncDecOutput:
    case AVX3Types::DiagnosticCode::ForceOpenLoopReverseInBackup:
    case AVX3Types::DiagnosticCode::ThrottleOutput:
    case AVX3Types::DiagnosticCode::ThrottleIncrementOutput:
    case AVX3Types::DiagnosticCode::ThrottleDecrementOutput:
    case AVX3Types::DiagnosticCode::PhysicalGearboxOutput:
    case AVX3Types::DiagnosticCode::ShaftEngagementOutput:
    case AVX3Types::DiagnosticCode::AutopilotActivated:
    case AVX3Types::DiagnosticCode::AutopilotSteeringInput:
    case AVX3Types::DiagnosticCode::RemoteSteeringDemand:
    case AVX3Types::DiagnosticCode::RemoteReverseDemand:
    case AVX3Types::DiagnosticCode::RemoteThrottleDemand:
    case AVX3Types::DiagnosticCode::RemoteGearboxDemand:
    case AVX3Types::DiagnosticCode::RemoteApplySteeringRamp:
    case AVX3Types::DiagnosticCode::RemoteApplyReverseRamp:
    case AVX3Types::DiagnosticCode::RemoteApplyThrottleRamp:
    case AVX3Types::DiagnosticCode::RemoteBackupControllerIsActive:
    case AVX3Types::DiagnosticCode::BowThrusterActivateDemand:
    case AVX3Types::DiagnosticCode::BowThrusterThrustXDemand:
    case AVX3Types::DiagnosticCode::BowThrusterThrustYDemand:
    case AVX3Types::DiagnosticCode::SyncCount:
    case AVX3Types::DiagnosticCode::ControlTransferLocked:
    case AVX3Types::DiagnosticCode::AutopilotState:
    case AVX3Types::DiagnosticCode::AutopilotSteeringFeedback:
    case AVX3Types::DiagnosticCode::ControlMode:
    case AVX3Types::DiagnosticCode::ControlAction:
        return true;
    default:
        // This isn't an AVX3 source diagnostic that this class handles
        break;
    }
    return false;
}

bool CCUControlDiagnostics::IsExternalElectricalSystemSourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    return ( (uint32_t)diagnosticCode >= (uint32_t)AVX3Types::DiagnosticCode::FirstElectricalSystemDiagnosticCode ) &&
           ( (uint32_t)diagnosticCode <= (uint32_t)AVX3Types::DiagnosticCode::LastElectricalSystemDiagnosticCode );
}

bool CCUControlDiagnostics::IsXCPESourceDiagnostic( AVX3Types::DiagnosticCode diagnosticCode )
{
    (void)diagnosticCode;
    return false;
}


}
// namespace AVX3
