/// Jet Control Model Manager
///
/// Manages the model of the system that a JCUControl has
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "OperatingConditionManager.h"
#include "JCUControl.h"

#include "JetControlModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void JetControlModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(GetInstance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void JetControlModelManager::UpdateSystemModel()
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
        if ( JCUControl::NodeRecordExists() )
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

    void JetControlModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::PropulsionLine* JetControlModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        // NOTE: Only the Propulsion-Line we care about is bound...
        if ( index == 0 )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! Add Extra Sauces...
                ppropulsionLine->AddJetSetupInProgressSource( _sourceHeap );

                // Set-up the Propulsion-Line...
                ppropulsionLine->SetProviderReference( JCUControl::Binding().PropulsionLine.UnitDesignReference );
                // NOTE: Only the Propulsion-Line we are part of is bound, so the Local Context Location IS this Propulsion-Line's Bound Location
                ppropulsionLine->SetBoundLocation( JCUControl::Context().Local.Location );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add Extra Sauces...
                        plinkedFunction->AddLinearWaterjetOutputSources( _sourceHeap );
                        plinkedFunction->AddHydraulicPowerIsPresentSource( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return ppropulsionLine;
    }

}
// namespace AVX3
