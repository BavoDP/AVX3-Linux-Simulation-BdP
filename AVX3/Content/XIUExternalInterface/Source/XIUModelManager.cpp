/// XIU Model Manager
///
/// Manages the model of the system that a XIUExternalInterface has
///
/// @file XIUModelManager.cpp
/// @date 29/07/2016
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "OperatingConditionManager.h"
#include "XIUExternalInterface.h"

#include "XIUModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void XIUModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(GetInstance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void XIUModelManager::UpdateSystemModel()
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
        if ( XIUExternalInterface::NodeRecordExists() )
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

    void XIUModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::Area* XIUModelManager::BuildArea( uint32_t index )
    {
        // Check this Area is in the Binding Data
        SystemModels::AVX3::Area* parea = nullptr;
        if ( index < XIUExternalInterface::Binding().AreaCount )
        {
            // Create Area
            parea = new(_sourceOwnerHeap) SystemModels::AVX3::Area();
            if ( parea != nullptr )
            {
                // We got one!
                // --- Nothing more to do!!! ---
            }
        }
        return parea;
    }

    SystemModels::AVX3::ControlStation* XIUModelManager::BuildControlStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Control Station is in the Binding Data
        SystemModels::AVX3::ControlStation* pstation = nullptr;
        if ( index < XIUExternalInterface::Binding().ControlStationCount )
        {
            // Create Control Station
            pstation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the ControlStation...
                XIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection& stationBinding =
                    XIUExternalInterface::Binding().ControlStation[index];

                pstation->SetName( stationBinding.Configuration.Name );
                // Don't need anything else for XIUExternalInterface - just the Name...

                areaIndex = stationBinding.Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::PropulsionLine* XIUModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index < XIUExternalInterface::Binding().PropulsionLineCount )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! Add Extra Sauces...
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );
                ppropulsionLine->AddCommonControlFeedbackSources( _sourceHeap );
                ppropulsionLine->AddSupplyABSources( _sourceHeap );
                // Set-up the Propulsion-Line...
                XIUExternalInterfaceNodeRecord::BindingSection::PropulsionLineData& propulsionLineBinding =
                    XIUExternalInterface::Binding().PropulsionLine[index];
                ppropulsionLine->SetProviderReference( propulsionLineBinding.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( propulsionLineBinding.Location );

                ppropulsionLine->SetRole( propulsionLineBinding.JetRole );
                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionLineBinding.ShaftEngagementControlIsFitted );

                // Initialise the Jet Reverse Source Owner (for Hydraulic Oil Sensors) & Link it to the Propulsion-Line...
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetReverse();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one! Add Extra Sauces...
                        plinkedFunction->AddHydraulicOilSources( _sourceHeap );
                        // Set-up the Jet...
                        plinkedFunction->SetProviderReference( propulsionLineBinding.ReverseJetControlUnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Initialise the Propulsion Output Controller Source Owner (for Hydraulic Power detection) & Link it to the Propulsion-Line...
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one! Add Extra Sauces...
                        plinkedFunction->AddLinearWaterjetOutputSources( _sourceHeap );
                        plinkedFunction->AddHydraulicPowerIsPresentSource( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::RemoteController* XIUModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < XIUExternalInterface::Binding().RemoteControllerCount )
        {
            // Create RemoteController
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddInControlSetContextSource( _sourceHeap );
                premoteController->AddRemoteNotificationLevelSources( _sourceHeap );
                premoteController->AddControlTransferLockedSource( _sourceHeap );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( XIUExternalInterface::Binding().RemoteController[index].UnitDesignReference );
            }
        }
        return premoteController;
    }

}
// namespace AVX3
