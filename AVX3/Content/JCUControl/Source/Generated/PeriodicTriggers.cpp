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
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/Measurements.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/MuxManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/ParameterManagerTemp.h"
#include "../../../Common/Interface/PerformanceMonitor.h"
#include "../../../Common/Interface/PowerMonitor.h"
#include "../../../Common/Interface/StatusLamp.h"
#include "../../../Common/Interface/Watchdog.h"
#include "../../../JetControlCommon/Interface/JetAxesManager.h"
#include "../../../JetControlCommon/Interface/JetLocationLamp.h"
#include "../../../JetControlCommon/Interface/JetOilMonitor.h"
#include "../../../JetControlCommon/Interface/JetShaftSpeedMonitor.h"
#include "../JCUmainPowerMonitor.h"
#include "../JetControlModelManager.h"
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
                AVX3::JetAxesManager::TickAxisOverrrides();
            }
            if ((counter % 10) == 2)
            {
                AVX3::MembershipManager::CheckTimers();
            }
            if ((counter % 50) == 3)
            {
                AVX3::JetOilMonitor::Tick();
            }
            if ((counter % 50) == 4)
            {
                AVX3::Pacemaker::Tick();
            }
            if ((counter % 50) == 5)
            {
                AVX3::Watchdog::Tick();
            }
            if ((counter % 50) == 6)
            {
                HamJet::SystemAccess::AVX3::NodeTracker::Tick();
            }
            if ((counter % 100) == 7)
            {
                AVX3::FaultMonitor::Poll();
            }
            if ((counter % 100) == 8)
            {
                AVX3::FlashableIndicator::TickAll();
            }
            if ((counter % 100) == 9)
            {
                AVX3::JetControlModelManager::Tick();
            }
            if ((counter % 100) == 10)
            {
                AVX3::JetShaftSpeedMonitor::Update();
            }
            if ((counter % 100) == 11)
            {
                AVX3::Measurements::Tick();
            }
            if ((counter % 100) == 12)
            {
                AVX3::MuxManager::Tick();
            }
            if ((counter % 100) == 13)
            {
                AVX3::ParameterManager::Tick();
            }
            if ((counter % 100) == 14)
            {
                HamJet::Repositories::System::AVX3Node::NodeDataManager::Tick();
            }
            if ((counter % 200) == 15)
            {
                AVX3::StatusLamp::Tick();
            }
            if ((counter % 500) == 16)
            {
                HamJet::Comms::DataLink::NodeMonitor::Tick();
            }
            if ((counter % 1000) == 17)
            {
                AVX3::JCUmainPowerMonitor::Poll();
            }
            if ((counter % 1000) == 18)
            {
                AVX3::JetLocationLamp::Tick();
            }
            if ((counter % 1000) == 19)
            {
                AVX3::Measurements::SendStatus();
            }
            if ((counter % 1000) == 20)
            {
                AVX3::MembershipManager::SendSystemCredentials();
            }
            if ((counter % 1000) == 21)
            {
                AVX3::PerformanceMonitor::Tick();
            }
            if ((counter % 1000) == 22)
            {
                AVX3::PowerMonitor::Tick();
            }

            if (++counter == 1000)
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
            if ((counter % 10) == 0)
            {
                AVX3::JetAxesManager::StepAxisSupervisors();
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

