/// Backup Model Manager
///
/// Manages the model of the system that a PCUBackupControl has
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"

#include "OperatingConditionManager.h"
#include "PCUBackupControl.h"
#include "BackupIndex.h"

#include "BackupModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void BackupModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(GetInstance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void BackupModelManager::UpdateSystemModel()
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
        if ( PCUBackupControl::NodeRecordExists() )
        {
            // Build a new System Model from Binding Data.
            // Everything will start off Unbound (as the NodeTracker is empty), and will
            // get bound as the NodeTracker sees Heartbeats from relevant Nodes.
            // NodeTracker's Handlers are all called in Command Thread, and so is this - so
            // there is no race condition here - everything will be built and ready
            // when the NodeTracker sees a Node, "Acquire"s a Unit, and tries to "Bind" it...
            BuildSystemModel();

            // Initialise the BackupIndex class that flattens the Backup Control Sets for us
            BackupIndex::Init( SystemModel() );
        }
        else
        {
            // PENDING: No valid Binding Data: What else do we need to do?

            // Clears backup index. It is either uninitialised or built from the last valid node record.
            BackupIndex::Clear();
        }

        SystemModelUpdated();
    }

    void BackupModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::Area* BackupModelManager::BuildArea( uint32_t index )
    {
        // Check this Area is in the Binding Data
        SystemModels::AVX3::Area* parea = nullptr;
        if ( index < PCUBackupControl::Binding().AreaCount )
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

    SystemModels::AVX3::ControlStation* BackupModelManager::BuildControlStation( uint32_t index, uint32_t& areaIndex )
    {
        // Check this Control Station is in the Binding Data
        SystemModels::AVX3::ControlStation* pstation = nullptr;
        if ( index < PCUBackupControl::Binding().ControlStationCount )
        {
            // Create Control Station
            pstation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation();
            if ( pstation != nullptr )
            {
                // We got one!
                // Set-up the ControlStation...
                const auto& stationBinding = PCUBackupControl::Binding().ControlStation[index];

                areaIndex = stationBinding.Context.AreaIndex;
           }
        }
        return pstation;
    }

    SystemModelManager::ExternalControlStation BackupModelManager::BuildExternalControlStation( uint32_t index, uint32_t& areaIndex )
    {
        ExternalControlStation result;
        if ( index < PCUBackupControl::Binding().ExternalControlStationCount )
        {
            // Build the External Control Station
            result.ControlStation = new(_sourceOwnerHeap) SystemModels::AVX3::ControlStation( true );
            if ( result.ControlStation != nullptr )
            {
                auto& binding = PCUBackupControl::Binding().ExternalControlStation[index];

                areaIndex = binding.Context.AreaIndex;

                // Nothing more to set-up...
            }
        }
        return result;
    }

    SystemModels::AVX3::BackupControlSet* BackupModelManager::BuildBackupControlSet( uint32_t stationIndex, uint32_t index )
    {
        // Check this Backup Control Set is in the Binding Data
        SystemModels::AVX3::BackupControlSet* pbackupControlSet = nullptr;
        if ( (stationIndex < PCUBackupControl::Binding().ControlStationCount) && (index == 0) )
        {
            // Create Backup Control Set
            pbackupControlSet = new(_sourceOwnerHeap) SystemModels::AVX3::BackupControlSet();
            if ( pbackupControlSet != nullptr )
            {
                // We got one!
                // Set-up the BackupControlSet...
                const auto& binding = PCUBackupControl::Binding().ControlStation[stationIndex];

                pbackupControlSet->SetProviderReference( binding.BackupControlSet.UnitDesignReference );
                pbackupControlSet->SetGearboxButtonIsShared( binding.Configuration.GearboxInputsAreShared );
                // Every BackupControlSet in our Model is targeted at our own LOCAL PropulsionLine:
                pbackupControlSet->SetTargetPropulsionLine( PCUBackupControl::Context().Local.Location );
            }
        }
        return pbackupControlSet;
    }


    SystemModels::AVX3::PropulsionLine* BackupModelManager::BuildPropulsionLine( uint32_t index )
    {
        // The PropulsionLine is ALWAYS bound to our LOCAL Unit
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        // NOTE: Only the Propulsion-Line we care about is bound - This should only ever be ONE...
        if ( index == 0 )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got it! Add Extra Sauces....
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );
                ppropulsionLine->AddCommonControlFeedbackSources( _sourceHeap );
                ppropulsionLine->AddShaftEngagementControlStatusSources( _sourceHeap );
                ppropulsionLine->AddElectricMachineStatusSources( _sourceHeap );
                // Set-up the Propulsion-Line...
                const auto& propulsionLineData = PCUBackupControl::Binding().PropulsionLine;
                // NOTE:- The Intended Unit is US! The Design Reference should match our own!
                // PENDING:(WLF:) Should we use the NodeDataManager::BindingDesignReference() mechanism here???
                ppropulsionLine->SetProviderReference( propulsionLineData.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( PCUBackupControl::Context().Local.Location );
                // We need to set our role so we can use the 'Boost Jet Derived Reverse Feedback' if necessary...
                ppropulsionLine->SetRole( PCUBackupControl::Configuration().Local.JetRole );
                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionLineData.ShaftEngagementControlIsFitted );
                ppropulsionLine->SetGearboxBackflushIsFitted( propulsionLineData.GearboxBackflushIsFitted );
                ppropulsionLine->SetElectricBackflushIsFitted( propulsionLineData.ElectricBackflushIsFitted );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        plinkedFunction->AddPowertrainOutputSources( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                //PENDING:(WLF:) ??? if ( propulsionLineData.GearboxIsFitted )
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
            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::RemoteController* BackupModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < PCUBackupControl::Binding().RemoteControllerCount )
        {
            // Create RemoteController
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddInControlSetContextSource( _sourceHeap );
                premoteController->AddControlTransferLockedSource( _sourceHeap );
                uint_fast8_t areaCount = PCUBackupControl::Binding().AreaCount;
                for ( uint_fast8_t i = 0; i < areaCount; i++ )
                {
                    premoteController->AddAreaIlluminationLevelSource( _sourceHeap, i );
                }
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( PCUBackupControl::Binding().RemoteController[index].UnitDesignReference );
            }
        }
        return premoteController;
    }

}
// namespace AVX3
