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
///     -t ../../Platform/HJNetworkComms/Templates/PGCommandTriggers.cpp.tmpl -o Source/Generated/PGCommandTriggers.cpp Source/Generated/Attributes.xml
///

// Includes
#include "../../../../Platform/AVX3NodeDataStore/Interface/AVX3NodeDataStore/NodeDataManager.h"
#include "../../../../Platform/HJFileSystem/Interface/HJFileSystem/FileSystemManager.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/VesselIdentityValidator.h"
#include "../../../VesselControlCommon/Interface/ControlModeManager.h"
#include "../../../VesselControlCommon/Interface/IlluminationController.h"
#include "../../../VesselControlCommon/Interface/RemoteDemandController.h"
#include "../VCUControlMeasurements.h"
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

void AVX3::CommandTask::ComplexCommandTrigger(const HamJet::Comms::ISO11783::PDU &pdu)
{
    _DEBUG_ASSERT_( pdu.PGN() == PGNumber::PGNCommandGroupFunction );

    // Decode the Command - everything but the variable length fields at the end.
    // We only really need the CommandedPGN here, the rest is for the handler...
    CommandGroupFunction command = CommandGroupFunction();
    // Unpack the PDU into the CommandGroupFunction
    if ( !command.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
    {
        // Bung message received! Go no further!
    }
    else if ( command.CommandGroupFunctionCode != GroupFunction::CommandMessage )
    {
        // This is not a command, ignore it completely
    }
    else
    {
        // Set-up some things that MIGHT be passed to handlers
        ISO11783Protocol::Address destinationAddress = pdu.DestinationAddress();
        ISO11783Protocol::Address sourceAddress = pdu.SourceAddress();
        uint32_t sourceNetwork = pdu.SourceNetwork();

        // Default to a "PGN Not Supported" Error Code Ack...
        AcknowledgeGroupFunction ack = AcknowledgeGroupFunction( command.CommandedPGN,
                                                                 ErrorCodesAcknowledgement::NotSupported, 
                                                                 ErrorCodesTransmitIntervalAcknowledgement::NotSupported,
                                                                 0, nullptr );
        // ... and we're going to send it unless someone tells us not to
        bool sendAck = true;

        if ( HamJet::Comms::Network::NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), HamJet::Protocols::BaseProtocol::ProtocolName::AVX3 ) )
        {
            switch (command.CommandedPGN)
            {
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNDEPRECATEDControlSync:
                {
                    HamJet::Protocols::AVX3Protocol::DEPRECATEDControlSyncParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the DEPRECATEDControlSync command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::ControlModeManager::HandleDEPRECATEDControlSyncCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync:
                {
                    HamJet::Protocols::AVX3Protocol::ControlSyncParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the ControlSync command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::ControlModeManager::HandleControlSyncCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTest:
                {
                    HamJet::Protocols::AVX3Protocol::LampTestParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the LampTest command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::IlluminationController::HandleLampTestCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemotePropulsionDemand:
                {
                    HamJet::Protocols::AVX3Protocol::RemotePropulsionDemandParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the RemotePropulsionDemand command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::RemoteDemandController::HandleRemotePropulsionDemandCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNThreeAxisControlSetupControlInput:
                {
                    HamJet::Protocols::AVX3Protocol::ThreeAxisControlSetupControlInputParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the ThreeAxisControlSetupControlInput command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::RemoteDemandController::HandleThreeAxisControlSetupControlInputCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetThrustEnvelope:
                {
                    HamJet::Protocols::AVX3Protocol::JetThrustEnvelopeParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the JetThrustEnvelope command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::VCUControlMeasurements::HandleJetThrustEnvelopeCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNThreeAxisControlThrottleMeasurements:
                {
                    HamJet::Protocols::AVX3Protocol::ThreeAxisControlThrottleMeasurementsParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the ThreeAxisControlThrottleMeasurements command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::VCUControlMeasurements::HandleThreeAxisControlThrottleMeasurementsCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNThreeAxisControlSwayMeasurements:
                {
                    HamJet::Protocols::AVX3Protocol::ThreeAxisControlSwayMeasurementsParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the ThreeAxisControlSwayMeasurements command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::VCUControlMeasurements::HandleThreeAxisControlSwayMeasurementsCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselThrottleMeasurements:
                {
                    HamJet::Protocols::AVX3Protocol::VesselThrottleMeasurementsParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the VesselThrottleMeasurements command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::VCUControlMeasurements::HandleVesselThrottleMeasurementsCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselIdentity:
                {
                    HamJet::Protocols::AVX3Protocol::VesselIdentityParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the VesselIdentity command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::VesselIdentityValidator::HandleVesselIdentityCommand(fields, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRegistration:
                {
                    HamJet::Protocols::AVX3Protocol::RegistrationParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the Registration command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleRegistrationCommand(fields, ack) && sendAck;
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
            switch (command.CommandedPGN)
            {
            case HamJet::Protocols::HJProtocol::PGNumber::PGNNVEraseDirectory:
                {
                    HamJet::Protocols::HJProtocol::NVEraseDirectoryParameterPairs fields;
                    // Point the Parameter Pairs at the received Blob
                    // (we don't really want to write to it, but have to use the 'Writable' interface)
                    fields.Blob().Set( command.Parameters.WritableData(), command.Parameters.Count() );
                    // Unpack the received Parameter Pairs
                    fields.Unpack( command.NumberOfPairsOfCommandedParameters );

                    // Call all functions that will respond to the NVEraseDirectory command
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = HamJet::DataAccess::FileSystemManager::HandleNVEraseDirectoryCommand(fields, destinationAddress, ack) && sendAck;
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

