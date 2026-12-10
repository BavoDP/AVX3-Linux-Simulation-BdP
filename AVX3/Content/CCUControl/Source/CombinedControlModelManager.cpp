/// CombinedControl Model Manager
///
/// Manages the model of the system that a CCUControl has
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

#include "Context.h"
#include "OperatingConditionManager.h"
#include "Utilities.h"
#include "CCUControl.h"

#include "CombinedControlModelManager.h"

#include "VesselControlParameters.h"
#include "Utilities.h"

using namespace HamJet::Models;
using namespace HamJet::Types;
using namespace HamJet::SystemAccess::AVX3;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;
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
    void CombinedControlModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(GetInstance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void CombinedControlModelManager::UpdateSystemModel()
    {
        // Clear out the NodeTracker's Node Table ready for the new Model
        // This will also call our own UnitHeap::Clear()
        NodeTracker::Clear();

        // Clear ourselves out
        Clear();

        // Clear stored pointers
        _plocalRemoteController = nullptr;
        _ppeerRemoteController = nullptr;

        if ( (OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped) &&
             (OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation) )
        {
            // We're being asked to update the SystemModel, but we're not Stopped or in Functional-Initialisation.... BAD!
            // BUT... This CAN happen when Critical Faults are present - we get stuck in "Non-Functional With Critical Faults".
            // So do nothing - everything is cleared, and it's just like we don't have a Node Record...
            return;
        }

        // Build the new Model...
        if ( CCUControl::NodeRecordExists() )
        {
            // Build a new System Model from Binding Data.
            // Everything will start off Unbound (as the NodeTracker is empty), and will
            // get bound as the NodeTracker sees Heartbeats from relevant Nodes.
            // NodeTracker's Handlers are all called in Command Thread, and so is this - so
            // there is no race condition here - everything will be built and ready
            // when the NodeTracker sees a Node, "Acquire"s a Unit, and tries to "Bind" it...
            BuildSystemModel();

            // PENDING: FiFi: Enable code when it supports FiFi
            // Initialise the FireFightingIndex class that flattens the Fire Fighting Control Sets for us
            // FireFightingIndex::Init( SystemModel() );
        }
        else
        {
            // PENDING: No valid Binding Data: Handle this properly
        }

        SystemModelUpdated();
    }

    void CombinedControlModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::Area* CombinedControlModelManager::BuildArea( uint32_t index )
    {
        // Check this Area is in the Binding Data
        SystemModels::AVX3::Area* parea = nullptr;
        if ( index < CCUControl::Binding().AreaCount )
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

    SystemModels::AVX3::ControlStation* CombinedControlModelManager::BuildControlStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Control Station is in the Binding Data
        SystemModels::AVX3::ControlStation* pstation = nullptr;
        if ( index < CCUControl::Binding().ControlStationCount )
        {
            // Create Station
            pstation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the ControlStation...
                CCUControlNodeRecord::BindingSection::ControlStationSection& stationBinding =
                        CCUControl::Binding().ControlStation[index];

                pstation->SetName( stationBinding.Configuration.Name );
                pstation->SetIgnoreLock( stationBinding.Configuration.IgnoreLock );
                pstation->SetAutopilotAllowed( stationBinding.Configuration.AutopilotIsAllowed );

                areaIndex = stationBinding.Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::OperatingPosition* CombinedControlModelManager::BuildOperatingPosition( uint32_t index,
                                                                                                uint32_t& areaIndex, uint32_t& stationIndex )
    {
        // Check this Operating Position is in the Binding Data
        SystemModels::AVX3::OperatingPosition* pposition = nullptr;
        if ( index < CCUControl::Binding().OperatingPositionCount )
        {
            // Create Operating Position
            pposition = new(_sourceOwnerHeap) SystemModels::AVX3::OperatingPosition();
            if ( pposition != nullptr )
            {
                // We got one!
                // Set-up the OperatingPosition...
                const auto& positionBinding = CCUControl::Binding().OperatingPosition[index];

                pposition->SetIsAftFacing( positionBinding.Configuration.IsAftFacing );

                // Create the User HMI(s)
                // PENDING: FAHK: Temporarily removed Dual-SDU from CCU Node Records to reduce maintenance burden.
                for ( uint_fast8_t i = 0; i < 1; i++ )
                {
                    if ( auto* poperatorHMI = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatorHMI( positionBinding.OperatorHMI.Provider.Role );
                         poperatorHMI != nullptr )
                    {
                        // We got one! Bind StationDisplayUnit inputs...
                        poperatorHMI->SetProviderReference( positionBinding.OperatorHMI.Provider.UnitDesignReference );
                        // Add Extra Sauces...
                        for ( uint_fast8_t j = 0; j < positionBinding.OperatorHMI.GearboxInputCount; j++ )
                        {
                            poperatorHMI->AddGearboxInputSource( _sourceHeap, positionBinding.OperatorHMI.GearboxInput[j].Target );
                        }

                        // PENDING: Dual SDU Support: We could probably avoid adding this Source now we have the concept of OperatorHMIRoles
                        poperatorHMI->AddStationOverrideSources( _sourceHeap );
                        const auto& vesselConfiguration = CCUControl::Configuration().Vessel;
                        switch ( vesselConfiguration.PropulsionType )
                        {
                            case HJTypes::VesselPropulsionType::ParallelHybrid:
                            case HJTypes::VesselPropulsionType::ExternalHybrid:
                                poperatorHMI->AddParallelHybridInputSources( _sourceHeap );
                                poperatorHMI->AddParallelHybridConsoleInputSources( _sourceHeap );
                                break;
                            case HJTypes::VesselPropulsionType::SeriesHybrid:
                                poperatorHMI->AddSeriesHybridInputSources( _sourceHeap );
                                break;
                            default:
                                // No Hybrid Input Sources
                                break;
                        }

                        // PENDING: We add Electrical System Control Input Sources for all Electric vessels,
                        //          but we need to not include these sources for some Electric vessels where Control
                        //          Mode is not needed and when there are no "Electrical System Control" buttons
                        //          see comment on review: http://hamctl-reviewboard/reviews/r/9370/
                        if ( Utilities::ElectricalSystemControlIsFitted( vesselConfiguration.PropulsionType ) )
                        {
                            poperatorHMI->AddElectricalSystemControlInputSources( _sourceHeap );
                        }

                        poperatorHMI->AddRemoteBackupInputSources( _sourceHeap );

                        // PENDING: We add Electrical System Control Input Sources for all Electric vessels,
                        //          but we need to not include these sources for some Electric vessels where Control
                        //          Mode is not needed and when there are no "Electrical System Control" buttons
                        //          see comment on review: http://hamctl-reviewboard/reviews/r/9370/
                        // PENDING: Add PropulsionType to CCUControl node record, and use it here
                        if ( Utilities::ElectricalSystemControlIsFitted( HJTypes::VesselPropulsionType::InternalCombustion  ) )
                        {
                            poperatorHMI->AddElectricalSystemControlInputSources( _sourceHeap );
                        }

                        // Link the Source Owner
                        pposition->AddOperatorHMI( *poperatorHMI );
                    }
                }

                pposition->SetAssociatedOperatorHMIIsFitted( positionBinding.AssociatedOperatorHMIIsFitted );
                if ( positionBinding.AssociatedOperatorHMIIsFitted )
                {
                    auto* poperatorHMI = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatorHMI( AVX3Types::OperatorHMIRole::ExternalAssociated );
                    if ( poperatorHMI != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        poperatorHMI->SetProviderReference( positionBinding.AssociatedOperatorHMI.UnitDesignReference );
                        // Add Extra Sauces...
                        const auto& vesselConfiguration = CCUControl::Configuration().Vessel;
                        switch ( vesselConfiguration.PropulsionType )
                        {
                            case HJTypes::VesselPropulsionType::ParallelHybrid:
                            case HJTypes::VesselPropulsionType::ExternalHybrid:
                                poperatorHMI->AddParallelHybridInputSources( _sourceHeap );
                                break;
                            case HJTypes::VesselPropulsionType::SeriesHybrid:
                                poperatorHMI->AddSeriesHybridInputSources( _sourceHeap );
                                break;
                            default:
                                // No Hybrid Input Sources
                                break;
                        }
                        poperatorHMI->AddElectricalSystemControlInputSources( _sourceHeap );
                        poperatorHMI->AddAlarmResetSources( _sourceHeap );

                        pposition->SetAssociatedOperatorHMI( *poperatorHMI );
                    }
                }

                areaIndex = positionBinding.Context.AreaIndex;
                stationIndex = positionBinding.Context.ControlStationIndex;
            }
        }
        return pposition;
    }

    SystemModels::AVX3::StandardControlSet* CombinedControlModelManager::BuildStandardControlSet( uint32_t index,
                                                                                                  uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                                  uint32_t& operatingPositionIndex )
    {
        // Check this Standard Control Set is in the Binding Data
        SystemModels::AVX3::StandardControlSet* pcontrolSet = nullptr;
        if ( index < CCUControl::Binding().StandardControlSetCount )
        {
            // Create Standard Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::StandardControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one!
                // Set-up the StandardControlSet...
                auto& controlSetBinding = CCUControl::Binding().StandardControlSet[index];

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

    SystemModels::AVX3::ThreeAxisControlSet* CombinedControlModelManager::BuildThreeAxisControlSet( uint32_t index,
                                                                                                    uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                                    uint32_t& operatingPositionIndex )
    {
        // Check this Three-Axis Control Set is in the Binding Data
        SystemModels::AVX3::ThreeAxisControlSet* pcontrolSet = nullptr;
        if ( index < CCUControl::Binding().ThreeAxisControlSetCount )
        {
            // Create Three-Axis Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::ThreeAxisControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one! Add Extra Sauces...
                pcontrolSet->AddThreeAxisButtonInputSources( _sourceHeap );
                // Set-up the ThreeAxisControlSet...
                CCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection& controlSetBinding =
                    CCUControl::Binding().ThreeAxisControlSet[index];

                pcontrolSet->SetProviderReference( controlSetBinding.Provider.UnitDesignReference );

                areaIndex = controlSetBinding.Context.AreaIndex;
                stationIndex = controlSetBinding.Context.ControlStationIndex;
                operatingPositionIndex = controlSetBinding.Context.OperatingPositionIndex;
            }
        }
        return pcontrolSet;
    }

    SystemModelManager::ExternalControlStation CombinedControlModelManager::BuildExternalControlStation( uint32_t index, uint32_t& areaIndex )
    {
        ExternalControlStation result;
        if ( index < CCUControl::Binding().ExternalControlStationCount )
        {
            // Build the External Control Station
            result.ControlStation = new( _sourceOwnerHeap ) SystemModels::AVX3::ControlStation( true );
            if ( result.ControlStation != nullptr )
            {
                auto& binding = CCUControl::Binding().ExternalControlStation[index];

                // Name should be one of the JETlink / JETsense Names
                result.ControlStation->SetName( binding.Configuration.Name );
                result.ControlStation->SetIgnoreLock( binding.Configuration.IgnoreLock );
                // Turn this OFF by default - the External Controller controls this dynamically
                result.ControlStation->SetAutopilotAllowed( false );

                areaIndex = binding.Context.AreaIndex;

                // Automagically Create an Operating Position for the External Station
                if ( result.OperatingPosition = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatingPosition();
                     result.OperatingPosition != nullptr )
                {
                    // We got one! Create what we need to...

                    // Create the User HMI for Gearbox Control: External Operating Positions only ever have exactly one
                    if ( auto* poperatorHMI = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatorHMI( HamJet::Types::AVX3Types::OperatorHMIRole::External );
                         poperatorHMI != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        poperatorHMI->SetProviderReference( binding.Provider.UnitDesignReference );
                        // Add Extra Sauces...
                        for ( uint_fast8_t j = 0; j < CCUControl::Binding().PropulsionLineCount; j++ )
                        {
                            poperatorHMI->AddGearboxInputSource( _sourceHeap, CCUControl::Binding().PropulsionLine[j].PropulsionController.Location );
                        }
                        poperatorHMI->AddStationOverrideSources( _sourceHeap );
                        // And add the OperatorHMI to the Operating Position
                        result.OperatingPosition->AddOperatorHMI( *poperatorHMI );
                    }

                    // Create a Standard Control Set for the External Station
                    // PENDING: We always assume that an ExternalHybrid is a Transfluid vessel, and that
                    // the XCIU Standard control set represents the Transfluid system. This will need to
                    // change for future ExternalHybrid implementations.
                    if ( DEPRECATEDVesselControlParameters::PropulsionType() == HJTypes::VesselPropulsionType::ExternalHybrid )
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
                        // Add Extra Sauces...
                        result.ThreeAxisControlSet->AddThreeAxisButtonInputSources( _sourceHeap );
                    }
                    // Create a Targeted Control Set for the External Station
                    result.TargetedControlSet = new( _sourceOwnerHeap ) SystemModels::AVX3::TargetedControlSet();
                    if ( result.TargetedControlSet != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        result.TargetedControlSet->SetProviderReference( binding.Provider.UnitDesignReference );
                        // Add Extra Sauces...
                        for ( uint_fast8_t j = 0; j < CCUControl::Binding().PropulsionLineCount; j++ )
                        {
                            result.TargetedControlSet->AddTargetedControlInputs( _sourceHeap, CCUControl::Binding().PropulsionLine[j].PropulsionController.Location );
                        }
                    }
                    if ( CCUControl::Binding().AdvancedControllerCount > 0 )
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

    SystemModels::AVX3::PropulsionLine* CombinedControlModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index < CCUControl::Binding().PropulsionLineCount )
        {
            // Create Propulsion-Line ready to be bound to a CCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! Set-up the Propulsion-Line...
                auto& propulsionLineData = CCUControl::Binding().PropulsionLine[ index ];
                auto& propulsionLineControllerData = propulsionLineData.PropulsionController;
                ppropulsionLine->SetProviderReference( propulsionLineControllerData.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( propulsionLineControllerData.Location );
                ppropulsionLine->SetRole( propulsionLineControllerData.JetRole );
                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionLineControllerData.ShaftEngagementControlIsFitted );
                ppropulsionLine->SetGearboxBackflushIsFitted( propulsionLineControllerData.GearboxBackflushIsFitted );
                ppropulsionLine->SetElectricBackflushIsFitted( propulsionLineControllerData.ElectricBackflushIsFitted );

                if ( Utilities::PropulsionPowerModeControlIsFitted( CCUControl::Configuration().Vessel.PropulsionType ) )
                {
                    // We got it! Just a little bit of Hybrid Sauce to add, otherwise we're covered by the Mandatory ones
                    ppropulsionLine->AddHybridOutputSources( _sourceHeap );
                }

                // NOTE: Be careful when adding propulsion line sources. We only want to add sources for all
                //       p-line when it is for Vessel Control. For Propulsion Line Control and Jet Control,
                //       we only add the sources for local propulsion line.

                // Add Extra Sauces...
                ppropulsionLine->AddEmergencyDisengageSources( _sourceHeap );
                // AVX-DS doesn't actually have Interlock Override capability - but the Remote Notification Controller always checks for it...
                ppropulsionLine->AddInterlocksOverriddenSource( _sourceHeap );
                ppropulsionLine->AddControlFeedbackSources( _sourceHeap );
                ppropulsionLine->AddShaftEngagementControlStatusSources( _sourceHeap );
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );

                ppropulsionLine->AddHybridOutputSources( _sourceHeap );
                ppropulsionLine->AddElectricMachineStatusSources( _sourceHeap );
                ppropulsionLine->AddShaftStatusSources( _sourceHeap );

                bool isBuildingLocalPropulsionLine = ( propulsionLineControllerData.Location == Context::PropulsionLineLocation() );
                if ( isBuildingLocalPropulsionLine )
                {
                    // Add the following source(s) only for local propulsion line just like what we do in JCU/PCU
                    ppropulsionLine->AddJetSetupInProgressSource( _sourceHeap );
                }

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddPowertrainOutputSources( _sourceHeap );
                        plinkedFunction->AddControlResponseSources( _sourceHeap );
                        plinkedFunction->AddLinearWaterjetOutputSources( _sourceHeap );
                        plinkedFunction->AddHydraulicPowerIsPresentSource( _sourceHeap );

                        if ( isBuildingLocalPropulsionLine )
                        {
                            // Add the following source(s) only for local propulsion line just like what we do in JCU/PCU
                            plinkedFunction->AddEngineOutputSources( _sourceHeap );
                        }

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
                if ( propulsionLineControllerData.GearboxIsFitted )
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::Gearbox();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::Engine();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                if ( propulsionLineData.ElectricMachineInterfaceIsFitted )
                {
                    if ( auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricMachineInterface();
                         plinkedFunction != nullptr )
                    {
                        plinkedFunction->SetInverterCount( propulsionLineData.ElectricMachineInterface.InverterCount );
                        plinkedFunction->SetProviderReference( propulsionLineData.ElectricMachineInterface.UnitDesignReference );
                        ppropulsionLine->AddElectricMachineInterface( *plinkedFunction );

                        if ( isBuildingLocalPropulsionLine )
                        {
                            // Add the following source(s) only for local propulsion line just like what we do in PCU
                            plinkedFunction->AddElectricMachineSources( _sourceHeap );
                        }
                    }
                }

                if ( isBuildingLocalPropulsionLine )
                {
                    // Add the following source(s) only for local propulsion line just like what we do in JCU/PCU

                    // PENDING: FOR NOW - we assume ALL Jets are 'Normal' Role and have Steering AND Reverse
                    // Link the Two types of Jet Function
                    //  - Steering + Bearing + RPM vs.
                    //  - Reverse + Hydraulic
                    // Initialise the Jet Source Owners & Link them to the Propulsion-Line...
                    {
                        auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetSteering();
                        if ( plinkedFunction != nullptr )
                        {
                            // We got it! Add Extra Sauces...
                            // For Steering, we just need the Position and the RPM...
                            plinkedFunction->AddLinearJetFeedbackSources( _sourceHeap );
                            // Set-up the Jet... Same CCU as the P-Line!
                            plinkedFunction->SetProviderReference( propulsionLineControllerData.UnitDesignReference );
                            ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                        }
                    }
                    {
                        auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::JetReverse();
                        if ( plinkedFunction != nullptr )
                        {
                            // We got it! Add Extra Sauces...
                            plinkedFunction->AddAllOptionalSources( _sourceHeap );
                            // Set-up the Jet... Same CCU as the P-Line!
                            plinkedFunction->SetProviderReference( propulsionLineControllerData.UnitDesignReference );
                            ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                        }
                    }
                }
            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::RemoteController* CombinedControlModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this is a valid Remote Vessel Control
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < RemoteControllerIdentifier::Max )
        {
            if ( ( index == RemoteControllerIdentifier::Local ) || CCUControl::Binding().PeerRemoteControllerIsFitted )
            {
                premoteController = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteController();
            }
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddSyncCountSource( _sourceHeap );
                premoteController->AddControlMethodSource( _sourceHeap );
                premoteController->AddControlModeSources( _sourceHeap );
                premoteController->AddInControlSetContextSource( _sourceHeap );
                premoteController->AddControlTransferLockedSource( _sourceHeap );
                premoteController->AddVesselPowerModeSources( _sourceHeap );
                // Set-up the RemoteController...
                if ( index == RemoteControllerIdentifier::Peer )
                {
                    // Set-up the Peer RemoteController ready to be bound to the Designated Peer CCU
                    premoteController->SetProviderReference( CCUControl::Binding().PeerRemoteController.UnitDesignReference );
                    // Should only have one Peer RemoteController
                    _DEBUG_ASSERT_( _ppeerRemoteController == nullptr );
                    _ppeerRemoteController = premoteController;
                    // We ONLY create a RemoteNotificationController for the Peer
                    // We don't bind our own RemoteNotificationController as we only want to synchronise with our Peer
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteNotificationController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                else
                {
                    // ( index == RemoteControllerIdentifier::LocalRemoteController )
                    // Set-up the Local RemoteController ready to be bound to THIS CCU
                    // We know the Node Record is valid so the Binding Design Reference will be too...
                    premoteController->SetProviderReference( NodeDataManager::BindingDesignReference() );
                    // Should only have one Local RemoteController
                    _DEBUG_ASSERT_( _plocalRemoteController == nullptr );
                    _plocalRemoteController = premoteController;
                }

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddCommonRemoteSources( _sourceHeap );
                        plinkedFunction->AddRemoteGearboxDemandSources( _sourceHeap );
                        plinkedFunction->AddRemoteDirectSurfaceDemandSources( _sourceHeap );
                        plinkedFunction->AddRemoteVectoredDemandSources( _sourceHeap );
                        plinkedFunction->AddBackupPropulsionDemandSources( _sourceHeap );
                        plinkedFunction->AddRemoteBackupOpenLoopControlSources( _sourceHeap );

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
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::CombinedUnitMonitor();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteController;
    }

    SystemModels::AVX3::AdvancedController* CombinedControlModelManager::BuildAdvancedController( uint32_t index )
    {
        // Check that an AdvancedController is in the Binding Data
        SystemModels::AVX3::AdvancedController* padvancedController = nullptr;
        if ( index < CCUControl::Binding().AdvancedControllerCount )
        {
            // Create a new AdvancedController ready to be bound to an ACU
            padvancedController = new(_sourceOwnerHeap) SystemModels::AVX3::AdvancedController();
            if ( padvancedController != nullptr )
            {
                // We got one! Add Extra Sauces...
                padvancedController->AddInputSources( _sourceHeap );
                padvancedController->AddSetpointStatusSources( _sourceHeap );
                padvancedController->AddHeadingAndVelocityFeedbackSources( _sourceHeap );
                // Set-up the AdvancedController...
                CCUControlNodeRecord::BindingSection::AdvancedControllerData& advancedControllerData =
                    CCUControl::Binding().AdvancedController[index];
                padvancedController->SetProviderReference( advancedControllerData.UnitDesignReference );
            }
        }
        return padvancedController;
    }

    SystemModels::AVX3::Autopilot* CombinedControlModelManager::BuildAutopilot( uint32_t index )
    {
        // Check that an Autopilot is in the Binding Data
        SystemModels::AVX3::Autopilot* pautopilot = nullptr;
        if ( index == 0 && CCUControl::Binding().AutopilotInterfaceIsFitted )
        {
            // Create a new Autopilot ready to be bound to a SDU
            pautopilot = new(_sourceOwnerHeap) SystemModels::AVX3::Autopilot();
            if ( pautopilot != nullptr )
            {
                // We got one!
                // Set-up the Autopilot...
                pautopilot->SetProviderReference( CCUControl::Binding().AutopilotInterface.UnitDesignReference );
            }
        }
        return pautopilot;
    }

    SystemModels::AVX3::VesselIOExpander* CombinedControlModelManager::BuildVesselIOExpander( uint32_t index )
    {
        // Check that an VesselIOExpander is in the Binding Data
        SystemModels::AVX3::VesselIOExpander* psourceOwner = nullptr;
        if ( index < CCUControl::Binding().VesselIOExpanderCount )
        {
            // Create a new Vessel IO Expander ready to be bound to an SDU (or, in a possible future, a VCXU)
            psourceOwner = new( _sourceOwnerHeap ) SystemModels::AVX3::VesselIOExpander();
            if ( psourceOwner != nullptr )
            {
                // We got one!
                // Set-up the Vessel IO Expander...
                psourceOwner->SetProviderReference( CCUControl::Binding().VesselIOExpander[index].UnitDesignReference );
            }
        }
        return psourceOwner;
    }

    AVX3Types::DesignReference CombinedControlModelManager::VoyageDataRecorderInterfaceReference() const
    {
        if ( !Node::NodeRecordExists() || !CCUControl::Binding().VoyageDataRecorderInterfaceIsFitted )
        {
            // No Node Record or no Voyage Data Recorder Interface fitted
            return AVX3Types::DesignReference::None;
        }
        return CCUControl::Binding().VoyageDataRecorderInterface.UnitDesignReference;
    }

    SystemModels::AVX3::ElectricalSystemInterface* CombinedControlModelManager::BuildElectricalSystemInterface( uint32_t index )
    {
        // Check that an ElectricalSystemInterface is in the Binding Data
        SystemModels::AVX3::ElectricalSystemInterface* pelectricalSystemInterface = nullptr;
        if ( index < CCUControl::Binding().ElectricalSystemInterfaceCount )
        {
            // Create a new ElectricalSystemInterface ready to be bound to an ESIU
            const auto& electricalSystemInterfaceData = CCUControl::Binding().ElectricalSystemInterface[index];
            pelectricalSystemInterface = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystemInterface();
            if ( pelectricalSystemInterface != nullptr )
            {
                // We got one! Add Extra Sauces...
                // .... none as of yet!
                // Set-up the ElectricalSystemInterface...
                pelectricalSystemInterface->SetProviderReference( electricalSystemInterfaceData.Provider.UnitDesignReference );
                pelectricalSystemInterface->SetIdentifier( electricalSystemInterfaceData.Context.Identifier );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystemErrorController();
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
                    // Add sauces
                    pelectricalSystem->AddElectricalSystemStatusSources( _sourceHeap );

                    pelectricalSystem->SetElectricalControlSystemCount( electricalSystemSection.Configuration.ElectricalControlSystemCount );

                    pelectricalSystemInterface->LinkSourceOwner( *pelectricalSystem );

                    // Add an Energy Storage System, if fitted
                    if ( electricalSystemSection.EnergyStorageSystemIsFitted )
                    {
                        auto pess = new( _sourceOwnerHeap ) SystemModels::AVX3::EnergyStorageSystem();
                        if ( pess != nullptr )
                        {
                            // Add sauces
                            pess->AddEnergyStorageSystemStatusSources( _sourceHeap );

                            const auto& essBinding = electricalSystemSection.EnergyStorageSystem;
                            pess->SetStringGroupCount( essBinding.StringGroupCount );
                            pess->SetTotalStringCount( essBinding.StringCount );
                            // PENDING: No Node Record support in the CCU for odd-one-out String Group Layouts, even though the model does support it.
                            // For now, we'll get away with assuming that all String Groups have the Nominal number of Strings.
                            // The rest of the code (including in the ESIU Node Record) is already in place to support cases where the last String Group
                            // is an odd-one-out, so when we need support it's just a Node Record addition here.
                            // This is protected by a Node Record Content check
                            pess->SetNominalStringCountPerGroup( essBinding.StringCount / essBinding.StringGroupCount );
                            // PENDING: No Node Record Support for Stack Counts, and none is currently needed in the CCU.
                            pess->SetStackCount( 0 );

                            pelectricalSystem->LinkSourceOwner( *pess );
                        }
                    }
                }
            }
        }
        return pelectricalSystemInterface;
    }

}
// namespace AVX3
