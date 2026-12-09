/// Display Model Manager
///
/// Manages the model of the system that a SDUDisplay has
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "HJIdentity/NodeIdentity.h"

#include "OperatingConditionManager.h"
#include "SDUDisplay.h"
#include "SDUDisplayParameters.h"
#include "DisplayModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::Types;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Characteristics::Identity;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;

namespace
{
    /// Enable ElectricalSystemLookup for this Node App
    HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup electricalSystemLookupInstance;
}

// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void DisplayModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>( GetInstance() )->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void DisplayModelManager::UpdateSystemModel()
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
        if ( SDUDisplay::NodeRecordExists() )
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

            // Whether we have binding data or not, bind a DisplayController to the Local Unit
            // PENDING :(WLF:) Do this manually here??? Or should we ALWAYS call manager.BuildSystemModel() and
            // let each Build<Thing>() function decide what to do based on SDUDisplay::NodeRecordExists()???
            SystemModels::AVX3::DisplayController* plocalDisplayController = BuildLocalDisplayController();
            if ( plocalDisplayController != nullptr )
            {
                // We got it!
                // Link the DisplayController to the System - NOTE that even though we have NO valid Node Record, will still get bound
                // correctly as it is a Local Function and so is bound by Unit GUID rather than Design Reference.
                plocalDisplayController->SetParentSystem( _model );
                HamJet::RTE::Diagnostics::Trace::WriteLineIf( _Trace, "Add LOCAL DisplayController( Ref=%u )",
                                                              plocalDisplayController->ProviderReference().BaseValue() );
            }

        }

        SystemModelUpdated();
    }

    void DisplayModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::Area* DisplayModelManager::BuildArea( uint32_t index )
    {
        // Check this Area is in the Binding Data
        SystemModels::AVX3::Area* parea = nullptr;
        if ( index < SDUDisplay::Binding().AreaCount )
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

    SystemModels::AVX3::ControlStation* DisplayModelManager::BuildControlStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Control Station is in the Binding Data
        SystemModels::AVX3::ControlStation* pstation = nullptr;
        if ( index < SDUDisplay::Binding().ControlStationCount )
        {
            // Create Control Station
            pstation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the ControlStation...
                const auto& stationBinding = SDUDisplay::Binding().ControlStation[index];

                pstation->SetName( stationBinding.Configuration.Name );

                areaIndex = stationBinding.Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::EngineeringStation* DisplayModelManager::BuildEngineeringStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Engineering Station is in the Binding Data
        SystemModels::AVX3::EngineeringStation* pstation = nullptr;
        if ( index < SDUDisplay::Binding().EngineeringStationCount )
        {
            // Create Control Station
            pstation = new( _sourceOwnerHeap ) SystemModels::AVX3::EngineeringStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the Engineering Station...
                const auto& stationBinding = SDUDisplay::Binding().EngineeringStation[index];
                pstation->SetRole( stationBinding.Configuration.Role );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::SupportInterface();
                    if ( plinkedFunction != nullptr )
                    {
                        const auto& supportInterfaceBinding = stationBinding.EngineerSupportInterface;
                        plinkedFunction->SetProviderReference( supportInterfaceBinding.Provider.UnitDesignReference );
                        pstation->LinkSourceOwner( *plinkedFunction );
                    }
                }

                areaIndex = stationBinding.Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::SupportInterface* DisplayModelManager::BuildOperatorSupportInterface( uint32_t index,
                                                                                              uint32_t& areaIndex, uint32_t& stationIndex )
    {
        // NOTE that we only create Support Interface System Functions for SDUDisplays OTHER than this one.
        // We're only interested in tracking what the OTHERS are up to - we determine out own status locally...

        // Check this Support Interface is in the Binding Data
        SystemModels::AVX3::SupportInterface* psupportInterface = nullptr;
        if ( index < SDUDisplay::Binding().OperatorSupportInterfaceCount )
        {
            const auto& supportInterfaceBinding = SDUDisplay::Binding().OperatorSupportInterface[index];
            // If this is NOT the local Support Interface (the one for THIS SDUDisplay)...
            if ( supportInterfaceBinding.Provider.UnitDesignReference != NodeDataManager::BindingDesignReference() )
            {
                // ...Create Support Interface
                psupportInterface = new( _sourceOwnerHeap ) SystemModels::AVX3::SupportInterface();
                if ( psupportInterface != nullptr )
                {
                    // We got one!
                    // Set-up the SupportInterface...
                    psupportInterface->SetProviderReference( supportInterfaceBinding.Provider.UnitDesignReference );

                    areaIndex = supportInterfaceBinding.Context.AreaIndex;
                    stationIndex = supportInterfaceBinding.Context.ControlStationIndex;
                }
            }
        }
        return psupportInterface;
    }

    SystemModels::AVX3::OperatingPosition* DisplayModelManager::BuildOperatingPosition( uint32_t index,
                                                                                        uint32_t& areaIndex, uint32_t& stationIndex )
    {
        // Check this Operating Position is in the Binding Data
        SystemModels::AVX3::OperatingPosition* pposition = nullptr;
        if ( index < SDUDisplay::Binding().OperatingPositionCount )
        {
            // Create Operating Position
            pposition = new(_sourceOwnerHeap) SystemModels::AVX3::OperatingPosition();
            if ( pposition != nullptr )
            {
                // We got one!
                // Set-up the OperatingPosition...
                const auto& positionBinding = SDUDisplay::Binding().OperatingPosition[index];

                areaIndex = positionBinding.Context.AreaIndex;
                stationIndex = positionBinding.Context.ControlStationIndex;
            }
        }
        return pposition;
    }

    SystemModels::AVX3::StandardControlSet* DisplayModelManager::BuildStandardControlSet( uint32_t index,
                                                                                          uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                          uint32_t& operatingPositionIndex )
    {
        // Check this Standard Control Set is in the Binding Data
        SystemModels::AVX3::StandardControlSet* pcontrolSet = nullptr;
        if ( index < SDUDisplay::Binding().StandardControlSetCount )
        {
            // Create Standard Control Set
            pcontrolSet = new( _sourceOwnerHeap ) SystemModels::AVX3::StandardControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one!
                // Set-up the StandardControlSet...
                const auto& controlSetBinding = SDUDisplay::Binding().StandardControlSet[index];

                pcontrolSet->SetProviderReference( controlSetBinding.Helm.UnitDesignReference );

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
                        // Dual Input. (Separate, combined, mixed lever)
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

    SystemModels::AVX3::ThreeAxisControlSet* DisplayModelManager::BuildThreeAxisControlSet( uint32_t index,
                                                                                            uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                            uint32_t& operatingPositionIndex )
    {
        // Check this Three-Axis Control Set is in the Binding Data
        SystemModels::AVX3::ThreeAxisControlSet* pcontrolSet = nullptr;
        if ( index < SDUDisplay::Binding().ThreeAxisControlSetCount )
        {
            // Create Three-Axis Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::ThreeAxisControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one!
                // Set-up the ThreeAxisControlSet...
                const auto& binding = SDUDisplay::Binding().ThreeAxisControlSet[index];

                pcontrolSet->SetProviderReference( binding.Provider.UnitDesignReference );

                areaIndex = binding.Context.AreaIndex;
                stationIndex = binding.Context.ControlStationIndex;
                operatingPositionIndex = binding.Context.OperatingPositionIndex;
            }
        }
        return pcontrolSet;
    }

    SystemModelManager::ExternalControlStation DisplayModelManager::BuildExternalControlStation( uint32_t index, uint32_t& areaIndex )
    {
        ExternalControlStation result;
        if ( index < SDUDisplay::Binding().ExternalControlStationCount )
        {
            // Build the External Control Station
            result.ControlStation = new( _sourceOwnerHeap ) SystemModels::AVX3::ControlStation( true );
            if ( result.ControlStation != nullptr )
            {
                auto& binding = SDUDisplay::Binding().ExternalControlStation[index];

                // Name should be one of the JETlink / JETsense Names
                result.ControlStation->SetName( binding.Configuration.Name );

                areaIndex = binding.Context.AreaIndex;

                // Automagically Create an Operating Position for the External Station
                result.OperatingPosition = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatingPosition();
                if ( result.OperatingPosition != nullptr )
                {
                    // We got one! Create what we need to...

                    // Create the User HMI
                    auto* poperatorHMI = new(_sourceOwnerHeap) SystemModels::AVX3::OperatorHMI( AVX3Types::OperatorHMIRole::External );
                    if ( poperatorHMI != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        poperatorHMI->SetProviderReference( binding.Provider.UnitDesignReference );
                        // Link the Source Owner
                        result.OperatingPosition->AddOperatorHMI( *poperatorHMI );
                    }

                    // Create a Standard Control Set for the External Station
                    // PENDING: We always assume that an ExternalHybrid is a Transfluid vessel, and that
                    // the XCIU Standard control set represents the Transfluid system. This will need to
                    // change for future ExternalHybrid implementations.
                    if ( SDUDisplayParameters::PropulsionType() == HJTypes::VesselPropulsionType::ExternalHybrid )
                    {
                        if ( result.StandardControlSet = new( _sourceOwnerHeap ) SystemModels::AVX3::StandardControlSet();
                             result.StandardControlSet != nullptr )
                        {
                            // We got one! Bind XCI inputs...
                            result.StandardControlSet->SetProviderReference( binding.Provider.UnitDesignReference );
                            // Create Dual Inputs as if they were Separate Levers
                            HJTypes::InputTarget targets[] = { HJTypes::InputTarget::Port, HJTypes::InputTarget::Starboard };
                            {
                                HJTypes::ControlSurface surfaces[] = { HJTypes::ControlSurface::Reverse, HJTypes::ControlSurface::Reverse };
                                result.StandardControlSet->AddDualInput( _sourceOwnerHeap, binding.Provider.UnitDesignReference,
                                                                         surfaces, targets );
                            }
                            {
                                HJTypes::ControlSurface surfaces[] = { HJTypes::ControlSurface::Throttle, HJTypes::ControlSurface::Throttle };
                                result.StandardControlSet->AddDualInput( _sourceOwnerHeap, binding.Provider.UnitDesignReference,
                                                                         surfaces, targets );
                            }
                        }
                    }
                    // Create a Three-Axis Control Set for the External Station
                    result.ThreeAxisControlSet = new( _sourceOwnerHeap ) SystemModels::AVX3::ThreeAxisControlSet();
                    if ( result.ThreeAxisControlSet != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        result.ThreeAxisControlSet->SetProviderReference( binding.Provider.UnitDesignReference );
                    }
                    // Create a Targeted Control Set for the External Station - NOTE: MUST BE AFTER Three-Axis Control Set!!!
                    result.TargetedControlSet = new( _sourceOwnerHeap ) SystemModels::AVX3::TargetedControlSet();
                    if ( result.TargetedControlSet != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        result.TargetedControlSet->SetProviderReference( binding.Provider.UnitDesignReference );
                        // Add Extra Sauces...
                        for ( uint_fast8_t j = 0; j < SDUDisplay::Binding().PropulsionLineCount; j++ )
                        {
                            result.TargetedControlSet->AddTargetedControlInputs( _sourceHeap, SDUDisplay::Binding().PropulsionLine[j].PropulsionController.Location );
                        }
                    }
                    if ( SDUDisplay::Binding().AdvancedControllerCount > 0 )
                    {
                        // Create a Navigation Control Set for the External Station
                        result.NavigationControlSet = new( _sourceOwnerHeap ) SystemModels::AVX3::NavigationControlSet();
                        if ( result.NavigationControlSet != nullptr )
                        {
                            // We got one! Bind XCI inputs...
                            result.NavigationControlSet->SetProviderReference( binding.Provider.UnitDesignReference );
                        }
                    }
                }
            }
        }
        return result;
    }

    SystemModels::AVX3::ElectricalSystemInterface* DisplayModelManager::BuildElectricalSystemInterface( uint32_t index )
    {
        // Check that an ElectricalSystemInterface is in the Binding Data
        SystemModels::AVX3::ElectricalSystemInterface* pelectricalSystemInterface = nullptr;
        if ( index < SDUDisplay::Binding().ElectricalSystemInterfaceCount )
        {
            // Create a new ElectricalSystemInterface ready to be bound to an ESIU
            const auto& electricalSystemInterfaceData = SDUDisplay::Binding().ElectricalSystemInterface[index];
            pelectricalSystemInterface = new(_sourceOwnerHeap) SystemModels::AVX3::ElectricalSystemInterface();
            if ( pelectricalSystemInterface != nullptr )
            {
                // We got one! Add Extra Sauces...
                // .... none as of yet!
                // Set-up the ElectricalSystemInterface...
                pelectricalSystemInterface->SetProviderReference( electricalSystemInterfaceData.Provider.UnitDesignReference );
                pelectricalSystemInterface->SetIdentifier( electricalSystemInterfaceData.Context.Identifier );

                // No Linked System Functions!

                // Build Electrical System
                const auto& electricalSystemSection = electricalSystemInterfaceData.ElectricalSystem;

                auto* pelectricalSystem = CreateElectricalSystem( electricalSystemSection.Configuration.EnergyStorageSystemIsFitted,
                                                                  electricalSystemSection.Configuration.ShoreChargingIsFitted,
                                                                  electricalSystemSection.Context.Scope );
                if ( pelectricalSystem != nullptr )
                {
                    // Add extra sauces... we do this here as we don't want to add this to
                    // the aggregated Electrical System model item
                    pelectricalSystem->AddShoreChargingPlugLockCountSources( _sourceHeap );
                    pelectricalSystemInterface->LinkSourceOwner( *pelectricalSystem );
                }
            }
        }
        return pelectricalSystemInterface;
    }



    SystemModels::AVX3::PropulsionLine* DisplayModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index < SDUDisplay::Binding().PropulsionLineCount )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! Add Extra Sauces...
                ppropulsionLine->AddEmergencyDisengageSources( _sourceHeap );
                ppropulsionLine->AddControlFeedbackSources( _sourceHeap );
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );
                ppropulsionLine->AddJetSetupInProgressSource( _sourceHeap );
                ppropulsionLine->AddDirectPropulsionInControlPrioritySource( _sourceHeap );
                ppropulsionLine->AddHybridOutputSources( _sourceHeap );
                ppropulsionLine->AddElectricMachineStatusSources( _sourceHeap );
                ppropulsionLine->AddShaftStatusSources( _sourceHeap );
                ppropulsionLine->AddNextModeSources( _sourceHeap );

                ppropulsionLine->AddJetOperatingTimeSource( _sourceHeap );
                // Set-up the Propulsion-Line...
                const auto& propulsionLineData = SDUDisplay::Binding().PropulsionLine[index];
                {
                    const auto& propulsionControllerData = propulsionLineData.PropulsionController;
                    ppropulsionLine->SetProviderReference( propulsionControllerData.UnitDesignReference );
                    ppropulsionLine->SetBoundLocation( propulsionControllerData.Location );
                    ppropulsionLine->SetRole( propulsionControllerData.JetRole );
                    ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionControllerData.ShaftEngagementControlIsFitted );
                }

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddPowertrainOutputSources( _sourceHeap );
                        plinkedFunction->AddControlResponseSources( _sourceHeap );
                        plinkedFunction->AddEngineOutputSources( _sourceHeap );
                        plinkedFunction->AddControlResponseSources( _sourceHeap );
                        plinkedFunction->AddEngineOutputSources( _sourceHeap );
                        plinkedFunction->AddElectricMachineOutputSources( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    // The Gearbox is *only* needed to provide access to the physical gearbox state for the
                    // HybridInformationScreen. All other functions in this node app use shaft-engagement
                    // which is part of the Propulsion-Line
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

                // Link the Two types of Jet Function
                //  - Steering + Bearing + RPM vs.
                //  - Reverse + Hydraulic
                // Initialise the Jet Source Owners & Link them to the Propulsion-Line...
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetSteering();
                    if ( plinkedFunction != nullptr )
                    {
                        // // We got it! Add Extra Sauces... (only interested in Bearing Oil)
                        plinkedFunction->AddBearingOilSources( _sourceHeap );

                        // Set-up the Jet...
                        plinkedFunction->SetProviderReference( propulsionLineData.JetController.SteeringBearingUnitDesignReference );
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
                        plinkedFunction->SetProviderReference( propulsionLineData.JetController.ReverseHydraulicUnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                if ( propulsionLineData.ElectricMachineInterfaceIsFitted )
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricMachineInterface();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddElectricMachineSources( _sourceHeap );
                        plinkedFunction->SetProviderReference( propulsionLineData.ElectricMachineInterface.UnitDesignReference );
                        ppropulsionLine->AddElectricMachineInterface( *plinkedFunction );
                    }
                }

                if ( propulsionLineData.PropulsionController.FFSIsFitted )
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

    SystemModels::AVX3::RemoteController* DisplayModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < SDUDisplay::Binding().RemoteControllerCount )
        {
            // Create RemoteController
            const auto& binding = SDUDisplay::Binding().RemoteController[index];
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddInControlSetContextSource( _sourceHeap );
                premoteController->AddRemoteNotificationLevelSources( _sourceHeap );
                premoteController->AddControlModeSources( _sourceHeap );
                premoteController->AddControlMethodSource( _sourceHeap );
                premoteController->AddControlTransferLockedSource( _sourceHeap );
                premoteController->AddVesselStatusSources( _sourceHeap );
                premoteController->AddVesselPowerModeSources( _sourceHeap );
                premoteController->AddRemoteHybridAvailabilitySources( _sourceHeap );
                premoteController->AddRemoteElectricalSystemControlAvailabilitySources( _sourceHeap );
                // We only need ONE of these for each RemoteController - the one for THIS Area...
                premoteController->AddAreaIlluminationLevelSource( _sourceHeap, SDUDisplay::Context().Local.AreaIndex );
                premoteController->AddRemoteAvailabilitySources( _sourceHeap );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( binding.UnitDesignReference );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one! Add Extra Sauces...
                        plinkedFunction->AddCommonRemoteSources( _sourceHeap );
                        plinkedFunction->AddRemoteGearboxDemandSources( _sourceHeap );
                        plinkedFunction->AddRemoteBackupOpenLoopControlSources( _sourceHeap );
                        plinkedFunction->AddRemoteDirectSurfaceDemandSources( _sourceHeap );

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
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::AutopilotController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                // PENDING: This could do with a rename to "AggregatedElectricalSystemIsFitted"
                // or maybe something more reflective of what features require an Aggregated Electrical System.
                if ( binding.AggregatedEnergyStorageSystemIsFitted )
                {
                    auto* plinkedFunction = CreateElectricalSystem( true, false, HJTypes::ElectricalSystemScope::Vessel );
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteController;
    }

    SystemModels::AVX3::AdvancedController* DisplayModelManager::BuildAdvancedController( uint32_t index )
    {
        // Check this AdvancedController is in the Binding Data
        SystemModels::AVX3::AdvancedController* padvancedController = nullptr;
        if ( index < SDUDisplay::Binding().AdvancedControllerCount )
        {
            // Create AdvancedController
            padvancedController = new(_sourceOwnerHeap) SystemModels::AVX3::AdvancedController();
            if ( padvancedController != nullptr )
            {
                // We got one! Add Extra Sauces...
                padvancedController->AddSetpointStatusSources( _sourceHeap );
                padvancedController->AddGPSStatusSources( _sourceHeap );
                padvancedController->AddHeadingAndVelocityFeedbackSources( _sourceHeap );
                // Set-up the AdvancedController ready to be bound to a AdvancedControlUnit
                padvancedController->SetProviderReference( SDUDisplay::Binding().AdvancedController[index].UnitDesignReference );
            }
        }
        return padvancedController;
    }

    SystemModels::AVX3::DisplayController* DisplayModelManager::BuildLocalDisplayController()
    {
        // There should only ever be 1 of these... That's what LOCAL means...
        auto plocalDisplayController = new(_sourceOwnerHeap) SystemModels::AVX3::DisplayController();
        if ( plocalDisplayController != nullptr )
        {
            // We got it! Add Extra Sauces...
            plocalDisplayController->AddButtonInputSources( _sourceHeap );
            // Set-up the Local DisplayController...
            // This is always bound to our local Unit GUID, even if we don't have a Node Record.
            plocalDisplayController->SetProviderReference( NodeIdentity::UnitGUID() );
        }
        return plocalDisplayController;
    }

    SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* DisplayModelManager::BuildAssociatedAlarmAckOrSilenceHMI()
    {
        SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* passociatedAlarmAckOrSilenceHMI = nullptr;

        if ( SDUDisplay::Binding().AssociatedAlarmAckOrSilenceHMIIsFitted )
        {
            passociatedAlarmAckOrSilenceHMI = new(_sourceOwnerHeap) SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI();
            if ( passociatedAlarmAckOrSilenceHMI != nullptr )
            {
                // We got it! No Extra Sauces required

                passociatedAlarmAckOrSilenceHMI->SetProviderReference( SDUDisplay::Binding().AssociatedAlarmAckOrSilenceHMI.Provider.UnitDesignReference );
            }
        }
        return passociatedAlarmAckOrSilenceHMI;
    }

    SystemModels::AVX3::ElectricalSystem* DisplayModelManager::CreateElectricalSystem( bool essIsFitted, bool shoreChargingIsFitted, HamJet::Types::HJTypes::ElectricalSystemScope scope )
    {
        auto pelectricalSystem = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystem( scope );
        if ( pelectricalSystem != nullptr )
        {
            // Add sauces
            pelectricalSystem->AddElectricalSystemStatusSources( _sourceHeap );

            // Currently only 0 or 1 supported, so we don't need a count here.
            static_assert( SystemModels::AVX3::SystemConstraints::MaximumShoreChargingInletsPerElectricalSystem == 1 );
            pelectricalSystem->SetShoreChargingInletCount( shoreChargingIsFitted ? 1 : 0 );

            // Add an Energy Storage System, if fitted
            if ( essIsFitted )
            {
                auto pess = new( _sourceOwnerHeap ) SystemModels::AVX3::EnergyStorageSystem();
                if ( pess != nullptr )
                {
                    // Add sauces
                    pess->AddEnergyStorageSystemStatusSources( _sourceHeap );

                    pelectricalSystem->LinkSourceOwner( *pess );
                }
            }
        }
        return pelectricalSystem;
    }

}
// namespace AVX3
