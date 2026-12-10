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
#include "../../../Common/Interface/EIUethPowerMonitor.h"
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/PerformanceMonitor.h"
#include "../../../Common/Interface/PowerMonitor.h"
#include "../../../Common/Interface/StatusLamp.h"
#include "../../../Common/Interface/TimeServer.h"
#include "../../../Common/Interface/Watchdog.h"
#include "../TransfluidControlInterface.h"
#include "../TransfluidSystemModelManager.h"
#include "../XCIUControlInterfaceModelManager.h"
#include "../XCPAlarmManager.h"
#include "../XCPAssociatedInputManager.h"
#include "../XCPComponentManager.h"
#include "../XCPElectricalSystemErrorManager.h"
#include "../XCPInputManager.h"
#include "../XCPOutputManager.h"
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
                AVX3::MembershipManager::CheckTimers();
            }
            if ((counter % 25) == 2)
            {
                AVX3::XCPAlarmManager::TickAlarms();
            }
            if ((counter % 25) == 3)
            {
                AVX3::XCPElectricalSystemErrorManager::Tick();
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
                AVX3::XCPOutputManager::SendSupplyStatus();
            }
            if ((counter % 50) == 7)
            {
                AVX3::XCPOutputManager::SendAllControlSetFeedback();
            }
            if ((counter % 50) == 8)
            {
                AVX3::XCPOutputManager::SendAllOperatingPositionStatus();
            }
            if ((counter % 50) == 9)
            {
                HamJet::SystemAccess::AVX3::NodeTracker::Tick();
            }
            if ((counter % 100) == 10)
            {
                AVX3::FaultMonitor::Poll();
            }
            if ((counter % 100) == 11)
            {
                AVX3::FlashableIndicator::TickAll();
            }
            if ((counter % 100) == 12)
            {
                AVX3::TransfluidControlInterface::SendExternalHybridFeedback();
            }
            if ((counter % 100) == 13)
            {
                AVX3::TransfluidSystemModelManager::Tick();
            }
            if ((counter % 100) == 14)
            {
                AVX3::XCIUControlInterfaceModelManager::Tick();
            }
            if ((counter % 100) == 15)
            {
                AVX3::XCPAlarmManager::TickAlarmText();
            }
            if ((counter % 100) == 16)
            {
                AVX3::XCPAssociatedInputManager::Tick();
            }
            if ((counter % 100) == 17)
            {
                AVX3::XCPInputManager::TickControlInputs();
            }
            if ((counter % 100) == 18)
            {
                AVX3::XCPInputManager::TickButtonInputs();
            }
            if ((counter % 100) == 19)
            {
                AVX3::XCPInputManager::TickStationOverrides();
            }
            if ((counter % 100) == 20)
            {
                AVX3::XCPOutputManager::SendAutopilotStatus();
            }
            if ((counter % 100) == 21)
            {
                AVX3::XCPOutputManager::SendWaterjetSteeringStatus();
            }
            if ((counter % 100) == 22)
            {
                AVX3::XCPOutputManager::SendWaterjetReverseStatus();
            }
            if ((counter % 100) == 23)
            {
                AVX3::XCPOutputManager::SendShaftStatus();
            }
            if ((counter % 100) == 24)
            {
                AVX3::XCPOutputManager::SendEngineStatus();
            }
            if ((counter % 100) == 25)
            {
                AVX3::XCPOutputManager::SendVesselHeadingAndVelocityStatus();
            }
            if ((counter % 100) == 26)
            {
                AVX3::XCPOutputManager::SendElectricAndHybridVesselStatus();
            }
            if ((counter % 100) == 27)
            {
                AVX3::XCPOutputManager::SendElectricRangeFeedback();
            }
            if ((counter % 100) == 28)
            {
                HamJet::Repositories::System::AVX3Node::NodeDataManager::Tick();
            }
            if ((counter % 150) == 29)
            {
                AVX3::TransfluidControlInterface::SendDrivetrainControlRequest();
            }
            if ((counter % 150) == 30)
            {
                AVX3::TransfluidControlInterface::SendDrivetrainControl();
            }
            if ((counter % 200) == 31)
            {
                AVX3::StatusLamp::Tick();
            }
            if ((counter % 200) == 32)
            {
                AVX3::XCPAlarmManager::TickAlarmAcknowledge();
            }
            if ((counter % 200) == 33)
            {
                AVX3::XCPComponentManager::Tick();
            }
            if ((counter % 250) == 34)
            {
                AVX3::XCPOutputManager::SendAdvancedControlErrors();
            }
            if ((counter % 500) == 35)
            {
                AVX3::TransfluidControlInterface::SendHeartbeat();
            }
            if ((counter % 500) == 36)
            {
                HamJet::Comms::DataLink::NodeMonitor::Tick();
            }
            if ((counter % 1000) == 37)
            {
                AVX3::EIUethPowerMonitor::Poll();
            }
            if ((counter % 1000) == 38)
            {
                AVX3::MembershipManager::SendSystemCredentials();
            }
            if ((counter % 1000) == 39)
            {
                AVX3::PerformanceMonitor::Tick();
            }
            if ((counter % 1000) == 40)
            {
                AVX3::PowerMonitor::Tick();
            }
            if ((counter % 1000) == 41)
            {
                AVX3::XCPOutputManager::SendSystemStatus();
            }
            if ((counter % 1000) == 42)
            {
                AVX3::XCPOutputManager::SendExternalControlInterface();
            }
            if ((counter % 1000) == 43)
            {
                AVX3::XCPOutputManager::SendThrustBearing();
            }
            if ((counter % 1000) == 44)
            {
                AVX3::XCPOutputManager::SendHydraulicPowerUnit();
            }
            if ((counter % 1000) == 45)
            {
                AVX3::XCPOutputManager::SendWaterjetControllerStatus();
            }
            if ((counter % 1000) == 46)
            {
                AVX3::XCPOutputManager::SendTransmissionStatus();
            }
            if ((counter % 1000) == 47)
            {
                AVX3::XCPOutputManager::SendEngineControllerStatus();
            }
            if ((counter % 1000) == 48)
            {
                AVX3::XCPOutputManager::SendAdvancedControlStatus();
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
            if ((counter % 50) == 0)
            {
                HamJet::Comms::DataLink::TXCANFramePool::Cleanup();
            }
            if ((counter % 50) == 1)
            {
                HamJet::Comms::Network::NetworkService::TickPorts();
            }
            if ((counter % 1000) == 2)
            {
                AVX3::TimeServer::Tick();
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

