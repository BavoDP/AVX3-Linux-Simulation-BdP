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
#include "../../../Common/Interface/AdjustmentsBackup.h"
#include "../../../Common/Interface/CommandTask.h"
#include "../../../Common/Interface/DiagnosticsMonitor.h"
#include "../../../Common/Interface/FaultMonitor.h"
#include "../../../Common/Interface/IlluminationManager.h"
#include "../../../Common/Interface/Indicator.h"
#include "../../../Common/Interface/MainTask.h"
#include "../../../Common/Interface/MeasurementsBackupManager.h"
#include "../../../Common/Interface/MembershipManager.h"
#include "../../../Common/Interface/Pacemaker.h"
#include "../../../Common/Interface/PerformanceMonitor.h"
#include "../../../Common/Interface/PowerMonitor.h"
#include "../../../Common/Interface/SystemFaultTracker.h"
#include "../../../Common/Interface/TimeServer.h"
#include "../../../Common/Interface/Watchdog.h"
#include "../DisplayExpiryWatcher.h"
#include "../DisplayModelManager.h"
#include "../DisplayNotificationManager.h"
#include "../ElectricAndHybridButtonMonitor.h"
#include "../GUI/GUIManager.h"
#include "../GUI/IndicatorArea/IndicatorAreaManager.h"
#include "../GUI/MainArea/BackupScreens/RemoteBackupControlFeedbackScreen.h"
#include "../GUI/MainArea/HomeScreens/HeadingAndVelocityScreen.h"
#include "../GUI/MainArea/HomeScreens/InControlFeedbackScreen.h"
#include "../GUI/MainArea/HomeScreens/NotInControlInputScreen.h"
#include "../GUI/MainArea/HomeScreens/SetPointTrackingScreen.h"
#include "../GUI/MainArea/HomeScreens/ThreeAxisInControlFeedbackScreen.h"
#include "../GUI/MainArea/HomeScreens/ThreeAxisNotInControlInputScreen.h"
#include "../GUI/MainArea/HomeScreens/VirtualAnchorScreen.h"
#include "../GUI/MainArea/MainAreaManager.h"
#include "../GUI/NotificationArea/DynamicNotifications/AlignmentNotification.h"
#include "../GUI/NotificationArea/NotificationAreaManager.h"
#include "../GUI/SoftkeyArea/SoftkeyAreaManager.h"
#include "../NTUCANTerminationController.h"
#include "../RemoteBackupButtonMonitor.h"
#include "../RemoteElectionMonitor.h"
#include "../SDUDisplay.h"
#include "../SDUDisplayStatusReporter.h"
#include "../SDUcomPowerMonitor.h"
#include "../SoftwareCompatibilityChecker.h"
#include "../SupportFunctionsLock.h"
#include "../SupportOperationsController.h"
#include "../SystemUpgradeController.h"
#include "../UnitReplacementStatusManager.h"
#include "../WifiAccessPoint.h"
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
                AVX3::IlluminationManager::Tick();
            }
            if ((counter % 10) == 2)
            {
                AVX3::MembershipManager::CheckTimers();
            }
            if ((counter % 10) == 3)
            {
                AVX3::RemoteElectionMonitor::CheckTimers();
            }
            if ((counter % 50) == 4)
            {
                AVX3::AlignmentNotification::UpdateViewModels();
            }
            if ((counter % 50) == 5)
            {
                AVX3::DisplayNotificationManager::Tick();
            }
            if ((counter % 50) == 6)
            {
                AVX3::HeadingAndVelocityScreen::Update();
            }
            if ((counter % 50) == 7)
            {
                AVX3::InControlFeedbackScreen::UpdateFeedback();
            }
            if ((counter % 50) == 8)
            {
                AVX3::NotInControlInputScreen::UpdateInputs();
            }
            if ((counter % 50) == 9)
            {
                AVX3::Pacemaker::Tick();
            }
            if ((counter % 50) == 10)
            {
                AVX3::RemoteBackupControlFeedbackScreen::UpdateFeedback();
            }
            if ((counter % 50) == 11)
            {
                AVX3::SetPointTrackingScreen::Update();
            }
            if ((counter % 50) == 12)
            {
                AVX3::ThreeAxisInControlFeedbackScreen::UpdateFeedback();
            }
            if ((counter % 50) == 13)
            {
                AVX3::ThreeAxisNotInControlInputScreen::UpdateInputs();
            }
            if ((counter % 50) == 14)
            {
                AVX3::VirtualAnchorScreen::Update();
            }
            if ((counter % 50) == 15)
            {
                AVX3::Watchdog::Tick();
            }
            if ((counter % 50) == 16)
            {
                HamJet::SystemAccess::AVX3::NodeTracker::Tick();
            }
            if ((counter % 100) == 17)
            {
                AVX3::AdjustmentsBackup::Tick();
            }
            if ((counter % 100) == 18)
            {
                AVX3::DiagnosticsMonitor::Tick();
            }
            if ((counter % 100) == 19)
            {
                AVX3::DisplayModelManager::Tick();
            }
            if ((counter % 100) == 20)
            {
                AVX3::ElectricAndHybridButtonMonitor::Tick();
            }
            if ((counter % 100) == 21)
            {
                AVX3::FaultMonitor::Poll();
            }
            if ((counter % 100) == 22)
            {
                AVX3::FlashableIndicator::TickAll();
            }
            if ((counter % 100) == 23)
            {
                AVX3::IndicatorAreaManager::Tick();
            }
            if ((counter % 100) == 24)
            {
                AVX3::MainAreaManager::Tick();
            }
            if ((counter % 100) == 25)
            {
                AVX3::MeasurementsBackupManager::Poll();
            }
            if ((counter % 100) == 26)
            {
                AVX3::NotificationAreaManager::UpdateStaticNotifications();
            }
            if ((counter % 100) == 27)
            {
                AVX3::NotificationAreaManager::UpdateDynamicNotifications();
            }
            if ((counter % 100) == 28)
            {
                AVX3::RemoteBackupButtonMonitor::SendNextStatusMessage();
            }
            if ((counter % 100) == 29)
            {
                AVX3::SDUDisplayStatusReporter::Tick();
            }
            if ((counter % 100) == 30)
            {
                AVX3::SoftkeyAreaManager::Tick();
            }
            if ((counter % 100) == 31)
            {
                AVX3::SoftwareCompatibilityChecker::Tick();
            }
            if ((counter % 100) == 32)
            {
                HamJet::Repositories::System::AVX3Node::NodeDataManager::Tick();
            }
            if ((counter % 500) == 33)
            {
                AVX3::SupportFunctionsLock::Tick();
            }
            if ((counter % 500) == 34)
            {
                AVX3::SupportOperationsController::Tick();
            }
            if ((counter % 500) == 35)
            {
                AVX3::SystemFaultTracker::UpdateFaultCount();
            }
            if ((counter % 500) == 36)
            {
                AVX3::SystemUpgradeController::Tick();
            }
            if ((counter % 500) == 37)
            {
                AVX3::WifiAccessPoint::Tick();
            }
            if ((counter % 500) == 38)
            {
                HamJet::Comms::DataLink::NodeMonitor::Tick();
            }
            if ((counter % 1000) == 39)
            {
                AVX3::DisplayExpiryWatcher::Tick();
            }
            if ((counter % 1000) == 40)
            {
                AVX3::DisplayNotificationManager::StartSendingAcknowledgements();
            }
            if ((counter % 1000) == 41)
            {
                AVX3::GUIManager::Tick();
            }
            if ((counter % 1000) == 42)
            {
                AVX3::MainAreaManager::UpdateCommonFeedback();
            }
            if ((counter % 1000) == 43)
            {
                AVX3::MembershipManager::SendSystemCredentials();
            }
            if ((counter % 1000) == 44)
            {
                AVX3::NTUCANTerminationController::Tick();
            }
            if ((counter % 1000) == 45)
            {
                AVX3::PerformanceMonitor::Tick();
            }
            if ((counter % 1000) == 46)
            {
                AVX3::PowerMonitor::Tick();
            }
            if ((counter % 1000) == 47)
            {
                AVX3::SDUcomPowerMonitor::Poll();
            }
            if ((counter % 1000) == 48)
            {
                AVX3::SDUDisplay::Tick();
            }
            if ((counter % 5000) == 49)
            {
                AVX3::UnitReplacementStatusManager::Tick();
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

