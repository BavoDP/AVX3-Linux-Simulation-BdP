///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/AttributeBasedCodeGen/Source/PGTriggerGen.py
/// XML Model:
///     BuildTools/CodeGen/AttributeBasedCodeGen/Source/AttributeModel.py
/// Code Model:
///     BuildTools/CodeGen/AttributeBasedCodeGen/Source/PGTriggerCodeModel.py
/// Generator Command Line:
///     -t ../../Platform/HJNetworkComms/Templates/PGComplexRequestTriggers.cpp.tmpl -o Source/Generated/PGComplexRequestTriggers.cpp Source/Generated/Attributes.xml
///

// Includes
#include "../../../../Platform/AVX3NodeDataStore/Interface/AVX3NodeDataStore/NodeDataManager.h"
#include "../../../Common/Interface/AdjustmentsOwner.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/LabelReporter.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/RecordedAddressesReporter.h"
#include "../../../JetControlCommon/Interface/JetControlParameters.h"
#include "../../../PropulsionControlCommon/Interface/JetModelManager.h"
#include "../CCUControlMeasurements.h"
#include "CCUControlDiagnostics.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkStack.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3Protocol/Protocol.h"
#include "HJProtocol/Protocol.h"

using namespace HamJet::Protocols::NMEA2000Protocol;
using namespace HamJet::Types::NMEA2000Types;
using namespace HamJet::Protocols;


// Defines & Macros

// Types

// External Data & Functions

// Global data

// Constant Data

// Local Data

// Local Functions

// Class Implementation

void AVX3::CommandTask::ComplexRequestTrigger(const HamJet::Comms::ISO11783::PDU &pdu)
{
    _DEBUG_ASSERT_( pdu.PGN() == PGNumber::PGNRequestGroupFunction );

    // Decode the Request - everything but the variable length fields at the end.
    // We only really need the RequestedPGN here, the rest is for the handler...
    RequestGroupFunction request = RequestGroupFunction();
    // Unpack the PDU into the RequestGroupFunction
    if ( !request.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
    {
        // Bung message received! Go no further!
    }
    else if ( request.ComplexRequestGroupFunctionCode != GroupFunction::RequestMessage )
    {
        // This is not a request, ignore it completely
    }
    else
    {
        // Set-up some things that MIGHT be passed to handlers
        ISO11783Protocol::Address destinationAddress = pdu.DestinationAddress();
        ISO11783Protocol::Address sourceAddress = pdu.SourceAddress();
        uint32_t sourceNetwork = pdu.SourceNetwork();

        // Default to a "PGN Not Supported" Error Code Ack...
        AcknowledgeGroupFunction ack = AcknowledgeGroupFunction( request.RequestedPGN,
                                                                 ErrorCodesAcknowledgement::NotSupported, 
                                                                 ErrorCodesTransmitIntervalAcknowledgement::NotSupported,
                                                                 0, nullptr );
        // ... and we're going to send it unless someone tells us not to
        bool sendAck = true;

        if ( HamJet::Comms::Network::NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), HamJet::Protocols::BaseProtocol::ProtocolName::AVX3 ) )
        {
            switch (request.RequestedPGN)
            {
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentItem:
                {
                    HamJet::Protocols::AVX3Protocol::AdjustmentItemParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the AdjustmentItem request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::AdjustmentsOwner::HandleAdjustmentItemRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSourceDiagnostic:
                {
                    HamJet::Protocols::AVX3Protocol::SourceDiagnosticParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the SourceDiagnostic request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlDiagnostics::HandleSourceDiagnosticRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetThrustEnvelope:
                {
                    HamJet::Protocols::AVX3Protocol::JetThrustEnvelopeParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the JetThrustEnvelope request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlMeasurements::HandleJetThrustEnvelopeRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    sendAck = AVX3::JetModelManager::HandleJetThrustEnvelopeRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselThrustAllocationEnvelope:
                {
                    HamJet::Protocols::AVX3Protocol::VesselThrustAllocationEnvelopeParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the VesselThrustAllocationEnvelope request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlMeasurements::HandleVesselThrustAllocationEnvelopeRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetupAxisMeasurements:
                {
                    HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurementsParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the JetSetupAxisMeasurements request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlMeasurements::HandleJetSetupAxisMeasurementsRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNEngineSetupThrottleResponseMeasurements:
                {
                    HamJet::Protocols::AVX3Protocol::EngineSetupThrottleResponseMeasurementsParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the EngineSetupThrottleResponseMeasurements request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlMeasurements::HandleEngineSetupThrottleResponseRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineSetupAxisMeasurements:
                {
                    HamJet::Protocols::AVX3Protocol::PropulsionLineSetupAxisMeasurementsParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the PropulsionLineSetupAxisMeasurements request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlMeasurements::HandlePropulsionLineSetupAxisRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetAxisControllerPositionParameters:
                {
                    HamJet::Protocols::AVX3Protocol::JetAxisControllerPositionParametersParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the JetAxisControllerPositionParameters request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::JetControlParameters::HandleJetAxisControllerPositionParametersRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRecordedAddresses:
                {
                    HamJet::Protocols::AVX3Protocol::RecordedAddressesParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the RecordedAddresses request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::RecordedAddressesReporter::HandleRecordedAddressesRequest(fields, sourceNetwork, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeRecord:
                {
                    HamJet::Protocols::AVX3Protocol::NodeRecordParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the NodeRecord request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleNodeRecordRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNMemberMap:
                {
                    HamJet::Protocols::AVX3Protocol::MemberMapParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the MemberMap request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleMemberMapRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            default:
                {
                    // Unless this is handled by a default protocol,
                    // will result in sending the default NACK
                    break;
                }
            }
        }
        if ( HamJet::Comms::Network::NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), HamJet::Protocols::BaseProtocol::ProtocolName::HJ ) )
        {
            switch (request.RequestedPGN)
            {
            case HamJet::Protocols::HJProtocol::PGNumber::PGNValueDiagnostic:
                {
                    HamJet::Protocols::HJProtocol::ValueDiagnosticParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the ValueDiagnostic request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlDiagnostics::HandleValueDiagnosticRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNLevelDiagnostic:
                {
                    HamJet::Protocols::HJProtocol::LevelDiagnosticParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the LevelDiagnostic request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlDiagnostics::HandleLevelDiagnosticRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNLevelDiagnosticRange:
                {
                    HamJet::Protocols::HJProtocol::LevelDiagnosticRangeParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the LevelDiagnosticRange request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlDiagnostics::HandleLevelDiagnosticRangeRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNTextDiagnostic:
                {
                    HamJet::Protocols::HJProtocol::TextDiagnosticParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the TextDiagnostic request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CCUControlDiagnostics::HandleTextDiagnosticRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNLabel:
                {
                    HamJet::Protocols::HJProtocol::LabelParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the Label request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::LabelReporter::HandleLabelRequest(fields, sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNNVFile:
                {
                    HamJet::Protocols::HJProtocol::NVFileParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( request.Parameters.WritableData(), request.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( request.NumberOfPairsOfRequestParameters );

                    // Call ALL functions that will respond to the NVFile request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::MainTask::HandleNVFileRequest(fields, sourceNetwork, sourceAddress, destinationAddress, ack) && sendAck;
                    break;
                }
            default:
                {
                    // Unless this is handled by a default protocol,
                    // will result in sending the default NACK
                    break;
                }
            }
        }
        if ( sendAck )
        {
            HamJet::Comms::Network::NetworkService::Send( &ack, sourceNetwork, sourceAddress );
        }
    }
}

