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
#include "../../../Common/Interface/Leadership.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/Measurements.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/PropulsionLineIndicationManager.h"
#include "../../../Common/Interface/RemoteIndicationManager.h"
#include "../ESIUAddressManager.h"
#include "../ESIUControlInterfaceSourceManager.h"
#include "../InTechCCLModelManager.h"
#include "../XCPElectricalSystemModelManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkStack.h"
#include "AVX3Protocol/PGN.h"
#include "HJProtocol/PGN.h"
#include "ISO11783Protocol/PGN.h"
#include "InTechCCLProtocol/PGN.h"
#include "NMEA2000Protocol/PGN.h"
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
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlResponse:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricMachineOutput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNHybridModeLimits:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainLimits:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNControlSync:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlSync:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemErrorPage:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteElectricalSystemDemand:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemOperation:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNMeasurementsStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemCredentials:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLocalUnitIdentity:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAreaIllumination:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeRecord:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNMemberMap:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNCumulativeRegistrationUpdateData:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRegistration:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNNodeFaults:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNExtendedNodeFaults:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearJetFeedback:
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
            case HamJet::Protocols::HJProtocol::PGNumber::PGNNVFile:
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
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::InTechCCL ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_SafePlugStates:
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_ChargingState:
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_EVSEChargingValues_1:
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_EVSEChargingValues_2:
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_Temperature:
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_Shutdown:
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
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::XC ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::XCProtocol::PGNumber::PGNDCLinkStatus:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNHighVoltagePowerSystemStatus:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNBatterySystemStatus:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricMachineFeedback:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricMachineFeedbackFlagBased:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricPropulsionFaults:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricalSystemFaults:
            case HamJet::Protocols::XCProtocol::PGNumber::PGNEnergyStorageSystemStatus:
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
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlResponse:
            {
                // Decode PDU into PropulsionControlResponse
                HamJet::Protocols::AVX3Protocol::PropulsionControlResponse parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUControlInterfaceSourceManager::HandlePropulsionControlResponseMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricMachineOutput:
            {
                // Decode PDU into ElectricMachineOutput
                HamJet::Protocols::AVX3Protocol::ElectricMachineOutput parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUControlInterfaceSourceManager::HandleElectricMachineOutputMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNHybridModeLimits:
            {
                // Decode PDU into HybridModeLimits
                HamJet::Protocols::AVX3Protocol::HybridModeLimits parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUControlInterfaceSourceManager::HandleHybridModeLimits(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainLimits:
            {
                // Decode PDU into PowertrainLimits
                HamJet::Protocols::AVX3Protocol::PowertrainLimits parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUControlInterfaceSourceManager::HandlePowertrainLimits(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::ESIUControlInterfaceSourceManager::HandleControlSyncMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlSync:
            {
                // Decode PDU into PropulsionControlSync
                HamJet::Protocols::AVX3Protocol::PropulsionControlSync parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUControlInterfaceSourceManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::ESIUControlInterfaceSourceManager::HandleLeadershipStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                    AVX3::Leadership::HandleLeadershipStatus(parameterGroup, sourceAddress, sourceNetwork);
                    AVX3::MembershipManager::HandleLeadershipStatusMessage(parameterGroup, sourceAddress, sourceNetwork);
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleLeadershipStatus(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::ESIUControlInterfaceSourceManager::HandleElectricalSystemErrorPageMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNRemoteElectricalSystemDemand:
            {
                // Decode PDU into RemoteElectricalSystemDemand
                HamJet::Protocols::AVX3Protocol::RemoteElectricalSystemDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUControlInterfaceSourceManager::HandleRemoteElectricalSystemDemand(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricalSystemOperation:
            {
                // Decode PDU into ElectricalSystemOperation
                HamJet::Protocols::AVX3Protocol::ElectricalSystemOperation parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUControlInterfaceSourceManager::HandleElectricalSystemOperation(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::ESIUControlInterfaceSourceManager::HandlePropulsionControlFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::ESIUControlInterfaceSourceManager::HandlePropulsionVectorControlFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::ESIUControlInterfaceSourceManager::HandlePropulsionLineStatus(parameterGroup, sourceNetwork, sourceAddress);
                    AVX3::PropulsionLineIndicationManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
                    HamJet::SystemAccess::AVX3::NodeTracker::HandlePropulsionLineStatus(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::ESIUControlInterfaceSourceManager::HandlePropulsionIndicationFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNMeasurementsStatus:
            {
                // Decode PDU into MeasurementsStatus
                HamJet::Protocols::AVX3Protocol::MeasurementsStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::Measurements::HandleMessage(parameterGroup, sourceAddress, sourceNetwork);
                }
                handled = true;
                break;
            }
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
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearJetFeedback:
            {
                // Decode PDU into LinearJetFeedback
                HamJet::Protocols::AVX3Protocol::LinearJetFeedback parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    HamJet::SystemAccess::AVX3::NodeTracker::HandleJetFeedback(parameterGroup, sourceNetwork, sourceAddress);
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
            case HamJet::Protocols::HJProtocol::PGNumber::PGNNVFile:
            {
                // Decode PDU into NVFile
                HamJet::Protocols::HJProtocol::NVFile parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::Measurements::HandleNVFileMessage(parameterGroup, sourceAddress, sourceNetwork);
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
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::InTechCCL ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_SafePlugStates:
            {
                // Decode PDU into CCL_SafePlugStates
                HamJet::Protocols::InTechCCLProtocol::CCL_SafePlugStates parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::InTechCCLModelManager::HandleParameterGroup(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_ChargingState:
            {
                // Decode PDU into CCL_ChargingState
                HamJet::Protocols::InTechCCLProtocol::CCL_ChargingState parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::InTechCCLModelManager::HandleParameterGroup(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_EVSEChargingValues_1:
            {
                // Decode PDU into CCL_EVSEChargingValues_1
                HamJet::Protocols::InTechCCLProtocol::CCL_EVSEChargingValues_1 parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::InTechCCLModelManager::HandleParameterGroup(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_EVSEChargingValues_2:
            {
                // Decode PDU into CCL_EVSEChargingValues_2
                HamJet::Protocols::InTechCCLProtocol::CCL_EVSEChargingValues_2 parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::InTechCCLModelManager::HandleParameterGroup(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_Temperature:
            {
                // Decode PDU into CCL_Temperature
                HamJet::Protocols::InTechCCLProtocol::CCL_Temperature parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::InTechCCLModelManager::HandleParameterGroup(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::InTechCCLProtocol::PGNumber::PGNCCL_Shutdown:
            {
                // Decode PDU into CCL_Shutdown
                HamJet::Protocols::InTechCCLProtocol::CCL_Shutdown parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::InTechCCLModelManager::HandleParameterGroup(parameterGroup, sourceNetwork, sourceAddress);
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
    if ( NetworkStack::ProtocolIsSupported( pdu.SourceNetwork(), BaseProtocol::ProtocolName::XC ) )
    {
        switch ( pgn )
        {
            case HamJet::Protocols::XCProtocol::PGNumber::PGNDCLinkStatus:
            {
                // Decode PDU into DCLinkStatus
                HamJet::Protocols::XCProtocol::DCLinkStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUAddressManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNHighVoltagePowerSystemStatus:
            {
                // Decode PDU into HighVoltagePowerSystemStatus
                HamJet::Protocols::XCProtocol::HighVoltagePowerSystemStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUAddressManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNBatterySystemStatus:
            {
                // Decode PDU into BatterySystemStatus
                HamJet::Protocols::XCProtocol::BatterySystemStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::ESIUAddressManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricMachineFeedback:
            {
                // Decode PDU into ElectricMachineFeedback
                HamJet::Protocols::XCProtocol::ElectricMachineFeedback parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPElectricalSystemModelManager::HandleElectricMachineFeedback(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricMachineFeedbackFlagBased:
            {
                // Decode PDU into ElectricMachineFeedbackFlagBased
                HamJet::Protocols::XCProtocol::ElectricMachineFeedbackFlagBased parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPElectricalSystemModelManager::HandleElectricMachineFeedbackFlagBased(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricPropulsionFaults:
            {
                // Decode PDU into ElectricPropulsionFaults
                HamJet::Protocols::XCProtocol::ElectricPropulsionFaults parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPElectricalSystemModelManager::HandleElectricPropulsionFaults(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNElectricalSystemFaults:
            {
                // Decode PDU into ElectricalSystemFaults
                HamJet::Protocols::XCProtocol::ElectricalSystemFaults parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPElectricalSystemModelManager::HandleElectricalSystemFaults(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::XCProtocol::PGNumber::PGNEnergyStorageSystemStatus:
            {
                // Decode PDU into EnergyStorageSystemStatus
                HamJet::Protocols::XCProtocol::EnergyStorageSystemStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::XCPElectricalSystemModelManager::HandleEnergyStorageSystemStatus(parameterGroup, sourceNetwork, sourceAddress);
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
    return false;
}

void AVX3::MainTask::PGTrigger(const HamJet::Comms::ISO11783::PDU &pdu)
{

    bool handled = false;
    // Not all Protocols can peacefully co-exist on the same Port. We MUST NOT misinterpret the PGN here - so we only check against the Protocols
    // we SHOULD be expecting...

    if ( !handled )
    {
        AVX3::MainTask::HandleUnknownPG(pdu);
    }

}

