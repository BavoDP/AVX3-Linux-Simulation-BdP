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
#include "../../../../Platform/HJInternetComms/Interface/HJInternetComms/Diagnostics.h"
#include "../../../../Platform/HJInternetComms/Interface/HJInternetComms/InternetStack.h"
#include "../../../../Platform/HJNetworkComms/Interface/HJNetworkComms/NetworkService.h"
#include "../../../../Platform/HamRTime/Interface/HamRTime/Timing/TimerManager.h"
#include "../../../../Platform/ModbusComms/Interface/ModbusComms/ModbusManager.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/EIUethPowerMonitor.h"
#include "../../../Common/Interface/ErrorController.h"
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/Leadership.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/Measurements.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/PerformanceMonitor.h"
#include "../../../Common/Interface/PowerSupplyManager.h"
#include "../../../Common/Interface/StatusLamp.h"
#include "../../../Common/Interface/Watchdog.h"
#include "../ChargeControllerDirector.h"
#include "../CorvusESSModelManager.h"
#include "../DanfossECSModelManager.h"
#include "../EHDUReporter.h"
#include "../ESIUAddressManager.h"
#include "../ESIUControlInterfaceModelManager.h"
#include "../ElectricMachineManager.h"
#include "../ElectricalSystemCounters.h"
#include "../ElectricalSystemDirector.h"
#include "../ElectricalSystemStatusReporter.h"
#include "../EnergyStorageSystemDirector.h"
#include "../EnergyStorageSystemStatusReporter.h"
#include "../EthernetMuxManager.h"
#include "../HJECSModelManager.h"
#include "../InTechCCLModelManager.h"
#include "../XCPElectricalSystemModelManager.h"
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
                AVX3::ChargeControllerDirector::FastTick();
            }
            if ((counter % 10) == 2)
            {
                AVX3::Leadership::Tick();
            }
            if ((counter % 10) == 3)
            {
                AVX3::MembershipManager::CheckTimers();
            }
            if ((counter % 50) == 4)
            {
                AVX3::EHDUReporter::Tick();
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
                AVX3::ChargeControllerDirector::SlowTick();
            }
            if ((counter % 100) == 10)
            {
                AVX3::ElectricalSystemDirector::Tick();
            }
            if ((counter % 100) == 11)
            {
                AVX3::ElectricMachineManager::Tick();
            }
            if ((counter % 100) == 12)
            {
                AVX3::EnergyStorageSystemDirector::Tick();
            }
            if ((counter % 100) == 13)
            {
                AVX3::ErrorController::Poll();
            }
            if ((counter % 100) == 14)
            {
                AVX3::ESIUControlInterfaceModelManager::Tick();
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
                AVX3::InTechCCLModelManager::Tick();
            }
            if ((counter % 100) == 18)
            {
                AVX3::Measurements::Tick();
            }
            if ((counter % 100) == 19)
            {
                AVX3::XCPElectricalSystemModelManager::Tick();
            }
            if ((counter % 100) == 20)
            {
                HamJet::Repositories::System::AVX3Node::NodeDataManager::Tick();
            }
            if ((counter % 200) == 21)
            {
                AVX3::StatusLamp::Tick();
            }
            if ((counter % 500) == 22)
            {
                HamJet::Comms::DataLink::NodeMonitor::Tick();
            }
            if ((counter % 1000) == 23)
            {
                AVX3::CorvusESSModelManager::Tick();
            }
            if ((counter % 1000) == 24)
            {
                AVX3::DanfossECSModelManager::Tick();
            }
            if ((counter % 1000) == 25)
            {
                AVX3::EIUethPowerMonitor::Poll();
            }
            if ((counter % 1000) == 26)
            {
                AVX3::ElectricalSystemCounters::Tick();
            }
            if ((counter % 1000) == 27)
            {
                AVX3::ElectricalSystemStatusReporter::Tick();
            }
            if ((counter % 1000) == 28)
            {
                AVX3::EnergyStorageSystemStatusReporter::Tick();
            }
            if ((counter % 1000) == 29)
            {
                AVX3::ESIUAddressManager::Tick();
            }
            if ((counter % 1000) == 30)
            {
                AVX3::HJECSModelManager::Tick();
            }
            if ((counter % 1000) == 31)
            {
                AVX3::Measurements::SendStatus();
            }
            if ((counter % 1000) == 32)
            {
                AVX3::MembershipManager::SendSystemCredentials();
            }
            if ((counter % 1000) == 33)
            {
                AVX3::PerformanceMonitor::Tick();
            }
            if ((counter % 2000) == 34)
            {
                AVX3::PowerSupplyManager::Tick();
            }

            if (++counter == 2000)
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
            if ((counter % 1) == 0)
            {
                HamJet::Comms::Internet::InternetStack::Tick();
            }
            if ((counter % 1) == 0)
            {
                HamJet::Comms::Modbus::ModbusManager::Tick();
            }
            if ((counter % 50) == 2)
            {
                HamJet::Comms::DataLink::TXCANFramePool::Cleanup();
            }
            if ((counter % 50) == 3)
            {
                HamJet::Comms::Network::NetworkService::TickPorts();
            }
            if ((counter % 100) == 4)
            {
                AVX3::EthernetMuxManager::Tick();
            }
            if ((counter % 1000) == 5)
            {
                HamJet::Comms::Modbus::ModbusManager::UpdateLeakyBuckets();
            }
            if ((counter % 5000) == 6)
            {
                HamJet::Comms::Internet::Diagnostics::Poll();
            }

            if (++counter == 5000)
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

