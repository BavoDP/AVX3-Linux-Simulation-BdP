/// Remote Model Manager
///
/// Manages the model of the system that a VCUControl has
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/ElectricalSystem.h"
#include "AVX3SystemModel/Layout/ExternalInterfaces/EnergyStorageSystem.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

#include "OperatingConditionManager.h"
#include "VCUControl.h"
#include "VCUControlParameters.h"
#include "FireFightingIndex.h"
#include "Utilities.h"

#include "RemoteModelManager.h"
#include "HamRTime/Compatibility.h"

using namespace HamJet::Models;
using namespace HamJet::Types;
using namespace HamJet::SystemAccess::AVX3;
using HamJet::Models::SystemModels::AVX3::SystemConstraints;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;


namespace
{
    // Note that the section is declared by the linker for the target, this is just to keep MSVC builds happy.
    DECLARE_SECTION( .bss2, read, write )

    uint8_t sourceMemory[AVX3::RemoteModelManager::RequiredSizeOfSourceHeap];
    // The Source Owner Heap doesn't fit in .bss2 after adding SEHX Source Owners, so the Unit Heap is the next biggest thing.
    uint8_t sourceOwnerMemory[AVX3::RemoteModelManager::RequiredSizeOfSourceOwnerHeap];
    LOCATE_IN_SECTION( uint8_t unitMemory[AVX3::RemoteModelManager::RequiredSizeOfUnitHeap], .bss2 );

    /// Enable ElectricalSystemLookup for this Node App
    HamJet::Models::SystemModels::AVX3::ElectricalSystemLookup electricalSystemLookupInstance;
}


// Class Implementation
namespace AVX3
{
    RemoteModelManager::RemoteModelManager() :
        _sourceHeap( sourceMemory, RequiredSizeOfSourceHeap ),
        _sourceOwnerHeap( sourceOwnerMemory, RequiredSizeOfSourceOwnerHeap ),
        _unitHeap( unitMemory, RequiredSizeOfUnitHeap ),
        _plocalRemoteController( nullptr ),
        _ppeerRemoteController( nullptr )
    { }

    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void RemoteModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(GetInstance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void RemoteModelManager::UpdateSystemModel()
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
        if ( VCUControl::NodeRecordExists() )
        {
            // Build a new System Model from Binding Data.
            // Everything will start off Unbound (as the NodeTracker is empty), and will
            // get bound as the NodeTracker sees Heartbeats from relevant Nodes.
            // NodeTracker's Handlers are all called in Command Thread, and so is this - so
            // there is no race condition here - everything will be built and ready
            // when the NodeTracker sees a Node, "Acquire"s a Unit, and tries to "Bind" it...
            BuildSystemModel();

            // Initialise the FireFightingIndex class that flattens the Fire Fighting Control Sets for us
            FireFightingIndex::Init( SystemModel() );
        }
        else
        {
            // PENDING: No valid Binding Data: Handle this properly
        }

        SystemModelUpdated();
    }

    void RemoteModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::Area* RemoteModelManager::BuildArea( uint32_t index )
    {
        // Check this Area is in the Binding Data
        SystemModels::AVX3::Area* parea = nullptr;
        if ( index < VCUControl::Binding().AreaCount )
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

    SystemModels::AVX3::ControlStation* RemoteModelManager::BuildControlStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Control Station is in the Binding Data
        SystemModels::AVX3::ControlStation* pstation = nullptr;
        if ( index < VCUControl::Binding().ControlStationCount )
        {
            // Create Station
            pstation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the ControlStation...
                VCUControlNodeRecord::BindingSection::ControlStationSection& stationBinding =
                        VCUControl::Binding().ControlStation[index];

                pstation->SetName( stationBinding.Configuration.Name );
                pstation->SetIgnoreLock( stationBinding.Configuration.IgnoreLock );
                pstation->SetAutopilotAllowed( stationBinding.Configuration.AutopilotIsAllowed );

                if ( VCUControl::Configuration().Vessel.DPIsFitted )
                {
                    HJTypes::DPPriorityFlags dpxAllowedFlags{};
                    if ( stationBinding.Configuration.DP1IsAllowed )
                    {
                        dpxAllowedFlags.Add( HJTypes::DirectPropulsionControlPriority::One );
                    }
                    if ( stationBinding.Configuration.DP2IsAllowed )
                    {
                        dpxAllowedFlags.Add( HJTypes::DirectPropulsionControlPriority::Two );
                    }
                    if ( stationBinding.Configuration.DP3IsAllowed )
                    {
                        dpxAllowedFlags.Add( HJTypes::DirectPropulsionControlPriority::Three );
                    }
                    pstation->SetDPxIsAllowedFlags( dpxAllowedFlags );
                }
                areaIndex = stationBinding.Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::EngineeringStation* RemoteModelManager::BuildEngineeringStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Engineering Station is in the Binding Data
        SystemModels::AVX3::EngineeringStation* pstation = nullptr;
        if ( index < VCUControl::Binding().EngineeringStationCount )
        {
            // Create Control Station
            pstation = new( _sourceOwnerHeap ) SystemModels::AVX3::EngineeringStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the Engineering Station...
                const auto& stationBinding = VCUControl::Binding().EngineeringStation[index];
                pstation->SetRole( stationBinding.Configuration.Role );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::EngineerHMI();
                    if ( plinkedFunction != nullptr )
                    {
                        const auto& engineerHMIBinding = stationBinding.EngineerHMI;
                        plinkedFunction->SetProviderReference( engineerHMIBinding.Provider.UnitDesignReference );
                        pstation->LinkSourceOwner( *plinkedFunction );
                    }
                }

                areaIndex = stationBinding.Context.AreaIndex;
            }
        }
        return pstation;
    }

    SystemModels::AVX3::SharedGearboxInput* RemoteModelManager::BuildSharedGearboxInput( uint32_t stationIndex, uint32_t index )
    {
        // Check this Shared Gearbox Input is in the Binding Data
        SystemModels::AVX3::SharedGearboxInput* psharedGearboxInput = nullptr;
        if ( (stationIndex < VCUControl::Binding().ControlStationCount) &&
            (index < VCUControl::Binding().ControlStation[stationIndex].BackupControlSetCount) )
        {
            // Create Shared Gearbox Input
            psharedGearboxInput = new(_sourceOwnerHeap) SystemModels::AVX3::SharedGearboxInput();
            if ( psharedGearboxInput != nullptr )
            {
                // We got one!
                // Set-up the SharedGearboxInput...
                VCUControlNodeRecord::BindingSection::ControlStationSection& stationSection =
                    VCUControl::Binding().ControlStation[stationIndex];

                // NOTE The "BackupGearboxInputData.UnitGUID" is the GUID of the PCU the BIU is connected to - NOT the BIU itself.
                // I know 'cos I checked.
                // The PCUBackupControl sends all the SharedGearboxInput messages from its own address as it's the middle-man between
                // the Remote and Backup systems.
                psharedGearboxInput->SetProviderReference( stationSection.BackupControlSet[index].UnitDesignReference );
            }
        }
        return psharedGearboxInput;
    }

    SystemModels::AVX3::OperatingPosition* RemoteModelManager::BuildOperatingPosition( uint32_t index, uint32_t& areaIndex, uint32_t& stationIndex )
    {
        // Check this Operating Position is in the Binding Data
        SystemModels::AVX3::OperatingPosition* pposition = nullptr;
        if ( index < VCUControl::Binding().OperatingPositionCount )
        {
            // Create Operating Position
            pposition = new(_sourceOwnerHeap) SystemModels::AVX3::OperatingPosition();
            if ( pposition != nullptr )
            {
                // We got one!
                // Set-up the OperatingPosition...
                const auto& positionBinding = VCUControl::Binding().OperatingPosition[index];

                pposition->SetIsAftFacing( positionBinding.Configuration.IsAftFacing );
                pposition->SetFiFiIsAllowed( positionBinding.Configuration.FiFiIsAllowed );

                // Create the User HMI(s)
                for ( uint_fast8_t i = 0; i < positionBinding.OperatorHMICount; i++ )
                {
                    auto* poperatorHMI = new(_sourceOwnerHeap) SystemModels::AVX3::OperatorHMI( positionBinding.OperatorHMI[i].Provider.Role );
                    if ( poperatorHMI != nullptr )
                    {
                        // We got one! Bind StationDisplayUnit inputs...
                        poperatorHMI->SetProviderReference( positionBinding.OperatorHMI[i].Provider.UnitDesignReference );
                        // Add Extra Sauces...
                        for ( uint_fast8_t j = 0; j < positionBinding.OperatorHMI[i].GearboxInputCount; j++ )
                        {
                            poperatorHMI->AddGearboxInputSource( _sourceHeap, positionBinding.OperatorHMI[i].GearboxInput[j].Target );
                        }
                        // PENDING: Dual SDU Support: Could we avoid adding this Source now we have the concept of OperatorHMIRole?
                        poperatorHMI->AddStationOverrideSources( _sourceHeap );
                        const auto& vesselConfiguration = VCUControl::Configuration().Vessel;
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

                        // Link the Source Owner
                        pposition->AddOperatorHMI( *poperatorHMI );
                    }
                }

                pposition->SetAssociatedOperatorHMIIsFitted( positionBinding.AssociatedOperatorHMIIsFitted );
                if ( positionBinding.AssociatedOperatorHMIIsFitted )
                {
                    auto* poperatorHMI = new(_sourceOwnerHeap) SystemModels::AVX3::OperatorHMI( AVX3Types::OperatorHMIRole::ExternalAssociated );
                    if ( poperatorHMI != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        poperatorHMI->SetProviderReference( positionBinding.AssociatedOperatorHMI.UnitDesignReference );
                        // Add Extra Sauces...
                        const auto& vesselConfiguration = VCUControl::Configuration().Vessel;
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

    SystemModels::AVX3::StandardControlSet* RemoteModelManager::BuildStandardControlSet( uint32_t index,
                                                                                         uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                         uint32_t& operatingPositionIndex )
    {
        // Check this Standard Control Set is in the Binding Data
        SystemModels::AVX3::StandardControlSet* pcontrolSet = nullptr;
        if ( index < VCUControl::Binding().StandardControlSetCount )
        {
            // Create Standard Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::StandardControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one!
                // Set-up the StandardControlSet...
                auto& controlSetBinding = VCUControl::Binding().StandardControlSet[index];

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

    SystemModels::AVX3::ThreeAxisControlSet* RemoteModelManager::BuildThreeAxisControlSet( uint32_t index,
                                                                                           uint32_t& areaIndex, uint32_t& stationIndex,
                                                                                           uint32_t& operatingPositionIndex )
    {
        // Check this Three-Axis Control Set is in the Binding Data
        SystemModels::AVX3::ThreeAxisControlSet* pcontrolSet = nullptr;
        if ( index < VCUControl::Binding().ThreeAxisControlSetCount )
        {
            // Create Three-Axis Control Set
            pcontrolSet = new(_sourceOwnerHeap) SystemModels::AVX3::ThreeAxisControlSet();
            if ( pcontrolSet != nullptr )
            {
                // We got one! Add Extra Sauces...
                pcontrolSet->AddThreeAxisButtonInputSources( _sourceHeap );
                // Set-up the ThreeAxisControlSet...
                VCUControlNodeRecord::BindingSection::ThreeAxisControlSetSection& controlSetBinding =
                    VCUControl::Binding().ThreeAxisControlSet[index];

                pcontrolSet->SetProviderReference( controlSetBinding.Provider.UnitDesignReference );

                areaIndex = controlSetBinding.Context.AreaIndex;
                stationIndex = controlSetBinding.Context.ControlStationIndex;
                operatingPositionIndex = controlSetBinding.Context.OperatingPositionIndex;
            }
        }
        return pcontrolSet;
    }

    SystemModels::AVX3::FireFightingControlSet* RemoteModelManager::BuildFireFightingControlSet( uint32_t stationIndex,
                                                                                                 uint32_t index )
    {
        // Check this Fire Fighting Control Set is in the Binding Data
        SystemModels::AVX3::FireFightingControlSet* pfifiControlSet = nullptr;
        if ( ( stationIndex < VCUControl::Binding().ControlStationCount ) &&
             ( index < VCUControl::Binding().ControlStation[stationIndex].FireFightingControlSetCount ) )
        {
            // Create Fire Fighting Control Set
            if ( pfifiControlSet = new( _sourceOwnerHeap ) SystemModels::AVX3::FireFightingControlSet();
                 pfifiControlSet != nullptr )
            {
                // We got one!
                const auto& binding = VCUControl::Binding().ControlStation[stationIndex].FireFightingControlSet[index];

                pfifiControlSet->SetProviderReference( binding.UnitDesignReference );
                pfifiControlSet->SetTargetPropulsionLine( binding.Target );
            }
        }
        return pfifiControlSet;
    }

    SystemModelManager::ExternalControlStation RemoteModelManager::BuildExternalControlStation( uint32_t index, uint32_t& areaIndex )
    {
        ExternalControlStation result;
        if ( index < VCUControl::Binding().ExternalControlStationCount )
        {
            // Build the External Control Station
            result.ControlStation = new( _sourceOwnerHeap ) SystemModels::AVX3::ControlStation( true );
            if ( result.ControlStation != nullptr )
            {
                auto& binding = VCUControl::Binding().ExternalControlStation[index];

                // Name should be one of the JETlink / JETsense Names
                result.ControlStation->SetName( binding.Configuration.Name );
                result.ControlStation->SetIgnoreLock( binding.Configuration.IgnoreLock );
                // Turn this OFF by default - the External Controller controls this dynamically
                result.ControlStation->SetAutopilotAllowed( false );

                areaIndex = binding.Context.AreaIndex;

                result.OperatingPosition = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatingPosition();
                if ( result.OperatingPosition != nullptr )
                {
                    // We got one! Create what we need to...

                    // Create the User HMI for Gearbox Control: External Operating Positions only ever have exactly one
                    auto* poperatorHMI = new( _sourceOwnerHeap ) SystemModels::AVX3::OperatorHMI( AVX3Types::OperatorHMIRole::External );
                    if ( poperatorHMI != nullptr )
                    {
                        // We got one! Bind XCI inputs...
                        poperatorHMI->SetProviderReference( binding.Provider.UnitDesignReference );
                        // Add Extra Sauces...
                        for ( uint_fast8_t j = 0; j < VCUControl::Binding().PropulsionLineCount; j++ )
                        {
                            poperatorHMI->AddGearboxInputSource( _sourceHeap, VCUControl::Binding().PropulsionLine[j].PropulsionController.Location );
                        }
                        poperatorHMI->AddStationOverrideSources( _sourceHeap );
                        // Link the Source Owner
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
                        for ( uint_fast8_t j = 0; j < VCUControl::Binding().PropulsionLineCount; j++ )
                        {
                            result.TargetedControlSet->AddTargetedControlInputs( _sourceHeap, VCUControl::Binding().PropulsionLine[j].PropulsionController.Location );
                        }
                    }
                    if ( VCUControl::Binding().AdvancedControllerCount > 0 )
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


    SystemModels::AVX3::PropulsionLine* RemoteModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index < VCUControl::Binding().PropulsionLineCount )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! Add Extra Sauces...
                ppropulsionLine->AddEmergencyDisengageSources( _sourceHeap );
                ppropulsionLine->AddInterlocksOverriddenSource( _sourceHeap );
                ppropulsionLine->AddControlFeedbackSources( _sourceHeap );
                ppropulsionLine->AddShaftEngagementControlStatusSources( _sourceHeap );
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );
                ppropulsionLine->AddHybridOutputSources( _sourceHeap );
                ppropulsionLine->AddElectricMachineStatusSources( _sourceHeap );
                ppropulsionLine->AddShaftStatusSources( _sourceHeap );
                ppropulsionLine->AddDirectPropulsionInControlPrioritySource( _sourceHeap );
                // Set-up the Propulsion-Line...
                const auto& propulsionLineData = VCUControl::Binding().PropulsionLine[index];
                const auto& propulsionControllerData = propulsionLineData.PropulsionController;
                ppropulsionLine->SetProviderReference( propulsionControllerData.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( propulsionControllerData.Location );
                ppropulsionLine->SetRole( propulsionControllerData.JetRole );
                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionControllerData.ShaftEngagementControlIsFitted );
                ppropulsionLine->SetGearboxBackflushIsFitted( propulsionControllerData.GearboxBackflushIsFitted );
                ppropulsionLine->SetElectricBackflushIsFitted( propulsionControllerData.ElectricBackflushIsFitted );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddPowertrainOutputSources( _sourceHeap );
                        plinkedFunction->AddControlResponseSources( _sourceHeap );
                        plinkedFunction->AddHydraulicPowerIsPresentSource( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto* plinkedFunctionA = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionLineUnitMonitor();
                    auto* plinkedFunctionB = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionLineUnitMonitor();
                    if ( ( plinkedFunctionA != nullptr ) && ( plinkedFunctionB != nullptr ) )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunctionA, *plinkedFunctionB );
                    }
                }
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::BackupUnitMonitor();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( propulsionControllerData.GearboxIsFitted )
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::Gearbox();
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
                if ( VCUControl::Configuration().Vessel.FFSIsFitted )
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::FFSController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                if ( propulsionLineData.ElectricMachineInterfaceIsFitted )
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::ElectricMachineInterface();
                    // Don't add ANY sources - we just need this to be able to link Electric Machine Interfaces to
                    // Electrical System Interfaces for checking for Notifications
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->SetInverterCount( propulsionLineData.ElectricMachineInterface.InverterCount );
                        plinkedFunction->SetProviderReference( propulsionLineData.ElectricMachineInterface.UnitDesignReference );
                        ppropulsionLine->AddElectricMachineInterface( *plinkedFunction );
                    }
                }
            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::RemoteController* RemoteModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this is a valid Remote Vessel Control
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < VCUIdentifier::MaximumVCUs )
        {
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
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
                if ( index == VCUIdentifier::PeerVCU )
                {
                    // Set-up the Peer RemoteController ready to be bound to the Peer VCU
                    premoteController->SetProviderReference( VCUControl::Binding().PeerRemoteController.UnitDesignReference );
                    // Should only have one Peer RemoteController
                    _DEBUG_ASSERT_( _ppeerRemoteController == nullptr );
                    _ppeerRemoteController = premoteController;
                    // We ONLY create a RemoteNotificationController for the Peer
                    // We don't bind our own RemoteNotificationController as we only want to synchronise with our Peer
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteNotificationController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                else
                {
                    // ( index == VCUIdentifier::ThisVCU )
                    // Set-up the Local RemoteController ready to be bound to THIS VCU
                    // We know the Node Record is valid so the Binding Design Reference will be too...
                    premoteController->SetProviderReference( NodeDataManager::BindingDesignReference() );
                    // Should only have one Local RemoteController
                    _DEBUG_ASSERT_( _plocalRemoteController == nullptr );
                    _plocalRemoteController = premoteController;
                }

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteDemandController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddRemoteGearboxDemandSources( _sourceHeap );
                        plinkedFunction->AddRemoteDirectSurfaceDemandSources( _sourceHeap );
                        plinkedFunction->AddRemoteVectoredDemandSources( _sourceHeap );
                        plinkedFunction->AddFiFiDemandSources( _sourceHeap );

                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::AutopilotController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteUnitMonitor();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteController;
    }

    SystemModels::AVX3::AdvancedController* RemoteModelManager::BuildAdvancedController( uint32_t index )
    {
        // Check that an AdvancedController is in the Binding Data
        SystemModels::AVX3::AdvancedController* padvancedController = nullptr;
        if ( index < VCUControl::Binding().AdvancedControllerCount )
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
                VCUControlNodeRecord::BindingSection::AdvancedControllerData& advancedControllerData =
                    VCUControl::Binding().AdvancedController[index];
                padvancedController->SetProviderReference( advancedControllerData.UnitDesignReference );
            }
        }
        return padvancedController;
    }

    SystemModels::AVX3::Autopilot* RemoteModelManager::BuildAutopilot( uint32_t index )
    {
        // Check that an Autopilot is in the Binding Data
        SystemModels::AVX3::Autopilot* pautopilot = nullptr;
        if ( index == 0 && VCUControl::Binding().AutopilotInterfaceIsFitted )
        {
            // Create a new Autopilot ready to be bound to a SDU
            pautopilot = new(_sourceOwnerHeap) SystemModels::AVX3::Autopilot();
            if ( pautopilot != nullptr )
            {
                // We got one!
                // Set-up the Autopilot...
                pautopilot->SetProviderReference( VCUControl::Binding().AutopilotInterface.UnitDesignReference );
            }
        }
        return pautopilot;
    }

    SystemModels::AVX3::VesselIOExpander* RemoteModelManager::BuildVesselIOExpander( uint32_t index )
    {
        // Check that an VesselIOExpander is in the Binding Data
        SystemModels::AVX3::VesselIOExpander* psourceOwner = nullptr;
        if ( index < VCUControl::Binding().VesselIOExpanderCount )
        {
            // Create a new Vessel IO Expander ready to be bound to an SDU (or, in a possible future, a VCXU)
            psourceOwner = new( _sourceOwnerHeap ) SystemModels::AVX3::VesselIOExpander();
            if ( psourceOwner != nullptr )
            {
                // We got one!
                // Set-up the Vessel IO Expander...
                psourceOwner->SetProviderReference( VCUControl::Binding().VesselIOExpander[index].UnitDesignReference );
            }
        }
        return psourceOwner;
    }

    SystemModels::AVX3::ElectricalSystemInterface* RemoteModelManager::BuildElectricalSystemInterface( uint32_t index )
    {
        // Check that an ElectricalSystemInterface is in the Binding Data
        SystemModels::AVX3::ElectricalSystemInterface* pelectricalSystemInterface = nullptr;
        if ( index < VCUControl::Binding().ElectricalSystemInterfaceCount )
        {
            // Create a new ElectricalSystemInterface ready to be bound to an ESIU
            const auto& electricalSystemInterfaceData = VCUControl::Binding().ElectricalSystemInterface[index];
            pelectricalSystemInterface = new(_sourceOwnerHeap) SystemModels::AVX3::ElectricalSystemInterface();
            if ( pelectricalSystemInterface != nullptr )
            {
                // We got one! Add Extra Sauces...
                // .... none as of yet!
                // Set-up the ElectricalSystemInterface...
                pelectricalSystemInterface->SetProviderReference( electricalSystemInterfaceData.Provider.UnitDesignReference );
                pelectricalSystemInterface->SetIdentifier( electricalSystemInterfaceData.Context.Identifier );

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

                auto pelectricalSystem = new(_sourceOwnerHeap) SystemModels::AVX3::ElectricalSystem( electricalSystemSection.Context.Scope );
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
                            // PENDING: No Node Record support in the VCU for odd-one-out String Group Layouts, even though the model does support it.
                            // For now, we'll get away with assuming that all String Groups have the Nominal number of Strings.
                            // The rest of the code (including in the ESIU Node Record) is already in place to support cases where the last String Group
                            // is an odd-one-out, so when we need support it's just a Node Record addition here.
                            // This is protected by a Node Record Content check
                            pess->SetNominalStringCountPerGroup( essBinding.StringCount / essBinding.StringGroupCount );
                            // PENDING: No Node Record Support for Stack Counts, and none is currently needed in the VCU.
                            pess->SetStackCount( 0 );

                            pelectricalSystem->LinkSourceOwner( *pess );
                        }
                    }
                }
            }
        }
        return pelectricalSystemInterface;
    }


    SystemModels::AVX3::RemoteNetworkExtender* RemoteModelManager::BuildRemoteNetworkExtender( uint32_t index,
                                                                                               SystemModels::AVX3::
                                                                                               RemoteNetworkExtender::Context context )
    {
        // Check that a RemoteNetworkExtender is in the Binding Data
        SystemModels::AVX3::RemoteNetworkExtender* premoteNetworkExtender = nullptr;
        // Choose Invalid if it's out of bounds.
        // Chosen because we can never get here with an Invalid Design Reference in the Node Record.
        AVX3Types::DesignReference reference( AVX3Types::DesignReference::Invalid );

        switch ( context )
        {
        case SystemModels::AVX3::RemoteNetworkExtender::Context::Local:
            if ( index < VCUControl::Binding().LocalRemoteNetworkExtenderCount )
            {
                auto& remoteNetworkExtenderData = VCUControl::Binding().LocalRemoteNetworkExtender[index];
                reference = remoteNetworkExtenderData.UnitDesignReference;
            }
            break;
        case SystemModels::AVX3::RemoteNetworkExtender::Context::Peer:
            if ( index < VCUControl::Binding().PeerRemoteNetworkExtenderCount )
            {
                auto& remoteNetworkExtenderData = VCUControl::Binding().PeerRemoteNetworkExtender[index];
                reference = remoteNetworkExtenderData.UnitDesignReference;
            }
            break;
        default:
            _DEBUG_ASSERT_( false );
            break;
        }

        if ( reference != AVX3Types::DesignReference::Invalid )
        {
            // Create a new RemoteNetworkExtender ready to be bound to an NTU
            premoteNetworkExtender = new( _sourceOwnerHeap ) SystemModels::AVX3::RemoteNetworkExtender();
            if ( premoteNetworkExtender != nullptr )
            {
                // We got one!
                premoteNetworkExtender->SetProviderReference( reference );
                // Link the Unit Monitor:
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::CrossBusUnitMonitor();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteNetworkExtender->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteNetworkExtender;
    }


    AVX3Types::DesignReference RemoteModelManager::VoyageDataRecorderInterfaceReference() const
    {
        if ( !Node::NodeRecordExists() || !VCUControl::Binding().VoyageDataRecorderInterfaceIsFitted )
        {
            // No Node Record or no Voyage Data Recorder Interface fitted
            return AVX3Types::DesignReference::None;
        }
        return VCUControl::Binding().VoyageDataRecorderInterface.UnitDesignReference;
    }

}
// namespace AVX3
