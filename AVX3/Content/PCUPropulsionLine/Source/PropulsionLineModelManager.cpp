/// PropulsionLine Model Manager
///
/// Manages the model of the system that a PCUPropulsionLine has
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "OperatingConditionManager.h"
#include "PCUPropulsionLine.h"

#include "PropulsionLineModelManager.h"
#include "Utilities.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Types;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void PropulsionLineModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>( GetInstance() )->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void PropulsionLineModelManager::UpdateSystemModel()
    {
        // Clear out the NodeTracker's Node Table ready for the new Model
        // This will also call our own UnitHeap::Clear()
        NodeTracker::Clear();

        // Clear ourselves out
        Clear();

        if ( ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped ) &&
            ( OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation ) )
        {
            // We're being asked to update the SystemModel, but we're not Stopped or in Functional-Initialisation.... BAD!
            // BUT... This CAN happen when Critical Faults are present - we get stuck in "Non-Functional With Critical Faults".
            // So do nothing - everything is cleared, and it's just like we don't have a Node Record...
            return;
        }

        // Build the new Model...
        if ( PCUPropulsionLine::NodeRecordExists() )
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

    void PropulsionLineModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::RemoteController* PropulsionLineModelManager::BuildRemoteController( uint32_t index )
    {
        bool hasMemberESIU = false;
        if ( PCUPropulsionLine::Binding().ElectricMachineInterfaceIsFitted &&
             PCUPropulsionLine::Binding().ElectricMachineInterface.IsOnLocalPropulsionLineBus )
        {
            hasMemberESIU = true;
        }
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < PCUPropulsionLine::Binding().RemoteControllerCount )
        {
            // Create RemoteController
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddControlMethodSource( _sourceHeap );
                premoteController->AddInControlSetContextSource( _sourceHeap );
                if ( PCUPropulsionLine::Binding().DirectPropulsionControllerCount > 0 )
                {
                    // Only add this if we have a member DPIU that we need to re-send this information to
                    premoteController->AddDPxIsAllowedFlagsSource( _sourceHeap );
                }
                premoteController->AddVesselPowerModeSources( _sourceHeap );
                premoteController->AddAutomaticShaftEngagementEnabledSource( _sourceHeap );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( PCUPropulsionLine::Binding().RemoteController[index].UnitDesignReference );

                // Create Linked System Functions and Link them
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one! Add Extra Sauces...
                    plinkedFunction->AddCommonRemoteSources( _sourceHeap );
                    plinkedFunction->AddRemoteGearboxDemandSources( _sourceHeap );
                    plinkedFunction->AddRemoteDirectSurfaceDemandSources( _sourceHeap );
                    plinkedFunction->AddRemoteVectoredDemandSources( _sourceHeap );
                    plinkedFunction->AddBackupPropulsionDemandSources( _sourceHeap );
                    plinkedFunction->AddRemoteBackupOpenLoopControlSources( _sourceHeap );

                    // PENDING: FiFi/CAP: FFSInterfaceIsFitted is currently in the parameter section of the node record.
                    //                    This is to reduce the size when saving to NV. In CAP, this should be moved to
                    //                    the binding section.
                    if ( PCUPropulsionLine::Parameters().PropulsionLine.FFSInterfaceIsFitted )
                    {
                        plinkedFunction->AddFiFiDemandSources( _sourceHeap );
                    }

                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( hasMemberESIU )
                {
                    // Only add this if we have a member ESIU that we need to re-send this information to
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystemController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteController;
    }

    SystemModels::AVX3::PropulsionLine* PropulsionLineModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Build ONE PropulsionLine for the Local Unit
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index == 0 )
        {
            // Create Propulsion-Line ready to be bound to the Local PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                if ( Utilities::PropulsionPowerModeControlIsFitted( PCUPropulsionLine::Configuration().Local.PropulsionType ) )
                {
                    // We got it! Just a little bit of Hybrid Sauce to add, otherwise we're covered by the Mandatory ones
                    ppropulsionLine->AddHybridOutputSources( _sourceHeap );
                }

                ppropulsionLine->AddCommonControlFeedbackSources( _sourceHeap );
                ppropulsionLine->AddElectricMachineStatusSources( _sourceHeap );
                ppropulsionLine->AddJetOperatingTimeSource( _sourceHeap );
                ppropulsionLine->AddShaftStatusSources( _sourceHeap );
                // We MAY not need this (i.e. if DP is not fitted), but let's add it to avoid any potential Trace Asserts...
                // If DP is fitted it gets used for Synchronisation and for keeping the DPI Source Timeouts correct...
                ppropulsionLine->AddDirectPropulsionInControlPrioritySource( _sourceHeap );

                // Set-up the Propulsion-Line... This is US!
                // We know the Node Record is valid so the Binding Design Reference will be too...
                ppropulsionLine->SetProviderReference( NodeDataManager::BindingDesignReference() );
                ppropulsionLine->SetBoundLocation( PCUPropulsionLine::Context().Local.Location );
                // PCUPropulsionLine *DOES* care about Jet Role - but only for itself - we read it from Context when required...
                ppropulsionLine->SetShaftEngagementControlIsFitted( PCUPropulsionLine::Configuration().Local.ShaftEngagementControlIsFitted );
                ppropulsionLine->SetGearboxBackflushIsFitted( PCUPropulsionLine::Configuration().Local.GearboxBackflushIsFitted );

                // Create Linked System Functions and Link them
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddAllNonElectricOptionalSources( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::BackupDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::Gearbox();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::Engine();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( PCUPropulsionLine::Binding().JetControllerIsFitted )
                {
                    // Link the Two types of Jet Function
                    //  - Steering + Bearing + RPM vs.
                    //  - Reverse + Hydraulic
                    // We always have a bearing, so the SteeringBearing sources always exist,
                    // but the ReverseHydraulic sources are optional and are not created for pure boost jets.
                    // Initialise the Jet Source Owners & Link them to the Propulsion-Line...
                    if ( PCUPropulsionLine::Binding().JetController.SteeringBearingUnitDesignReference != AVX3Types::DesignReference::Values::None )
                    {
                        auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetSteering();
                        if ( plinkedFunction != nullptr )
                        {
                            // We got it! Add Extra Sauces...
                            plinkedFunction->AddLinearJetFeedbackSources( _sourceHeap );
                            // Set-up the Jet...
                            plinkedFunction->SetProviderReference( PCUPropulsionLine::Binding().JetController.SteeringBearingUnitDesignReference );
                            ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                        }
                    }
                    if ( PCUPropulsionLine::Binding().JetController.ReverseHydraulicUnitDesignReference != AVX3Types::DesignReference::Values::None )
                    {
                        auto* plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::JetReverse();
                        if ( plinkedFunction != nullptr )
                        {
                            // We got it! Add Extra Sauces...
                            plinkedFunction->AddAllOptionalSources( _sourceHeap );
                            // Set-up the Jet... (may actually be the same GUID as the 'Steering')
                            plinkedFunction->SetProviderReference( PCUPropulsionLine::Binding().JetController.ReverseHydraulicUnitDesignReference );
                            ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                        }
                    }
                }
                // PENDING: FiFi/CAP: FFSInterfaceIsFitted is currently in the parameter section of the node record.
                //                    This is to reduce the size when saving to NV. In CAP, this should be moved to
                //                    the binding section.
                if ( PCUPropulsionLine::Parameters().PropulsionLine.FFSInterfaceIsFitted )
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::FFSController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add Extra Sauces...
                        plinkedFunction->AddFFSExternalInputSources( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( PCUPropulsionLine::Binding().IOExpanderIsFitted )
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::IOExpander();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->SetProviderReference( PCUPropulsionLine::Binding().IOExpander.UnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                for ( uint_fast8_t dpIndex = 0; dpIndex < PCUPropulsionLine::Binding().DirectPropulsionControllerCount; dpIndex++ )
                {
                    // See Review:7610 (http://hamctl-reviewboard/reviews/r/7610/) - the order in the array (index) *IS* the Priority.
                    // The order in the NR array is guaranteed to follow the order in the FST array.
                    // NOTE that Index is 0-based (as usual) but Priority is 1-based *BUT* '0' = "One" in the Priority Enum.
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::DirectPropulsionController( static_cast<HJTypes::DirectPropulsionControlPriority>( dpIndex ) );
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->SetProviderReference( PCUPropulsionLine::Binding().DirectPropulsionController[dpIndex].UnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( PCUPropulsionLine::Binding().LocalControllerIsFitted )
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::LocalDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->SetProviderReference( PCUPropulsionLine::Binding().LocalController.UnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( PCUPropulsionLine::Binding().ElectricMachineInterfaceIsFitted )
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricMachineInterface();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddElectricMachineSources( _sourceHeap );
                        plinkedFunction->SetProviderReference( PCUPropulsionLine::Binding().ElectricMachineInterface.UnitDesignReference );
                        ppropulsionLine->AddElectricMachineInterface( *plinkedFunction );
                    }
                }

                if ( PCUPropulsionLine::Binding().ExternalHybridControlInterfaceIsFitted )
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ExternalHybridControlInterface( PCUPropulsionLine::Context().Local.Location );
                    if ( plinkedFunction != nullptr )
                    {
                        // No Extra Sauces... all mandatory
                        // Set-up the hybrid control interface...
                        plinkedFunction->SetProviderReference( PCUPropulsionLine::Binding().ExternalHybridControlInterface.UnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::AdvancedController* PropulsionLineModelManager::BuildAdvancedController( uint32_t index )
    {
        // Check that an AdvancedController is in the Binding Data
        SystemModels::AVX3::AdvancedController* padvancedController = nullptr;
        if ( index < PCUPropulsionLine::Binding().AdvancedControllerCount )
        {
            // Create a new AdvancedController ready to be bound to an ACU
            padvancedController = new( _sourceOwnerHeap ) SystemModels::AVX3::AdvancedController();
            if ( padvancedController != nullptr )
            {
                // We got one! Add Extra Sauces...
                padvancedController->AddHeadingAndVelocityFeedbackSources( _sourceHeap );
                // Set-up the AdvancedController...
                PCUPropulsionLineNodeRecord::BindingSection::AdvancedControllerData& advancedControllerData =
                    PCUPropulsionLine::Binding().AdvancedController[index];
                padvancedController->SetProviderReference( advancedControllerData.UnitDesignReference );
            }
        }
        return padvancedController;
    }

}
// namespace AVX3
