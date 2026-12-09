/// XCIU Control Interface Model Manager
///
/// Manages the model of the system that an XCIUControlInterface has
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "OperatingConditionManager.h"
#include "XCIUControlInterface.h"
// NOTE that this code assumes Parameters are loaded BEFORE the System Model is built
// Parameters are loaded in XCIUControlInterface::HandleNewNodeRecord() - which is called BEFORE XCIUControlnterface::UpdateSystemModel()
// @see BoundNode::LoadAndCheckNodeRecord()
#include "XCIUControlInterfaceParameters.h"
#include "XCPOutputManager.h"

#include "XCIUControlInterfaceModelManager.h"

using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void XCIUControlInterfaceModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(GetInstance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void XCIUControlInterfaceModelManager::UpdateSystemModel()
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
        if ( XCIUControlInterface::NodeRecordExists() )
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

        // NOTE: Dependent classes expect this to be called EVEN if the System Model was not built...
        SystemModelUpdated();
    }

    void XCIUControlInterfaceModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();

        // Reset the magic JETsense 'Operator Position Feedback' control point
        XCPOutputManager::SetOperatorPositionFeedbackControlSet();
    }


    SystemModels::AVX3::Area* XCIUControlInterfaceModelManager::BuildArea( uint32_t index )
    {
        // Check this Area is in the Binding Data
        SystemModels::AVX3::Area* parea = nullptr;
        if ( index < XCIUControlInterface::Binding().AreaCount )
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

    SystemModels::AVX3::ControlStation* XCIUControlInterfaceModelManager::BuildControlStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Control Station is in the Binding Data
        SystemModels::AVX3::ControlStation* pstation = nullptr;
        if ( index < XCIUControlInterface::Binding().ControlStationCount )
        {
            // Create Control Station
            pstation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the ControlStation...
                XCIUControlInterfaceNodeRecord::BindingSection::ControlStationSection& stationBinding =
                                                                                            XCIUControlInterface::Binding().ControlStation[index];

                pstation->SetName( stationBinding.Configuration.Name );
                // Don't need anything else for XCIUControlInterface - just the Name...

                areaIndex = stationBinding.Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::OperatingPosition* XCIUControlInterfaceModelManager::BuildOperatingPosition( uint32_t index,
                                                                                                     uint32_t& areaIndex, uint32_t& stationIndex )
    {
        // Check this Operating Position is in the Binding Data
        SystemModels::AVX3::OperatingPosition* pposition = nullptr;
        if ( index < XCIUControlInterface::Binding().OperatingPositionCount )
        {
            // Create Operating Position
            pposition = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatingPosition();
            if ( pposition != nullptr )
            {
                // We got one!
                // Set-up the OperatingPosition...
                auto& binding = XCIUControlInterface::Binding().OperatingPosition[index];

                // Create the Operator HMI - XCIU is only ever bound to one (if there are multiple we don't care, we trust that the Node Record
                // is giving us *the* one we need to care about)
                // The XCIU doesn't care whether the role is Primary or PrimaryHybrid, so we assume Primary
                // Other OperatorHMI Roles are not supported here, and we shouldn't be bound to them
                auto* poperatorHMI = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatorHMI( AVX3Types::OperatorHMIRole::Primary );
                if ( poperatorHMI != nullptr )
                {
                    // We got one! Bind StationDisplayUnit inputs...
                    poperatorHMI->SetProviderReference( binding.OperatorHMI.Provider.UnitDesignReference );

                    // Link the Source Owner
                    pposition->AddOperatorHMI( *poperatorHMI );
                }
                // Create a Notification Indicator. Although there can be two Notification Indicators per Operating Position (e.g. on a mythical sex-jet)
                // the  XCIU is only ever bound to one. We trust that the Node Record is giving us *the* one we need to care about.
                auto* pnotificationIndicator = new( _sourceOwnerHeap ) SystemModels::AVX3::NotificationIndicator();
                if ( pnotificationIndicator != nullptr )
                {
                    // We got one! Bind StationDisplayUnit inputs...
                    // We assume here that all OperatorHMIs are also NotificationIndicators
                    pnotificationIndicator->SetProviderReference( binding.OperatorHMI.Provider.UnitDesignReference );

                    // Link the Source Owner
                    pposition->AddNotificationIndicator( *pnotificationIndicator );
                }

                pposition->SetAssociatedOperatorHMIIsFitted( binding.Configuration.AssociatedOperatorHMIIsFitted );

                areaIndex = binding.Context.AreaIndex;
                stationIndex = binding.Context.ControlStationIndex;
            }
        }
        return pposition;
    }

    SystemModels::AVX3::StandardControlSet* XCIUControlInterfaceModelManager::BuildStandardControlSet( uint32_t index,
                                                                                                       uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                                       uint32_t& operatingPositionIndex )
    {
        // Check this Standard Control Set is in the Binding Data
        SystemModels::AVX3::StandardControlSet* pcontrolSet = nullptr;
        if ( index < XCIUControlInterface::Binding().StandardControlSetCount )
        {
            // Create Standard Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::StandardControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one!
                // Set-up the StandardControlSet...
                auto& controlSetBinding = XCIUControlInterface::Binding().StandardControlSet[index];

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
                        // Dual Input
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
                // Notify the XCPOutputManager if this is our magic JETsense Control Set...
                if ( controlSetBinding.Configuration.IsJETsenseControlPoint )
                {
                    XCPOutputManager::SetOperatorPositionFeedbackControlSet( pcontrolSet );
                }
                areaIndex = controlSetBinding.Context.AreaIndex;
                stationIndex = controlSetBinding.Context.ControlStationIndex;
                operatingPositionIndex = controlSetBinding.Context.OperatingPositionIndex;
            }
        }
        return pcontrolSet;
    }

    SystemModels::AVX3::ThreeAxisControlSet* XCIUControlInterfaceModelManager::BuildThreeAxisControlSet( uint32_t index,
                                                                                                         uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                                         uint32_t& operatingPositionIndex )
    {
        // Check this Three-Axis Control Set is in the Binding Data
        SystemModels::AVX3::ThreeAxisControlSet* pcontrolSet = nullptr;
        if ( index < XCIUControlInterface::Binding().ThreeAxisControlSetCount )
        {
            // Create Three-Axis Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::ThreeAxisControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one! Add Extra Sauces...
                pcontrolSet->AddThreeAxisButtonInputSources( _sourceHeap );
                // Set-up the ThreeAxisControlSet...
                auto& controlSetBinding = XCIUControlInterface::Binding().ThreeAxisControlSet[index];

                pcontrolSet->SetProviderReference( controlSetBinding.Provider.UnitDesignReference );

                areaIndex = controlSetBinding.Context.AreaIndex;
                stationIndex = controlSetBinding.Context.ControlStationIndex;
                operatingPositionIndex = controlSetBinding.Context.OperatingPositionIndex;
            }
        }
        return pcontrolSet;
    }

    SystemModelManager::ExternalControlStation XCIUControlInterfaceModelManager::BuildExternalControlStation( uint32_t index,
                                                                                                                  uint32_t& areaIndex )
    {
        // WE ACTUALLY ONLY NEED THIS SO WE CAN GET TELL WHEN THE XCI STATION IS IN-CONTROL!!!

        ExternalControlStation result;
        if ( ( index == 0 ) && XCIUControlInterface::Configuration().ExternalControlStationIsFitted )
        {
            // Build an External Control Interface (as a Control Station) to represent ourselves
            result.ControlStation = new( _sourceOwnerHeap ) SystemModels::AVX3::ControlStation( true );
            if ( result.ControlStation != nullptr )
            {
                // Name should be one of the JETlink / JETsense Names
                result.ControlStation->SetName( XCIUControlInterfaceParameters::XCIName() );
                areaIndex = XCIUControlInterface::Configuration().ExternalControlStation.AreaIndex;
            }
        }
        return result;
    }


    SystemModels::AVX3::PropulsionLine* XCIUControlInterfaceModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index < XCIUControlInterface::Binding().PropulsionLineCount )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! Add Extra Sauces...
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );
                ppropulsionLine->AddSupplyABSources( _sourceHeap );
                // WE DO NOT CARE about X/Y and Steering/Reverse Control Feedback - just the Throttle and Shaft Engagement...
                ppropulsionLine->AddCommonControlFeedbackSources( _sourceHeap );
                ppropulsionLine->AddShaftStatusSources( _sourceHeap );
                // Set-up the Propulsion-Line...
                XCIUControlInterfaceNodeRecord::BindingSection::PropulsionLineData& propulsionLineBinding =
                                                                                            XCIUControlInterface::Binding().PropulsionLine[index];
                ppropulsionLine->SetProviderReference( propulsionLineBinding.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( propulsionLineBinding.Location );

                ppropulsionLine->SetRole( propulsionLineBinding.JetRole );
                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionLineBinding.ShaftEngagementControlIsFitted );

                // Initialise the Jet Steering Source Owner (for Bearing Oil Sensors) & Link it to the Propulsion-Line...
                // NOTE that we get the Steering Feedback from the Propulsion-Line itself!!!
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetSteering();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one! Add Extra Sauces... (Just the Bearing Oil for Steering)
                        plinkedFunction->AddBearingOilSources( _sourceHeap );
                        // Set-up the Jet...
                        plinkedFunction->SetProviderReference( propulsionLineBinding.SteeringJetControlUnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Initialise the Jet Reverse Source Owner (for Hydraulic Oil Sensors) & Link it to the Propulsion-Line...
                // NOTE that we get the Reverse Feedback from the Propulsion-Line itself!!!
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetReverse();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one! Add Extra Sauces...
                        plinkedFunction->AddAllOptionalSources( _sourceHeap );
                        // Set-up the Jet...
                        plinkedFunction->SetProviderReference( propulsionLineBinding.ReverseJetControlUnitDesignReference );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Initialise the Engine Source Owner & Link it to the Propulsion-Line...
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::Engine();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one!
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Initialise the Gearbox Source Owner & Link it to the Propulsion-Line...
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::Gearbox();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one!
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
                        plinkedFunction->AddEngineOutputSources( _sourceHeap );
                        plinkedFunction->AddPowertrainOutputSources( _sourceHeap );

                        // PENDING: We always assume that an ExternalHybrid is a Transfluid vessel, and that
                        // the XCIU Standard control set represents the Transfluid system. This will need to
                        // change for future ExternalHybrid implementations.
                        if ( XCIUControlInterfaceParameters::PropulsionType() == HJTypes::VesselPropulsionType::ExternalHybrid )
                        {
                            plinkedFunction->AddExternalHybridOutputSources( _sourceHeap );
                        }

                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Initialise the Propulsion Error Controller Source Owner & Link it to the Propulsion-Line...
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got one! No Extra Sauces Needed...
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::RemoteController* XCIUControlInterfaceModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < XCIUControlInterface::Binding().RemoteControllerCount )
        {
            // Create RemoteController
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                const auto& binding = XCIUControlInterface::Binding().RemoteController[index];
                // We got one! Add Extra Sauces...
                premoteController->AddSyncCountSource( _sourceHeap );
                premoteController->AddControlModeSources( _sourceHeap );
                premoteController->AddControlMethodSource( _sourceHeap );
                premoteController->AddRemoteAvailabilitySources( _sourceHeap );
                premoteController->AddRemoteHybridAvailabilitySources( _sourceHeap );
                premoteController->AddRemoteElectricalSystemControlAvailabilitySources( _sourceHeap );
                premoteController->AddInControlSetContextSource( _sourceHeap );
                premoteController->AddControlTransferLockedSource( _sourceHeap );
                premoteController->AddRemoteNotificationLevelSources( _sourceHeap );
                premoteController->AddVesselPowerModeSources( _sourceHeap );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( binding.UnitDesignReference );

                // Create Linked System Functions and Link them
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
                    auto pelectricalSystem = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystem( HJTypes::ElectricalSystemScope::Vessel );
                    if ( pelectricalSystem != nullptr )
                    {
                        // No sources: This is only acting as the Owner for the Energy Storage System
                        premoteController->LinkSourceOwner( *pelectricalSystem );

                        auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::EnergyStorageSystem();
                        if ( plinkedFunction != nullptr )
                        {
                            plinkedFunction->AddEnergyStorageSystemStatusSources( _sourceHeap );

                            pelectricalSystem->LinkSourceOwner( *plinkedFunction );
                        }
                    }
                }
            }
        }
        return premoteController;
    }

    SystemModels::AVX3::Autopilot* XCIUControlInterfaceModelManager::BuildAutopilot( uint32_t index )
    {
        // Check that an Autopilot is in the Binding Data
        SystemModels::AVX3::Autopilot* pautopilot = nullptr;
        if ( index == 0 && XCIUControlInterface::Binding().AutopilotInterfaceIsFitted )
        {
            // Create a new Autopilot ready to be bound to a SDU
            pautopilot = new( _sourceOwnerHeap ) SystemModels::AVX3::Autopilot();
            if ( pautopilot != nullptr )
            {
                // We got one!
                // Set-up the Autopilot...
                pautopilot->SetProviderReference( XCIUControlInterface::Binding().AutopilotInterface.UnitDesignReference );
            }
        }
        return pautopilot;
    }

    SystemModels::AVX3::AdvancedController* XCIUControlInterfaceModelManager::BuildAdvancedController( uint32_t index )
    {
        // Check that an AdvancedController is in the Binding Data
        SystemModels::AVX3::AdvancedController* padvancedController = nullptr;
        if ( index < XCIUControlInterface::Binding().AdvancedControllerCount )
        {
            // Create a new AdvancedController ready to be bound to an ACU
            padvancedController = new( _sourceOwnerHeap ) SystemModels::AVX3::AdvancedController();
            if ( padvancedController != nullptr )
            {
                // We got one! Add Extra Sauces...
                padvancedController->AddAllOptionalSources( _sourceHeap );
                // Set-up the AdvancedController...
                auto& advancedControllerData = XCIUControlInterface::Binding().AdvancedController[index];
                padvancedController->SetProviderReference( advancedControllerData.UnitDesignReference );
            }
        }
        return padvancedController;
    }

    SystemModels::AVX3::ElectricalSystemInterface* XCIUControlInterfaceModelManager::BuildElectricalSystemInterface( uint32_t index )
    {
        // Check that an ElectricalSystemInterface is in the Binding Data
        SystemModels::AVX3::ElectricalSystemInterface* pelectricalSystemInterface = nullptr;
        if ( index < XCIUControlInterface::Binding().ElectricalSystemInterfaceCount )
        {
            // Create a new ElectricalSystemInterface ready to be bound to an ESIU
            const auto& electricalSystemInterfaceData = XCIUControlInterface::Binding().ElectricalSystemInterface[index];
            pelectricalSystemInterface = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystemInterface();
            if ( pelectricalSystemInterface != nullptr )
            {
                // We got one! Add Extra Sources
                // Set-up the ElectricalSystemInterface...
                pelectricalSystemInterface->SetProviderReference( electricalSystemInterfaceData.Provider.UnitDesignReference );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::ElectricalSystemErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        pelectricalSystemInterface->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Build Electrical System
                const auto& electricalSystemSection = electricalSystemInterfaceData.ElectricalSystem;
                auto pelectricalSystem = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystem( electricalSystemSection.Context.Scope );

                if ( pelectricalSystem != nullptr )
                {
                    pelectricalSystemInterface->LinkSourceOwner( *pelectricalSystem );
                }
            }
        }
        return pelectricalSystemInterface;
    }

}
// namespace AVX3
