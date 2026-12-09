/// Console Model Manager
///
/// Manages the model of the System that a SDUConsole has
///
/// Which Control Set is In-Control; which Propulsion-Lines are in Remote; and what Alarms are
/// active
///

// Includes
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HJIdentity/NodeIdentity.h"

#include "OperatingConditionManager.h"
#include "SDUConsole.h"

#include "ConsoleModelManager.h"

using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Characteristics::Identity;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;


// Class Implementation
namespace AVX3
{
    /// Tick the model belonging to this Manager. Used to expire sources.
    /// Ticked at ModelTickPeriod rate.
    ///
    void ConsoleModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>( GetInstance() )->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void ConsoleModelManager::UpdateSystemModel()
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

        // Build the new Model... ALWAYS - each BuildXXX() function will check for a valid Node Record
        // This is so that whether we have Binding data or not, we bind the DisplayController to the local Unit
        // NOTE that if we have NO valid Node Record, the Local Display Controller will still get bound
        // correctly as it is a Local Function and so is bound by Unit GUID rather than Design Reference.
        // ALSO NOTE that this is different to most other nodes that check for a valid Node Record HERE
        {
            // Build a new System Model from Binding Data.
            // Everything will start off Unbound (as the NodeTracker is empty), and will
            // get bound as the NodeTracker sees Heartbeats from relevant Nodes.
            // NodeTracker's Handlers are all called in Command Thread, and so is this - so
            // there is no race condition here - everything will be built and ready
            // when the NodeTracker sees a Node, "Acquire"s a Unit, and tries to "Bind" it...
            BuildSystemModel();
        }

        SystemModelUpdated();
    }

    void ConsoleModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();
    }


    SystemModels::AVX3::PropulsionLine* ConsoleModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( SDUConsole::NodeRecordExists() && ( index < SDUConsole::Binding().PropulsionLineCount ) )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! Add Extra Sauces...
                ppropulsionLine->AddShaftEngagementControlStatusSources( _sourceHeap );
                // Set-up the Propulsion-Line...
                SDUConsoleNodeRecord::BindingSection::PropulsionLineData& propulsionLineBinding =
                    SDUConsole::Binding().PropulsionLine[index];
                ppropulsionLine->SetProviderReference( propulsionLineBinding.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( propulsionLineBinding.Location );

                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionLineBinding.ShaftEngagementControlIsFitted );
            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::RemoteController* ConsoleModelManager::BuildRemoteController( uint32_t index )
    {
        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( SDUConsole::NodeRecordExists() && ( index < SDUConsole::Binding().RemoteControllerCount ) )
        {
            // Create RemoteController
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddInControlSetContextSource( _sourceHeap );
                premoteController->AddRemoteNotificationLevelSources( _sourceHeap );
                premoteController->AddRemoteHybridAvailabilitySources( _sourceHeap );
                // We only need ONE of these for each RemoteController - the one for THIS Area...
                premoteController->AddAreaIlluminationLevelSource( _sourceHeap, SDUConsole::Context().Local.AreaIndex );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( SDUConsole::Binding().RemoteController[index].UnitDesignReference );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteNotificationController();
                    if ( plinkedFunction != nullptr )
                    {
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteController;
    }

    SystemModels::AVX3::DisplayController* ConsoleModelManager::BuildLocalDisplayController()
    {
        // Whether we have binding data or not - Create a new DisplayController ready to be
        // bound to the local Station Display Unit
        // There should only ever be 1 of these... That's what LOCAL means...
        auto plocalDisplayController = new(_sourceOwnerHeap) SystemModels::AVX3::DisplayController();
        if ( plocalDisplayController != nullptr )
        {
            // We got it! Add Extra Sauces...
            plocalDisplayController->AddButtonAvailabilitySources( _sourceHeap );
            plocalDisplayController->SetProviderReference( NodeIdentity::UnitGUID() );
        }
        return plocalDisplayController;
    }

    SystemModels::AVX3::NotificationIndicator* ConsoleModelManager::BuildLocalNotificationIndicator()
    {
        // Create a new NotificationIndicator ready to be bound to the LOCAL Station Display Unit (the one for THIS Operating Position)
        // There should only ever be 1 of these...
        auto presult = new( _sourceOwnerHeap ) SystemModels::AVX3::NotificationIndicator();
        if ( presult != nullptr )
        {
            // We got it!
            // Set-up the NotificationIndicator ready to be bound to a StationDisplayUnit
            // If we don't have a valid Node Record, this will have a Design Reference of 'None'
            // This means we will not successfully bind this System Function unless we ourselves are bound.
            presult->SetProviderReference( NodeDataManager::BindingDesignReference() );
        }
        return presult;
    }

    SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* ConsoleModelManager::BuildAssociatedAlarmAckOrSilenceHMI()
    {
        SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI* passociatedAlarmAckOrSilenceHMI = nullptr;

        if ( SDUConsole::NodeRecordExists() && SDUConsole::Binding().AssociatedAlarmAckOrSilenceHMIIsFitted )
        {
            passociatedAlarmAckOrSilenceHMI = new(_sourceOwnerHeap) SystemModels::AVX3::AssociatedAlarmAckOrSilenceHMI();
            if ( passociatedAlarmAckOrSilenceHMI != nullptr )
            {
                // We got it! No Extra Sauces required

                passociatedAlarmAckOrSilenceHMI->SetProviderReference( SDUConsole::Binding().AssociatedAlarmAckOrSilenceHMI.UnitDesignReference );
            }
        }
        return passociatedAlarmAckOrSilenceHMI;
    }

}
// namespace AVX3
