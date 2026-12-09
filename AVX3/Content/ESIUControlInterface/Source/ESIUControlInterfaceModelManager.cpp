/// ESIU Control Interface Model Manager
///
/// Manages the model of the system that an ESIUControlInterface has
///

// Includes
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "AVX3SystemTracking/NodeTracker.h"
#include "AVX3NodeDataStore/NodeDataManager.h"
#include "HamRTime/Math/Math.h"

#include "OperatingConditionManager.h"
#include "ESIUControlInterface.h"

#include "ESIUControlInterfaceModelManager.h"

using namespace HamJet::RTE::Math;
using namespace HamJet::Types;
using namespace HamJet::Models;
using namespace HamJet::SystemAccess::AVX3;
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
    /// Ticked at BaseSource::ModelTickPeriod rate.
    ///
    void ESIUControlInterfaceModelManager::Tick()
    {
        if ( Exists() )
        {
            static_cast<SystemModelManager*>(&Instance())->Tick();
        }
    }


    /// (Re)Build the SystemModel when a new Node Record is loaded
    ///
    void ESIUControlInterfaceModelManager::UpdateSystemModel()
    {
        if ( (OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::Stopped) &&
             (OperatingConditionManager::OperatingConditionState() != OperatingConditionSTM::State::FunctionalInitialisation) )
        {
            // We're being asked to update the SystemModel, but we're not Stopped or in Functional-Initialisation.... BAD!
            _DEBUG_ASSERT_( false );
            return;
        }
        // Clear out the NodeTracker's Node Table ready for the new Model
        // This will also call our own UnitHeap::Clear()
        NodeTracker::Clear();

        // Clear ourselves out
        Clear();
        // Build the new Model...
        if ( ESIUControlInterface::NodeRecordExists() )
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

    void ESIUControlInterfaceModelManager::ClearModel()
    {
        // Clear all of the SystemModel's Lists
        _model.Clear();

        // Reset Source Owner and Source Heaps (Unit Heap was cleared by NodeTracker)
        _sourceOwnerHeap.Clear();
        _sourceHeap.Clear();

        _plocalElectricalSystemInterface = nullptr;
    }

    SystemModels::AVX3::PropulsionLine* ESIUControlInterfaceModelManager::BuildPropulsionLine( uint32_t index )
    {
        // Check this Propulsion-Line is in the Binding Data
        SystemModels::AVX3::PropulsionLine* ppropulsionLine = nullptr;
        if ( index < ESIUControlInterface::Binding().AVX3.PropulsionLineCount )
        {
            // Create Propulsion-Line ready to be bound to a PCU
            ppropulsionLine = new(_sourceOwnerHeap) SystemModels::AVX3::PropulsionLine();
            if ( ppropulsionLine != nullptr )
            {
                // We got one! No extra sauces needed...
                // Set-up the Propulsion-Line...
                const auto& propulsionLineBinding = ESIUControlInterface::Binding().AVX3.PropulsionLine[index];
                ppropulsionLine->SetProviderReference( propulsionLineBinding.UnitDesignReference );
                ppropulsionLine->SetBoundLocation( propulsionLineBinding.Location );

                ppropulsionLine->SetRole( propulsionLineBinding.JetRole );
                ppropulsionLine->SetShaftEngagementControlIsFitted( propulsionLineBinding.ShaftEngagementControlIsFitted );
                ppropulsionLine->AddHybridOutputSources( _sourceHeap );
                ppropulsionLine->AddIndicationFeedbackSources( _sourceHeap );
                ppropulsionLine->AddCommonControlFeedbackSources( _sourceHeap );

                if ( ESIUControlInterface::Context().Local.Group == HamJet::Types::AVX3Types::Group::PropulsionLine )
                {
                    // We only add this if we're in the Propulsion-Line group, otherwise we Link one of these to each Remote Controller
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystemController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add extra sauces...
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::PropulsionOutputController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add extra sauces...
                        plinkedFunction->AddElectricMachineOutputSources( _sourceHeap );
                        plinkedFunction->AddControlResponseSources( _sourceHeap );
                        plinkedFunction->AddHybridModeLimitSources( _sourceHeap );
                        plinkedFunction->AddPowertrainLimitSources( _sourceHeap );
                        ppropulsionLine->LinkSourceOwner( *plinkedFunction );
                    }
                }
                {
                    // The ESIU Provides an Electric Machine interface, it does not need to Model the Sources and it doesn't add or update them.
                    // However, the ElectricPropulsionLineCycler logic (common to the ESIU and the Vessel Controller) currently relies
                    // on the ElectricMachineInterface Count to determine whether to consider or skip a Propulsion-Line.
                    // Additionally, the Inverter Count is also used to cycle through inverters.
                    // So this Model is here to model the configuration in a common way, but not otherwise.
                    // The ESIU is only bound to Propulsion-lines that it provides an EM interface for
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricMachineInterface();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! No sauces needed
                        plinkedFunction->SetInverterCount( propulsionLineBinding.InverterCount );
                        ppropulsionLine->AddElectricMachineInterface( *plinkedFunction );
                    }
                }
            }
        }
        return ppropulsionLine;
    }

    SystemModels::AVX3::RemoteController* ESIUControlInterfaceModelManager::BuildRemoteController( uint32_t index )
    {
        // Yes, we do need to have a bound RemoteController - Vessel group ESIUs need it

        // Check this RemoteController is in the Binding Data
        SystemModels::AVX3::RemoteController* premoteController = nullptr;
        if ( index < ESIUControlInterface::Binding().AVX3.RemoteControllerCount )
        {
            // Create RemoteController
            premoteController = new(_sourceOwnerHeap) SystemModels::AVX3::RemoteController();
            if ( premoteController != nullptr )
            {
                // We got one! Add Extra Sauces...
                premoteController->AddSyncCountSource( _sourceHeap );
                // Set-up the RemoteController ready to be bound to a VesselControlUnit
                premoteController->SetProviderReference( ESIUControlInterface::Binding().AVX3.RemoteController[index].UnitDesignReference );

                // Create Linked System Functions and Link them
                {
                    auto plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystemController();
                    if ( plinkedFunction != nullptr )
                    {
                        // We got it! Add extra sauces...
                        premoteController->LinkSourceOwner( *plinkedFunction );
                    }
                }
            }
        }
        return premoteController;
    }

    SystemModels::AVX3::ElectricalSystemInterface* ESIUControlInterfaceModelManager::BuildElectricalSystemInterface( uint32_t index )
    {
        // Check that an ElectricalSystemInterface is in the Binding Data
        SystemModels::AVX3::ElectricalSystemInterface* pelectricalSystemInterface = nullptr;
        if ( index != ESIUIdentifier::ThisESIU )
        {
            // Not implemented yet... leave at nullptr
            // We don't currently bind to the Peer ESIU(s): We only communicate over UDP to negotiate the Mux.
            // On the AVX CAN Network, we don't currently need any information from our Peer.
        }
        else
        {
            // Set-up the local ElectricalSystemInterface ready to be bound to THIS ESIU
            // We know the Node Record is valid so the Scope will be too...
            pelectricalSystemInterface = new(_sourceOwnerHeap) SystemModels::AVX3::ElectricalSystemInterface();
            if ( pelectricalSystemInterface != nullptr )
            {
                // We got one! Add Extra Sauces...
                // .... none as of yet!
                // Set-up the ElectricalSystemInterface...
                pelectricalSystemInterface->SetProviderReference( NodeDataManager::BindingDesignReference() );
                pelectricalSystemInterface->SetIdentifier( ESIUControlInterface::Context().Local.ElectricalSystemInterfaceIdentifier );

                // Create an ElectricalSystemErrorController and link it
                {
                    auto* plinkedFunction = new( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystemErrorController();
                    if ( plinkedFunction != nullptr )
                    {
                        pelectricalSystemInterface->LinkSourceOwner( *plinkedFunction );
                    }
                }

                // We also need to add Electrical Systems and Energy Storage Systems for our Electrical System Interface
                // - because these are used by Cyclers to determine what Errors to check
                const auto& binding = ESIUControlInterface::Binding();
                auto scope = HJTypes::ElectricalSystemScope::Unknown;
                bool essIsFitted = false;
                uint32_t totalStringCount = 0;
                uint32_t stringGroupCount = 0;
                uint32_t nominalStringCountPerGroup = 0;
                uint32_t stackCount = 0;
                uint32_t ecsCount = 0;
                uint32_t gensetCount = 0;
                uint32_t gensetInverterCount = 0;
                bool batteryStacksAreFitted = false;
                uint32_t houseLoadCount = 0;
                uint32_t houseLoadInverterCount = 0;
                if ( ESIUControlInterface::Configuration().ElectricalControlSystem.Interface.Type == HJTypes::ElectricalSystemInterfaceType::HJECS )
                {
                    scope = ESIUControlInterface::Context().Local.ElectricalSystemInterfaceIdentifier.Position;
                    ecsCount = 1;
                }
                else if ( binding.XCPElectricalSystemIsFitted )
                {
                    scope = binding.XCPElectricalSystem.Context.Scope;
                    essIsFitted = binding.XCPElectricalSystem.EnergyStorageSystemIsFitted;
                    // XCP doesn't report string or string group, or stack level information, so set these to zero
                    stringGroupCount = 0;
                    totalStringCount = 0;
                    nominalStringCountPerGroup = 0;
                    stackCount = 0;
                    // We only provide faults for one ECS via XCP
                    ecsCount = 1;
                    // XCP doesn't currently support series Hybrid
                    gensetInverterCount = 0;
                }
                else if ( binding.DanfossECSIsFitted )
                {
                    scope = binding.DanfossECS.Context.Scope;
                    ecsCount = binding.DanfossECS.EditronControlSystemCount;
                    // String / String-Group counts come from the ESS binding
                    // Note: Only 1 or 0 Gensets are currently supported by both Binding data and the Danfoss ECS Model.
                    // To support multiple Gensets per Electrical System, both aspects need to change simultaneously.
                    gensetCount = binding.DanfossECS.GensetIsFitted ? 1 : 0;
                    gensetInverterCount = binding.DanfossECS.GensetIsFitted ? binding.DanfossECS.Genset.InverterCount : 0;

                    houseLoadCount = binding.DanfossECS.ACHouseLoadCount;
                    houseLoadInverterCount = houseLoadCount > 0 ? binding.DanfossECS.ACHouseLoad[0].InverterCount : 0;
                }
                else
                {
                    // Should have Node Record checks to ensure _some_ kind of Electrical System is fitted!
                    _DEBUG_ASSERT_( false );
                }

                if ( binding.CorvusESSIsFitted )
                {
                    essIsFitted = true;
                    if ( binding.CorvusESS.BatteryStringsCount > 0 )
                    {
                        stringGroupCount = 1;
                        const auto& essStrings = binding.CorvusESS.BatteryStrings;
                        auto currentStringGroup = essStrings[0].Binding.BatteryString.StringGroup;
                        for ( uint32_t i = 0; i < binding.CorvusESS.BatteryStringsCount; i++ )
                        {
                            if ( const auto newStringGroup = essStrings[i].Binding.BatteryString.StringGroup;
                                 newStringGroup != currentStringGroup )
                            {
                                stringGroupCount++;
                                currentStringGroup = newStringGroup;
                            }

                            // We have a NodeRecordContent check that the grouping of strings is "well formed".
                            // That means that all string groups have the same, nominal, count of strings, except for the last
                            // group, which is unconstrained. So just count the number of strings in the first string group.
                            if ( currentStringGroup == HJTypes::StringGroupID::Minimum )
                            {
                                nominalStringCountPerGroup++;
                            }
                            totalStringCount++;
                        }
                    }
                    else
                    {
                        // No string level information
                        stringGroupCount = 0;
                        totalStringCount = 0;
                        nominalStringCountPerGroup = 0;
                    }

                    // This code assumes that there are no duplicate Stacks to consider.
                    static_assert( System::CorvusESS::SystemConstraints::MaximumBatteryStringGroupsPerStack == 1 );
                    for ( uint32_t i = 0; i < binding.CorvusESS.BatterySystemControllersCount; i++ )
                    {
                        if ( const auto& bsc = binding.CorvusESS.BatterySystemControllers[i];
                             bsc.BatteryStackIsFitted )
                        {
                            stackCount++;
                        }
                    }
                }

                // PENDING: Only one Charge Controller integration is currently implemented
                const bool shoreChargingInletCount = binding.InTechCLL.ChargeControllerCount;

                auto* pelectricalSystem = new ( _sourceOwnerHeap ) SystemModels::AVX3::ElectricalSystem( scope );
                if ( pelectricalSystem != nullptr )
                {
                    pelectricalSystem->SetElectricalControlSystemCount( ecsCount );
                    pelectricalSystem->SetGensetCount( gensetCount );
                    pelectricalSystem->SetGensetInverterCount( gensetInverterCount );
                    pelectricalSystem->SetHouseLoadCount( houseLoadCount );
                    pelectricalSystem->SetHouseLoadInverterCount( houseLoadInverterCount );
                    pelectricalSystem->SetShoreChargingInletCount( shoreChargingInletCount );
                    pelectricalSystemInterface->LinkSourceOwner( *pelectricalSystem );
                    if ( essIsFitted )
                    {
                        auto* pess = new ( _sourceOwnerHeap ) SystemModels::AVX3::EnergyStorageSystem();
                        if ( pess != nullptr )
                        {
                            pess->SetTotalStringCount( totalStringCount );
                            pess->SetStringGroupCount( stringGroupCount );
                            pess->SetNominalStringCountPerGroup( nominalStringCountPerGroup );
                            pess->SetStackCount( stackCount );
                            pelectricalSystem->LinkSourceOwner( *pess );
                        }
                    }
                }

                // Should only have one Local ElectricalSystemInterface
                _DEBUG_ASSERT_( _plocalElectricalSystemInterface == nullptr );
                _plocalElectricalSystemInterface = pelectricalSystemInterface;
            }
        }
        // else leave at nullptr
        return pelectricalSystemInterface;
    }

}
// namespace AVX3
