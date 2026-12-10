/// ACU Model Manager
///
/// Manages the model of the system that an ACUControl has
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"

#include "OperatingConditionManager.h"
#include "ACUControl.h"

#include "ACUModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void ACUModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>( GetInstance() )->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void ACUModelManager::UpdateSystemModel()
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
        if ( ACUControl::NodeRecordExists() )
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

    void ACUModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::Area* ACUModelManager::BuildArea( uint32_t index )
    {
        // Check this Area is in the Binding Data
        SystemModels::AVX3::Area* parea = nullptr;
        if ( index < ACUControl::Binding().AreaCount )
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

    SystemModels::AVX3::ControlStation* ACUModelManager::BuildControlStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Control Station is in the Binding Data
        SystemModels::AVX3::ControlStation* pstation = nullptr;
        if ( index < ACUControl::Binding().ControlStationCount )
        {
            // Create Control Station
            pstation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // --- Nothing more to do!!! ---

                areaIndex = ACUControl::Binding().ControlStation[index].Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::OperatingPosition* ACUModelManager::BuildOperatingPosition( uint32_t index,
                                                                                    uint32_t& areaIndex, uint32_t& stationIndex )
    {
        // Check this Operating Position is in the Binding Data
        SystemModels::AVX3::OperatingPosition* pposition = nullptr;
        if ( index < ACUControl::Binding().OperatingPositionCount )
        {
            // Create Operating Position
            pposition = new(_sourceOwnerHeap) SystemModels::AVX3::OperatingPosition();
            if ( pposition != nullptr )
            {
                // We got one!
                // Set-up the OperatingPosition...
                const auto& binding = ACUControl::Binding().OperatingPosition[index];

                areaIndex = binding.Context.AreaIndex;
                stationIndex = binding.Context.ControlStationIndex;
            }
        }
        return pposition;
    }

    SystemModels::AVX3::StandardControlSet* ACUModelManager::BuildStandardControlSet( uint32_t index,
                                                                                      uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                      uint32_t& operatingPositionIndex )
    {
        // Check this Standard Control Set is in the Binding Data
        SystemModels::AVX3::StandardControlSet* pcontrolSet = nullptr;
        if ( index < ACUControl::Binding().StandardControlSetCount )
        {
            // Create Standard Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::StandardControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one!
                // Set-up the StandardControlSet...
                auto& controlSetBinding = ACUControl::Binding().StandardControlSet[index];

                pcontrolSet->SetProviderReference( controlSetBinding.Helm.UnitDesignReference );

                // Add Extra Sauces...
                for ( uint_fast8_t i = 0; i < controlSetBinding.TargetedInputsCount; i++ )
                {
                    auto& inputBinding = controlSetBinding.TargetedInputs[i];
                    if ( inputBinding.InputCount != SystemModels::AVX3::DualInput::MaxInputs )
                    {
                        // No Single Input Support yet
                    }
                    else if ( inputBinding.InputCount > SystemModels::AVX3::DualInput::MaxInputs )
                    {
                        // No Triple (or quad or whatever) Input Support yet
                    }
                    else
                    {
                        // Dual Input.
                        HJTypes::ControlSurface controlSurfaces[SystemModels::AVX3::DualInput::MaxInputs];
                        HJTypes::InputTarget inputTargets[SystemModels::AVX3::DualInput::MaxInputs];
                        for ( uint_fast8_t j = 0; j < inputBinding.InputCount; j++ )
                        {
                            controlSurfaces[j] = inputBinding.Input[j].Surface;
                            inputTargets[j] = inputBinding.Input[j].Target;
                        }

                        AddDualInputToControlSet( _sourceOwnerHeap,
                                                  *pcontrolSet,
                                                  inputBinding.Provider.UnitDesignReference,
                                                  controlSurfaces,
                                                  inputTargets );
                    }
                }
                areaIndex = controlSetBinding.Context.AreaIndex;
                stationIndex = controlSetBinding.Context.ControlStationIndex;
                operatingPositionIndex = controlSetBinding.Context.OperatingPositionIndex;
            }
        }
        return pcontrolSet;
    }

    SystemModels::AVX3::ThreeAxisControlSet* ACUModelManager::BuildThreeAxisControlSet( uint32_t index,
                                                                                        uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                        uint32_t& operatingPositionIndex )
    {
        // Check this Three-Axis Control Set is in the Binding Data
        SystemModels::AVX3::ThreeAxisControlSet* pcontrolSet = nullptr;
        if ( index < ACUControl::Binding().ThreeAxisControlSetCount )
        {
            // Create Three-Axis Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::ThreeAxisControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one!
                // Set-up the ThreeAxisControlSet...
                const auto& binding = ACUControl::Binding().ThreeAxisControlSet[index];

                pcontrolSet->SetProviderReference( binding.Provider.UnitDesignReference );

                areaIndex = binding.Context.AreaIndex;
                stationIndex = binding.Context.ControlStationIndex;
                operatingPositionIndex = binding.Context.OperatingPositionIndex;
            }
        }
        return pcontrolSet;
    }

    SystemModelManager::ExternalControlStation ACUModelManager::BuildExternalControlStation( uint32_t index, uint32_t& areaIndex )
    {
        ExternalControlStation result;
        if ( index < ACUControl::Binding().ExternalControlStationCount )
        {
            // Build the External Control Station
            result.ControlStation = new( _sourceOwnerHeap ) SystemModels::AVX3::ControlStation( true );
            if ( result.ControlStation != nullptr )
            {
                auto& binding = ACUControl::Binding().ExternalControlStation[index];

                areaIndex = binding.Context.AreaIndex;

                // Automagically Create an Operating Position for the External Station
                result.OperatingPosition = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatingPosition();
                if ( result.OperatingPosition != nullptr )
                {
                    // We got one! Create what we need to... (we don't care about Standard or Targeted Control Sets in the ACU)
                    // Create the User HMI
                    auto* poperatorHMI = new(_sourceOwnerHeap) SystemModels::AVX3::OperatorHMI( AVX3Types::OperatorHMIRole::External );
                    if ( poperatorHMI != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        poperatorHMI->SetProviderReference( binding.Provider.UnitDesignReference );
                        // Link the Source Owner
                        result.OperatingPosition->AddOperatorHMI( *poperatorHMI );
                    }

                    // Create a Three-Axis Control Set for the External Station
                    result.ThreeAxisControlSet = new( _sourceOwnerHeap ) SystemModels::AVX3::ThreeAxisControlSet();
                    if ( result.ThreeAxisControlSet != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        result.ThreeAxisControlSet->SetProviderReference( binding.Provider.UnitDesignReference );
                        // Nothing more to set-up...
                    }
                    // Create a Navigation Control Set for the External Station
                    result.NavigationControlSet = new( _sourceOwnerHeap ) SystemModels::AVX3::NavigationControlSet();
                    if ( result.NavigationControlSet != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        result.NavigationControlSet->SetProviderReference( binding.Provider.UnitDesignReference );
                        // Nothing more to set-up...
                    }
                }
            }
        }
        return result;
    }

    SystemModels::AVX3::RemoteController* ACUModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < ACUControl::Binding().RemoteControllerCount )
        {
            // Create RemoteController
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddSyncCountSource( _sourceHeap );
                premoteController->AddInControlSetContextSource( _sourceHeap );
                premoteController->AddControlModeSources( _sourceHeap );
                premoteController->AddControlMethodSource( _sourceHeap );
                premoteController->AddThrustScalingFactorSource( _sourceHeap );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( ACUControl::Binding().RemoteController[index].UnitDesignReference );
            }
        }
        return premoteController;
    }

}
// namespace AVX3
