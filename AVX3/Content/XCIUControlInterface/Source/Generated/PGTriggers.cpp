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
///     -t ../../Platform/HJNetworkComms/Templates/PGTriggers.cpp.tmpl -o Source/Generated/PGTriggers.cpp Source/Generated/Attributes.xml
///

// Includes
#include "../../../../Platform/AVX3NodeDataStore/Interface/AVX3NodeDataStore/NodeDataManager.h"
#include "../../../../Platform/AVX3SystemAccess/AVX3SystemTracking/Interface/AVX3SystemTracking/NodeTracker.h"
#include "../../../../Platform/NMEA2000Comms/Interface/NMEA2000Comms/GroupFunctionManager.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/CommonCommandHandler.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/RemoteIndicationManager.h"
#include "../../../Common/Interface/TimeServer.h"
#include "../TransfluidSystemModelManager.h"
#include "../XCIUControlInterfaceSourceManager.h"
#include "../XCPAlarmManager.h"
#include "../XCPAssociatedInputManager.h"
#include "../XCPComponentManager.h"
#include "../XCPInputManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkStack.h"
#include "AVX3Protocol/PGN.h"
#include "HJProtocol/PGN.h"
#include "ISO11783Protocol/PGN.h"
#include "NMEA2000Protocol/PGN.h"
#include "TransfluidProtocol/PGN.h"
#include "XCProtocol/PGN.h"

using namespace HamJet::Comms::Network;
using namespace HamJet::Protocols;


// Defines & Macros

// Types

// External Data & Functions

// Global data

// Constant Data

// Local Data

// Local Functions

// Class Implementation

bool AVX3::CommandTask::PGTriggerHandles(const HamJet::Comms::ISO11783::PDU &pdu)
{
    uint32_t pgn = pdu.PGN();

    // Not all Protocols can peacefully co-exist on the same Port. So to avoid false positives here, we only check against the Protocols
    // we SHOULD be expecting...
    // This prevents a "YES" answer if (for example) we receive XC PGN 65123 - which we don't handle - yet we DO handle AVX3 PGN 65123.
    // These would get filtered out in the actual "PG Trigger" functions anyway, but good to catch them early and the extra processing is
    // considered insignificant.
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::AVX3 ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemCredentials:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLocalUnitIdentity:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAreaIllumination:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearJetFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearPropulsionLineOutput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainOutput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNExternalHybridOutput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteAvailabilityIndication:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNotification:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetOilStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSupplyStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotInput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlsSetpointStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNGPSStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNorthEastVelocity:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselVelocityFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNGeographicCoordinates:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlInput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNIndicatedNotification:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemErrorPage:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNEnergyStorageSystemStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineErrorPage:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeRecord:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNMemberMap:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNCumulativeRegistrationUpdateData:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRegistration:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeFaults:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNExtendedNodeFaults:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLocalPropulsionDemand:
                return true;
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::HJ ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::HJProtocol::PGNumber::PGNBootMessage:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNHWVCommandBlock:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNHWVCommand:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNLabel:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersionExtended:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNApplicationVersionExtended:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersionExtended:
                return true;
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::ISO11783 ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAcknowledgementMessage:
            case HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAddressClaimed:
                return true;
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::NMEA2000 ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::NMEA2000Protocol::PGNumber::PGNAcknowledgeGroupFunction:
                return true;
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::Transfluid ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControl:
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControlRequestTF:
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControlRequestHJ:
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNControlFeedbackPort:
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNControlFeedbackStarboard:
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNThrottleAttenuationPort:
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNThrottleAttenuationStarboard:
                return true;
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::XC ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::XCProtocol::PGNumber::PGNAlarmAcknowledge:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricAndHybridButtonInput:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNOperatorPositionButtonInput:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNSubSystemReset:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNVesselThrustDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNWaterjetSteeringDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNWaterjetReverseDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNEngineDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNTransmissionDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNTransferDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNAdvancedControlDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNIdleRPMDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNVesselHeadingAndVelocityDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNVesselHeadingAndSurgeThrustDemand:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNVesselYawThrustAndVelocityDemand:
                return true;
            default:
                break;
        }
    }

    return false;
}

void AVX3::CommandTask::PGTrigger(const HamJet::Comms::ISO11783::PDU &pdu)
{
    uint32_t pgn = pdu.PGN();
    ISO11783Protocol::Address sourceAddress = pdu.SourceAddress();
    uint32_t sourceNetwork = pdu.SourceNetwork();

    bool handled = false;
    // Not all Protocols can peacefully co-exist on the same Port. We MUST NOT misinterpret the PGN here - so we only check against the Protocols
    // we SHOULD be expecting...
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::AVX3 ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat:
            {
                // Decode PDU into Heartbeat
                HamJet::Protocols::AVX3Protocol::Heartbeat parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::MembershipManager::HandleHeartbeatMessage(parameterGroup, sourceAddress, sourceNetwork);
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleHeartbeat(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus:
            {
                // Decode PDU into LeadershipStatus
                HamJet::Protocols::AVX3Protocol::LeadershipStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::MembershipManager::HandleLeadershipStatusMessage(parameterGroup, sourceAddress, sourceNetwork);
                    AVX3::XCIUControlInterfaceSourceManager::HandleLeadershipStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleLeadershipStatus(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemCredentials:
            {
                // Decode PDU into SystemCredentials
                HamJet::Protocols::AVX3Protocol::SystemCredentials parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::MembershipManager::HandleSystemCredentialsMessage(parameterGroup, sourceAddress, sourceNetwork);
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleSystemCredentials(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLocalUnitIdentity:
            {
                // Decode PDU into LocalUnitIdentity
                HamJet::Protocols::AVX3Protocol::LocalUnitIdentity parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::MembershipManager::HandleLocalUnitIdentityMessage(parameterGroup, sourceAddress, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAreaIllumination:
            {
                // Decode PDU into AreaIllumination
                HamJet::Protocols::AVX3Protocol::AreaIllumination parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::RemoteIndicationManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearJetFeedback:
            {
                // Decode PDU into LinearJetFeedback
                HamJet::Protocols::AVX3Protocol::LinearJetFeedback parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleJetFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleJetFeedback(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback:
            {
                // Decode PDU into PropulsionControlFeedback
                HamJet::Protocols::AVX3Protocol::PropulsionControlFeedback parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandlePropulsionControlFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback:
            {
                // Decode PDU into PropulsionVectorControlFeedback
                HamJet::Protocols::AVX3Protocol::PropulsionVectorControlFeedback parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandlePropulsionVectorControlFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback:
            {
                // Decode PDU into PropulsionIndicationFeedback
                HamJet::Protocols::AVX3Protocol::PropulsionIndicationFeedback parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandlePropulsionIndicationFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearPropulsionLineOutput:
            {
                // Decode PDU into LinearPropulsionLineOutput
                HamJet::Protocols::AVX3Protocol::LinearPropulsionLineOutput parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandlePropulsionLineOutputMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainOutput:
            {
                // Decode PDU into PowertrainOutput
                HamJet::Protocols::AVX3Protocol::PowertrainOutput parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNExternalHybridOutput:
            {
                // Decode PDU into ExternalHybridOutput
                HamJet::Protocols::AVX3Protocol::ExternalHybridOutput parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleExternalHybridOutputMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync:
            {
                // Decode PDU into ControlSync
                HamJet::Protocols::AVX3Protocol::ControlSync parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleControlSyncMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteAvailabilityIndication:
            {
                // Decode PDU into RemoteAvailabilityIndication
                HamJet::Protocols::AVX3Protocol::RemoteAvailabilityIndication parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleRemoteAvailabilityIndicationMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNotification:
            {
                // Decode PDU into Notification
                HamJet::Protocols::AVX3Protocol::Notification parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleNotificationMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus:
            {
                // Decode PDU into PropulsionLineStatus
                HamJet::Protocols::AVX3Protocol::PropulsionLineStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandlePropulsionLineStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                    HamJet::SystemAccess::AVX3::NodeTracker::HandlePropulsionLineStatus(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetOilStatus:
            {
                // Decode PDU into JetOilStatus
                HamJet::Protocols::AVX3Protocol::JetOilStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleJetOilStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSupplyStatus:
            {
                // Decode PDU into SupplyStatus
                HamJet::Protocols::AVX3Protocol::SupplyStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleSupplyStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotInput:
            {
                // Decode PDU into AutopilotInput
                HamJet::Protocols::AVX3Protocol::AutopilotInput parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleAutopilotInputMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAutopilotFeedback:
            {
                // Decode PDU into AutopilotFeedback
                HamJet::Protocols::AVX3Protocol::AutopilotFeedback parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleAutopilotFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdvancedControlsSetpointStatus:
            {
                // Decode PDU into AdvancedControlsSetpointStatus
                HamJet::Protocols::AVX3Protocol::AdvancedControlsSetpointStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleAdvancedControlsSetpointStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNGPSStatus:
            {
                // Decode PDU into GPSStatus
                HamJet::Protocols::AVX3Protocol::GPSStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleGPSStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNorthEastVelocity:
            {
                // Decode PDU into NorthEastVelocity
                HamJet::Protocols::AVX3Protocol::NorthEastVelocity parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleNorthEastVelocityMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNVesselVelocityFeedback:
            {
                // Decode PDU into VesselVelocityFeedback
                HamJet::Protocols::AVX3Protocol::VesselVelocityFeedback parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleVesselVelocityFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNGeographicCoordinates:
            {
                // Decode PDU into GeographicCoordinates
                HamJet::Protocols::AVX3Protocol::GeographicCoordinates parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleGeographicCoordinatesMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlInput:
            {
                // Decode PDU into ControlInput
                HamJet::Protocols::AVX3Protocol::ControlInput parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleControlInputMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNIndicatedNotification:
            {
                // Decode PDU into IndicatedNotification
                HamJet::Protocols::AVX3Protocol::IndicatedNotification parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleIndicatedNotificationMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemErrorPage:
            {
                // Decode PDU into ElectricalSystemErrorPage
                HamJet::Protocols::AVX3Protocol::ElectricalSystemErrorPage parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleElectricalSystemErrorPageMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNEnergyStorageSystemStatus:
            {
                // Decode PDU into EnergyStorageSystemStatus
                HamJet::Protocols::AVX3Protocol::EnergyStorageSystemStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandleEnergyStorageSystemStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineErrorPage:
            {
                // Decode PDU into PropulsionLineErrorPage
                HamJet::Protocols::AVX3Protocol::PropulsionLineErrorPage parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCIUControlInterfaceSourceManager::HandlePropulsionLineErrorPageMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeRecord:
            {
                // Decode PDU into NodeRecord
                HamJet::Protocols::AVX3Protocol::NodeRecord parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleNodeRecordMessage(parameterGroup, pdu, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNMemberMap:
            {
                // Decode PDU into MemberMap
                HamJet::Protocols::AVX3Protocol::MemberMap parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleMemberMapMessage(parameterGroup, pdu, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNCumulativeRegistrationUpdateData:
            {
                // Decode PDU into CumulativeRegistrationUpdateData
                HamJet::Protocols::AVX3Protocol::CumulativeRegistrationUpdateData parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleCRUDMessage(parameterGroup, pdu, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRegistration:
            {
                // Decode PDU into Registration
                HamJet::Protocols::AVX3Protocol::Registration parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleRegistrationMessage(parameterGroup, pdu, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeFaults:
            {
                // Decode PDU into NodeFaults
                HamJet::Protocols::AVX3Protocol::NodeFaults parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleNodeFaults(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNExtendedNodeFaults:
            {
                // Decode PDU into ExtendedNodeFaults
                HamJet::Protocols::AVX3Protocol::ExtendedNodeFaults parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleNodeFaults(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLocalPropulsionDemand:
            {
                // Decode PDU into LocalPropulsionDemand
                HamJet::Protocols::AVX3Protocol::LocalPropulsionDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleLocalPropulsionDemand(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::HJ ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::HJProtocol::PGNumber::PGNBootMessage:
            {
                // Decode PDU into BootMessage
                HamJet::Protocols::HJProtocol::BootMessage parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::CommonCommandHandler::HandleBootMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNHWVCommandBlock:
            {
                // Decode PDU into HWVCommandBlock
                HamJet::Protocols::HJProtocol::HWVCommandBlock parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::CommonCommandHandler::HandleHWVCommandBlock(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNHWVCommand:
            {
                // Decode PDU into HWVCommand
                HamJet::Protocols::HJProtocol::HWVCommand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::CommonCommandHandler::HandleHWVCommand(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNLabel:
            {
                // Decode PDU into Label
                HamJet::Protocols::HJProtocol::Label parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPComponentManager::HandleMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersionExtended:
            {
                // Decode PDU into PackageVersionExtended
                HamJet::Protocols::HJProtocol::PackageVersionExtended parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPComponentManager::HandleMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNApplicationVersionExtended:
            {
                // Decode PDU into ApplicationVersionExtended
                HamJet::Protocols::HJProtocol::ApplicationVersionExtended parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPComponentManager::HandleMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersionExtended:
            {
                // Decode PDU into BootloaderVersionExtended
                HamJet::Protocols::HJProtocol::BootloaderVersionExtended parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPComponentManager::HandleMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::ISO11783 ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAcknowledgementMessage:
            {
                // Decode PDU into AcknowledgementMessage
                HamJet::Protocols::ISO11783Protocol::AcknowledgementMessage parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::Comms::NMEA2000::GroupFunctionManager::HandleAcknowledge(parameterGroup, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::ISO11783Protocol::PGNumber::PGNAddressClaimed:
            {
                // Decode PDU into AddressClaimed
                HamJet::Protocols::ISO11783Protocol::AddressClaimed parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleAddressClaimed(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::NMEA2000 ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::NMEA2000Protocol::PGNumber::PGNAcknowledgeGroupFunction:
            {
                // Decode PDU into AcknowledgeGroupFunction
                HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::Comms::NMEA2000::GroupFunctionManager::HandleAcknowledge(parameterGroup, sourceAddress);
                }
                handled = true;
                break;
            }
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::Transfluid ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControl:
            {
                // Decode PDU into DrivetrainControl
                HamJet::Protocols::TransfluidProtocol::DrivetrainControl parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::TransfluidSystemModelManager::HandleMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControlRequestTF:
            {
                // Decode PDU into DrivetrainControlRequestTF
                HamJet::Protocols::TransfluidProtocol::DrivetrainControlRequestTF parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::TransfluidSystemModelManager::HandleMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNDrivetrainControlRequestHJ:
            {
                // Decode PDU into DrivetrainControlRequestHJ
                HamJet::Protocols::TransfluidProtocol::DrivetrainControlRequestHJ parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::TransfluidSystemModelManager::HandleMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNControlFeedbackPort:
            {
                // Decode PDU into ControlFeedbackPort
                HamJet::Protocols::TransfluidProtocol::ControlFeedbackPort parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::TransfluidSystemModelManager::HandleMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNControlFeedbackStarboard:
            {
                // Decode PDU into ControlFeedbackStarboard
                HamJet::Protocols::TransfluidProtocol::ControlFeedbackStarboard parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::TransfluidSystemModelManager::HandleMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNThrottleAttenuationPort:
            {
                // Decode PDU into ThrottleAttenuationPort
                HamJet::Protocols::TransfluidProtocol::ThrottleAttenuationPort parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::TransfluidSystemModelManager::HandleMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::TransfluidProtocol::PGNumber::PGNThrottleAttenuationStarboard:
            {
                // Decode PDU into ThrottleAttenuationStarboard
                HamJet::Protocols::TransfluidProtocol::ThrottleAttenuationStarboard parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::TransfluidSystemModelManager::HandleMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            default:
                break;
        }
    }
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::XC ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::XCProtocol::PGNumber::PGNAlarmAcknowledge:
            {
                // Decode PDU into AlarmAcknowledge
                HamJet::Protocols::XCProtocol::AlarmAcknowledge parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPAlarmManager::HandleAlarmAcknowledgeMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricAndHybridButtonInput:
            {
                // Decode PDU into ElectricAndHybridButtonInput
                HamJet::Protocols::XCProtocol::ElectricAndHybridButtonInput parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPAssociatedInputManager::HandleElectricAndHybridButtonInput(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNOperatorPositionButtonInput:
            {
                // Decode PDU into OperatorPositionButtonInput
                HamJet::Protocols::XCProtocol::OperatorPositionButtonInput parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPAssociatedInputManager::HandleOperatorPositionButtonInput(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNSubSystemReset:
            {
                // Decode PDU into SubSystemReset
                HamJet::Protocols::XCProtocol::SubSystemReset parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPAssociatedInputManager::HandleSubSystemReset(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNVesselThrustDemand:
            {
                // Decode PDU into VesselThrustDemand
                HamJet::Protocols::XCProtocol::VesselThrustDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleVesselThrustDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNWaterjetSteeringDemand:
            {
                // Decode PDU into WaterjetSteeringDemand
                HamJet::Protocols::XCProtocol::WaterjetSteeringDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleSteeringDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNWaterjetReverseDemand:
            {
                // Decode PDU into WaterjetReverseDemand
                HamJet::Protocols::XCProtocol::WaterjetReverseDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleReverseDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNEngineDemand:
            {
                // Decode PDU into EngineDemand
                HamJet::Protocols::XCProtocol::EngineDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleEngineDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNTransmissionDemand:
            {
                // Decode PDU into TransmissionDemand
                HamJet::Protocols::XCProtocol::TransmissionDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleTransmissionDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNTransferDemand:
            {
                // Decode PDU into TransferDemand
                HamJet::Protocols::XCProtocol::TransferDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleTransferDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNAdvancedControlDemand:
            {
                // Decode PDU into AdvancedControlDemand
                HamJet::Protocols::XCProtocol::AdvancedControlDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleAdvancedControlsDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNIdleRPMDemand:
            {
                // Decode PDU into IdleRPMDemand
                HamJet::Protocols::XCProtocol::IdleRPMDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleIdleRPMDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNVesselHeadingAndVelocityDemand:
            {
                // Decode PDU into VesselHeadingAndVelocityDemand
                HamJet::Protocols::XCProtocol::VesselHeadingAndVelocityDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleVesselHeadingAndVelocityDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNVesselHeadingAndSurgeThrustDemand:
            {
                // Decode PDU into VesselHeadingAndSurgeThrustDemand
                HamJet::Protocols::XCProtocol::VesselHeadingAndSurgeThrustDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleVesselHeadingAndSurgeThrustDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNVesselYawThrustAndVelocityDemand:
            {
                // Decode PDU into VesselYawThrustAndVelocityDemand
                HamJet::Protocols::XCProtocol::VesselYawThrustAndVelocityDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPInputManager::HandleVesselYawThrustAndVelocityDemand(parameterGroup, sourceNetwork);
                }
                handled = true;
                break;
            }
            default:
                break;
        }
    }

    if ( !handled )
    {
        AVX3::CommandTask::HandleUnknownPG(pdu);
    }

}

bool AVX3::MainTask::PGTriggerHandles(const HamJet::Comms::ISO11783::PDU &pdu)
{
    uint32_t pgn = pdu.PGN();

    // Not all Protocols can peacefully co-exist on the same Port. So to avoid false positives here, we only check against the Protocols
    // we SHOULD be expecting...
    // This prevents a "YES" answer if (for example) we receive XC PGN 65123 - which we don't handle - yet we DO handle AVX3 PGN 65123.
    // These would get filtered out in the actual "PG Trigger" functions anyway, but good to catch them early and the extra processing is
    // considered insignificant.
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::AVX3 ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemTime:
                return true;
            default:
                break;
        }
    }

    return false;
}

void AVX3::MainTask::PGTrigger(const HamJet::Comms::ISO11783::PDU &pdu)
{
    uint32_t pgn = pdu.PGN();
    ISO11783Protocol::Address sourceAddress = pdu.SourceAddress();
    uint32_t sourceNetwork = pdu.SourceNetwork();

    bool handled = false;
    // Not all Protocols can peacefully co-exist on the same Port. We MUST NOT misinterpret the PGN here - so we only check against the Protocols
    // we SHOULD be expecting...
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::AVX3 ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemTime:
            {
                // Decode PDU into SystemTime
                HamJet::Protocols::AVX3Protocol::SystemTime parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::TimeServer::HandleSystemTime(parameterGroup, sourceAddress, sourceNetwork);
                }
                handled = true;
                break;
            }
            default:
                break;
        }
    }

    if ( !handled )
    {
        AVX3::MainTask::HandleUnknownPG(pdu);
    }

}

