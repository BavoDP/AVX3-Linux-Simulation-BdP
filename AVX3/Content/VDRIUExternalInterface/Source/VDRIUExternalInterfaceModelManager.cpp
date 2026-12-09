/// VDRIU External Interface Model Manager
///
/// Manages the model of the system that an VDRIUExternalInterface has
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "OperatingConditionManager.h"
#include "VDRIUExternalInterface.h"

#include "VDRIUExternalInterfaceModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void VDRIUExternalInterfaceModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(GetInstance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void VDRIUExternalInterfaceModelManager::UpdateSystemModel()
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
        if ( VDRIUExternalInterface::NodeRecordExists() )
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

    void VDRIUExternalInterfaceModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::Area* VDRIUExternalInterfaceModelManager::BuildArea( uint32_t index )
    {
        // Check this Area is in the Binding Data
        SystemModels::AVX3::Area* parea = nullptr;
        if ( index < VDRIUExternalInterface::Binding().AreaCount )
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

    SystemModels::AVX3::ControlStation* VDRIUExternalInterfaceModelManager::BuildControlStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Control Station is in the Binding Data
        SystemModels::AVX3::ControlStation* pstation = nullptr;
        if ( index < VDRIUExternalInterface::Binding().ControlStationCount )
        {
            // Create Control Station
            pstation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the ControlStation...
                VDRIUExternalInterfaceNodeRecord::BindingSection::ControlStationSection& stationBinding =
                    VDRIUExternalInterface::Binding().ControlStation[index];

                pstation->SetName( stationBinding.Configuration.Name );
                // Don't need anything else for VDRIUExternalInterface - just the Name...

                areaIndex = stationBinding.Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::PropulsionLine* VDRIUExternalInterfaceModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index < VDRIUExternalInterface::Binding().PropulsionLineCount )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! Add Extra Sauces...
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );
                ppropulsionLine->AddCommonControlFeedbackSources( _sourceHeap );
                // Set-up the Propulsion-Line...
                const auto& propulsionLineBinding = VDRIUExternalInterface::Binding().PropulsionLine[index];
                ppropulsionLine->SetProviderReference( propulsionLineBinding.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( propulsionLineBinding.Location );

                ppropulsionLine->SetRole( propulsionLineBinding.JetRole );
                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionLineBinding.ShaftEngagementControlIsFitted );

                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add Extra Sauces...
                        plinkedFunction->AddEngineOutputSources( _sourceHeap );
                        plinkedFunction->AddControlResponseSources( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( propulsionLineBinding.FFSIsFitted )
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::FFSController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add Extra Sauces...
                        plinkedFunction->AddFFSExternalInputSources( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Link the Two types of Jet Function
                //  - Steering + Bearing + RPM vs.
                //  - Reverse + Hydraulic
                // Initialise the Jet Source Owners & Link them to the Propulsion-Line...
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::JetSteering();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add Extra Sauces... (only interested in Bearing Oil)
                        plinkedFunction->AddBearingOilSources( _sourceHeap );
                        // Set-up the Jet...
                        plinkedFunction->SetProviderReference( propulsionLineBinding.SteeringJetControlUnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::JetReverse();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add Extra Sauces... (only interested in Hydraulic Oil)
                        plinkedFunction->AddHydraulicOilSources( _sourceHeap );
                        // Set-up the Jet... (may actually be the same GUID as the 'Steering')
                        plinkedFunction->SetProviderReference( propulsionLineBinding.ReverseJetControlUnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::RemoteController* VDRIUExternalInterfaceModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < VDRIUExternalInterface::Binding().RemoteControllerCount )
        {
            // Create RemoteController
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddInControlSetContextSource( _sourceHeap );
                premoteController->AddControlMethodSource( _sourceHeap );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( VDRIUExternalInterface::Binding().RemoteController[index].UnitDesignReference );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddRemoteDirectSurfaceDemandSources( _sourceHeap );
                        plinkedFunction->AddRemoteGearboxDemandSources( _sourceHeap );
                        plinkedFunction->AddFiFiDemandSources( _sourceHeap );

                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }

                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteNotificationController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteController;
    }

}
