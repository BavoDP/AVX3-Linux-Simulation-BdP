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
#include "../../../Common/Interface/AdjustmentsBackup.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/CommonCommandHandler.h"
#include "../../../Common/Interface/DiagnosticsMonitor.h"
#include "../../../Common/Interface/JetSetupController.h"
#include "../../../Common/Interface/LampTester.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/PropulsionLineIndicationManager.h"
#include "../LCULocalControlSourceManager.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "ISO11783Protocol/ProtocolDefinitions.h"
#include "HJNetworkComms/NetworkStack.h"
#include "AVX3Protocol/PGN.h"
#include "HJProtocol/PGN.h"
#include "ISO11783Protocol/PGN.h"
#include "NMEA2000Protocol/PGN.h"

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
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentItem:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecordPage:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecord:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecordStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSoftwareVersion:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetup:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetupAxisMeasurements:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTestIndication:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionControlFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionVectorControlFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLinearPropulsionLineOutput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPowertrainOutput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionLineErrorPage:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupErrorPage:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNPropulsionIndicationFeedback:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSupplyStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetOilStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupPropulsionDemand:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNElectricMachineOutput:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNFFSStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNHeartbeat:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSystemCredentials:
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLocalUnitIdentity:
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
            case HamJet::Protocols::HJProtocol::PGNumber::PGNValueDiagnostic:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNLevelDiagnostic:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNLabel:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersion:
            case HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersion:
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
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentItem:
            {
                // Decode PDU into AdjustmentItem
                HamJet::Protocols::AVX3Protocol::AdjustmentItem parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::AdjustmentsBackup::HandleAdjustmentItem(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecordPage:
            {
                // Decode PDU into AdjustmentsRecordPage
                HamJet::Protocols::AVX3Protocol::AdjustmentsRecordPage parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::AdjustmentsBackup::HandleAdjustmentsRecordPage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecord:
            {
                // Decode PDU into AdjustmentsRecord
                HamJet::Protocols::AVX3Protocol::AdjustmentsRecord parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::AdjustmentsBackup::HandleAdjustmentsRecord(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNAdjustmentsRecordStatus:
            {
                // Decode PDU into AdjustmentsRecordStatus
                HamJet::Protocols::AVX3Protocol::AdjustmentsRecordStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::AdjustmentsBackup::HandleAdjustmentsRecordStatus(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNSoftwareVersion:
            {
                // Decode PDU into SoftwareVersion
                HamJet::Protocols::AVX3Protocol::SoftwareVersion parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::DiagnosticsMonitor::HandleSoftwareVersionMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetup:
            {
                // Decode PDU into JetSetup
                HamJet::Protocols::AVX3Protocol::JetSetup parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::JetSetupController::HandleJetSetupMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNJetSetupAxisMeasurements:
            {
                // Decode PDU into JetSetupAxisMeasurements
                HamJet::Protocols::AVX3Protocol::JetSetupAxisMeasurements parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::JetSetupController::HandleJetSetupAxisMeasurements(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLampTestIndication:
            {
                // Decode PDU into LampTestIndication
                HamJet::Protocols::AVX3Protocol::LampTestIndication parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::LampTester::HandleLampTestIndicationMessage(parameterGroup);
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
                    AVX3::LCULocalControlSourceManager::HandlePropulsionLineStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                    AVX3::PropulsionLineIndicationManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
                    HamJet::SystemAccess::AVX3::NodeTracker::HandlePropulsionLineStatus(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandlePropulsionControlFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandlePropulsionVectorControlFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandlePropulsionLineOutputMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandleMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandlePropulsionLineErrorPageMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupErrorPage:
            {
                // Decode PDU into BackupErrorPage
                HamJet::Protocols::AVX3Protocol::BackupErrorPage parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::LCULocalControlSourceManager::HandleBackupErrorPageMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandlePropulsionIndicationFeedbackMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandleSupplyStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandleJetOilStatusMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNBackupPropulsionDemand:
            {
                // Decode PDU into BackupPropulsionDemand
                HamJet::Protocols::AVX3Protocol::BackupPropulsionDemand parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::LCULocalControlSourceManager::HandleBackupPropulsionDemandMessage(parameterGroup, sourceNetwork, sourceAddress);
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
                    AVX3::LCULocalControlSourceManager::HandleElectricMachineOutputMessage(parameterGroup, sourceNetwork, sourceAddress);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNFFSStatus:
            {
                // Decode PDU into FFSStatus
                HamJet::Protocols::AVX3Protocol::FFSStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::LCULocalControlSourceManager::Handle(parameterGroup, sourceNetwork, sourceAddress);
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
            case HamJet::Protocols::AVX3Protocol::PGNumber::PGNLeadershipStatus:
            {
                // Decode PDU into LeadershipStatus
                HamJet::Protocols::AVX3Protocol::LeadershipStatus parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::MembershipManager::HandleLeadershipStatusMessage(parameterGroup, sourceAddress, sourceNetwork);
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
            case HamJet::Protocols::HJProtocol::PGNumber::PGNValueDiagnostic:
            {
                // Decode PDU into ValueDiagnostic
                HamJet::Protocols::HJProtocol::ValueDiagnostic parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::DiagnosticsMonitor::HandleValueDiagnosticMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNLevelDiagnostic:
            {
                // Decode PDU into LevelDiagnostic
                HamJet::Protocols::HJProtocol::LevelDiagnostic parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::DiagnosticsMonitor::HandleLevelDiagnosticMessage(parameterGroup);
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
                    AVX3::DiagnosticsMonitor::HandleLabelMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNBootloaderVersion:
            {
                // Decode PDU into BootloaderVersion
                HamJet::Protocols::HJProtocol::BootloaderVersion parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::DiagnosticsMonitor::HandleBootloaderVersionMessage(parameterGroup);
                }
                handled = true;
                break;
            }
            case HamJet::Protocols::HJProtocol::PGNumber::PGNPackageVersion:
            {
                // Decode PDU into PackageVersion
                HamJet::Protocols::HJProtocol::PackageVersion parameterGroup;
                // Only pass the PG to Handlers if we can successfully unpack it (meaning it is a supported Size)
                if ( parameterGroup.UnpackFromBytes( pdu.EncodedParameterGroup(), pdu.EncodedParameterGroupLength() ) )
                {
                    AVX3::DiagnosticsMonitor::HandlePackageVersionMessage(parameterGroup);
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

