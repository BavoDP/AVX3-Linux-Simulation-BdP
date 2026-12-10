///
/// Automagically generated - Do not edit!
///
/// Generator:
///     BuildTools/CodeGen/AttributeBasedCodeGen/Source/PeriodicTriggerGen.py
/// XML Model:
///     BuildTools/CodeGen/AttributeBasedCodeGen/Source/PeriodicTriggerCodeModel.py
/// Generator Command Line:
///     -t ../../BuildTools/CodeGen/AttributeBasedCodeGen/Templates/PeriodicTriggers.cpp.tmpl -o Source/Generated/PeriodicTriggers.cpp Source/Generated/Attributes.xml
///
/// $generated
///

// Includes

#include "../../../../Platform/AVX3NodeDataStore/Interface/AVX3NodeDataStore/NodeDataManager.h"
#include "../../../../Platform/AVX3SystemAccess/AVX3SystemTracking/Interface/AVX3SystemTracking/NodeTracker.h"
#include "../../../../Platform/HJDataLinkComms/Interface/HJDataLinkComms/CANFramePool.h"
#include "../../../../Platform/HJDataLinkComms/Interface/HJDataLinkComms/NodeMonitor.h"
#include "../../../../Platform/HJNetworkComms/Interface/HJNetworkComms/NetworkService.h"
#include "../../../../Platform/HamRTime/Interface/HamRTime/Timing/TimerManager.h"
#include "../../../Common/Interface/AdjustmentsOwner.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/ErrorController.h"
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/Leadership.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/Measurements.h"
#include "../../../Common/Interface/MeasurementsBackupManager.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/PerformanceMonitor.h"
#include "../../../Common/Interface/PowerMonitor.h"
#include "../../../Common/Interface/PowerSupplyManager.h"
#include "../../../Common/Interface/Watchdog.h"
#include "../../../VesselControlCommon/Interface/AutopilotController.h"
#include "../../../VesselControlCommon/Interface/ControlModeManager.h"
#include "../../../VesselControlCommon/Interface/ControlSyncManager.h"
#include "../../../VesselControlCommon/Interface/FiFiDemandController.h"
#include "../../../VesselControlCommon/Interface/IlluminationController.h"
#include "../../../VesselControlCommon/Interface/RemoteAvailabilityManager.h"
#include "../../../VesselControlCommon/Interface/RemoteBackupController.h"
#include "../../../VesselControlCommon/Interface/RemoteDemandController.h"
#include "../../../VesselControlCommon/Interface/RemoteElectricalSystemController.h"
#include "../../../VesselControlCommon/Interface/RemoteFeedbackManager.h"
#include "../../../VesselControlCommon/Interface/RemoteNotificationController.h"
#include "../../../VesselControlCommon/Interface/Transfer.h"
#include "../../../VesselControlCommon/Interface/UnitReplacementMonitor.h"
#include "../../../VesselControlCommon/Interface/VesselPowerDirector.h"
#include "../../../VesselControlCommon/Interface/VesselStatusReporter.h"
#include "../ParametersBackupStore.h"
#include "../RemoteModelManager.h"
#include "../VCUControlUnitMonitor.h"
#include "../VCUmainPowerMonitor.h"
#include "HamRTime/Diagnostics/Debug.h"

// Defines & Macros

// Types

// External Data & Functions

// Global data

// Constant Data

// Local Data

// Local Functions


bool AVX3::CommandTask::CommandTick(uint32_t tickCount, uint32_t &tickID)
{
    static bool first = true;
    static uint32_t previous = 0;
    static uint32_t counter = 0;
    
    if (first)
    {
        previous = tickCount;
        counter = 0;
        first = false;
        return false;
    }
    else
    {
        if (previous != tickCount)
        {
            tickID = counter;
            if ((counter % 1) == 0)
            {
                HamJet::RTE::Timing::TimerManager::TickAll();
            }
            if ((counter % 10) == 1)
            {
                AVX3::Leadership::Tick();
            }
            if ((counter % 10) == 2)
            {
                AVX3::MembershipManager::CheckTimers();
            }
            if ((counter % 50) == 3)
            {
                AVX3::AutopilotController::MonitorSteeringAvailable();
            }
            if ((counter % 50) == 4)
            {
                AVX3::Leadership::SendLeadershipStatus();
            }
            if ((counter % 50) == 5)
            {
                AVX3::Pacemaker::Tick();
            }
            if ((counter % 50) == 6)
            {
                AVX3::RemoteElectricalSystemController::Tick();
            }
            if ((counter % 50) == 7)
            {
                AVX3::RemoteNotificationController::Poll();
            }
            if ((counter % 50) == 8)
            {
                AVX3::VCUControlUnitMonitor::AnnounceNextNotOKUnit();
            }
            if ((counter % 50) == 9)
            {
                AVX3::Watchdog::Tick();
            }
            if ((counter % 50) == 10)
            {
                HamJet::SystemAccess::AVX3::NodeTracker::Tick();
            }
            if ((counter % 100) == 11)
            {
                AVX3::AdjustmentsOwner::Tick();
            }
            if ((counter % 100) == 12)
            {
                AVX3::AutopilotController::SendAutopilotFeedback();
            }
            if ((counter % 100) == 13)
            {
                AVX3::AutopilotController::PollAutopilotFaults();
            }
            if ((counter % 100) == 14)
            {
                AVX3::ControlModeManager::Tick();
            }
            if ((counter % 100) == 15)
            {
                AVX3::ErrorController::Poll();
            }
            if ((counter % 100) == 16)
            {
                AVX3::FaultMonitor::Poll();
            }
            if ((counter % 100) == 17)
            {
                AVX3::FiFiDemandController::SendFiFiDemand();
            }
            if ((counter % 100) == 18)
            {
                AVX3::FlashableIndicator::TickAll();
            }
            if ((counter % 100) == 19)
            {
                AVX3::Measurements::Tick();
            }
            if ((counter % 100) == 20)
            {
                AVX3::MeasurementsBackupManager::Poll();
            }
            if ((counter % 100) == 21)
            {
                AVX3::ParametersBackupStore::Poll();
            }
            if ((counter % 100) == 22)
            {
                AVX3::RemoteBackupController::SendVesselControlStatus();
            }
            if ((counter % 100) == 23)
            {
                AVX3::RemoteDemandController::CheckThreeAxisControlSetupCommandState();
            }
            if ((counter % 100) == 24)
            {
                AVX3::RemoteDemandController::Tick();
            }
            if ((counter % 100) == 25)
            {
                AVX3::RemoteModelManager::Tick();
            }
            if ((counter % 100) == 26)
            {
                AVX3::VCUmainPowerMonitor::Poll();
            }
            if ((counter % 100) == 27)
            {
                AVX3::VesselPowerDirector::Tick();
            }
            if ((counter % 100) == 28)
            {
                HamJet::Repositories::System::AVX3Node::NodeDataManager::Tick();
            }
            if ((counter % 100) == 29)
            {
                AVX3::RemoteAvailabilityManager::SendRemoteAvailabilityIndication();
            }
            if ((counter % 200) == 30)
            {
                AVX3::IlluminationController::Tick();
            }
            if ((counter % 500) == 31)
            {
                AVX3::Transfer::Tick();
            }
            if ((counter % 500) == 32)
            {
                HamJet::Comms::DataLink::NodeMonitor::Tick();
            }
            if ((counter % 1000) == 33)
            {
                AVX3::Measurements::SendStatus();
            }
            if ((counter % 1000) == 34)
            {
                AVX3::MembershipManager::SendSystemCredentials();
            }
            if ((counter % 1000) == 35)
            {
                AVX3::PerformanceMonitor::Tick();
            }
            if ((counter % 1000) == 36)
            {
                AVX3::PowerMonitor::Tick();
            }
            if ((counter % 1000) == 37)
            {
                AVX3::RemoteFeedbackManager::Tick();
            }
            if ((counter % 1000) == 38)
            {
                AVX3::UnitReplacementMonitor::Tick();
            }
            if ((counter % 1000) == 39)
            {
                AVX3::VCUControlUnitMonitor::UpdateExpectedUnitStatus();
            }
            if ((counter % 1000) == 40)
            {
                AVX3::VesselStatusReporter::Tick();
            }
            if ((counter % 2000) == 41)
            {
                AVX3::PowerSupplyManager::Tick();
            }
            if ((counter % 3000) == 42)
            {
                AVX3::VCUControlUnitMonitor::StartNextAnnouncementCycle();
            }

            if (++counter == 3000)
            {
                counter = 0;
            }
            
            return (++previous != tickCount);
        }
        else
        {
            return false;
        }
    }
}

bool AVX3::MainTask::TimerTick(uint32_t tickCount, uint32_t &tickID)
{
    static bool first = true;
    static uint32_t previous = 0;
    static uint32_t counter = 0;
    
    if (first)
    {
        previous = tickCount;
        counter = 0;
        first = false;
        return false;
    }
    else
    {
        if (previous != tickCount)
        {
            tickID = counter;
            if ((counter % 50) == 0)
            {
                AVX3::ControlSyncManager::Tick();
            }
            if ((counter % 50) == 1)
            {
                HamJet::Comms::DataLink::TXCANFramePool::Cleanup();
            }
            if ((counter % 50) == 2)
            {
                HamJet::Comms::Network::NetworkService::TickPorts();
            }

            if (++counter == 50)
            {
                counter = 0;
            }
            
            return (++previous != tickCount);
        }
        else
        {
            return false;
        }
    }
}

