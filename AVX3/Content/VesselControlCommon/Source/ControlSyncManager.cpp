/// ControlSyncManager
///
/// Sends ControlSync messages to request an instant transmission of all
/// relevant Inputs, Demands, Outputs and Feedbacks required for vessel
/// control. When this is active it forces these messages to be sent at a
/// higher rate, decreasing control
/// latency.
//

// Includes
#include "ControlSyncManager.h"
#include "Transfer.h"
#include "ControlModeManager.h"
#include "AutopilotController.h"
#include "RemoteNotificationController.h"
#include "ControlModeManager.h"
#include "VesselPowerDirector.h"
#include "VesselControlParameters.h"
#include "GearboxSTMManager.h"

#include "OperatingConditionManager.h"
#include "LeadershipManager.h"

#include "HJTypes/Types.h"
#include "HJTypes/Flags.h"
#include "AVX3Protocol/Protocol.h"
#include "HJNetworkComms/NetworkService.h"
#include "AVX3SystemModel/Layout/Area/Area.h"

using namespace HamJet::Comms;
using namespace HamJet::Models;
using namespace HamJet::Types::HJTypes;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Protocols::AVX3Protocol;

using AVX3::ControlSyncManager;


// Defines & Macros

// Types

// Class Implementation

void ControlSyncManager::Tick()
{
    // Only send the ControlSync message if we are:
    //   - Operational AND
    //   - (Active OR Stand-down)
    // NOTE: Currently called on Main Tick!
    if ( OperatingConditionManager::IsOperational() )
    {
        if ( LeadershipManager::IsLeading( Group::Vessel ) )
        {
            SendControlSyncMessage();
        }
    }
}

void ControlSyncManager::SendControlSyncMessage()
{
    // 'count' goes from 0-19
    // This divides 1 second into 20 x 50ms chunks
    static const uint32_t maxCount = 19;
    static uint8_t count = 0;

    AreaIndex area = AreaIndex::None;
    ControlStationIndex controlStation = ControlStationIndex::None;
    OperatingPositionIndex operatingPosition = OperatingPositionIndex::None;
    ControlSetType inControlSetType = ControlSetType::None;
    ControlSetIndex inControlSet = ControlSetIndex::None;

    ControlMode controlMode = ControlModeManager::ControlMode();
    ControlAction controlAction = ControlModeManager::ControlAction();
    ControlMethod controlMethod = ControlModeManager::ControlMethod();

    bool locked = false;

    SystemModels::AVX3::RemoteControlSet* pinControl = Transfer::ControlSetInControl();
    if ( pinControl != nullptr )
    {
        area = pinControl->ParentOperatingPosition()->ParentControlStation()->ParentArea()->Index();
        controlStation = pinControl->ParentOperatingPosition()->ParentControlStation()->Index();
        operatingPosition = pinControl->ParentOperatingPosition()->Index();
        inControlSet = pinControl->Index();
        inControlSetType = pinControl->Type();
        locked = Transfer::ControlTransferLocked();
    }

    bool autoPilotOn = AutopilotController::IsEngaged();
    bool alarmPresent = RemoteNotificationController::HasActiveAlarm();
    bool warningPresent = RemoteNotificationController::HasActiveWarning();
    bool cautionPresent = false;

    DPPriorityFlags dpxAllowedFlags{};
    if ( const auto* pcontrolSetInControl = Transfer::ControlSetInControl();
         pcontrolSetInControl != nullptr )
    {
        if ( AutopilotController::IsEngaged() && DEPRECATEDVesselControlParameters::AutopilotPreventsDP() )
        {
            // Autopilot CANNOT become engaged if *ANY* DP is engaged - by design.
            // We don't need to check anything else here - if the AP is ON *NO* DPs are allowed to become activated
        }
        else
        {
            dpxAllowedFlags = pcontrolSetInControl->ParentOperatingPosition()->ParentControlStation()->DPxIsAllowedFlags();
        }
    }
    else
    {
        // Nothing in control - *NO* DPs are allowed
    }

    ControlSync controlSync( count, area, controlStation, operatingPosition, inControlSet, locked,
                             autoPilotOn, alarmPresent, warningPresent, cautionPresent,
                             controlMode, controlAction, controlMethod,
                             VesselPowerDirector::PowerMode(), VesselPowerDirector::PowerModeSequence(),
                             VesselPowerDirector::InAutomatic(), inControlSetType,
                             // PENDING: BT: Merge: This should be "BowThrustManager::ThrustIsAllocatable()"
                             false,
                             GearboxSTMManager::AutomaticShaftEngagementEnabled(),
                             dpxAllowedFlags.Value() );

    // Loop-back to update the System Model in our Node
    static_assert( Network::NetworkService::LoopbackIsSupported( PGNControlSync, ControlSync::MaxEncodedSize ),
                   "Loop-back not supported for ControlSync!" );
    Network::NetworkService::Loopback( controlSync );
    // Send to everybody else
    Network::NetworkService::Send( &controlSync );

    if ( ++count >  maxCount )
    {
        count = 0;
    };
}
