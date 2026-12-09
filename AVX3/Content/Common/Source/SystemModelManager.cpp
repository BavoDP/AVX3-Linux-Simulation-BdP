/// System Model Manager
///
/// Base class for managing the various System Models.
/// Also provides the interface to check the status of the Sources in the Model.
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Diagnostics/Debug.h"
#include "SystemModelBase/LostFunctionalityVisitor.h"
#include "SystemModelBase/LostRedundancyVisitor.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"
#include "HJNetworkComms/NetworkService.h"
#include "OperatingConditionManager.h"
#include "SystemModelManager.h"

using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Memory;
using namespace HamJet::Types;
using namespace HamJet::Comms;

using HamJet::Types::AVX3Types::DiagnosticCode;
using HamJet::Models::System::LostFunctionalityVisitor;
using HamJet::Models::System::LostRedundancyVisitor;


// Class Implementation
namespace AVX3
{

// NOTE: This function now has a side-effect of sending a `SourceDiagnostic` PGN on the transition from no-fault to fault state.
//
bool SystemModelManager::LostRedundancy()
{
    static bool isLost = false;
    if ( OperatingConditionManager::IsOperational() )
    {
        // Using the Visitor pattern as implemented in the system model
        LostRedundancyVisitor visitor;
        _model.Host( visitor );

        // On the transition to Fault state - send out a PGN to help diagnose the problem
        if ( !isLost && visitor.LostRedundancy() )
        {
            // Add the Diagnostic Code of the FIRST Source that we have detected has "Lost Redundancy".
            // There may well be more - this is just the FIRST one we found...
            HamJet::Protocols::AVX3Protocol::SourceDiagnostic message( static_cast<DiagnosticCode>( visitor.LostSourceID() ),
                                                                        0, 0xFFFF, HJTypes::FailureCode::LostRedundancyFailure );
            HamJet::Comms::Network::NetworkService::Send( &message, _internalNetworks );
        }
        isLost = visitor.LostRedundancy();
    }
    return isLost;
}

bool SystemModelManager::LostFunctionality()
{
    static bool isLost = false;
    if ( OperatingConditionManager::IsOperational() )
    {
        // Using the Visitor pattern as implemented in the system model
        LostFunctionalityVisitor visitor;
        _model.Host( visitor );

        // On the transition to Fault state - send out a PGN to help diagnose the problem
        if ( !isLost && visitor.LostFunctionality() )
        {
            // Add the Diagnostic Code of the FIRST Source that we have detected has "Lost Functionality".
            // There may well be more - this is just the FIRST one we found...
            HamJet::Protocols::AVX3Protocol::SourceDiagnostic message( static_cast<DiagnosticCode>( visitor.LostSourceID() ),
                                                                        0, 0xFFFF, HJTypes::FailureCode::LostFunctionalityFailure );
            HamJet::Comms::Network::NetworkService::Send( &message, _internalNetworks );
        }
        isLost = visitor.LostFunctionality();
    }
    return isLost;
}

void SystemModelManager::Clear()
{
    ClearModel();
    ElectricalSystemLookup::ClearIfExists();
}

void SystemModelManager::BuildSystemModel()
{
    // Build all of the Areas (if any) - go until we get a 'nullptr'...
    {
        uint32_t areaIndex = 0;
        for ( Area* parea = BuildArea( areaIndex );
              parea != nullptr;
              parea = BuildArea( ++areaIndex ) )
        {
            // We got one! Link the Area to the System...
            parea->SetParentSystem( _model );
        }
    }
    // End of Area Building

    // Build all of the Control Stations (if any) - go until we get a 'nullptr'...
    {
        uint32_t stationIndex = 0;
        uint32_t areaIndex = HJTypes::AreaIndex::None;
        for ( ControlStation* pstation = BuildControlStation( stationIndex, areaIndex );
              pstation != nullptr;
              pstation = BuildControlStation( ++stationIndex, areaIndex ) )
        {
            // We got one! Link the Control Station to the Area...
            auto* parea = _model.FindArea( areaIndex );
            _DEBUG_ASSERT_INFO_( parea != nullptr, "ERROR: Control Station with no Parent Area!" );
            if ( parea != nullptr )
            {
                pstation->SetParentArea( *parea );
            }

            // Build the Shared Gearbox Inputs for this ControlStation (if any) - go until we get a 'nullptr'...
            {
                uint32_t index = 0;
                for ( SharedGearboxInput* psharedGearboxInput = BuildSharedGearboxInput( stationIndex, index );
                      psharedGearboxInput != nullptr;
                      psharedGearboxInput = BuildSharedGearboxInput( stationIndex, ++index ) )
                {
                    // We got one! Link the Shared Gearbox Input to the Control Station...
                    psharedGearboxInput->SetParentControlStation( *pstation );
                    // Nothing standard to Initialise beyond what the custom 'Build' has done
                    Trace::WriteLineIf( _Trace, "Add SharedGearboxInput( Ref=%u )", psharedGearboxInput->ProviderReference().BaseValue() );
                }
            }
            // Build the Backup Control Sets for this ControlStation (if any) - go until we get a 'nullptr'...
            {
                uint32_t index = 0;
                for ( BackupControlSet* pbackupControlSet = BuildBackupControlSet( stationIndex, index );
                      pbackupControlSet != nullptr;
                      pbackupControlSet = BuildBackupControlSet( stationIndex, ++index ) )
                {
                    // We got one! Link the Backup Control Set to the Control Station...
                    pbackupControlSet->SetParentControlStation( *pstation );
                    // Nothing standard to Initialise beyond what the custom 'Build' has done
                    Trace::WriteLineIf( _Trace, "Add BackupControlSet( Ref=%u )", pbackupControlSet->ProviderReference().BaseValue() );
                }
            }
            // Build the Fire Fighting Control Sets for this ControlStation (if any) - go until we get a 'nullptr'...
            {
                uint32_t index = 0;
                for ( auto* pfifiControlSet = BuildFireFightingControlSet( stationIndex, index );
                      pfifiControlSet != nullptr;
                      pfifiControlSet = BuildFireFightingControlSet( stationIndex, ++index ) )
                {
                    // We got one! Link the Control Set to the Control Station...
                    pfifiControlSet->SetParentControlStation( *pstation );
                    // Nothing standard to Initialise beyond what the custom 'Build' has done
                    Trace::WriteLineIf( _Trace, "Add FireFightingControlSet( Ref=%u )", pfifiControlSet->ProviderReference().BaseValue() );
                }
            }

            areaIndex = HJTypes::AreaIndex::None;
        }
    }
    // End of Control Station Building

    // Build all of the Engineering Stations (if any) - go until we get a 'nullptr'...
    {
        uint32_t stationIndex = 0;
        uint32_t areaIndex = HJTypes::AreaIndex::None;
        for ( EngineeringStation* pstation = BuildEngineeringStation( stationIndex, areaIndex );
              pstation != nullptr;
              pstation = BuildEngineeringStation( ++stationIndex, areaIndex ) )
        {
            // We got one! Link the Engineering Station to the Area...
            auto* parea = _model.FindArea( areaIndex );
            _DEBUG_ASSERT_INFO_( parea != nullptr, "ERROR: Control Station with no Parent Area!" );
            if ( parea != nullptr )
            {
                pstation->SetParentArea( *parea );
            }

            areaIndex = HJTypes::AreaIndex::None;
        }
    }
    // End of Engineering Station Building

    // Build all of the Operator Support Interfaces (if any) - go until we get a 'nullptr'...
    // Note that Engineer Support Interfaces are built as part of the Engineering Station (as there is always a 1:1 relationship)
    {
        uint32_t index = 0;
        uint32_t areaIndex = HJTypes::AreaIndex::None;
        uint32_t stationIndex = HJTypes::ControlStationIndex::None;
        for ( SupportInterface* psupportInterface = BuildOperatorSupportInterface( index, areaIndex, stationIndex );
                psupportInterface != nullptr;
                psupportInterface = BuildOperatorSupportInterface( ++index, areaIndex, stationIndex ) )
        {
            // We got one! Link the Support Interface to the Control Station...
            auto* pstation = _model.FindControlStation( areaIndex, stationIndex );
            _DEBUG_ASSERT_INFO_( pstation != nullptr, "ERROR: Support Interface with no Parent Control Station!" );
            if ( pstation != nullptr )
            {
                psupportInterface->SetParent( *pstation );
            }
            // Nothing standard to Initialise beyond what the custom 'Build' has done
            Trace::WriteLineIf( _Trace, "Add OperatorSupportInterface( Ref=%u )", psupportInterface->ProviderReference().BaseValue() );

            areaIndex = HJTypes::AreaIndex::None;
            stationIndex = HJTypes::ControlStationIndex::None;
        }
    }
    // End of Support Interface Building

    // Build all of the Operating Positions (if any) - go until we get a 'nullptr'...
    {
        uint32_t operatingPositionIndex = 0;
        uint32_t areaIndex = HJTypes::AreaIndex::None;
        uint32_t stationIndex = HJTypes::ControlStationIndex::None;
        for ( OperatingPosition* pposition = BuildOperatingPosition( operatingPositionIndex, areaIndex, stationIndex );
              pposition != nullptr;
              pposition = BuildOperatingPosition( ++operatingPositionIndex, areaIndex, stationIndex ) )
        {
            // We got one! Link the OperatingPosition to the ControlStation, and add it to the Model...
            auto* pstation = _model.FindControlStation( areaIndex, stationIndex );
            _DEBUG_ASSERT_INFO_( pstation != nullptr, "ERROR: Operating Position with no Parent Control Station!" );
            if ( pstation != nullptr )
            {
                pposition->SetParentControlStation( *pstation );
            }
            for ( const auto& operatorHMI : pposition->OperatorHMIs() )
            {
                Trace::WriteLineIf( _Trace, "Add OperatorHMI( Ref=%u )", operatorHMI.Item().ProviderReference().BaseValue() );
            }

            areaIndex = HJTypes::AreaIndex::None;
            stationIndex = HJTypes::ControlStationIndex::None;
        }
    }
    // End of Operating Position Building

    // Build all of the Standard Control Sets (if any) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        uint32_t areaIndex = HJTypes::AreaIndex::None;
        uint32_t stationIndex = HJTypes::ControlStationIndex::None;
        uint32_t operatingPositionIndex = HJTypes::OperatingPositionIndex::None;
        for ( StandardControlSet* pcontrolSet = BuildStandardControlSet( index, areaIndex, stationIndex, operatingPositionIndex );
                pcontrolSet != nullptr;
                pcontrolSet = BuildStandardControlSet( ++index, areaIndex, stationIndex, operatingPositionIndex ) )
        {
            // We got one! Link the StandardControlSet to the OperatingPosition, and add it to the Model...
            auto* pposition = _model.FindOperatingPosition( areaIndex, stationIndex, operatingPositionIndex );
            _DEBUG_ASSERT_INFO_( pposition != nullptr, "ERROR: Standard Control Set with no Parent Operating Position!" );
            if ( pposition != nullptr )
            {
                pcontrolSet->SetParentOperatingPosition( *pposition );
            }

            Trace::WriteLineIf( _Trace, "Add StandardControlSet( Ref=%u )", pcontrolSet->ProviderReference().BaseValue() );

            areaIndex = HJTypes::AreaIndex::None;
            stationIndex = HJTypes::ControlStationIndex::None;
            operatingPositionIndex = HJTypes::OperatingPositionIndex::None;
        }
    }
    // End of Standard Control Set Building

    // Build all of the Three-Axis Control Sets (if any) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        uint32_t areaIndex = HJTypes::AreaIndex::None;
        uint32_t stationIndex = HJTypes::ControlStationIndex::None;
        uint32_t operatingPositionIndex = HJTypes::OperatingPositionIndex::None;
        for ( ThreeAxisControlSet* pcontrolSet = BuildThreeAxisControlSet( index, areaIndex, stationIndex, operatingPositionIndex );
                pcontrolSet != nullptr;
                pcontrolSet = BuildThreeAxisControlSet( ++index, areaIndex, stationIndex, operatingPositionIndex ) )
        {
            // We got one! Link the ThreeAxisControlSet to the OperatingPosition, and add it to the Model...
            auto* pposition = _model.FindOperatingPosition( areaIndex, stationIndex, operatingPositionIndex );
            _DEBUG_ASSERT_INFO_( pposition != nullptr, "ERROR: Three-Axis Control Set with no Parent Operating Position!" );
            if ( pposition != nullptr )
            {
                pcontrolSet->SetParentOperatingPosition( *pposition );
            }

            Trace::WriteLineIf( _Trace, "Add ThreeAxisControlSet( Ref=%u )", pcontrolSet->ProviderReference().BaseValue() );

            areaIndex = HJTypes::AreaIndex::None;
            stationIndex = HJTypes::ControlStationIndex::None;
            operatingPositionIndex = HJTypes::OperatingPositionIndex::None;
        }
    }
    // End of Three-Axis Control Set Building

    // Build all of the External Control Interfaces (if any) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        uint32_t areaIndex = HJTypes::AreaIndex::None;

        for ( auto builtInterface = BuildExternalControlStation( index, areaIndex );
              builtInterface.ControlStation != nullptr;
              builtInterface = BuildExternalControlStation( ++index, areaIndex ) )
        {
            // We got one! Link the External Control Interface to the Area...
            auto* parea = _model.FindArea( areaIndex );
            _DEBUG_ASSERT_INFO_( parea != nullptr, "ERROR: External Control Interface with no Parent Area!" );
            if ( parea != nullptr )
            {
                builtInterface.ControlStation->SetParentArea( *parea );
                if ( builtInterface.OperatingPosition != nullptr )
                {
                    // Link the Operating Position to the External Station
                    builtInterface.OperatingPosition->SetParentControlStation( *builtInterface.ControlStation );

                    // Operator HMI should already be linked-up

                    // NOTE: MUST BE ADDED FIRST - BEFORE any other Control Set types!!! This is so that
                    // `SystemModel::FindStandardControlSet( <by set of indexes> )` will work correctly...
                    if ( builtInterface.StandardControlSet != nullptr )
                    {
                        // Link the Control Set to Operating Position of the External Station
                        builtInterface.StandardControlSet->SetParentOperatingPosition( *builtInterface.OperatingPosition );
                    }
                    // NOTE: MUST BE ADDED AFTER any Standard Control Sets!!! This is so that
                    // `SystemModel::FindThreeAxisControlSet( <by set of indexes> )` will work correctly...
                    if ( builtInterface.ThreeAxisControlSet != nullptr )
                    {
                        // Link the Control Set to Operating Position of the External Station
                        builtInterface.ThreeAxisControlSet->SetParentOperatingPosition( *builtInterface.OperatingPosition );
                    }
                    // NOTE: MUST BE ADDED AFTER any Three-Axis Control Sets!!! This is so that
                    // `SystemModel::FindTargetedControlSet( <by set of indexes> )` will work correctly...
                    if ( builtInterface.TargetedControlSet != nullptr )
                    {
                        // Link the Control Set to Operating Position of the External Station
                        builtInterface.TargetedControlSet->SetParentOperatingPosition( *builtInterface.OperatingPosition );
                    }
                    // NOTE: MUST BE ADDED AFTER any Targeted Control Sets!!! This is so that
                    // `SystemModel::FindNavigationControlSet( <by set of indexes> )` will work correctly...
                    if ( builtInterface.NavigationControlSet != nullptr )
                    {
                        // Link the Control Set to Operating Position of the External Station
                        builtInterface.NavigationControlSet->SetParentOperatingPosition( *builtInterface.OperatingPosition );
                    }
                }
            }
            // Reset for the next one
            areaIndex = HJTypes::AreaIndex::None;
        }
    }
    // End of External Control Interface Building


    // Build all of the Propulsion-Lines (if any) - go until we get a 'nullptr'...
    // Any required Linked Source Owners are expected to be built and Linked before the parent is passed back
    {
        uint32_t index = 0;
        for ( PropulsionLine* ppropulsionLine = BuildPropulsionLine( index );
                ppropulsionLine != nullptr;
                ppropulsionLine = BuildPropulsionLine( ++index ) )
        {
            // We got one! Link the Propulsion-Line to the System...
            ppropulsionLine->SetParentSystem( _model );
            // Nothing standard to Initialise beyond what the custom 'Build' has done
            Trace::WriteLineIf( _Trace, "Add PropulsionLine( Ref=%u )", ppropulsionLine->ProviderReference().BaseValue() );
        }
    }
    // End of Propulsion-Line Building

    // Build all of the Vessel Remote Controls (if any) - go until we get a 'nullptr'...
    // Any required Linked Source Owners are expected to be built and Linked before the parent is passed back
    {
        uint32_t index = 0;
        for ( RemoteController* premoteController = BuildRemoteController( index );
                premoteController != nullptr;
                premoteController = BuildRemoteController( ++index ) )
        {
            // We got one! Link the RemoteController to the System...
            premoteController->SetParentSystem( _model );
            // Nothing standard to Initialise beyond what the custom 'Build' has done
            Trace::WriteLineIf( _Trace, "Add RemoteController( Ref=%u )", premoteController->ProviderReference().BaseValue() );
        }
    }
    // End of Vessel Remote Control Building

    // Build all of the Advanced Controllers (if any) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        for ( AdvancedController* padvancedController = BuildAdvancedController( index );
                padvancedController != nullptr;
                padvancedController = BuildAdvancedController( ++index ) )
        {
            // We got one! Link the AdvancedController to the System...
            padvancedController->SetParentSystem( _model );

            Trace::WriteLineIf( _Trace, "Add AdvancedController( Ref=%u )", padvancedController->ProviderReference().BaseValue() );
        }
    }
    // End of Advanced Controller Building

    // Build all of the Autopilots (if any) - go until we get a 'nullptr'...
    // NOTE - currently limited to '1' by SystemConstraints::MaximumAutopilots
    {
        uint32_t index = 0;
        for ( Autopilot* pautopilot = BuildAutopilot( index );
                pautopilot != nullptr;
                pautopilot = BuildAutopilot( ++index ) )
        {
            // We got one! Link the Autopilot to the System...
            pautopilot->SetParentSystem( _model );
            // Nothing standard to Initialise beyond what the custom 'Build' has done
            Trace::WriteLineIf( _Trace, "Add Autopilot( Ref=%u )", pautopilot->ProviderReference().BaseValue() );
        }
    }
    // End of Autopilot Building

    // Build all of the Vessel IO Expanders (if any) - go until we get a 'nullptr'...
    // NOTE - currently limited to '1' by SystemConstraints::MaximumVesselIOExpanders
    {
        uint32_t index = 0;
        for ( VesselIOExpander* pioExpander = BuildVesselIOExpander( index );
              pioExpander != nullptr;
              pioExpander = BuildVesselIOExpander( ++index ) )
        {
            // We got one! Link it to the System...
            pioExpander->SetParentSystem( _model );
            // Nothing standard to Initialise beyond what the custom 'Build' has done
            Trace::WriteLineIf( _Trace, "Add Vessel IO Expander( Ref=%u )", pioExpander->ProviderReference().BaseValue() );
        }
    }
    // End of Vessel IO Expander Building

    // Build all of the Electrical System Interfaces (if any) - go until we get a 'nullptr'...
    {
        uint32_t index = 0;
        for ( ElectricalSystemInterface* pelectricalSystemInterface = BuildElectricalSystemInterface( index );
                pelectricalSystemInterface != nullptr;
                pelectricalSystemInterface = BuildElectricalSystemInterface( ++index ) )
        {
            // We got one! Link the ElectricalSystemInterface to the System...
            pelectricalSystemInterface->SetParentSystem( _model );

            // We need to determine the scope of the Electrical System interfaced by this interface
            // in order to determine which scope the associated Electric Propulsion Lines are in.
            // This only works because we only support one Electrical System per Interface.
            // If we need to support multiple Electrical Systems per Interface, then we need to
            // properly describe the scope of Electric Propulsion-Lines - maybe by extra node record config.
            const auto* pelectricalSystem = pelectricalSystemInterface->ElectricalSystems().ItemIfExists( 0 );
            _DEBUG_ASSERT_INFO_( pelectricalSystem != nullptr, "Electrical System Interface with no owned Electrical System!" );
            static_assert( SystemConstraints::MaximumElectricalSystemsPerElectricalSystemInterface == 1,
                           "Multiple Electrical Systems per Interface - need a different way of determining the Electrical System scope for an Electric Propulsion Line" );
            const auto interfaceScope = ( pelectricalSystem != nullptr ) ? pelectricalSystem->Scope() : HJTypes::ElectricalSystemScope::None;

            // Find any Electric Machine Interfaces provided by this interface
            for ( auto& plineIter : _model.PropulsionLines() )
            {
                auto& pline = plineIter.Item();
                for ( auto& emInterfaceIter : pline.ElectricMachineInterfaces() )
                {
                    auto& emInterface = emInterfaceIter.Item();
                    if ( emInterface.ProviderReference() == pelectricalSystemInterface->ProviderReference() )
                    {
                        emInterface.SetProviderElectricalSystemInterface( pelectricalSystemInterface );

                        ElectricalSystemLookup::AddElectricPropulsionLineIfExists( pline.BoundLocation(), interfaceScope );
                    }
                }
            }

            Trace::WriteLineIf( _Trace, "Add ElectricalSystemInterface( Ref=%d )", (int)pelectricalSystemInterface->ProviderReference() );
        }

        ElectricalSystemLookup::InitIfExists( _model.ElectricalSystemInterfaces() );
    }
    // End of Electrical System Interface Building

    // Build the LOCAL Display Controller (if required)
    // NOTE that currently we only ever build ONE of these for the LOCAL Unit - it's not a per-SDU thing.
    {
        DisplayController* plocalDisplayController = BuildLocalDisplayController();
        if ( plocalDisplayController != nullptr )
        {
            // We got it! Link the DisplayController to the System...
            plocalDisplayController->SetParentSystem( _model );
            // Nothing standard to Initialise beyond what the custom 'Build' has done
            Trace::WriteLineIf( _Trace, "Add LOCAL DisplayController( Ref=%u )", plocalDisplayController->ProviderReference().BaseValue() );
        }
    }
    // End of LOCAL Display Controller Building

    // Build the Local Notification Indicator (if required)
    // NOTE that some node (SDUConole, HRIURemoteInterface) only ever build ONE of these for the Unit local to our Operating Position - it's not a per-SDU thing.
    // Other nodes build one of these per Operating Position- but that happens as part of Operating Position Building
    {
        NotificationIndicator* pnotificationIndicator = BuildLocalNotificationIndicator();
        if ( pnotificationIndicator != nullptr )
        {
            // We got it! Link the NotificationIndicator to the System...
            pnotificationIndicator->SetParentSystem( _model );
            // Nothing standard to Initialise beyond what the custom 'Build' has done
            Trace::WriteLineIf( _Trace, "Add NotificationIndicator( Ref=%d )", (int)pnotificationIndicator->ProviderReference() );
        }
    }
    // End of Notification Indicator Building

    // Build an AssociatedAlarmAckOrSilenceHMI for the ready to be bound to a specific ExternalControlInterfaceUnit.
    // NOTE that currently we only ever build ONE of these for the associated input associated with the LOCAL Unit - it's not a per-XCIU thing.
    {
        AssociatedAlarmAckOrSilenceHMI* passociatedAlarmAckOrSilenceHMI = BuildAssociatedAlarmAckOrSilenceHMI();
        if ( passociatedAlarmAckOrSilenceHMI != nullptr )
        {
            // We got it! Link the AssociatedAlarmAckOrSilenceHMI to the System...
            passociatedAlarmAckOrSilenceHMI->SetParentSystem( _model );
            // Nothing standard to Initialise beyond what the custom 'Build' has done
            Trace::WriteLineIf( _Trace, "Add AssociatedAlarmAckOrSilenceHMI( Ref=%u )", passociatedAlarmAckOrSilenceHMI->ProviderReference().BaseValue() );
        }
    }
    // End of Associated Alarm Ack Or Silence Controller Building

    // Build all of the Remote Network Extenders (if any) - go until we get a 'nullptr'...
    {
        RemoteNetworkExtender::Context contexts[]{ RemoteNetworkExtender::Context::Local,
                                                   RemoteNetworkExtender::Context::Peer
                                                 };
        for ( auto context : contexts )
        {
            uint32_t index = 0;
            for ( RemoteNetworkExtender* premoteNetworkExtender = BuildRemoteNetworkExtender( index, context );
                  premoteNetworkExtender != nullptr;
                  premoteNetworkExtender = BuildRemoteNetworkExtender( ++index, context ) )
            {
                // We got one! Link the Remote Network Extender to the System...
                premoteNetworkExtender->SetParentSystem( _model, context );
                // Nothing standard to Initialise beyond what the custom 'Build' has done
                Trace::WriteLineIf( _Trace, "Add RemoteNetworkExtender( Ref=%u )", premoteNetworkExtender->ProviderReference().BaseValue() );
            }
        }
    }
    // End of Remote Network Extender Building
}
// End of BuildSystemModel()


void SystemModelManager::AddDualInputToControlSet( Heap& sourceOwnerHeap,
                                                   StandardControlSet& controlSet,
                                                   AVX3Types::DesignReference dualInputReference,
                                                   HJTypes::ControlSurface( &surfaces )[DualInput::MaxInputs],
                                                   HJTypes::InputTarget (&targets)[DualInput::MaxInputs] )
{

    DualInput* pdualInput = _model.FindDualInput( dualInputReference );
    if ( pdualInput != nullptr )
    {
        // Already allocated and Bound to at least one Standard Control Set
        if ( pdualInput->ParentCount() < SystemConstraints::MaximumSharedDualInputParents )
        {
            controlSet.AddSharedDualInput( *pdualInput );
        }
    }
    else
    {
        // Create a new DualInput
        controlSet.AddDualInput( sourceOwnerHeap, dualInputReference, surfaces, targets );
    }
}

bool SystemModelManager::AnyHeapFailedToAcquire( const Heap& sourceHeap,
                                                 const Heap& sourceOwnerHeap,
                                                 const HamJet::Models::SystemModels::AVX3::UnitHeap& unitHeap ) const
{
    return ( sourceHeap.FailedToAcquire() ||
             AnyHeapFailedToAcquire( sourceOwnerHeap, unitHeap ) );
}

bool SystemModelManager::AnyHeapFailedToAcquire( const Heap& sourceOwnerHeap,
                                                 const HamJet::Models::SystemModels::AVX3::UnitHeap& unitHeap ) const
{
    return ( sourceOwnerHeap.FailedToAcquire() ||
             unitHeap.FailedToAcquire() );
}

void SystemModelManager::HandleAllInternalNetworksEstablished( Network::NetworkPortReference networkReference )
{
    _internalNetworks = networkReference;
}

}
// namespace AVX3
