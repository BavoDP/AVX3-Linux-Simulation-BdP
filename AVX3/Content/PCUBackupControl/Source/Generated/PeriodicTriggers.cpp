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
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/ErrorController.h"
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/Leadership.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/PerformanceMonitor.h"
#include "../../../Common/Interface/PowerMonitor.h"
#include "../../../Common/Interface/StatusLamp.h"
#include "../../../Common/Interface/Watchdog.h"
#include "../BackupAvailabilityManager.h"
#include "../BackupDemandController.h"
#include "../BackupIndicationController.h"
#include "../BackupModelManager.h"
#include "../BackupNotificationController.h"
#include "../FrameTunnelManager.h"
#include "../PCUBackupControlUnitMonitor.h"
#include "../PCUbackupPowerMonitor.h"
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
                AVX3::BackupIndicationController::SendJetAxesIndication();
            }
            if ((counter % 50) == 4)
            {
                AVX3::BackupNotificationController::Poll();
            }
            if ((counter % 50) == 5)
            {
                AVX3::Leadership::SendLeadershipStatus();
            }
            if ((counter % 50) == 6)
            {
                AVX3::Pacemaker::Tick();
            }
            if ((counter % 50) == 7)
            {
                AVX3::Watchdog::Tick();
            }
            if ((counter % 50) == 8)
            {
                HamJet::SystemAccess::AVX3::NodeTracker::Tick();
            }
            if ((counter % 100) == 9)
            {
                AVX3::BackupAvailabilityManager::SendAllBackupAvailabilityIndication();
            }
            if ((counter % 100) == 10)
            {
                AVX3::BackupDemandController::Tick();
            }
            if ((counter % 100) == 11)
            {
                AVX3::BackupIndicationController::SendPropulsionLineIndication();
            }
            if ((counter % 100) == 12)
            {
                AVX3::BackupIndicationController::SendGearboxIndication();
            }
            if ((counter % 100) == 13)
            {
                AVX3::BackupModelManager::Tick();
            }
            if ((counter % 100) == 14)
            {
                AVX3::ErrorController::Poll();
            }
            if ((counter % 100) == 15)
            {
                AVX3::FaultMonitor::Poll();
            }
            if ((counter % 100) == 16)
            {
                AVX3::FlashableIndicator::TickAll();
            }
            if ((counter % 100) == 17)
            {
                AVX3::PCUbackupPowerMonitor::Poll();
            }
            if ((counter % 100) == 18)
            {
                HamJet::Repositories::System::AVX3Node::NodeDataManager::Tick();
            }
            if ((counter % 200) == 19)
            {
                AVX3::PCUBackupControlUnitMonitor::AnnounceNextNotOKUnit();
            }
            if ((counter % 200) == 20)
            {
                AVX3::StatusLamp::Tick();
            }
            if ((counter % 500) == 21)
            {
                HamJet::Comms::DataLink::NodeMonitor::Tick();
            }
            if ((counter % 1000) == 22)
            {
                AVX3::BackupAvailabilityManager::Tick();
            }
            if ((counter % 1000) == 23)
            {
                AVX3::MembershipManager::SendSystemCredentials();
            }
            if ((counter % 1000) == 24)
            {
                AVX3::PCUBackupControlUnitMonitor::UpdateExpectedUnitStatus();
            }
            if ((counter % 1000) == 25)
            {
                AVX3::PerformanceMonitor::Tick();
            }
            if ((counter % 1000) == 26)
            {
                AVX3::PowerMonitor::Tick();
            }
            if ((counter % 3000) == 27)
            {
                AVX3::PCUBackupControlUnitMonitor::StartNextAnnouncementCycle();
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
                AVX3::FrameTunnelManager::TickFrameTunnels();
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

