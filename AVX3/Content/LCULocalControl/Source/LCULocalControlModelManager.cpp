/// LCU Local Control Model Manager
///
/// Manages the model of the system that a LCULocalControl has
///

// Includes
#include "LCULocalControlModelManager.h"
#include "LCULocalControl.h"
#include "OperatingConditionManager.h"

using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models;

// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void LCULocalControlModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(GetInstance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void LCULocalControlModelManager::UpdateSystemModel()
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
        if ( LCULocalControl::NodeRecordExists() )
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

    void LCULocalControlModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::PropulsionLine* LCULocalControlModelManager::BuildPropulsionLine( uint32_t index )
    {
        // The PropulsionLine is ALWAYS bound to our LOCAL Unit
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index == 0 )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got it! Add Extra Sauces....
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );
                // WE DO NOT CARE about X/Y and Steering/Reverse Control Feedback - just the Throttle and Shaft Engagement...
                ppropulsionLine->AddCommonControlFeedbackSources( _sourceHeap );
                ppropulsionLine->AddShaftEngagementControlStatusSources( _sourceHeap );
                ppropulsionLine->AddInterlocksOverriddenSource( _sourceHeap );
                ppropulsionLine->AddSupplyABSources( _sourceHeap );
                ppropulsionLine->AddElectricMachineStatusSources( _sourceHeap );
                ppropulsionLine->AddShaftStatusSources( _sourceHeap );

                ppropulsionLine->AddDirectPropulsionInControlPrioritySource( _sourceHeap );

                // Set-up the Propulsion-Line...
                LCULocalControlNodeRecord::BindingSection::PropulsionLineData& propulsionLineBinding = LCULocalControl::Binding().PropulsionLine;
                ppropulsionLine->SetProviderReference( propulsionLineBinding.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( LCULocalControl::Context().Local.Location );
                // We need to set our role so we can use the 'Boost Jet Derived Reverse Feedback' if necessary...
                ppropulsionLine->SetRole( LCULocalControl::Configuration().Local.JetRole );
                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionLineBinding.ShaftEngagementControlIsFitted );
                ppropulsionLine->SetGearboxBackflushIsFitted( propulsionLineBinding.GearboxBackflushIsFitted );
                ppropulsionLine->SetElectricBackflushIsFitted( propulsionLineBinding.ElectricBackflushIsFitted );
                ppropulsionLine->SetBoundLocation( LCULocalControl::Context().Local.Location );

                // Create Linked System Functions and Link them
                if ( propulsionLineBinding.GearboxIsFitted )
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::Gearbox();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::Engine();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( propulsionLineBinding.FFSIsFitted )
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::FFSController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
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
                        plinkedFunction->AddLinearWaterjetOutputSources( _sourceHeap );
                        plinkedFunction->AddEngineOutputSources( _sourceHeap );
                        plinkedFunction->AddPowertrainOutputSources( _sourceHeap );
                        plinkedFunction->AddElectricMachineOutputSources( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::BackupDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                // Build ourselves so we know we are the provider for our LocalDemandController.
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::LocalDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->SetProviderReference( Node::GetBindingDesignReference() );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Link the Two types of Jet Function
                //  - Steering + Bearing + RPM vs.
                //  - Reverse + Hydraulic
                // Initialise the Jet Source Owners & Link them to the Propulsion-Line...
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetSteering();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add Extra Sauces... (only interested in Bearing Oil)
                        plinkedFunction->AddBearingOilSources( _sourceHeap );
                        // Set-up the Jet...
                        plinkedFunction->SetProviderReference( LCULocalControl::Binding().JetController.SteeringBearingUnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetReverse();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add Extra Sauces... (only interested in Hydraulic Oil)
                        plinkedFunction->AddHydraulicOilSources( _sourceHeap );
                        // Set-up the Jet... (may actually be the same GUID as the 'Steering')
                        plinkedFunction->SetProviderReference( LCULocalControl::Binding().JetController.ReverseHydraulicUnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                if ( LCULocalControl::Binding().ElectricMachineInterfaceIsFitted )
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricMachineInterface();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->SetProviderReference( LCULocalControl::Binding().ElectricMachineInterface.UnitDesignReference );
                        ppropulsionLine->AddElectricMachineInterface( *plinkedFunction );
                    }
                }
            }
        }
        return ppropulsionLine;
    }

}
// namespace AVX3
