/// Manages the model of the system that a FFCUConsole has
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "Context.h"
#include "OperatingConditionManager.h"
#include "FFCUConsole.h"

#include "FFCUModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void FFCUModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>( GetInstance() )->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void FFCUModelManager::UpdateSystemModel()
    {
        // Clear out the NodeTracker's Node Table ready for the new Model
        // This will also call our own UnitHeap::Clear()
        NodeTracker::Clear();

        // Clear ourselves out
        ClearModel();

        if ( (OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped) &&
             (OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation) )
        {
            // We're being asked to update the SystemModel, but we're not Stopped or in Functional-Initialisation.... BAD!
            // BUT... This CAN happen when Critical Faults are present - we get stuck in "Non-Functional With Critical Faults".
            // So do nothing - everything is cleared, and it's just like we don't have a Node Record...
            return;
        }

        // Build the new Model...
        if ( FFCUConsole::NodeRecordExists() )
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
            // PENDING: What to do when no Node Record
        }

        SystemModelUpdated();
    }

    void FFCUModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }

    SystemModels::AVX3::RemoteController* FFCUModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < FFCUConsole::Binding().RemoteControllerCount )
        {
            // Create RemoteController
            premoteController = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddSyncCountSource( _sourceHeap );
                premoteController->AddRemoteAvailabilitySources( _sourceHeap );
                premoteController->AddInControlSetContextSource( _sourceHeap );
                // We only need ONE of these for each RemoteController - the one for THIS Area...
                premoteController->AddAreaIlluminationLevelSource( _sourceHeap, FFCUConsole::Context().Local.AreaIndex );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( FFCUConsole::Binding().RemoteController[index].UnitDesignReference );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteNotificationController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteController;
    }

    SystemModels::AVX3::PropulsionLine* FFCUModelManager::BuildPropulsionLine( uint32_t index )
    {
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index == 0 )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got it! Add Extra Sauces....
                // Set-up the Propulsion-Line...
                const auto& propulsionLineBinding = FFCUConsole::Binding().PropulsionLine;
                ppropulsionLine->SetProviderReference( propulsionLineBinding.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( Context::PropulsionLineLocation() );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::FFSController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return ppropulsionLine;
    }

}
