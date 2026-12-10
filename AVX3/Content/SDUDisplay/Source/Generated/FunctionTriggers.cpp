///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/AttributeBasedCodeGen/Source/TriggerGen.py
/// XML Model:
///     BuildTools/CodeGen/AttributeBasedCodeGen/Source/AttributeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/AttributeBasedCodeGen/Templates/FunctionTriggers.cpp.tmpl -o Source/Generated/FunctionTriggers.cpp Source/Generated/Attributes.xml
///
/// $generated
///

// Includes
// Trigger includes
#include "../../../../Platform/AVX3NodeDataStore/Interface/AVX3NodeDataStore/NodeDataManager.h"
#include "../../../../Platform/AVX3SystemAccess/AVX3SystemTracking/Interface/AVX3SystemTracking/NodeTracker.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/AdvancedController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/BackupControlSet.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/FireFightingControlSet.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/NavigationControlSet.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/OperatorHMI.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/RemoteControlSet.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/SharedGearboxInput.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/StandardControlSet.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/TargetedControlSet.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/ThreeAxisControlSet.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Area/UserHMI.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/AssociatedAlarmAckOrSilenceHMI.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/Autopilot.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/AutopilotController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/DisplayController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/ElectricalSystemController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/ElectricalSystemErrorController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystem.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/ExternalInterfaces/EnergyStorageSystem.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/ExternalInterfaces/SupportInterface.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/NotificationIndicator.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/BackupDemandController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/DirectPropulsionController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/ElectricMachineInterface.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/Engine.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/ExternalHybridControlInterface.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/FFSController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/Gearbox.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/IOExpander.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/JetReverse.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/JetSteering.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/LocalDemandController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/PropulsionErrorController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/PropulsionLine.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/PropulsionLine/PropulsionOutputController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/RemoteController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/RemoteDemandController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/RemoteErrorController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/RemoteNotificationController.h"
#include "../../../../Platform/AVX3SystemModel/Interface/AVX3SystemModel/Layout/VesselIOExpander.h"
#include "../../../../Platform/HJFileSystem/Interface/HJFileSystem/Extensions/NVFileSystem.h"
#include "../../../../Platform/HJFileSystem/Interface/HJFileSystem/FileSystemManager.h"
#include "../../../../Platform/HJNetworkComms/Interface/HJNetworkComms/NetworkService.h"
#include "../../../../Platform/HJNetworkComms/Interface/HJNetworkComms/NetworkStack.h"
#include "../../../../Platform/ISO11783Comms/Interface/ISO11783Comms/AddressClaimSTM.h"
#include "../../../../Platform/NMEA2000Comms/Interface/NMEA2000Comms/GroupFunction.h"
#include "../../../Common/Interface/Adjustments.h"
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/LeadershipManager.h"
#include "../../../Common/Interface/LeadershipSTM.h"
#include "../../../Common/Interface/Membership.h"
#include "../../../Common/Interface/Node.h"
#include "../../../Common/Interface/NotificationScheduler.h"
#include "../../../Common/Interface/OperatingConditionSTM.h"
#include "../../../Common/Interface/SystemFaultTracker.h"
#include "../../../Common/Interface/SystemMembership.h"
#include "../../../Common/Interface/SystemModelManager.h"
#include "../../../Common/Interface/TimeServer.h"
#include "../DisplayButtonManager.h"
#include "../DisplayNotificationManager.h"
#include "../GUI/MainArea/MainAreaManager.h"
#include "../GUI/MainArea/MainAreaSTM.h"
#include "../GUI/MainArea/MenuScreens/JetSetupProcedureListScreen.h"
#include "../GUI/MainArea/MenuScreens/JetSetupScreen.h"
#include "../GUI/MainArea/MenuScreens/WifiSettingsScreen.h"
#include "../NTUCANTerminationController.h"
#include "../SDUDisplayInControlTracker.h"
#include "../SDUDisplayParameters.h"

// Handler includes
#include "../../../../Platform/AVX3NodeDataStore/Interface/AVX3NodeDataStore/NodeDataManager.h"
#include "../../../../Platform/AVX3SystemAccess/AVX3SystemTracking/Interface/AVX3SystemTracking/NodeTracker.h"
#include "../../../../Platform/HJNetworkComms/Interface/HJNetworkComms/NetworkService.h"
#include "../../../Common/Interface/AdjustmentsBackup.h"
#include "../../../Common/Interface/DiagnosticsMonitor.h"
#include "../../../Common/Interface/IlluminationManager.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/JetSetupController.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/MeasurementsBackupManager.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/OperatingConditionManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/RemoteIlluminationManager.h"
#include "../../../Common/Interface/TimeServer.h"
#include "../../../Common/Interface/VesselIdentityManager.h"
#include "../DisplayExpiryWatcher.h"
#include "../DisplayNotificationManager.h"
#include "../ElectricAndHybridButtonMonitor.h"
#include "../GUI/AdvancedControllerModel.h"
#include "../GUI/IndicatorArea/IndicatorAreaManager.h"
#include "../GUI/MainArea/BackupScreens/RemoteBackupConfirmationScreen.h"
#include "../GUI/MainArea/BackupScreens/RemoteBackupControlFeedbackScreen.h"
#include "../GUI/MainArea/HomeScreens/HeadingAndVelocityScreen.h"
#include "../GUI/MainArea/HomeScreens/NotInControlInputScreen.h"
#include "../GUI/MainArea/HomeScreens/NotInRemotePropulsionLineScreen.h"
#include "../GUI/MainArea/HomeScreens/SetPointTrackingScreen.h"
#include "../GUI/MainArea/HomeScreens/ThreeAxisInControlFeedbackScreen.h"
#include "../GUI/MainArea/HomeScreens/ThreeAxisNotInControlInputScreen.h"
#include "../GUI/MainArea/HomeScreens/VirtualAnchorScreen.h"
#include "../GUI/MainArea/MainAreaManager.h"
#include "../GUI/MainArea/MenuScreens/ActiveAlarmListScreen.h"
#include "../GUI/MainArea/MenuScreens/DiagnosticScreens/DisplayDiagnosticsMonitor.h"
#include "../GUI/MainArea/MenuScreens/PropulsionSettingsMenuScreen.h"
#include "../GUI/MainArea/MenuScreens/RegistrationStatusScreen.h"
#include "../GUI/MainArea/MenuScreens/UpdateRegistrationScreen.h"
#include "../GUI/NotificationArea/DynamicNotifications/AlignmentNotification.h"
#include "../GUI/SoftkeyArea/SoftkeyAreaManager.h"
#include "../HybridSettingsModel.h"
#include "../Logger.h"
#include "../RemoteBackupButtonMonitor.h"
#include "../SDUDisplay.h"
#include "../SDUDisplayStatusReporter.h"
#include "../SDUJetSetupController.h"
#include "../SupportOperationsController.h"

#include "HamRTime/Diagnostics/Debug.h"


// Defines & Macros

// Types

// External Data & Functions

// Global data

// Constant Data

// Local Data

// Local Functions

// Class Implementation


void AVX3::Adjustments::AdjustmentsInitialised()
{
}

void AVX3::Adjustments::AdjustmentItemUpdated(HamJet::Types::AVX3Types::AdjustmentsRecordID recordID, HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t newValue)
{
    (void)recordID;
    (void)itemID;
    (void)newValue;
}

void AVX3::DisplayButtonManager::ButtonAvailabilityChanged()
{
    ::AVX3::SDUDisplayStatusReporter::HandleButtonAvailabilityChanged();
}

void AVX3::DisplayButtonManager::DisplayButtonEvent(HamJet::Types::HJTypes::ButtonEvent buttonEvent, Function function)
{
    ::AVX3::MainAreaManager::HandleDisplayButtonEvent(buttonEvent, function);
}

void AVX3::DisplayButtonManager::AlarmButtonEvent(HamJet::Types::HJTypes::ButtonEvent buttonEvent)
{
    ::AVX3::DisplayNotificationManager::HandleAlarmButtonEvent(buttonEvent);
}

void AVX3::DisplayButtonManager::ButtonFunctionChanged(Button button, Function function)
{
    ::AVX3::SoftkeyAreaManager::HandleButtonFunctionChanged(button, function);
}

void AVX3::DisplayNotificationManager::IndicatedNotificationChanged()
{
    ::AVX3::SDUDisplayStatusReporter::HandleIndicatedNotificationChanged();
}

void AVX3::FaultMonitor::CriticalFault()
{
    ::AVX3::OperatingConditionManager::HandleCriticalFault();
}

void AVX3::FaultMonitor::CriticalFaultsHealed()
{
    ::AVX3::OperatingConditionManager::HandleCriticalFaultsHealed();
}

void AVX3::FaultMonitor::NonCriticalFault()
{
    ::AVX3::OperatingConditionManager::HandleNonCriticalFault();
}

void AVX3::FaultMonitor::NonCriticalFaultsHealed()
{
    ::AVX3::OperatingConditionManager::HandleNonCriticalFaultsHealed();
}

void AVX3::JetSetupProcedureListScreen::JetSetupProcedureListExitToJetSetup(SettingsModel::Measurement &selectedMeasurement)
{
    (void)selectedMeasurement;
}

void AVX3::JetSetupProcedureListScreen::JetSetupProcedureListExitToJetSetupSummary(SettingsModel::Measurement &selectedMeasurement)
{
    (void)selectedMeasurement;
}

void AVX3::JetSetupScreen::JetSetupScreenExit()
{
}

void AVX3::LeadershipManager::LeadershipEstablished()
{
    ::AVX3::OperatingConditionManager::HandleLeadershipEstablished();
}

void AVX3::LeadershipManager::AllMembersLostTrust()
{
    ::AVX3::OperatingConditionManager::HandleAllMembersLostTrust();
}

void AVX3::LeadershipManager::LeadershipStateChanged()
{
}

void AVX3::LeadershipSTM::StateChanged(const LeadershipSTM *psignallingSTM, State previous, State current)
{
    (void)psignallingSTM;
    (void)previous;
    (void)current;
}

void AVX3::MainAreaManager::MainAreaInBackupScreen(bool inBackupScreen)
{
    ::AVX3::DisplayNotificationManager::HandleMainAreaInBackupScreen(inBackupScreen);
}

void AVX3::MainAreaManager::MainAreaScreenChanged()
{
    ::AVX3::SDUDisplayStatusReporter::HandleMainAreaScreenChanged();
}

void AVX3::MainAreaSTM::StateChanged(State previous, State current)
{
    ::AVX3::MainAreaManager::HandleMainAreaSTMStateChanged(previous, current);
}

void AVX3::MainAreaSTM::SignalEmitted(Signal signal)
{
    ::AVX3::MainAreaManager::HandleMainAreaSTMSignal(signal);
}

void AVX3::Membership::LeaderFound()
{
    ::AVX3::DisplayNotificationManager::HandleLeaderFound();
    ::AVX3::FaultMonitor::HandleLeaderFound();
}

void AVX3::Membership::LeaderMissing()
{
    ::AVX3::DisplayNotificationManager::HandleLeaderMissing();
    ::AVX3::FaultMonitor::HandleLeaderMissing();
    ::AVX3::OperatingConditionManager::HandleLeaderMissing();
}

void AVX3::Membership::MembershipEstablished()
{
    ::AVX3::OperatingConditionManager::HandleMembershipEstablished();
}

void AVX3::Membership::OverrideActive()
{
    ::HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleOverrideActive();
}

void AVX3::Membership::OverrideCancelled()
{
    ::HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleOverrideCancelled();
}

void AVX3::Membership::StoppedActive()
{
    ::AVX3::OperatingConditionManager::HandleStoppedActive();
    ::HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleStoppedActive();
}

void AVX3::Membership::StoppedCancelled()
{
    ::AVX3::OperatingConditionManager::HandleStoppedCancelled();
    ::HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleStoppedCancelled();
}

void AVX3::Membership::SystemKeyUpdated(HamJet::Types::HJTypes::Key32 newKey)
{
    ::HamJet::SystemAccess::AVX3::NodeTracker::HandleSystemKeyUpdated(newKey);
}

void AVX3::NTUCANTerminationController::CANTerminationStateChanged()
{
    ::AVX3::MainAreaManager::HandleCANTerminationStatusUpdated();
}

void AVX3::Node::NewNodeRecordLoaded()
{
    ::AVX3::DiagnosticsMonitor::HandleNewNodeRecordLoaded();
    ::AVX3::IlluminationManager::HandleNodeRecordLoaded();
    ::AVX3::RemoteIlluminationManager::HandleNodeRecordLoaded();
    ::AVX3::TimeServer::HandleNewNodeRecordLoaded();
}

void AVX3::Node::NewVesselKeyDetected()
{
    ::AVX3::Adjustments::HandleNewVesselKeyDetected();
}

void AVX3::NotificationScheduler::NotificationAdded(const ScheduledNotification &notification)
{
    ::AVX3::Logger::HandleNotificationAdded(notification);
}

void AVX3::NotificationScheduler::NotificationHealed(const ScheduledNotification &notification)
{
    ::AVX3::Logger::HandleNotificationHealed(notification);
}

void AVX3::NotificationScheduler::NotificationAcknowledged(const ScheduledNotification &notification)
{
    ::AVX3::Logger::HandleNotificationAcknowledged(notification);
}

void AVX3::NotificationScheduler::NotificationSuperseded(const ScheduledNotification &notification)
{
    ::AVX3::Logger::HandleNotificationSuperseded(notification);
}

void AVX3::NotificationScheduler::NotificationRetriggered(const ScheduledNotification &notification)
{
    ::AVX3::Logger::HandleNotificationRetriggered(notification);
}

void AVX3::NotificationScheduler::NotificationSilenced(const ScheduledNotification &notification)
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationReactivated(const ScheduledNotification &notification)
{
    (void)notification;
}

void AVX3::OperatingConditionSTM::StateChanged(const OperatingConditionSTM *psignallingSTM, State previous, State current)
{
    ::AVX3::DisplayNotificationManager::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::Indicator::HandleOperatingConditionChanged(psignallingSTM, previous, current);
    ::AVX3::MainAreaManager::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::MainTask::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::SDUJetSetupController::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
}

void AVX3::SDUDisplayInControlTracker::InControlStateChanged(bool isInControlNow)
{
    ::AVX3::DisplayNotificationManager::HandleInControlStateChanged(isInControlNow);
}

void AVX3::SDUDisplayParameters::NewParametersLoaded()
{
    ::AVX3::MainAreaManager::HandleNewParametersLoaded();
    ::AVX3::NotInRemotePropulsionLineScreen::HandleNewParametersLoaded();
}

void AVX3::SystemFaultTracker::FaultyNodeUpdated(const FaultyNode &node)
{
    (void)node;
}

void AVX3::SystemFaultTracker::FaultyNodeBeingRemoved(const FaultyNode &node)
{
    (void)node;
}

void AVX3::SystemFaultTracker::TimedFaultyNodeUpdated(const TimedFaultyNode &node)
{
    (void)node;
}

void AVX3::SystemFaultTracker::TimedFaultyNodeBeingRemoved(const TimedFaultyNode &node)
{
    (void)node;
}

void AVX3::SystemMembership::AllRetrievedNodeDataLoaded()
{
    ::AVX3::SupportOperationsController::HandleAllRetrievedNodeDataLoaded();
}

void AVX3::SystemModelManager::SystemModelUpdated()
{
    ::AVX3::AlignmentNotification::HandleSystemModelUpdated();
    ::AVX3::DisplayExpiryWatcher::HandleSystemModelUpdated();
    ::AVX3::ElectricAndHybridButtonMonitor::HandleSystemModelUpdated();
    ::AVX3::MainAreaManager::HandleSystemModelUpdated();
    ::AVX3::NotInControlInputScreen::HandleSystemModelUpdated();
    ::AVX3::PropulsionSettingsMenuScreen::HandleSystemModelUpdated();
    ::AVX3::RemoteBackupConfirmationScreen::HandleSystemModelUpdated();
    ::AVX3::SDUDisplay::HandleSystemModelUpdated();
    ::AVX3::SoftkeyAreaManager::HandleSystemModelUpdated();
    ::AVX3::ThreeAxisInControlFeedbackScreen::HandleSystemModelUpdated();
    ::AVX3::ThreeAxisNotInControlInputScreen::HandleSystemModelUpdated();
    ::AVX3::UpdateRegistrationScreen::HandleSystemModelUpdated();
}

void AVX3::TimeServer::SystemTimeUpdated()
{
}

void AVX3::WifiSettingsScreen::WifiEnableSettingChanged(bool active)
{
    (void)active;
}

void HamJet::Comms::ISO11783::AddressClaimSTM::StateChanged(const AddressClaimSTM *psignallingClaim, State previous, State current)
{
    ::AVX3::Pacemaker::HandleAddressClaimStateChanged(psignallingClaim, previous, current);
}

void HamJet::Comms::ISO11783::AddressClaimSTM::SignalEmitted(const AddressClaimSTM *psignallingAddressClaimSTM, Signal signal)
{
    ::HamJet::Comms::Network::NetworkService::HandleAddressClaimSignal(psignallingAddressClaimSTM, signal);
}

void HamJet::Comms::NMEA2000::GroupFunction::DispatchError(GroupFunction *pfunction)
{
    ::AVX3::AdjustmentsBackup::HandleRequestError(pfunction);
    ::AVX3::DiagnosticsMonitor::HandleRequestError(pfunction);
    ::AVX3::JetSetupController::HandleGroupFunctionError(pfunction);
    ::AVX3::MeasurementsBackupManager::HandleRequestError(pfunction);
    ::HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleRequestError(pfunction);
}

void HamJet::Comms::NMEA2000::GroupFunction::DispatchSuccess(GroupFunction *pfunction)
{
    ::AVX3::JetSetupController::HandleGroupFunctionSuccess(pfunction);
}

void HamJet::Comms::Network::NetworkService::CommsEstablished()
{
    ::AVX3::OperatingConditionManager::HandleCommsEstablished();
}

void HamJet::Comms::Network::NetworkService::CommsLost()
{
    ::AVX3::OperatingConditionManager::HandleCommsLost();
}

void HamJet::Comms::Network::NetworkStack::SystemNetworkEstablished(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    (void)networkReference;
}

void HamJet::Comms::Network::NetworkStack::SystemNetwork0Established(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    (void)networkReference;
}

void HamJet::Comms::Network::NetworkStack::SystemNetwork1Established(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    (void)networkReference;
}

void HamJet::Comms::Network::NetworkStack::PrivateNetworkEstablished(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    (void)networkReference;
}

void HamJet::Comms::Network::NetworkStack::AllInternalNetworksEstablished(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    ::AVX3::FaultMonitor::HandleAllInternalNetworksEstablished(networkReference);
    ::AVX3::MembershipManager::HandleAllInternalNetworksEstablished(networkReference);
    ::AVX3::SystemModelManager::HandleAllInternalNetworksEstablished(networkReference);
    ::AVX3::TimeServer::HandleAllInternalNetworksEstablished(networkReference);
}

void HamJet::Comms::Network::NetworkStack::ExternalNetworkEstablished(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    (void)networkReference;
}

void HamJet::Comms::Network::NetworkStack::ExternalNetwork0Established(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    (void)networkReference;
}

void HamJet::Comms::Network::NetworkStack::ExternalNetwork1Established(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    (void)networkReference;
}

void HamJet::Comms::Network::NetworkStack::SupportNetworkEstablished(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    ::AVX3::SupportOperationsController::HandleSupportNetworkEstablished(networkReference);
}

void HamJet::DataAccess::FileSystemManager::FileSystemReformatted()
{
}

void HamJet::DataAccess::NVFileSystem::DirectoryErased(File::DirectoryID directoryID)
{
    ::AVX3::VesselIdentityManager::HandleDirectoryErased(directoryID);
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::AdvancedControlInputUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    (void)advancedController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::AdvancedControlSetpointStatusUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    ::AVX3::MainAreaManager::HandleAdvancedControlsSetpointStatusUpdated(advancedController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::HeadingAndVelocityFeedbackUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    (void)advancedController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::GPSStatusUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    (void)advancedController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::GPSDynamicsUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    (void)advancedController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::GPSPositionUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    (void)advancedController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI::AssociatedAlarmAckOrSilenceButtonInputUpdated(AssociatedAlarmAckOrSilenceHMI &sender, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayButtonManager::HandleAssociatedAlarmAckOrSilenceButtonInputUpdated(sender, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::Autopilot::AutopilotInputsUpdated(Autopilot &autopilot, const SourceEvents &eventFlags)
{
    (void)autopilot;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::AutopilotController::AutopilotStateUpdated(AutopilotController &autopilotController, const SourceEvents &eventFlags)
{
    ::AVX3::IndicatorAreaManager::HandleAutopilotStateUpdated(autopilotController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::AutopilotController::AutopilotFeedbackUpdated(AutopilotController &autopilotController, const SourceEvents &eventFlags)
{
    (void)autopilotController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::BackupControlSet::BackupOnOffInputUpdated(BackupControlSet &backupControlSet, const SourceEvents &eventFlags)
{
    (void)backupControlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::BackupControlSet::BackupGearboxInputUpdated(BackupControlSet &backupControlSet, const SourceEvents &eventFlags)
{
    (void)backupControlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::BackupControlSet::BackupIncDecInputsUpdated(BackupControlSet &backupControlSet, const SourceEvents &eventFlags)
{
    (void)backupControlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::BackupDemandController::BackupPropulsionDemandUpdated(BackupDemandController &backupDemandController, const SourceEvents &eventFlags)
{
    (void)backupDemandController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::DirectPropulsionController::DirectPropulsionControlDemandUpdated(DirectPropulsionController &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::DirectPropulsionController::DirectPropulsionControlOutputStateUpdated(DirectPropulsionController &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::DisplayController::DisplayButtonInputsUpdated(DisplayController &displayController, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayButtonManager::HandleDisplayButtonInputsUpdated(displayController, eventFlags);
    ::AVX3::DisplayExpiryWatcher::HandleDisplayButtonInputsUpdated(displayController, eventFlags);
    ::AVX3::RemoteBackupButtonMonitor::HandleDisplayButtonInputsUpdated(displayController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::DisplayController::DisplayButtonAvailabilityUpdated(DisplayController &displayController, const SourceEvents &eventFlags)
{
    (void)displayController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::ElectricMachineInterface::ElectricMachineFeedbackUpdated(ElectricMachineInterface &owner, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleElectricMachineFeedbackUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::ElectricalSystem::ElectricalSystemStatusUpdated(ElectricalSystem &electricalSystem, const SourceEvents &eventFlags)
{
    ::AVX3::MainAreaManager::HandleElectricalSystemStatusUpdated(electricalSystem, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::ElectricalSystem::ShoreChargingLockCountUpdated(ElectricalSystem &electricalSystem, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleShoreChargingLockCountUpdated(electricalSystem, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::ElectricalSystemController::ElectricalSystemDemandUpdated(ElectricalSystemController &electricalSystemController, const SourceEvents &eventFlags)
{
    (void)electricalSystemController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::ElectricalSystemController::ElectricalSystemOperationUpdated(ElectricalSystemController &electricalSystemController, const SourceEvents &eventFlags)
{
    (void)electricalSystemController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::ElectricalSystemErrorController::ElectricalSystemErrorListUpdated(ElectricalSystemErrorController &remoteErrorController, const SourceEvents &eventFlags)
{
    (void)remoteErrorController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::EnergyStorageSystem::EnergyStorageSystemStatusUpdated(EnergyStorageSystem &ess, const SourceEvents &eventFlags)
{
    ::AVX3::MainAreaManager::HandleEnergyStorageSystemStatusUpdated(ess, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::Engine::EngineStatusUpdated(Engine &engine, const SourceEvents &eventFlags)
{
    ::AVX3::NotInRemotePropulsionLineScreen::HandleEngineStatusUpdated(engine, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::Engine::EngineSpeedUpdated(Engine &engine, const SourceEvents &eventFlags)
{
    (void)engine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::ExternalHybridControlInterface::ExternalHybridFeedbackUpdated(ExternalHybridControlInterface &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::FFSController::FFSStatusUpdated(FFSController &ffsController, const SourceEvents &eventFlags)
{
    ::AVX3::IndicatorAreaManager::HandleFFSStatusUpdated(ffsController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::FFSController::FFSExternalInputUpdated(FFSController &ffsController, const SourceEvents &eventFlags)
{
    (void)ffsController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::FireFightingControlSet::FiFiButtonInputUpdated(FireFightingControlSet &fifiControlSet, const SourceEvents &eventFlags)
{
    (void)fifiControlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::FireFightingControlSet::FiFiThrottleInputUpdated(FireFightingControlSet &fifiControlSet, const SourceEvents &eventFlags)
{
    (void)fifiControlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::Gearbox::ControlGearboxFeedbackUpdated(Gearbox &gearbox, const SourceEvents &eventFlags)
{
    ::AVX3::SoftkeyAreaManager::HandleControlGearboxFeedbackUpdated(gearbox, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::Gearbox::GearboxShiftInhibitUpdated(Gearbox &gearbox, const SourceEvents &eventFlags)
{
    (void)gearbox;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::IOExpander::ExtendedDigitalInputUpdated(IOExpander &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::IOExpander::ExtendedAnalogInputUpdated(IOExpander &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::JetReverse::JetControlReverseFeedbackUpdated(JetReverse &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::JetReverse::JetIndicationReverseFeedbackUpdated(JetReverse &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::JetReverse::JetHydraulicOilSensorsUpdated(JetReverse &owner, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleJetHydraulicOilSensorsUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::JetSteering::JetControlSteeringFeedbackUpdated(JetSteering &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::JetSteering::JetIndicationSteeringFeedbackUpdated(JetSteering &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::JetSteering::JetBearingOilSensorsUpdated(JetSteering &owner, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleJetBearingOilSensorsUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::LocalDemandController::LocalPropulsionDemandUpdated(LocalDemandController &localDemandController, const SourceEvents &eventFlags)
{
    (void)localDemandController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::NavigationControlSet::NavigationControlInputsUpdated(NavigationControlSet &controlSet, const SourceEvents &eventFlags)
{
    (void)controlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::NotificationIndicator::IndicatedNotificationUpdated(NotificationIndicator &notificationIndicator, const SourceEvents &eventFlags)
{
    (void)notificationIndicator;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::RemoteGearboxInputUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    (void)operatorHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::HybridConsoleInputUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    (void)operatorHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::HybridInputUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    (void)operatorHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::ElectricalSystemControlInputUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    (void)operatorHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::AlarmAcknowledgementUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    (void)operatorHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::RemoteBackupInputsUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    (void)operatorHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::AlarmResetUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    (void)operatorHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionErrorController::PropulsionLineErrorListUpdated(PropulsionErrorController &propulsionErrorController, const SourceEvents &eventFlags)
{
    (void)propulsionErrorController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionErrorController::BackupErrorListUpdated(PropulsionErrorController &propulsionErrorController, const SourceEvents &eventFlags)
{
    (void)propulsionErrorController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::PropulsionLineModeUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    ::AVX3::IndicatorAreaManager::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
    ::AVX3::MainAreaManager::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
    ::AVX3::NotInRemotePropulsionLineScreen::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
    ::AVX3::SoftkeyAreaManager::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::IndicationFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleIndicationFeedbackUpdated(propulsionLine, eventFlags);
    ::AVX3::RemoteBackupControlFeedbackScreen::HandleIndicationFeedbackUpdated(propulsionLine, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::ControlThrottleFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    (void)propulsionLine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::ControlShaftEngagementFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    (void)propulsionLine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::DirectSurfaceControlFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    (void)propulsionLine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::VectorControlFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    (void)propulsionLine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::SupplyABStatusUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    (void)propulsionLine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::DPInterfaceUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    (void)propulsionLine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::JetOperatingTimeUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleJetOperatingTimeUpdated(propulsionLine, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::PropulsionOutputUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandlePropulsionOutputUpdated(propulsionOutputController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::PowertrainOutputUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    ::AVX3::SoftkeyAreaManager::HandlePowertrainOutputUpdated(propulsionOutputController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::PropulsionControlResponseUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandlePropulsionControlResponseUpdated(propulsionOutputController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::ElectricMachineOutputUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleElectricMachineOutputUpdated(propulsionOutputController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::ExternalHybridOutputUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    (void)propulsionOutputController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::ExtendedIOOutputUpdated(PropulsionOutputController &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::HybridModeLimitsUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    (void)propulsionOutputController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::PowertrainLimitsUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    (void)propulsionOutputController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteControlSet::TakeControlInputUpdated(RemoteControlSet &controlSet, const SourceEvents &eventFlags)
{
    (void)controlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::DemandSync(RemoteController &remoteController)
{
    (void)remoteController;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::FeedbackSync(RemoteController &remoteController)
{
    (void)remoteController;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::TakeControlAvailableUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::RemoteAvailabilityUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::MainAreaManager::HandleRemoteAvailabilityUpdated(remoteController, eventFlags);
    ::AVX3::RemoteBackupControlFeedbackScreen::HandleRemoteAvailabilityUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::RemoteHybridAvailabilityUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::RemoteElectricalSystemControlAvailabilityUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::MainAreaManager::HandleRemoteElectricalSystemControlAvailabilityUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::VesselStatusUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::RegistrationStatusScreen::HandleVesselStatusUpdated(remoteController, eventFlags);
    ::AVX3::UpdateRegistrationScreen::HandleVesselStatusUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::InControlSetUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::AdvancedControllerModel::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::AlignmentNotification::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::IndicatorAreaManager::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::MainAreaManager::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::NotInControlInputScreen::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::RemoteBackupButtonMonitor::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::RemoteBackupControlFeedbackScreen::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::SDUDisplayInControlTracker::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::ThreeAxisInControlFeedbackScreen::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::ThreeAxisNotInControlInputScreen::HandleInControlSetUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::DPxIsAllowedFlagsUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::ControlTransferLockedUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::IndicatorAreaManager::HandleControlTransferLockedUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::RemoteNotificationLevelUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayNotificationManager::HandleRemoteNotificationLevelUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::AreaIlluminationUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteIlluminationManager::HandleAreaIlluminationUpdated(remoteController, eventFlags);
    ::AVX3::SDUDisplay::HandleAreaIlluminationUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::LampTestsUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::ControlModeAndActionUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::HeadingAndVelocityScreen::HandleControlModeAndActionUpdated(remoteController, eventFlags);
    ::AVX3::IndicatorAreaManager::HandleControlModeAndActionUpdated(remoteController, eventFlags);
    ::AVX3::MainAreaManager::HandleControlModeAndActionUpdated(remoteController, eventFlags);
    ::AVX3::SetPointTrackingScreen::HandleControlModeAndActionUpdated(remoteController, eventFlags);
    ::AVX3::ThreeAxisInControlFeedbackScreen::HandleControlModeAndActionUpdated(remoteController, eventFlags);
    ::AVX3::VirtualAnchorScreen::HandleControlModeAndActionUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::ControlMethodUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::MainAreaManager::HandleControlMethodUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::ThrustScalingFactorUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::AutomaticShaftEngagementEnabledUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::VesselPowerModeUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::SettingsModel::PowerModeSelectionList::HandleVesselPowerModeUpdated(remoteController, eventFlags);
    ::AVX3::SoftkeyAreaManager::HandleVesselPowerModeUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteCommonDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    (void)remoteDemandController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteBackupControlUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::IndicatorAreaManager::HandleRemoteBackupControlUpdated(remoteDemandController, eventFlags);
    ::AVX3::MainAreaManager::HandleRemoteBackupControlUpdated(remoteDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteGearboxDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleRemoteGearboxDemandUpdated(remoteDemandController, eventFlags);
    ::AVX3::SoftkeyAreaManager::HandleRemoteGearboxDemandUpdated(remoteDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemotePropulsionDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::DisplayDiagnosticsMonitor::HandleRemotePropulsionDemandUpdated(remoteDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteBackupPropulsionDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    (void)remoteDemandController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteBackupOpenLoopControlUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::MainAreaManager::HandleVesselOpenLoopControlUpdated(remoteDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::FiFiDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    (void)remoteDemandController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteErrorController::RemoteErrorListUpdated(RemoteErrorController &remoteErrorController, const SourceEvents &eventFlags)
{
    (void)remoteErrorController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteNotificationController::RemoteNotificationListUpdated(RemoteNotificationController &remoteNotificationController, const SourceEvents &eventFlags)
{
    ::AVX3::ActiveAlarmListScreen::HandleRemoteNotificationListUpdated(remoteNotificationController, eventFlags);
    ::AVX3::DisplayNotificationManager::HandleRemoteNotificationListUpdated(remoteNotificationController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::SharedGearboxInput::SharedGearboxInputUpdated(SharedGearboxInput &sharedGearboxInput, const SourceEvents &eventFlags)
{
    (void)sharedGearboxInput;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::StandardControlSet::StandardControlDualInputUpdated(DualInput &dualInput, const SourceEvents &eventFlags)
{
    (void)dualInput;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::StandardControlSet::StandardControlSteeringInputUpdated(StandardControlSet &controlSet, const SourceEvents &eventFlags)
{
    ::AVX3::AlignmentNotification::HandleStandardControlSteeringInputUpdated(controlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::SupportInterface::WifiAccessPointUpdated(SupportInterface &supportInterface, const SourceEvents &eventFlags)
{
    (void)supportInterface;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::TargetedControlSet::TargetedControlInputsUpdated(TargetedControlSet &controlSet, const SourceEvents &eventFlags)
{
    (void)controlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet::ThreeAxisButtonInputsUpdated(ThreeAxisControlSet &controlSet, const SourceEvents &eventFlags)
{
    (void)controlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet::ThreeAxisControlInputsUpdated(ThreeAxisControlSet &controlSet, const SourceEvents &eventFlags)
{
    (void)controlSet;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::UserHMI::IlluminationInputUpdated(UserHMI &userHMI, const SourceEvents &eventFlags)
{
    (void)userHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::UserHMI::ClearElectricalSystemFaultsInputUpdated(UserHMI &userHMI, const SourceEvents &eventFlags)
{
    (void)userHMI;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::VesselIOExpander::VesselDigitalInputsUpdated(VesselIOExpander &vesselIOExpander, const SourceEvents &eventFlags)
{
    (void)vesselIOExpander;
    (void)eventFlags;
}

void HamJet::Repositories::System::AVX3Node::NodeDataManager::BindingKeyUpdated(HamJet::Types::HJTypes::Key32 newBindingKey)
{
    ::AVX3::Logger::HandleBindingKeyUpdated(newBindingKey);
    ::AVX3::MembershipManager::UpdateSystemKey(newBindingKey);
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeFaultsChanged(const HamJet::Models::SystemModels::AVX3::Node &node, HamJet::Protocols::ISO11783Protocol::Address sourceAddress, HamJet::Comms::Network::NetworkPortReference sourceNetwork)
{
    ::AVX3::Logger::HandleNodeFaultsChanged(node, sourceAddress, sourceNetwork);
    ::AVX3::SystemFaultTracker::HandleNodeFaultsChanged(node);
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeAddressChanged(const HamJet::Models::SystemModels::AVX3::Node &node, HamJet::Protocols::ISO11783Protocol::Address newAddress, HamJet::Comms::Network::NetworkPortReference sourceNetwork)
{
    ::AVX3::Logger::HandleNodeAddressChanged(node, newAddress, sourceNetwork);
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeTrackerCleared()
{
    ::AVX3::MeasurementsBackupManager::HandleNodeTrackerCleared();
}

