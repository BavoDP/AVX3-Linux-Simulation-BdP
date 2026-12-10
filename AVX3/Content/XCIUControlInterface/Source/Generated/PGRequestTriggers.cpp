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
///     -t ../../Platform/HJNetworkComms/Templates/PGRequestTriggers.cpp.tmpl -o Source/Generated/PGRequestTriggers.cpp Source/Generated/Attributes.xml
///

// Includes
#include "../../../../Platform/AVX3NodeDataStore/Interface/AVX3NodeDataStore/NodeDataManager.h"
#include "../../../../Platform/HJNetworkComms/Interface/HJNetworkComms/NetworkService.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/CommonCommandHandler.h"
#include "../../../Common/Interface/SoftwareVersionReporter.h"
#include "../XCPAlarmManager.h"
#include "../XCPComponentManager.h"
#include "../XCPOutputManager.h"
#include "../XCPTimeServer.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "HJNetworkComms/NetworkService.h"
#include "HJNetworkComms/NetworkStack.h"
#include "AVX3Protocol/Protocol.h"
#include "HJProtocol/Protocol.h"
#include "ISO11783Protocol/Protocol.h"
#include "NMEA2000Protocol/Protocol.h"
#include "XCProtocol/Protocol.h"


using namespace HamJet::Protocols::ISO11783Protocol;
using HamJet::Protocols::ISO11783Protocol::Address;
using HamJet::Types::ISO11783Types::AcknowledgementType;


// Defines & Macros

// Types

// External Data & Functions

// Global data

// Constant Data

// Local Data

// Local Functions

// Class Implementation
void AVX3::CommandTask::RequestTrigger(const HamJet::Comms::ISO11783::PDU &pdu)
{
    _DEBUG_ASSERT_( pdu.PGN() == PGNumber::PGNRequest );

    // Decode the Request
    Request request = Request();
    if ( request.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
    {
        // Set-up some things that MIGHT be passed to handlers
        Address destinationAddress = pdu.DestinationAddress();
        Address sourceAddress = pdu.SourceAddress();
        uint32_t sourceNetwork = pdu.SourceNetwork();

        // Default to a "NACK"...
        AcknowledgementMessage ack = AcknowledgementMessage( AcknowledgementType::NACK, 0xFF, sourceAddress, request.RequestedPGN );
        // ... and we're going to send it unless someone tells us not to
        bool sendAck = true;

        if ( HamJet::Comms::Network::NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), HamJet::Protocols::BaseProtocol::ProtocolName::AVX3 ) )
        {
            switch (request.RequestedPGN)
            {
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSoftwareVersion:
                {
                    // Call all functions that will respond to the SoftwareVersion request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::SoftwareVersionReporter::HandleSoftwareVersionRequest(sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNCumulativeRegistrationUpdateData:
                {
                    // Call all functions that will respond to the CumulativeRegistrationUpdateData request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleCRUDRequest(sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRegistration:
                {
                    // Call all functions that will respond to the Registration request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleRegistrationRequest(sourceNetwork, sourceAddress, ack) && sendAck;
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
            case HamJet::Protocols::HJProtocol::PGNumber::PGNReformatNVFileSystem:
                {
                    // Call all functions that will respond to the ReformatNVFileSystem request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::CommonCommandHandler::HandleReformatNVFileSystemRequest(sourceNetwork, destinationAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNApplicationVersion:
                {
                    // Call all functions that will respond to the ApplicationVersion request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::SoftwareVersionReporter::HandleApplicationVersionRequest(sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersion:
                {
                    // Call all functions that will respond to the BootloaderVersion request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::SoftwareVersionReporter::HandleBootloaderVersionRequest(sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersion:
                {
                    // Call all functions that will respond to the PackageVersion request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::SoftwareVersionReporter::HandlePackageVersionRequest(sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNApplicationVersionExtended:
                {
                    // Call all functions that will respond to the ApplicationVersionExtended request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::SoftwareVersionReporter::HandleApplicationVersionExtendedRequest(sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersionExtended:
                {
                    // Call all functions that will respond to the BootloaderVersionExtended request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::SoftwareVersionReporter::HandleBootloaderVersionExtendedRequest(sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersionExtended:
                {
                    // Call all functions that will respond to the PackageVersionExtended request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::SoftwareVersionReporter::HandlePackageVersionExtendedRequest(sourceNetwork, sourceAddress, ack) && sendAck;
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
        if ( HamJet::Comms::Network::NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), HamJet::Protocols::BaseProtocol::ProtocolName::ISO11783 ) )
        {
            switch (request.RequestedPGN)
            {
            case HamJet::Protocols::ISO11783Protocol::PGNumber::PGNComponentIdentification:
                {
                    // Call all functions that will respond to the ComponentIdentification request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::XCPComponentManager::HandleComponentIdentificationRequest(sourceNetwork, sourceAddress, destinationAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::ISO11783Protocol::PGNumber::PGNSoftwareIdentification:
                {
                    // Call all functions that will respond to the SoftwareIdentification request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::XCPComponentManager::HandleSoftwareIdentificationRequest(sourceNetwork, sourceAddress, destinationAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::ISO11783Protocol::PGNumber::PGNTimeDate:
                {
                    // Call all functions that will respond to the TimeDate request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::XCPTimeServer::HandleTimeDateRequest(sourceNetwork, sourceAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAddressClaimed:
                {
                    // Call all functions that will respond to the AddressClaimed request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = HamJet::Comms::Network::NetworkService::HandleAddressClaimedRequest(sourceNetwork, destinationAddress, ack) && sendAck;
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
        if ( HamJet::Comms::Network::NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), HamJet::Protocols::BaseProtocol::ProtocolName::NMEA2000 ) )
        {
            switch (request.RequestedPGN)
            {
            case HamJet::Protocols::NMEA2000Protocol::PGNumber::PGNPGNList:
                {
                    // Call all functions that will respond to the PGNList request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::XCPComponentManager::HandlePGNListRequest(sourceNetwork, sourceAddress, destinationAddress, ack) && sendAck;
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
        if ( HamJet::Comms::Network::NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), HamJet::Protocols::BaseProtocol::ProtocolName::XC ) )
        {
            switch (request.RequestedPGN)
            {
            case HamJet::Protocols::XCProtocol::PGNumber::PGNAlarmText:
                {
                    // Call all functions that will respond to the AlarmText request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::XCPAlarmManager::HandleAlarmTextRequest(sourceNetwork, sourceAddress, destinationAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNAdvancedControlGPSDynamics:
                {
                    // Call all functions that will respond to the AdvancedControlGPSDynamics request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::XCPOutputManager::HandleAdvancedControlGPSDynamicsRequest(sourceNetwork, sourceAddress, destinationAddress, ack) && sendAck;
                    break;
                }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNAdvancedControlGPSPositionAndAccuracy:
                {
                    // Call all functions that will respond to the AdvancedControlGPSPositionAndAccuracy request
                    // If ONE of them says "Don't send the Ack" - that wins
                    sendAck = AVX3::XCPOutputManager::HandleAdvancedControlGPSPositionAndAccuracyRequest(sourceNetwork, sourceAddress, destinationAddress, ack) && sendAck;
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

