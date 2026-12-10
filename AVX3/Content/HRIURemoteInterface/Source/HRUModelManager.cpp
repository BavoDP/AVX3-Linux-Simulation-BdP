/// HRU Model Manager
///
/// Manages the model of the system that a HRIURemoteInterface has
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "OperatingConditionManager.h"
#include "HRIURemoteInterface.h"

#include "HRUModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;


// Class Implementation
namespace AVX3
{
/// Tick the model belonging to this Manager. Used to expire sources.
/// Ticked at ModelTickPeriod rate.
///
void HRUModelManager::Tick()
{
    if ( Exists() )
    {
        static_cast<SystemModelManager*>(GetInstance())->Tick();
    }
}


/// (Re)Build the SystemModel when a new Node Record is loaded
///
void HRUModelManager::UpdateSystemModel()
{
    // Clear out the NodeTracker's Node Table ready for the new Model
    // This will also call our own UnitHeap::Clear()
    NodeTracker::Clear();

    // Clear ourselves out
    Clear();

    if ( (OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped) &&
         (OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation) )
    {
        // We're being asked to update the SystemModel, but we're not Stopped or in Functional-Initialisation.... BAD!
        // BUT... This CAN happen when Critical Faults are present - we get stuck in "Non-Functional With Critical Faults".
        // So do nothing - everything is cleared, and it's just like we don't have a Node Record...
        return;
    }

    // Build the new Model...
    if ( HRIURemoteInterface::NodeRecordExists() )
    {
        // Build a new System Model from Binding Data.
        // Everything will start off Unbound (as the NodeTracker is empty), and will
        // get bound as the NodeTracker sees Heartbeats from relevant Nodes.
        // NodeTracker's Handlers are all called in Command Thread, and so is this - so
        // there is no race condition here - everything will be built and ready
        // when the NodeTracker sees a Node, "Acquire"s a Unit, and tries to "Bind" it...
        BuildSystemModel();
    }
    else
    {
        // PENDING: No valid Binding Data: Handle this properly
    }

    SystemModelUpdated();
}

void HRUModelManager::ClearModel()
{
    // Clear all of the SystemModel's Lists
    _model.Clear();

    // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
    _sourceOwnerHeap.Clear();
    _sourceHeap.Clear();
}


HamJet::Models::SystemModels::AVX3::RemoteController* HRUModelManager::BuildRemoteController( uint32_t index )
{
    // Check this RemoteController is in the Binding Data
    SystemModels::AVX3::RemoteController* premoteController = nullptr;
    if ( index < HRIURemoteInterface::Binding().RemoteControllerCount )
    {
        // Create RemoteController
        premoteController = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteController();
        if ( premoteController != nullptr )
        {
            // We got one! Add Extra Sauces...
            premoteController->AddSyncCountSource( _sourceHeap );
            premoteController->AddRemoteNotificationLevelSources( _sourceHeap );
            premoteController->AddInControlSetContextSource( _sourceHeap );
            premoteController->AddControlModeSources( _sourceHeap );
            premoteController->AddTakeControlAvailableSource( _sourceHeap );
            premoteController->AddControlTransferLockedSource( _sourceHeap );
            premoteController->AddRemoteAvailabilitySources( _sourceHeap );
            // We only need ONE of these for each RemoteController - the one for THIS Area...
            premoteController->AddAreaIlluminationLevelSource( _sourceHeap, HRIURemoteInterface::Context().Local.AreaIndex );
            // Set-up the RemoteController ready to be bound to a VesselControlUnit
            premoteController->SetProviderReference( HRIURemoteInterface::Binding().RemoteController[index].UnitDesignReference );

            // NO Linked System Functions to create...
        }
    }
    return premoteController;
}

SystemModels::AVX3::NotificationIndicator* HRUModelManager::BuildLocalNotificationIndicator()
{
    // Create a new NotificationIndicator ready to be bound to the LOCAL Station Display Unit (the one for THIS Operating Position)
    // There should only ever be 1 of these...
    auto presult = new(_sourceOwnerHeap) SystemModels::AVX3::NotificationIndicator();
    if ( presult != nullptr )
    {
        // We got it!
        // Set-up the NotificationIndicator ready to be bound to a StationDisplayUnit
        presult->SetProviderReference( HRIURemoteInterface::Binding().DisplayController.UnitDesignReference );
    }
    return presult;
}

}
// namespace AVX3
