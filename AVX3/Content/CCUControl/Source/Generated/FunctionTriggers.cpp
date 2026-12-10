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
#include "../../../Common/Interface/AIO.h"
#include "../../../Common/Interface/Adjustments.h"
#include "../../../Common/Interface/AutomaticGearboxDemandSTM.h"
#include "../../../Common/Interface/ControlSyncClient.h"
#include "../../../Common/Interface/DIO.h"
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/GearboxDemandSTM.h"
#include "../../../Common/Interface/LeadershipManager.h"
#include "../../../Common/Interface/LeadershipSTM.h"
#include "../../../Common/Interface/Measurements.h"
#include "../../../Common/Interface/Membership.h"
#include "../../../Common/Interface/Node.h"
#include "../../../Common/Interface/NotificationScheduler.h"
#include "../../../Common/Interface/OperatingConditionSTM.h"
#include "../../../Common/Interface/SystemMembership.h"
#include "../../../Common/Interface/SystemModelManager.h"
#include "../../../PropulsionControlCommon/Interface/EmergencyDisengageMonitor.h"
#include "../../../PropulsionControlCommon/Interface/EngineStateManager.h"
#include "../../../PropulsionControlCommon/Interface/FFSInterfaceSTM.h"
#include "../../../PropulsionControlCommon/Interface/GearboxSTM.h"
#include "../../../PropulsionControlCommon/Interface/HybridModeTransitions.h"
#include "../../../PropulsionControlCommon/Interface/JetSetupMaster.h"
#include "../../../PropulsionControlCommon/Interface/OutputController.h"
#include "../../../PropulsionControlCommon/Interface/PropulsionLineModeSTM.h"
#include "../../../PropulsionControlCommon/Interface/ShaftBrakeSTM.h"
#include "../../../PropulsionControlCommon/Interface/SystemPowerManager.h"
#include "../../../VesselControlCommon/Interface/ControlModeSTM.h"
#include "../../../VesselControlCommon/Interface/FiFiDemandController.h"
#include "../../../VesselControlCommon/Interface/Transfer.h"
#include "../CCUControlParameters.h"
#include "../CCUmainPowerMonitor.h"

// Handler includes
#include "../../../../Platform/AVX3NodeDataStore/Interface/AVX3NodeDataStore/NodeDataManager.h"
#include "../../../../Platform/AVX3SystemAccess/AVX3SystemTracking/Interface/AVX3SystemTracking/NodeTracker.h"
#include "../../../../Platform/HJNetworkComms/Interface/HJNetworkComms/NetworkService.h"
#include "../../../Common/Interface/ErrorController.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/Leadership.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/MeasurementsBackupManager.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/MuxManager.h"
#include "../../../Common/Interface/OperatingConditionManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/StatusLamp.h"
#include "../../../Common/Interface/VesselIdentityManager.h"
#include "../../../JetControlCommon/Interface/JetAxesManager.h"
#include "../../../JetControlCommon/Interface/JetOilMonitor.h"
#include "../../../JetControlCommon/Interface/JetSetupSlave.h"
#include "../../../PropulsionControlCommon/Interface/AuxiliaryRelayManager.h"
#include "../../../PropulsionControlCommon/Interface/BatteryInputManager.h"
#include "../../../PropulsionControlCommon/Interface/DPInterface.h"
#include "../../../PropulsionControlCommon/Interface/EngineStateManager.h"
#include "../../../PropulsionControlCommon/Interface/FFSController.h"
#include "../../../PropulsionControlCommon/Interface/FeedbackManager.h"
#include "../../../PropulsionControlCommon/Interface/GearboxManager.h"
#include "../../../PropulsionControlCommon/Interface/HydraulicPowerManager.h"
#include "../../../PropulsionControlCommon/Interface/JetModelManager.h"
#include "../../../PropulsionControlCommon/Interface/JetSetupMaster.h"
#include "../../../PropulsionControlCommon/Interface/JetSetupShaftEngagementManager.h"
#include "../../../PropulsionControlCommon/Interface/OutputMonitorManager.h"
#include "../../../PropulsionControlCommon/Interface/PowertrainOutput.h"
#include "../../../PropulsionControlCommon/Interface/PropulsionLineCounters.h"
#include "../../../PropulsionControlCommon/Interface/PropulsionLineSourceTracker.h"
#include "../../../PropulsionControlCommon/Interface/PropulsionOutputController.h"
#include "../../../PropulsionControlCommon/Interface/ShaftBrakeManager.h"
#include "../../../PropulsionControlCommon/Interface/ThrottleBiasManager.h"
#include "../../../PropulsionControlCommon/Interface/ThrottleManager.h"
#include "../../../VesselControlCommon/Interface/AdvancedControlProcessor.h"
#include "../../../VesselControlCommon/Interface/AutopilotController.h"
#include "../../../VesselControlCommon/Interface/ControlModeManager.h"
#include "../../../VesselControlCommon/Interface/GearboxSTMManager.h"
#include "../../../VesselControlCommon/Interface/IlluminationController.h"
#include "../../../VesselControlCommon/Interface/RemoteActionMonitor.h"
#include "../../../VesselControlCommon/Interface/RemoteBackupController.h"
#include "../../../VesselControlCommon/Interface/RemoteDemandController.h"
#include "../../../VesselControlCommon/Interface/RemoteElectricalSystemController.h"
#include "../../../VesselControlCommon/Interface/RemoteFeedbackManager.h"
#include "../../../VesselControlCommon/Interface/RemoteNotificationController.h"
#include "../../../VesselControlCommon/Interface/RemoteNotificationDelayTimers.h"
#include "../../../VesselControlCommon/Interface/RemoteSourceTracker.h"
#include "../../../VesselControlCommon/Interface/StandardControlSetProcessor.h"
#include "../../../VesselControlCommon/Interface/ThreeAxisControlSetProcessor.h"
#include "../../../VesselControlCommon/Interface/Transfer.h"
#include "../../../VesselControlCommon/Interface/VesselPowerDirector.h"
#include "../CCUControl.h"
#include "../CCUControlUnitMonitor.h"
#include "../CCUmainPowerMonitor.h"
#include "../CombinedControlSourceManager.h"

#include "HamRTime/Diagnostics/Debug.h"


// Defines & Macros

// Types

// External Data & Functions

// Global data

// Constant Data

// Local Data

// Local Functions

// Class Implementation


void AVX3::AIO::AIOConfigurationUpdated()
{
}

void AVX3::Adjustments::AdjustmentsInitialised()
{
    ::AVX3::JetAxesManager::HandleAdjustmentsInitialised();
}

void AVX3::Adjustments::AdjustmentItemUpdated(HamJet::Types::AVX3Types::AdjustmentsRecordID recordID, HamJet::Types::AVX3Types::AdjustmentItemID itemID, uint8_t newValue)
{
    ::AVX3::JetAxesManager::HandleAdjustmentItemUpdated(recordID, itemID, newValue);
    ::AVX3::PropulsionOutputController::HandleAdjustmentItemUpdated(recordID, itemID, newValue);
}

void AVX3::AutomaticGearboxDemandSTM::StateChanged(State previous, State current)
{
    ::AVX3::GearboxSTMManager::HandleStateChanged(previous, current);
}

void AVX3::AutomaticGearboxDemandSTM::SignalEmitted(HamJet::Types::HJTypes::PropulsionLineLocation location, Signal signal)
{
    ::AVX3::RemoteActionMonitor::HandleAutomaticGearboxDemandStateSignal(location, signal);
}

void AVX3::CCUControlParameters::NewParametersLoaded()
{
    ::AVX3::AdvancedControlProcessor::HandleNewParametersLoaded();
    ::AVX3::AutopilotController::HandleNewParametersLoaded();
    ::AVX3::CCUmainPowerMonitor::HandleNewParametersLoaded();
    ::AVX3::ControlModeManager::HandleNewParametersLoaded();
    ::AVX3::EngineStateManager::HandleNewParametersLoaded();
    ::AVX3::FFSController::HandleNewParametersLoaded();
    ::AVX3::GearboxSTMManager::HandleNewParametersLoaded();
    ::AVX3::HydraulicPowerManager::HandleNewParametersLoaded();
    ::AVX3::JetAxesManager::HandleNewParametersLoaded();
    ::AVX3::JetModelManager::HandleNewParametersLoaded();
    ::AVX3::JetOilMonitor::HandleNewParametersLoaded();
    ::AVX3::JetSetupMaster::HandleNewParametersLoaded();
    ::AVX3::OutputMonitorManager::HandleNewParametersLoaded();
    ::AVX3::PowertrainOutput::HandleNewParametersLoaded();
    ::AVX3::PropulsionLineCounters::HandleNewParametersLoaded();
    ::AVX3::PropulsionOutputController::HandleNewParametersLoaded();
    ::AVX3::RemoteBackupController::HandleNewParametersLoaded();
    ::AVX3::ShaftBrakeManager::HandleNewParametersLoaded();
    ::AVX3::StandardControlSetProcessor::HandleNewParametersLoaded();
    ::AVX3::ThrottleBiasManager::HandleNewParametersLoaded();
    ::AVX3::ThrottleManager::HandleNewParametersLoaded();
    ::AVX3::VesselPowerDirector::HandleNewParametersLoaded();
}

void AVX3::CCUmainPowerMonitor::PowerInValuesUpdated(bool updateNow)
{
    ::AVX3::BatteryInputManager::MonitorBatteryInput(updateNow);
}

void AVX3::ControlModeSTM::ControlModeChangeDenied(HamJet::Types::HJTypes::ControlMode deniedControlMode, HamJet::Types::HJTypes::ControlAction deniedControlAction)
{
    ::AVX3::RemoteActionMonitor::HandleControlModeChangeDenied(deniedControlMode, deniedControlAction);
}

void AVX3::ControlModeSTM::JETanchorRefusedFunctionNotAvailable(HamJet::Types::HJTypes::ControlMode deniedControlMode, HamJet::Types::HJTypes::ControlAction deniedControlAction)
{
    ::AVX3::RemoteActionMonitor::HandleJETanchorRefusedFunctionNotAvailable(deniedControlMode, deniedControlAction);
}

void AVX3::ControlModeSTM::JETanchorAlarmNotificationEnabled(HamJet::Types::HJTypes::ControlMode controlMode, HamJet::Types::HJTypes::ControlAction controlAction)
{
    ::AVX3::RemoteActionMonitor::HandleJETanchorAlarmNotificationEnabled(controlMode, controlAction);
}

void AVX3::ControlModeSTM::StateChanged(State previous, State current)
{
    ::AVX3::AutopilotController::HandleControlModeSTMStateChanged(current);
    ::AVX3::ControlModeManager::HandleControlModeSTMStateChanged(previous, current);
    ::AVX3::RemoteActionMonitor::HandleControlModeSTMStateChanged(previous, current);
    ::AVX3::RemoteDemandController::HandleControlModeSTMStateChanged(previous, current);
}

void AVX3::ControlModeSTM::SignalEmitted(Signal signal)
{
    (void)signal;
}

void AVX3::ControlSyncClient::SyncDemandAndOutput()
{
}

void AVX3::ControlSyncClient::SyncInputAndFeedback()
{
    ::AVX3::JetAxesManager::HandleFeedbackSync();
}

void AVX3::DIO::DIOConfigurationUpdated()
{
    ::AVX3::GearboxManager::HandleDIOConfigurationUpdated();
}

void AVX3::EmergencyDisengageMonitor::EmergencyDisengageActive(bool signalChanged)
{
    ::AVX3::PropulsionOutputController::HandleEmergencyDisengageActive(signalChanged);
}

void AVX3::EmergencyDisengageMonitor::EmergencyDisengageInactive(bool signalChanged)
{
    ::AVX3::PropulsionOutputController::HandleEmergencyDisengageInactive(signalChanged);
}

void AVX3::EngineStateManager::EngineInLocalChanged()
{
    ::AVX3::PropulsionOutputController::HandleEngineInLocalChanged();
}

void AVX3::FFSInterfaceSTM::StateChanged(State previous, State current)
{
    (void)previous;
    (void)current;
}

void AVX3::FFSInterfaceSTM::SignalEmitted(Signal signal)
{
    ::AVX3::PropulsionOutputController::HandleSignal(signal);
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

void AVX3::FiFiDemandController::FiFiThrottleIdleRequested(HamJet::Types::HJTypes::PropulsionLineLocation location)
{
    ::AVX3::RemoteDemandController::HandleFiFiThrottleIdleRequested(location);
}

void AVX3::GearboxDemandSTM::SignalEmitted(HamJet::Types::HJTypes::PropulsionLineLocation location, Signal signal)
{
    ::AVX3::RemoteActionMonitor::HandleGearboxDemandStateSignal(location, signal);
}

void AVX3::GearboxSTM::StateChanged(const GearboxSTM *pgearbox, BaseGearboxSTM::State previous, BaseGearboxSTM::State current)
{
    ::AVX3::GearboxManager::HandleStateChanged(previous, current);
}

void AVX3::GearboxSTM::SignalEmitted(const GearboxSTM *pgearbox, Signal signal)
{
    (void)pgearbox;
    (void)signal;
}

void AVX3::JetSetupMaster::JetSetupStarted()
{
    ::AVX3::PropulsionOutputController::HandleJetSetupStarted();
}

void AVX3::JetSetupMaster::JetSetupCommandThyself(uint32_t pgn, const HamJet::Protocols::BaseProtocol::BaseParameterPairs &parameterPairs, HamJet::Protocols::NMEA2000Protocol::AcknowledgeGroupFunction &ack)
{
    ::AVX3::CCUControl::JetSetupCommandThyself(pgn, parameterPairs, ack);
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
    ::AVX3::CombinedControlSourceManager::HandleLeadershipStateChanged();
    ::AVX3::MuxManager::HandleLeadershipStateChanged();
}

void AVX3::LeadershipSTM::StateChanged(const LeadershipSTM *psignallingSTM, State previous, State current)
{
    ::AVX3::Leadership::HandleLeadershipSTMStateChanged(psignallingSTM, previous, current);
}

void AVX3::Measurements::MeasurementsUpdated()
{
    ::AVX3::AdvancedControlProcessor::HandleMeasurementsUpdated();
    ::AVX3::JetAxesManager::HandleMeasurementsUpdated();
    ::AVX3::JetModelManager::HandleMeasurementsUpdated();
    ::AVX3::PowertrainOutput::HandleMeasurementsUpdated();
    ::AVX3::PropulsionOutputController::HandleMeasurementsUpdated();
}

void AVX3::Membership::LeaderFound()
{
    ::AVX3::FaultMonitor::HandleLeaderFound();
}

void AVX3::Membership::LeaderMissing()
{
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
    ::AVX3::ControlModeManager::HandleOverrideCancelled();
    ::HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleOverrideCancelled();
}

void AVX3::Membership::StoppedActive()
{
    ::AVX3::OperatingConditionManager::HandleStoppedActive();
    ::AVX3::PropulsionOutputController::HandleStoppedActive();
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

void AVX3::Node::NewNodeRecordLoaded()
{
    ::AVX3::CCUControlUnitMonitor::HandleNewNodeRecordLoaded();
    ::AVX3::IlluminationController::HandleNodeRecordLoaded();
}

void AVX3::Node::NewVesselKeyDetected()
{
    ::AVX3::Adjustments::HandleNewVesselKeyDetected();
    ::AVX3::Measurements::HandleNewVesselKeyDetected();
}

void AVX3::NotificationScheduler::NotificationAdded(const ScheduledNotification &notification)
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationHealed(const ScheduledNotification &notification)
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationAcknowledged(const ScheduledNotification &notification)
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationSuperseded(const ScheduledNotification &notification)
{
    (void)notification;
}

void AVX3::NotificationScheduler::NotificationRetriggered(const ScheduledNotification &notification)
{
    (void)notification;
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
    ::AVX3::EngineStateManager::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::ErrorController::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::Indicator::HandleOperatingConditionChanged(psignallingSTM, previous, current);
    ::AVX3::JetAxesManager::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::JetSetupMaster::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::JetSetupShaftEngagementManager::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::JetSetupSlave::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::MainTask::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::MuxManager::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::PropulsionOutputController::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::RemoteNotificationController::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::ShaftBrakeManager::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
    ::AVX3::StatusLamp::HandleOperatingConditionSTMStateChanged(psignallingSTM, previous, current);
}

void AVX3::OutputController::ElectricMachineIsInLocalChanged()
{
    ::AVX3::PropulsionOutputController::HandleElectricMachineIsInLocalChanged();
}

void AVX3::PropulsionLineModeSTM::StateChanged(State previous, State current)
{
    ::AVX3::EmergencyDisengageMonitor::HandlePropulsionLineModeSTMChanged(previous, current);
}

void AVX3::PropulsionLineModeSTM::SignalEmitted(Signal signal)
{
    ::AVX3::PropulsionOutputController::HandlePropulsionLineModeSignal(signal);
}

void AVX3::ShaftBrakeSTM::StateChanged(const ShaftBrakeSTM *pshaftbrake, BaseShaftBrakeSTM::State previous, BaseShaftBrakeSTM::State current)
{
    (void)pshaftbrake;
    (void)previous;
    (void)current;
}

void AVX3::ShaftBrakeSTM::SignalEmitted(const ShaftBrakeSTM *pshaftBrake, Signal signal)
{
    (void)pshaftBrake;
    (void)signal;
}

void AVX3::SystemMembership::AllRetrievedNodeDataLoaded()
{
}

void AVX3::SystemModelManager::SystemModelUpdated()
{
    ::AVX3::BatteryInputManager::HandleSystemModelUpdated();
    ::AVX3::DPInterface::HandleSystemModelUpdated();
    ::AVX3::FeedbackManager::HandleSystemModelUpdated();
    ::AVX3::FiFiDemandController::HandleSystemModelUpdated();
    ::AVX3::Leadership::HandleSystemModelUpdated();
    ::AVX3::PowertrainOutput::HandleSystemModelUpdated();
    ::AVX3::PropulsionOutputController::HandleSystemModelUpdated();
    ::AVX3::RemoteActionMonitor::HandleSystemModelUpdated();
    ::AVX3::RemoteBackupController::HandleSystemModelUpdated();
    ::AVX3::RemoteDemandController::HandleSystemModelUpdated();
    ::AVX3::RemoteElectricalSystemController::HandleSystemModelUpdated();
    ::AVX3::RemoteNotificationController::HandleSystemModelUpdated();
    ::AVX3::RemoteNotificationDelayTimers::HandleSystemModelUpdated();
    ::AVX3::Transfer::HandleSystemModelUpdated();
}

void AVX3::SystemPowerManager::SystemPowerStateUpdated(bool updateNow)
{
    ::AVX3::BatteryInputManager::MonitorBatteryInput(updateNow);
}

void AVX3::Transfer::ControlTransferredOrReasserted()
{
    ::AVX3::AutopilotController::HandleControlTransferredOrReasserted();
    ::AVX3::ControlModeManager::HandleControlTransferredOrReasserted();
    ::AVX3::FiFiDemandController::HandleControlTransferredOrReasserted();
}

void AVX3::Transition::FailedToEngageGearbox()
{
    ::AVX3::OutputController::HandleTransitionFailedToEngageGearbox();
}

void AVX3::Transition::FailedToDisengageGearbox()
{
    ::AVX3::OutputController::HandleTransitionFailedToDisengageGearbox();
}

void AVX3::Transition::FailedToEngageAuxiliaryClutch()
{
    ::AVX3::OutputController::HandleTransitionFailedToEngageAuxiliaryClutch();
}

void AVX3::Transition::FailedToDisengageAuxiliaryClutch()
{
    ::AVX3::OutputController::HandleTransitionFailedToDisengageAuxiliaryClutch();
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
    ::AVX3::JetSetupMaster::HandleGroupFunctionError(pfunction);
    ::AVX3::JetSetupShaftEngagementManager::HandleGroupFunctionError(pfunction);
    ::AVX3::Measurements::HandleRequestError(pfunction);
    ::AVX3::MeasurementsBackupManager::HandleRequestError(pfunction);
    ::HamJet::Repositories::System::AVX3Node::NodeDataManager::HandleRequestError(pfunction);
}

void HamJet::Comms::NMEA2000::GroupFunction::DispatchSuccess(GroupFunction *pfunction)
{
    ::AVX3::JetSetupMaster::HandleGroupFunctionSuccess(pfunction);
    ::AVX3::JetSetupShaftEngagementManager::HandleGroupFunctionSuccess(pfunction);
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
    ::AVX3::ErrorController::HandleSystemNetworkEstablished(networkReference);
}

void HamJet::Comms::Network::NetworkStack::SystemNetwork0Established(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    ::AVX3::ErrorController::HandleSystemNetwork0Established(networkReference);
    ::AVX3::RemoteDemandController::HandleSystemNetwork0Established(networkReference);
}

void HamJet::Comms::Network::NetworkStack::SystemNetwork1Established(HamJet::Comms::Network::NetworkPortReference networkReference)
{
    ::AVX3::ErrorController::HandleSystemNetwork1Established(networkReference);
    ::AVX3::RemoteDemandController::HandleSystemNetwork1Established(networkReference);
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
    (void)networkReference;
}

void HamJet::DataAccess::FileSystemManager::FileSystemReformatted()
{
}

void HamJet::DataAccess::NVFileSystem::DirectoryErased(File::DirectoryID directoryID)
{
    ::AVX3::Measurements::HandleDirectoryErased(directoryID);
    ::AVX3::VesselIdentityManager::HandleDirectoryErased(directoryID);
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::AdvancedControlInputUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandleAdvancedControlInputUpdated(advancedController, eventFlags);
    ::AVX3::RemoteDemandController::HandleAdvancedControlsInputUpdated(advancedController, eventFlags);
    ::AVX3::RemoteSourceTracker::HandleAdvancedControlsInputUpdated(advancedController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::AdvancedControlSetpointStatusUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteActionMonitor::HandleAdvancedControlsSetpointStatusUpdated(advancedController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::AdvancedController::HeadingAndVelocityFeedbackUpdated(AdvancedController &advancedController, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandleHeadingAndVelocityFeedbackUpdated(advancedController, eventFlags);
    ::AVX3::FeedbackManager::HandleHeadingAndVelocityFeedbackUpdated(advancedController, eventFlags);
    ::AVX3::JetModelManager::HandleHeadingAndVelocityFeedbackUpdated(advancedController, eventFlags);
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
    (void)sender;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::Autopilot::AutopilotInputsUpdated(Autopilot &autopilot, const SourceEvents &eventFlags)
{
    ::AVX3::AutopilotController::HandleAutopilotInputsUpdated(autopilot, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::AutopilotController::AutopilotStateUpdated(AutopilotController &autopilotController, const SourceEvents &eventFlags)
{
    (void)autopilotController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::AutopilotController::AutopilotFeedbackUpdated(AutopilotController &autopilotController, const SourceEvents &eventFlags)
{
    ::AVX3::AutopilotController::HandleAutopilotFeedbackUpdated(autopilotController, eventFlags);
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
    ::AVX3::PropulsionOutputController::HandleBackupPropulsionDemandUpdated(backupDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::DirectPropulsionController::DirectPropulsionControlDemandUpdated(DirectPropulsionController &owner, const SourceEvents &eventFlags)
{
    ::AVX3::PropulsionLineSourceTracker::HandleDirectPropulsionControlDemandUpdated(owner, eventFlags);
    ::AVX3::PropulsionOutputController::HandleDirectPropulsionDemandUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::DirectPropulsionController::DirectPropulsionControlOutputStateUpdated(DirectPropulsionController &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::DisplayController::DisplayButtonInputsUpdated(DisplayController &displayController, const SourceEvents &eventFlags)
{
    (void)displayController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::DisplayController::DisplayButtonAvailabilityUpdated(DisplayController &displayController, const SourceEvents &eventFlags)
{
    (void)displayController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::ElectricMachineInterface::ElectricMachineFeedbackUpdated(ElectricMachineInterface &owner, const SourceEvents &eventFlags)
{
    ::AVX3::FeedbackManager::HandleElectricMachineFeedbackUpdated(owner, eventFlags);
    ::AVX3::GearboxManager::HandleElectricMachineFeedbackUpdated(owner, eventFlags);
    ::AVX3::JetSetupShaftEngagementManager::HandleElectricMachineFeedbackUpdated(owner, eventFlags);
    ::AVX3::PowertrainOutput::HandleElectricMachineFeedbackUpdated(owner, eventFlags);
    ::AVX3::PropulsionLineSourceTracker::HandleElectricMachineFeedbackUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::ElectricalSystem::ElectricalSystemStatusUpdated(ElectricalSystem &electricalSystem, const SourceEvents &eventFlags)
{
    (void)electricalSystem;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::ElectricalSystem::ShoreChargingLockCountUpdated(ElectricalSystem &electricalSystem, const SourceEvents &eventFlags)
{
    (void)electricalSystem;
    (void)eventFlags;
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
    (void)ess;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::Engine::EngineStatusUpdated(Engine &engine, const SourceEvents &eventFlags)
{
    ::AVX3::PropulsionOutputController::HandleEngineStatusUpdated(engine, eventFlags);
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
    ::AVX3::ControlModeManager::HandleFFSStatusUpdated(eventFlags);
    ::AVX3::FFSController::HandleFFSStatusUpdated(ffsController, eventFlags);
    ::AVX3::FiFiDemandController::HandleFFSStatusUpdated(ffsController, eventFlags);
    ::AVX3::RemoteActionMonitor::HandleFFSStatusUpdated(ffsController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::FFSController::FFSExternalInputUpdated(FFSController &ffsController, const SourceEvents &eventFlags)
{
    (void)ffsController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::FireFightingControlSet::FiFiButtonInputUpdated(FireFightingControlSet &fifiControlSet, const SourceEvents &eventFlags)
{
    ::AVX3::FiFiDemandController::HandleFiFiButtonInputUpdated(fifiControlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::FireFightingControlSet::FiFiThrottleInputUpdated(FireFightingControlSet &fifiControlSet, const SourceEvents &eventFlags)
{
    ::AVX3::FiFiDemandController::HandleFiFiThrottleInputUpdated(fifiControlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::Gearbox::ControlGearboxFeedbackUpdated(Gearbox &gearbox, const SourceEvents &eventFlags)
{
    ::AVX3::EngineStateManager::HandleControlGearboxFeedbackUpdated(gearbox, eventFlags);
    ::AVX3::GearboxManager::HandleControlGearboxFeedbackUpdated(gearbox, eventFlags);
    ::AVX3::HydraulicPowerManager::HandleControlGearboxFeedbackUpdated(gearbox, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::Gearbox::GearboxShiftInhibitUpdated(Gearbox &gearbox, const SourceEvents &eventFlags)
{
    (void)gearbox;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::IOExpander::ExtendedDigitalInputUpdated(IOExpander &owner, const SourceEvents &eventFlags)
{
    ::AVX3::PropulsionLineSourceTracker::HandleExtendedDigitalInputUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::IOExpander::ExtendedAnalogInputUpdated(IOExpander &owner, const SourceEvents &eventFlags)
{
    ::AVX3::PropulsionLineSourceTracker::HandleExtendedAnalogInputUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::JetReverse::JetControlReverseFeedbackUpdated(JetReverse &owner, const SourceEvents &eventFlags)
{
    ::AVX3::FeedbackManager::HandleJetControlReverseFeedbackUpdated(owner, eventFlags);
    ::AVX3::PropulsionLineSourceTracker::HandleJetControlReverseFeedbackUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::JetReverse::JetIndicationReverseFeedbackUpdated(JetReverse &owner, const SourceEvents &eventFlags)
{
    ::AVX3::FeedbackManager::HandleJetIndicationReverseFeedbackUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::JetReverse::JetHydraulicOilSensorsUpdated(JetReverse &owner, const SourceEvents &eventFlags)
{
    ::AVX3::EngineStateManager::HandleJetHydraulicOilSensorsUpdated(owner, eventFlags);
    ::AVX3::HydraulicPowerManager::HandleJetHydraulicOilSensorsUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::JetSteering::JetControlSteeringFeedbackUpdated(JetSteering &owner, const SourceEvents &eventFlags)
{
    ::AVX3::EngineStateManager::HandleJetControlSteeringFeedbackUpdated(owner, eventFlags);
    ::AVX3::FeedbackManager::HandleJetControlSteeringFeedbackUpdated(owner, eventFlags);
    ::AVX3::GearboxManager::HandleJetControlSteeringFeedbackUpdated(owner, eventFlags);
    ::AVX3::HydraulicPowerManager::HandleJetControlSteeringFeedbackUpdated(owner, eventFlags);
    ::AVX3::PropulsionLineSourceTracker::HandleJetControlSteeringFeedbackUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::JetSteering::JetIndicationSteeringFeedbackUpdated(JetSteering &owner, const SourceEvents &eventFlags)
{
    ::AVX3::FeedbackManager::HandleJetIndicationSteeringFeedbackUpdated(owner, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::JetSteering::JetBearingOilSensorsUpdated(JetSteering &owner, const SourceEvents &eventFlags)
{
    (void)owner;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::LocalDemandController::LocalPropulsionDemandUpdated(LocalDemandController &localDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::PropulsionOutputController::HandleLocalPropulsionDemandUpdated(localDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::NavigationControlSet::NavigationControlInputsUpdated(NavigationControlSet &controlSet, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandleNavigationInputsUpdated(controlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::NotificationIndicator::IndicatedNotificationUpdated(NotificationIndicator &notificationIndicator, const SourceEvents &eventFlags)
{
    (void)notificationIndicator;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::RemoteGearboxInputUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteDemandController::HandleRemoteGearboxInputUpdated(operatorHMI, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::HybridConsoleInputUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    ::AVX3::VesselPowerDirector::HandleHybridConsoleInputUpdated(operatorHMI, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::HybridInputUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    ::AVX3::VesselPowerDirector::HandleHybridInputUpdated(operatorHMI, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::ElectricalSystemControlInputUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteElectricalSystemController::HandleElectricalSystemControlInputUpdated(operatorHMI, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::AlarmAcknowledgementUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteNotificationController::HandleAlarmAcknowledgementUpdated(operatorHMI, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::RemoteBackupInputsUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteBackupController::HandleRemoteBackupInputsUpdated(operatorHMI, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::OperatorHMI::AlarmResetUpdated(OperatorHMI &operatorHMI, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteElectricalSystemController::HandleAlarmResetUpdated(operatorHMI, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionErrorController::PropulsionLineErrorListUpdated(PropulsionErrorController &propulsionErrorController, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandlePropulsionLineErrorListUpdated(propulsionErrorController, eventFlags);
    ::AVX3::FFSController::HandlePropulsionLineErrorListUpdated(propulsionErrorController, eventFlags);
    ::AVX3::RemoteActionMonitor::HandlePropulsionLineErrorListUpdated(propulsionErrorController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionErrorController::BackupErrorListUpdated(PropulsionErrorController &propulsionErrorController, const SourceEvents &eventFlags)
{
    (void)propulsionErrorController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::PropulsionLineModeUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandlePropulsionLineModeUpdated(eventFlags);
    ::AVX3::JetSetupSlave::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
    ::AVX3::PowertrainOutput::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
    ::AVX3::PropulsionOutputController::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
    ::AVX3::RemoteActionMonitor::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
    ::AVX3::RemoteDemandController::HandlePropulsionLineModeUpdated(propulsionLine, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::IndicationFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    (void)propulsionLine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::ControlThrottleFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    (void)propulsionLine;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::ControlShaftEngagementFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    ::AVX3::PropulsionOutputController::HandleControlShaftEngagementFeedbackUpdated(propulsionLine, eventFlags);
    ::AVX3::RemoteActionMonitor::HandleControlShaftEngagementFeedbackUpdated(propulsionLine, eventFlags);
    ::AVX3::RemoteDemandController::HandleControlShaftEngagementFeedbackUpdated(propulsionLine, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionLine::DirectSurfaceControlFeedbackUpdated(PropulsionLine &propulsionLine, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteBackupController::HandleDirectSurfaceControlFeedbackUpdated(eventFlags);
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
    ::AVX3::PropulsionLineCounters::HandleJetOperatingTimeUpdated(propulsionLine, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::PropulsionOutputUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    ::AVX3::EngineStateManager::HandlePropulsionOutputUpdated(propulsionOutputController, eventFlags);
    ::AVX3::JetAxesManager::HandlePropulsionOutputUpdated(propulsionOutputController, eventFlags);
    ::AVX3::PropulsionOutputController::HandlePropulsionOutputUpdated(propulsionOutputController, eventFlags);
    ::AVX3::ThrottleManager::HandlePropulsionOutputUpdated(propulsionOutputController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::PowertrainOutputUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    ::AVX3::EngineStateManager::HandlePowertrainOutputUpdated(propulsionOutputController, eventFlags);
    ::AVX3::GearboxManager::HandlePowertrainOutputUpdated(propulsionOutputController, eventFlags);
    ::AVX3::PropulsionOutputController::HandlePowertrainOutputUpdated(propulsionOutputController, eventFlags);
    ::AVX3::RemoteBackupController::HandlePowertrainOutputUpdated(propulsionOutputController, eventFlags);
    ::AVX3::RemoteDemandController::HandlePowertrainOutputUpdated(propulsionOutputController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::PropulsionControlResponseUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    (void)propulsionOutputController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::PropulsionOutputController::ElectricMachineOutputUpdated(PropulsionOutputController &propulsionOutputController, const SourceEvents &eventFlags)
{
    (void)propulsionOutputController;
    (void)eventFlags;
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
    ::AVX3::ControlModeManager::HandleTakeControlInputUpdated(controlSet, eventFlags);
    ::AVX3::Transfer::HandleTakeControlInputUpdated(controlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::DemandSync(RemoteController &remoteController)
{
    ::AVX3::RemoteDemandController::HandleDemandSync(remoteController);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::FeedbackSync(RemoteController &remoteController)
{
    ::AVX3::AutopilotController::HandleFeedbackSync(remoteController);
    ::AVX3::RemoteDemandController::HandleFeedbackSync(remoteController);
    ::AVX3::RemoteFeedbackManager::HandleFeedbackSync(remoteController);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::TakeControlAvailableUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::RemoteAvailabilityUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::RemoteHybridAvailabilityUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::RemoteElectricalSystemControlAvailabilityUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::VesselStatusUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::InControlSetUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::AuxiliaryRelayManager::HandleInControlSetUpdated(remoteController, eventFlags);
    ::AVX3::Transfer::HandleInControlSetUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::DPxIsAllowedFlagsUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::DPInterface::HandleDPxIsAllowedFlagsUpdated(remoteController, eventFlags);
    ::AVX3::PropulsionOutputController::HandleDPxIsAllowedFlagsUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::ControlTransferLockedUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::Transfer::HandleControlTransferLockedUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::RemoteNotificationLevelUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::AreaIlluminationUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::LampTestsUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::ControlModeAndActionUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandleControlModeAndActionUpdated(remoteController, eventFlags);
    ::AVX3::FiFiDemandController::HandleControlModeAndActionUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::ControlMethodUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::FeedbackManager::HandleControlMethodUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::ThrustScalingFactorUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    (void)remoteController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteController::AutomaticShaftEngagementEnabledUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::PropulsionOutputController::HandleAutomaticShaftEngagementEnabledUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteController::VesselPowerModeUpdated(RemoteController &remoteController, const SourceEvents &eventFlags)
{
    ::AVX3::OutputController::HandleVesselPowerModeUpdated(remoteController, eventFlags);
    ::AVX3::VesselPowerDirector::HandleVesselPowerModeUpdated(remoteController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteCommonDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    (void)remoteDemandController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteBackupControlUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteActionMonitor::HandleRemoteBackupControlUpdated(remoteDemandController, eventFlags);
    ::AVX3::RemoteBackupController::HandleRemoteBackupControlUpdated(remoteDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteGearboxDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteDemandController::HandleRemoteGearboxDemandUpdated(remoteDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemotePropulsionDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::EngineStateManager::HandleRemotePropulsionDemandUpdated(remoteDemandController, eventFlags);
    ::AVX3::PropulsionLineSourceTracker::HandleRemoteDemandUpdated(remoteDemandController, eventFlags);
    ::AVX3::PropulsionOutputController::HandleRemotePropulsionDemandUpdated(remoteDemandController, eventFlags);
    ::AVX3::RemoteBackupController::HandleRemotePropulsionDemandUpdated(remoteDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteBackupPropulsionDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    (void)remoteDemandController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::RemoteBackupOpenLoopControlUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    (void)remoteDemandController;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::RemoteDemandController::FiFiDemandUpdated(RemoteDemandController &remoteDemandController, const SourceEvents &eventFlags)
{
    ::AVX3::FFSController::HandleFiFiDemandUpdated(remoteDemandController, eventFlags);
    ::AVX3::FiFiDemandController::HandleFiFiDemandUpdated(remoteDemandController, eventFlags);
    ::AVX3::RemoteDemandController::HandleFiFiDemandUpdated(remoteDemandController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteErrorController::RemoteErrorListUpdated(RemoteErrorController &remoteErrorController, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandleRemoteErrorListUpdated(remoteErrorController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::RemoteNotificationController::RemoteNotificationListUpdated(RemoteNotificationController &remoteNotificationController, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteNotificationController::HandleRemoteNotificationListUpdated(remoteNotificationController, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::SharedGearboxInput::SharedGearboxInputUpdated(SharedGearboxInput &sharedGearboxInput, const SourceEvents &eventFlags)
{
    ::AVX3::RemoteDemandController::HandleSharedGearboxInputUpdated(sharedGearboxInput, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::StandardControlSet::StandardControlDualInputUpdated(DualInput &dualInput, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandleStandardDualInputUpdated(dualInput, eventFlags);
    ::AVX3::RemoteActionMonitor::HandleStandardControlDualInputUpdated(dualInput, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::StandardControlSet::StandardControlSteeringInputUpdated(StandardControlSet &controlSet, const SourceEvents &eventFlags)
{
    ::AVX3::AutopilotController::HandleStandardControlSteeringInputUpdated(controlSet, eventFlags);
    ::AVX3::ControlModeManager::HandleStandardSteeringInputUpdated(controlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::SupportInterface::WifiAccessPointUpdated(SupportInterface &supportInterface, const SourceEvents &eventFlags)
{
    (void)supportInterface;
    (void)eventFlags;
}

void HamJet::Models::SystemModels::AVX3::TargetedControlSet::TargetedControlInputsUpdated(TargetedControlSet &controlSet, const SourceEvents &eventFlags)
{
    ::AVX3::AutopilotController::HandleTargetedInputsUpdated(controlSet, eventFlags);
    ::AVX3::ControlModeManager::HandleTargetedInputsUpdated(controlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet::ThreeAxisButtonInputsUpdated(ThreeAxisControlSet &controlSet, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandleThreeAxisButtonInputsUpdated(controlSet, eventFlags);
    ::AVX3::ThreeAxisControlSetProcessor::HandleThreeAxisButtonInputsUpdated(controlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::ThreeAxisControlSet::ThreeAxisControlInputsUpdated(ThreeAxisControlSet &controlSet, const SourceEvents &eventFlags)
{
    ::AVX3::ControlModeManager::HandleThreeAxisInputsUpdated(controlSet, eventFlags);
    ::AVX3::RemoteActionMonitor::HandleThreeAxisControlInputsUpdated(controlSet, eventFlags);
}

void HamJet::Models::SystemModels::AVX3::UserHMI::IlluminationInputUpdated(UserHMI &userHMI, const SourceEvents &eventFlags)
{
    ::AVX3::IlluminationController::HandleIlluminationInputUpdated(userHMI, eventFlags);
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
    ::AVX3::MembershipManager::UpdateSystemKey(newBindingKey);
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeFaultsChanged(const HamJet::Models::SystemModels::AVX3::Node &node, HamJet::Protocols::ISO11783Protocol::Address sourceAddress, HamJet::Comms::Network::NetworkPortReference sourceNetwork)
{
    ::AVX3::ControlModeManager::HandleNodeFaultsChanged(node, sourceAddress, sourceNetwork);
    ::AVX3::FiFiDemandController::HandleNodeFaultsChanged(node, sourceAddress, sourceNetwork);
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeAddressChanged(const HamJet::Models::SystemModels::AVX3::Node &node, HamJet::Protocols::ISO11783Protocol::Address newAddress, HamJet::Comms::Network::NetworkPortReference sourceNetwork)
{
    (void)node;
    (void)newAddress;
    (void)sourceNetwork;
}

void HamJet::SystemAccess::AVX3::NodeTracker::NodeTrackerCleared()
{
    ::AVX3::MeasurementsBackupManager::HandleNodeTrackerCleared();
}

