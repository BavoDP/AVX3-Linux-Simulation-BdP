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
#include "../../../Common/Interface/AIO.h"
#include "../../../Common/Interface/AdjustmentsOwner.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/DIO.h"
#include "../../../Common/Interface/ErrorController.h"
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/Leadership.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/Measurements.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/MuxManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/PerformanceMonitor.h"
#include "../../../Common/Interface/PowerMonitor.h"
#include "../../../Common/Interface/PowerSupplyManager.h"
#include "../../../Common/Interface/StatusLamp.h"
#include "../../../Common/Interface/Watchdog.h"
#include "../../../PropulsionControlCommon/Interface/AuxiliaryRelayManager.h"
#include "../../../PropulsionControlCommon/Interface/DPInterface.h"
#include "../../../PropulsionControlCommon/Interface/EmergencyDisengageMonitor.h"
#include "../../../PropulsionControlCommon/Interface/EngineStateManager.h"
#include "../../../PropulsionControlCommon/Interface/FFSController.h"
#include "../../../PropulsionControlCommon/Interface/FeedbackManager.h"
#include "../../../PropulsionControlCommon/Interface/GearboxManager.h"
#include "../../../PropulsionControlCommon/Interface/HydraulicPowerManager.h"
#include "../../../PropulsionControlCommon/Interface/JetSetupShaftEngagementManager.h"
#include "../../../PropulsionControlCommon/Interface/OutputMonitorManager.h"
#include "../../../PropulsionControlCommon/Interface/PropulsionLineCounters.h"
#include "../../../PropulsionControlCommon/Interface/PropulsionLineIOExpander.h"
#include "../../../PropulsionControlCommon/Interface/PropulsionOutputController.h"
#include "../../../PropulsionControlCommon/Interface/ShaftBrakeManager.h"
#include "../../../PropulsionControlCommon/Interface/SystemPowerManager.h"
#include "../../../PropulsionControlCommon/Interface/ThrottleManager.h"
#include "../PCULocalUnitIdentityReporter.h"
#include "../PCUPropulsionLineUnitMonitor.h"
#include "../PCUmainPowerMonitor.h"
#include "../PropulsionLineModelManager.h"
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
                AVX3::EmergencyDisengageMonitor::Poll();
            }
            if ((counter % 50) == 4)
            {
                AVX3::FFSController::Tick();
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
                AVX3::PCUmainPowerMonitor::Poll();
            }
            if ((counter % 50) == 8)
            {
                AVX3::Watchdog::Tick();
            }
            if ((counter % 50) == 9)
            {
                HamJet::SystemAccess::AVX3::NodeTracker::Tick();
            }
            if ((counter % 100) == 10)
            {
                AVX3::AdjustmentsOwner::Tick();
            }
            if ((counter % 100) == 11)
            {
                AVX3::AIO::Flush();
            }
            if ((counter % 100) == 12)
            {
                AVX3::AuxiliaryRelayManager::Tick();
            }
            if ((counter % 100) == 13)
            {
                AVX3::DIO::Flush();
            }
            if ((counter % 100) == 14)
            {
                AVX3::DPInterface::Tick();
            }
            if ((counter % 100) == 15)
            {
                AVX3::EngineStateManager::UpdateEngineRPMSensor();
            }
            if ((counter % 100) == 16)
            {
                AVX3::ErrorController::Poll();
            }
            if ((counter % 100) == 17)
            {
                AVX3::FaultMonitor::Poll();
            }
            if ((counter % 100) == 18)
            {
                AVX3::FeedbackManager::SendControlFeedback();
            }
            if ((counter % 100) == 19)
            {
                AVX3::FeedbackManager::SendIndicationFeedback();
            }
            if ((counter % 100) == 20)
            {
                AVX3::FeedbackManager::CheckForFreewheeling();
            }
            if ((counter % 100) == 21)
            {
                AVX3::FlashableIndicator::TickAll();
            }
            if ((counter % 100) == 22)
            {
                AVX3::GearboxManager::UpdateHardware();
            }
            if ((counter % 100) == 23)
            {
                AVX3::HydraulicPowerManager::Tick();
            }
            if ((counter % 100) == 24)
            {
                AVX3::JetSetupShaftEngagementManager::TickJetSetupShaftEngagement();
            }
            if ((counter % 100) == 25)
            {
                AVX3::Measurements::Tick();
            }
            if ((counter % 100) == 26)
            {
                AVX3::MuxManager::Tick();
            }
            if ((counter % 100) == 27)
            {
                AVX3::OutputMonitorManager::Tick();
            }
            if ((counter % 100) == 28)
            {
                AVX3::PropulsionLineIOExpander::SendPropulsionLineExtendedOutput();
            }
            if ((counter % 100) == 29)
            {
                AVX3::PropulsionLineModelManager::Tick();
            }
            if ((counter % 100) == 30)
            {
                AVX3::PropulsionOutputController::UpdateAndSendPropulsionLineOutput();
            }
            if ((counter % 100) == 31)
            {
                AVX3::PropulsionOutputController::MonitorExpiries();
            }
            if ((counter % 100) == 32)
            {
                AVX3::PropulsionOutputController::SendNextStatusMessage();
            }
            if ((counter % 100) == 33)
            {
                AVX3::ShaftBrakeManager::Tick();
            }
            if ((counter % 100) == 34)
            {
                AVX3::SystemPowerManager::MonitorSystemPowerState();
            }
            if ((counter % 100) == 35)
            {
                AVX3::ThrottleManager::MonitorExpiries();
            }
            if ((counter % 100) == 36)
            {
                AVX3::ThrottleManager::MonitorThrottles();
            }
            if ((counter % 100) == 37)
            {
                HamJet::Repositories::System::AVX3Node::NodeDataManager::Tick();
            }
            if ((counter % 200) == 38)
            {
                AVX3::EngineStateManager::Tick();
            }
            if ((counter % 200) == 39)
            {
                AVX3::PCUPropulsionLineUnitMonitor::AnnounceNextNotOKUnit();
            }
            if ((counter % 200) == 40)
            {
                AVX3::StatusLamp::Tick();
            }
            if ((counter % 250) == 41)
            {
                AVX3::DPInterface::TickStatus();
            }
            if ((counter % 500) == 42)
            {
                AVX3::EngineStateManager::UpdateECUBasedEngineState();
            }
            if ((counter % 500) == 43)
            {
                AVX3::GearboxManager::Tick();
            }
            if ((counter % 500) == 44)
            {
                HamJet::Comms::DataLink::NodeMonitor::Tick();
            }
            if ((counter % 1000) == 45)
            {
                AVX3::Measurements::SendStatus();
            }
            if ((counter % 1000) == 46)
            {
                AVX3::MembershipManager::SendSystemCredentials();
            }
            if ((counter % 1000) == 47)
            {
                AVX3::PCULocalUnitIdentityReporter::SendNextLocalUnitIdentityMessage();
            }
            if ((counter % 1000) == 48)
            {
                AVX3::PCUPropulsionLineUnitMonitor::UpdateExpectedUnitStatus();
            }
            if ((counter % 1000) == 49)
            {
                AVX3::PerformanceMonitor::Tick();
            }
            if ((counter % 1000) == 50)
            {
                AVX3::PowerMonitor::Tick();
            }
            if ((counter % 1000) == 51)
            {
                AVX3::PropulsionLineCounters::Tick();
            }
            if ((counter % 1000) == 52)
            {
                AVX3::PropulsionOutputController::SendHybridModeLimits();
            }
            if ((counter % 1000) == 53)
            {
                AVX3::PropulsionOutputController::SendPowertrainLimits();
            }
            if ((counter % 2000) == 54)
            {
                AVX3::PowerSupplyManager::Tick();
            }
            if ((counter % 3000) == 55)
            {
                AVX3::PCUPropulsionLineUnitMonitor::StartNextAnnouncementCycle();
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
                HamJet::Comms::DataLink::TXCANFramePool::Cleanup();
            }
            if ((counter % 50) == 1)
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

