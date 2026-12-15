/// The Top-Level System Model.
///

// Includes
#include "HamRTime/Diagnostics/Trace.h"
#include "HamRTime/Utilities/ChangeDetection.h"

#include "SystemModelBase/FindSourceVisitor.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/SystemModel.h"
#include "SystemModelBase/PropulsionLineMap.h"

using namespace HamJet::RTE::Diagnostics;
using namespace HamJet::RTE::Patterns;
using namespace HamJet::RTE::Utilities;
using namespace HamJet::Types;

using HamJet::Models::System::FindSourceVisitor;


// Functions
namespace HamJet::Models::SystemModels::AVX3
{

    void SystemModel::Tick()
    {
        // Record the Time of this Tick so 'Updates' can get half-Tick resolution on Expiries...
        AVX3PotentialSourceData::RecordTimeOfModelTick();

        // Tick all Source Owners
        TickAll( _areas );
        TickAll( _advancedControllers );
        TickAll( _autopilots );
        TickAll( _vesselIOExpanders );
        // RemoteControllers will also Tick all Linked Source Owners
        TickAll( _remoteControllers );
        TickAll( _propulsionLines );
        TickAll( _localRemoteNetworkExtenders );
        TickAll( _peerRemoteNetworkExtenders );
        TickAll( _electricalSystemInterfaces );
        if ( _plocalDisplayController != nullptr )
        {
            _plocalDisplayController->Tick();
        }
        if ( _plocalnotificationIndicator != nullptr )
        {
            _plocalnotificationIndicator->Tick();
        }
        if ( _passociatedAlarmAckOrSilenceController != nullptr )
        {
            _passociatedAlarmAckOrSilenceController->Tick();
        }
    }

    bool SystemModel::Host( IVisitor<IModelItem&>& visitor )
    {
        bool keepHosting = true;

        // Host the Visitor in all Source Owners in the System Model
        HostInAll( _areas, visitor, keepHosting );
        HostInAll( _advancedControllers, visitor, keepHosting );
        HostInAll( _autopilots, visitor, keepHosting );
        HostInAll( _vesselIOExpanders, visitor, keepHosting );
        // RemoteControllers will also Visit all Linked Source Owners
        HostInAll( _remoteControllers, visitor, keepHosting );
        HostInAll( _propulsionLines, visitor, keepHosting );
        HostInAll( _localRemoteNetworkExtenders, visitor, keepHosting );
        HostInAll( _peerRemoteNetworkExtenders, visitor, keepHosting );
        HostInAll( _electricalSystemInterfaces, visitor, keepHosting );
        if ( keepHosting && ( _plocalDisplayController != nullptr ) )
        {
            keepHosting = _plocalDisplayController->Host( visitor );
        }
        if ( keepHosting && ( _passociatedAlarmAckOrSilenceController != nullptr ) )
        {
            keepHosting = _passociatedAlarmAckOrSilenceController->Host( visitor );
        }
        if ( keepHosting && ( _plocalnotificationIndicator != nullptr ) )
        {
            keepHosting = _plocalnotificationIndicator->Host( visitor );
        }

        return keepHosting;
    }


    void SystemModel::Clear()
    {
        // Clear all Top-Level Lists and Pointers
        _areas.Clear();
        _advancedControllers.Clear();
        _autopilots.Clear();
        _vesselIOExpanders.Clear();
        _remoteControllers.Clear();
        _propulsionLines.Clear();
        _localRemoteNetworkExtenders.Clear();
        _peerRemoteNetworkExtenders.Clear();
        _electricalSystemInterfaces.Clear();
        _plocalDisplayController = nullptr;
        _plocalnotificationIndicator = nullptr;

        _standardControlSets.Clear();
        _threeAxisControlSets.Clear();
        _targetedControlSets.Clear();
        _navigationControlSets.Clear();
        _operatorHMIs.Clear();
        _engineerHMIs.Clear();
        _engineeringStations.Clear();
        _notificationIndicators.Clear();
        _controlStations.Clear();

        // Doesn't have to do ANYTHING else - everything is constructed from NEW every time.
    }


    HJTypes::ControlStationName SystemModel::ControlStationName( uint32_t areaIndex, uint32_t controlStationIndex ) const
    {
        const ControlStation* pcontrolStation = FindControlStation( areaIndex, controlStationIndex );
        return ( pcontrolStation != nullptr ) ? pcontrolStation->Name() : HJTypes::ControlStationName::Unknown;
    }

    HJTypes::ControlStationName SystemModel::ControlStationName( GlobalControlStationIndex globalIndex ) const
    {
        const ControlStation* pcontrolStation = FindControlStation( globalIndex );
        return ( pcontrolStation != nullptr ) ? pcontrolStation->Name() : HJTypes::ControlStationName::Unknown;
    }

    // Re-evaluate the 'Enabled' state of all ControlMethod Dependant Sources whenever the ControlMethod changes.
    void SystemModel::HandleControlMethodUpdated( RemoteController& remoteController, const SourceEvents& eventFlags )
    {
        // This handler is only called in response to a Leading (Active or Stand-down) VCU.
        // If we are Leading, treat ourselves as the Leader to Re-evaluate the Control Method Dependent Sources.
        // If we're not, trust our Peer (as the Sources we are listening to are likely trusting our Peer too!).
        (void)eventFlags;
        const auto method = remoteController.ControlMethod().Latched();
        // Fail set on Expired Control Method
        if ( method.has_value() )
        {
            // NOTE: Do not apply change detection to the remoteController because there are two of them and this
            // function only applies the change to the active one.
            // Note that Enabling/Disabling sources that are already Enabled/Disabled has no effect,
            // so separate change detection per RemoteController is unnecessary (and won't give any efficiency boost)
            remoteController.EnableDisableControlMethodDependentSources( method.value() );
            // As iterating over all Propulsion-Lines is mildly expensive, and this will be called every 50ms,
            // apply change detection to this part.
            // It is only safe to do the Propulsion-Lines as we always do all of them here!
            // NOTE2: If you do track the changes in the two RemoteControllers, be careful, the leadership changes will
            //        cause ALL sources in the leader RemoteController to be enabled. The correct sources need to be
            //        disabled again after this.
            static ChangeOrFirstSetDetector<HJTypes::ControlMethod> methodChangeDetector;
            bool changed = false;
            methodChangeDetector.DetectChange( changed, method.value() );
            if ( changed )
            {
                SystemModel& model = *( remoteController.ParentSystem() );
                for ( const auto& iterator : model.PropulsionLines() )
                {
                    iterator.Item().EnableDisableControlMethodDependentSources( method.value() );
                }
            }
        }
    }

    void SystemModel::HandleFFSStatusUpdated( FFSController& ffsController, const SourceEvents& eventFlags )
    {
        if ( const auto location = ffsController.BoundUnit()->ReportedLocation();
             IsValid( location ) )
        {
            static HamJet::Models::System::PropulsionLineSpecific<ChangeOrFirstSetDetector<bool>> ffsIsActive( false );
            bool changed = false;
            ffsIsActive[location].DetectChange( changed, ffsController.State().Value( HJTypes::JETfighterState::Unknown ) == HJTypes::JETfighterState::Active );

            if ( changed )
            {
                // Loop over all FFCUs
                // It would be nice to have a flattened model collection of FFCUs,
                // but this is the only use case in System Model so far.
                SystemModel& model = *( ffsController.Parent()->ParentSystem() );
                for ( auto& controlStationIterator : model.ControlStations() )
                {
                    for ( auto& fifiControlSet : controlStationIterator.Item().FireFightingControlSets() )
                    {
                        if ( ( fifiControlSet.Item().TargetPropulsionLine() == location ) )
                        {
                            // We always exit FiFi when changing control station. This means we don't need to track change in which station is in control.
                            fifiControlSet.Item().UpdateFiFiInputSourcesTimeout( controlStationIterator.Item().IsInControl() && ffsIsActive[location] );
                        }
                    }
                }
            }
        }
    }

    IModelItem* SystemModel::FindSource( AVX3Types::DiagnosticCode code, ISystemFunction* powner, uint_fast8_t index /*=0*/ )
    {
        // Using the Visitor pattern as implemented in the system model
        FindSourceVisitor visitor( static_cast<HJTypes::DiagnosticCode>( code ), index );
        IModelItem* psource = nullptr;

        if (powner != nullptr)
        {
            powner->Host( visitor );
        }

        if (visitor.Found())
        {
            psource = visitor.Source();
        }
        return psource;
    }


    Area* SystemModel::FindArea( uint32_t areaIndex )
    {
        return _areas.ItemIfExists( areaIndex );
    }

    EngineeringStation* SystemModel::FindEngineeringStation( uint32_t areaIndex, uint32_t engineeringStationIndex )
    {
        EngineeringStation* pengineeringStation = nullptr;
        if ( areaIndex < Areas().Count() )
        {
            Area& area = Areas().Item( areaIndex );
            pengineeringStation = area.EngineeringStations().ItemIfExists( engineeringStationIndex );
        }
        return pengineeringStation;
    }

    EngineeringStation* SystemModel::FindEngineeringStation( EngineeringStation::GlobalEngineeringStationIndex globalIndex )
    {
        return _engineeringStations.ItemIfExists( globalIndex );
    }

    ControlStation* SystemModel::FindControlStation( uint32_t areaIndex, uint32_t controlStationIndex )
    {
        ControlStation* pcontrolStation = nullptr;
        if ( areaIndex < Areas().Count() )
        {
            Area& area = Areas().Item( areaIndex );
            pcontrolStation = area.ControlStations().ItemIfExists( controlStationIndex );
        }
        return pcontrolStation;
    }

    const ControlStation* SystemModel::FindControlStation( uint32_t areaIndex, uint32_t controlStationIndex ) const
    {
        const ControlStation* pcontrolStation = nullptr;
        if ( areaIndex < Areas().Count() )
        {
            const Area& area = Areas().Item( areaIndex );
            pcontrolStation = area.ControlStations().ItemIfExists( controlStationIndex );
        }
        return pcontrolStation;
    }

    ControlStation* SystemModel::FindControlStation( GlobalControlStationIndex globalIndex )
    {
        return _controlStations.ItemIfExists( globalIndex );
    }

    const ControlStation* SystemModel::FindControlStation( GlobalControlStationIndex globalIndex ) const
    {
        return _controlStations.ItemIfExists( globalIndex );
    }

    OperatingPosition* SystemModel::FindOperatingPosition( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex )
    {
        OperatingPosition* poperatingPosition = nullptr;
        ControlStation* pcontrolStation = FindControlStation( areaIndex, controlStationIndex );
        if ( pcontrolStation != nullptr )
        {
            poperatingPosition = pcontrolStation->OperatingPositions().ItemIfExists( operatingPositionIndex );
        }
        return poperatingPosition;
    }

    StandardControlSet* SystemModel::FindStandardControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex,
                                                             uint32_t standardControlSetIndex )
    {
        StandardControlSet* pstandardControlSet = nullptr;
        OperatingPosition* poperatingPosition = FindOperatingPosition( areaIndex, controlStationIndex, operatingPositionIndex );
        if ( poperatingPosition != nullptr )
        {
            if ( standardControlSetIndex < poperatingPosition->StandardControlSetCount() )
            {
                // Standard Control Sets are FIRST in the List of Remote Control Sets...
                RemoteControlSet& controlSet = poperatingPosition->RemoteControlSets().Item( standardControlSetIndex );
                pstandardControlSet = Caster::Cast<StandardControlSet>( &controlSet );
                _DEBUG_ASSERT_( pstandardControlSet != nullptr );
            }
            else
            {
                // Bad standard control set index
            }
        }
        return pstandardControlSet;
    }

    StandardControlSet* SystemModel::FindStandardControlSet( uint32_t globalIndex )
    {
        return _standardControlSets.ItemIfExists( globalIndex );
    }

    ThreeAxisControlSet* SystemModel::FindThreeAxisControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex,
                                                               uint32_t threeAxisControlSetIndex )
    {
        ThreeAxisControlSet* pthreeAxisControlSet = nullptr;
        OperatingPosition* poperatingPosition = FindOperatingPosition( areaIndex, controlStationIndex, operatingPositionIndex );
        if ( poperatingPosition != nullptr )
        {
            // Three Axis Control Sets are AFTER all of the Standard Control Sets in the List of Remote Control Sets...
            uint32_t remoteControlSetIndex = threeAxisControlSetIndex + poperatingPosition->StandardControlSetCount();
            if ( ( threeAxisControlSetIndex < poperatingPosition->ThreeAxisControlSetCount() ) &&
                 ( remoteControlSetIndex < poperatingPosition->RemoteControlSets().Count() ) )
            {
                RemoteControlSet& controlSet = poperatingPosition->RemoteControlSets().Item( remoteControlSetIndex );
                pthreeAxisControlSet = Caster::Cast<ThreeAxisControlSet>( &controlSet );
                _DEBUG_ASSERT_( pthreeAxisControlSet != nullptr );
            }
            else
            {
                // Bad three axis control set index
            }
        }
        return pthreeAxisControlSet;
    }

    ThreeAxisControlSet* SystemModel::FindThreeAxisControlSet( uint32_t globalIndex )
    {
        return _threeAxisControlSets.ItemIfExists( globalIndex );
    }

    TargetedControlSet* SystemModel::FindTargetedControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex )
    {
        TargetedControlSet* ptargetedControlSet = nullptr;
        OperatingPosition* poperatingPosition = FindOperatingPosition( areaIndex, controlStationIndex, operatingPositionIndex );
        if ( poperatingPosition != nullptr )
        {
            // Targeted Control Set is AFTER all of the Standard Control AND Three-Axis Control Sets in the List of Remote Control Sets,
            // AND there can be only one...
            uint32_t remoteControlSetIndex = poperatingPosition->StandardControlSetCount() + poperatingPosition->ThreeAxisControlSetCount();
            if ( ( poperatingPosition->TargetedControlSetCount() > 0 ) &&
                 ( remoteControlSetIndex < poperatingPosition->RemoteControlSets().Count() ) )
            {
                RemoteControlSet& controlSet = poperatingPosition->RemoteControlSets().Item( remoteControlSetIndex );
                ptargetedControlSet = Caster::Cast<TargetedControlSet>( &controlSet );
                _DEBUG_ASSERT_( ptargetedControlSet != nullptr );
            }
            else
            {
                // No Targeted Control Set
            }
        }
        return ptargetedControlSet;
    }

    TargetedControlSet* SystemModel::FindTargetedControlSet( uint32_t globalIndex )
    {
        return _targetedControlSets.ItemIfExists( globalIndex );
    }

    NavigationControlSet* SystemModel::FindNavigationControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t operatingPositionIndex )
    {
        NavigationControlSet* presult = nullptr;
        OperatingPosition* pparent = FindOperatingPosition( areaIndex, controlStationIndex, operatingPositionIndex );
        if ( pparent != nullptr )
        {
            // Navigation Control Set is AFTER all of the Standard Control AND Three-Axis Control Sets AND Targeted Control Sets
            // in the List of Remote Control Sets,
            // AND there can be only one...
            uint32_t remoteControlSetIndex = pparent->StandardControlSetCount() + pparent->ThreeAxisControlSetCount() + pparent->TargetedControlSetCount();
            if ( ( pparent->NavigationControlSetCount() > 0 ) &&
                 ( remoteControlSetIndex < pparent->RemoteControlSets().Count() ) )
            {
                RemoteControlSet& controlSet = pparent->RemoteControlSets().Item( remoteControlSetIndex );
                presult = Caster::Cast<NavigationControlSet>( &controlSet );
                _DEBUG_ASSERT_( presult != nullptr );
            }
            else
            {
                // No Navigation Control Set
            }
        }
        return presult;
    }

    NavigationControlSet* SystemModel::FindNavigationControlSet( uint32_t globalIndex )
    {
        return _navigationControlSets.ItemIfExists( globalIndex );
    }


    RemoteControlSet* SystemModel::FindRemoteControlSet( uint32_t globalIndex )
    {
        if ( globalIndex < _standardControlSets.Count() )
        {
            return FindStandardControlSet( globalIndex );
        }
        return FindThreeAxisControlSet( globalIndex - _standardControlSets.Count() );
    }


    BackupControlSet* SystemModel::FindBackupControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t backupControlSetIndex )
    {
        BackupControlSet* pbackupControlSet = nullptr;
        ControlStation* pcontrolStation = FindControlStation( areaIndex, controlStationIndex );
        if (pcontrolStation != nullptr)
        {
            pbackupControlSet = pcontrolStation->BackupControlSets().ItemIfExists( backupControlSetIndex );
        }
        return pbackupControlSet;
    }

    FireFightingControlSet* SystemModel::FindFireFightingControlSet( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t fifiControlSetIndex )
    {
        FireFightingControlSet* presult = nullptr;
        ControlStation* pcontrolStation = FindControlStation( areaIndex, controlStationIndex );
        if ( pcontrolStation != nullptr )
        {
            presult = pcontrolStation->FireFightingControlSets().ItemIfExists( fifiControlSetIndex );
        }
        return presult;
    }

    SupportInterface* SystemModel::FindSupportInterface( uint32_t areaIndex, uint32_t controlStationIndex, uint32_t supportInterfaceIndex )
    {
        SupportInterface* psupportInterface = nullptr;
        ControlStation* pcontrolStation = FindControlStation( areaIndex, controlStationIndex );
        if ( pcontrolStation != nullptr )
        {
            psupportInterface = pcontrolStation->SupportInterfaces().ItemIfExists( supportInterfaceIndex );
        }
        return psupportInterface;
    }


    AdvancedController* SystemModel::FindAdvancedController( uint32_t advancedControllerIndex )
    {
        return _advancedControllers.ItemIfExists( advancedControllerIndex );
    }


    Autopilot* SystemModel::FindAutopilot( uint32_t autopilotIndex /*=0*/ )
    {
        return _autopilots.ItemIfExists( autopilotIndex );
    }


    RemoteController* SystemModel::FindRemoteController( uint32_t remoteControllerIndex )
    {
        return _remoteControllers.ItemIfExists( remoteControllerIndex );
    }

    RemoteDemandController* SystemModel::FindRemoteDemandController( uint32_t remoteControllerIndex )
    {
        RemoteController* premoteController = FindRemoteController( remoteControllerIndex );
        return premoteController != nullptr ? premoteController->RemoteDemandController() : nullptr;
    }

    AutopilotController* SystemModel::FindAutopilotController( uint32_t remoteControllerIndex )
    {
        RemoteController* premoteController = FindRemoteController( remoteControllerIndex );
        return premoteController != nullptr ? premoteController->AutopilotController() : nullptr;
    }

    RemoteErrorController* SystemModel::FindRemoteErrorController( uint32_t remoteControllerIndex )
    {
        RemoteController* premoteController = FindRemoteController( remoteControllerIndex );
        return premoteController != nullptr ? premoteController->RemoteErrorController() : nullptr;
    }

    RemoteNotificationController* SystemModel::FindRemoteNotificationController( uint32_t remoteControllerIndex )
    {
        RemoteController* premoteController = FindRemoteController( remoteControllerIndex );
        return premoteController != nullptr ? premoteController->RemoteNotificationController() : nullptr;
    }

    RemoteUnitMonitor* SystemModel::FindRemoteUnitMonitor( uint32_t remoteUnitMonitorIndex )
    {
        RemoteController* premoteController = FindRemoteController( remoteUnitMonitorIndex );
        return premoteController != nullptr ? premoteController->RemoteUnitMonitor() : nullptr;
    }

    /// WARNING! Read this if you are dealing with a problem regarding propulsion line location on >2 jets system!
    /// Propulsion Lines are not stored in the order of PropulsionLineLocation enum values in _propulsionLines.
    /// We've been caught out so many times using propulsionLineIndex as the PropulsionLineLocation!
    /// Use the location based find method below if you wish to find propulsion line from location.
    ///
    PropulsionLine* SystemModel::FindPropulsionLine( uint32_t propulsionLineIndex )
    {
        return _propulsionLines.ItemIfExists( propulsionLineIndex );
    }

    PropulsionLine* SystemModel::FindPropulsionLine( HJTypes::PropulsionLineLocation location )
    {
        return const_cast<PropulsionLine*>( static_cast<const SystemModel&>( *this ).FindPropulsionLine( location ) );
    }

    const PropulsionLine* SystemModel::FindPropulsionLine( HamJet::Types::HJTypes::PropulsionLineLocation location ) const
    {
        for ( const auto& iterator : _propulsionLines )
        {
            if ( iterator.Item().BoundLocation() == location )
            {
                return &iterator.Item();
            }
        }

        return nullptr;
    }

    PropulsionOutputController* SystemModel::FindPropulsionOutputController( uint32_t propulsionLineIndex )
    {
        PropulsionLine* ppropulsionLine = FindPropulsionLine( propulsionLineIndex );
        return ppropulsionLine != nullptr ? ppropulsionLine->PropulsionOutputController() : nullptr;
    }

    PropulsionOutputController* SystemModel::FindPropulsionOutputController( HJTypes::PropulsionLineLocation location )
    {
        PropulsionLine* ppropulsionLine = FindPropulsionLine( location );
        return ppropulsionLine != nullptr ? ppropulsionLine->PropulsionOutputController() : nullptr;
    }

    BackupDemandController* SystemModel::FindBackupDemandController( uint32_t propulsionLineIndex )
    {
        PropulsionLine* ppropulsionLine = FindPropulsionLine( propulsionLineIndex );
        return ppropulsionLine != nullptr ? ppropulsionLine->BackupDemandController() : nullptr;
    }

    LocalDemandController* SystemModel::FindLocalDemandController( uint32_t propulsionLineIndex )
    {
        PropulsionLine* ppropulsionLine = FindPropulsionLine( propulsionLineIndex );
        return ppropulsionLine != nullptr ? ppropulsionLine->LocalDemandController() : nullptr;
    }

    JetSteering* SystemModel::FindJetSteering( uint32_t propulsionLineIndex )
    {
        PropulsionLine* ppropulsionLine = FindPropulsionLine( propulsionLineIndex );
        return ppropulsionLine != nullptr ? ppropulsionLine->JetSteering() : nullptr;
    }

    JetReverse* SystemModel::FindJetReverse( uint32_t propulsionLineIndex )
    {
        PropulsionLine* ppropulsionLine = FindPropulsionLine( propulsionLineIndex );
        return ppropulsionLine != nullptr ? ppropulsionLine->JetReverse() : nullptr;
    }

    DualInput* SystemModel::FindDualInput( AVX3Types::DesignReference target )
    {
        for ( const auto& iterator : StandardControlSets() )
        {
            StandardControlSet& controlSet = iterator.Item();

            for ( DualInput::UnitConfiguration unitConfig : _AllUnitConfigurations )
            {
                DualInput* pdualInput = controlSet.GetDualInput( unitConfig );
                if ( pdualInput != nullptr && pdualInput->ProviderReference() == target )
                {
                    return pdualInput;
                }
            }
        }
        return nullptr;
    }

    ExternalHybridControlInterface* SystemModel::FindExternalHybridControlInterface( uint32_t propulsionLineIndex )
    {
        PropulsionLine* ppropulsionLine = FindPropulsionLine( propulsionLineIndex );
        return ppropulsionLine != nullptr ? ppropulsionLine->ExternalHybridControlInterface() : nullptr;
    }

    void SystemModel::BindSystemFunctions( Unit& unit )
    {
        unit.UnbindSystemFunctions();

        switch ( unit.Type() )
        {
            // It seems a bit naff to have this mapping both in Caster and here.
            // There's probably a clever way to consolidate them but we can't think of one we're happy with right now...
            case AVX3Types::UnitType::ACU:
                BindACU( *(Caster::Cast<AdvancedControlUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::BIU:
                BindBIU( *(Caster::Cast<BackupInputUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::CCU:
                BindCCU( *(Caster::Cast<CombinedControlUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::DLU:
                BindDLU( *(Caster::Cast<DualLeverUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::DPIU:
                BindDPIU( *( Caster::Cast<DirectPropulsionInterfaceUnit>( &unit ) ) );
                break;
            case AVX3Types::UnitType::ESIU:
                BindESIU( *(Caster::Cast<ElectricalSystemInterfaceUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::FFCU:
                BindFFCU( *( Caster::Cast<FireFightingControlUnit>( &unit ) ) );
                break;
            case AVX3Types::UnitType::HJU:
                BindHJU( *(Caster::Cast<HelmJoystickUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::HRIU:
                BindHRIU( *(Caster::Cast<HandheldRemoteInterfaceUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::HRJU:
                // NOT BOUND!!!
                break;
            case AVX3Types::UnitType::HTU:
                BindHTU( *(Caster::Cast<HelmTillerUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::HWU:
                BindHWU( *(Caster::Cast<HelmWheelUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::JCU:
                BindJCU( *(Caster::Cast<JetControlUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::LCU:
                BindLCU( *(Caster::Cast<LocalControlUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::MBU:
                BindMBU( *(Caster::Cast<MouseBoatUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::MJU:
            case AVX3Types::UnitType::SMJU:
                BindMJU( *( Caster::Cast<ManoeuvringJoystickUnit>( &unit ) ) );
                break;
            case AVX3Types::UnitType::NTU:
                BindNTU( *(Caster::Cast<NetworkTeeUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::PCU:
                BindPCU( *(Caster::Cast<PropulsionControlUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::PCXU:
                BindPCXU( *( Caster::Cast<PropulsionControlExpansionUnit>( &unit ) ) );
                break;
            case AVX3Types::UnitType::SDU:
                BindSDU( *(Caster::Cast<StationDisplayUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::SJU:
                BindSJU( *( Caster::Cast<SteeringJoystickUnit>( &unit ) ) );
                break;
            case AVX3Types::UnitType::STU:
                BindSTU( *(Caster::Cast<SupportToolUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::VCU:
                BindVCU( *(Caster::Cast<VesselControlUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::VDRIU:
                BindVDRIU( *(Caster::Cast<VoyageDataRecorderInterfaceUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::XCIU:
                BindXCIU( *(Caster::Cast<ExternalControlInterfaceUnit>( &unit )) );
                break;
            case AVX3Types::UnitType::XIU:
                BindXIU( *(Caster::Cast<ExternalInterfaceUnit>( &unit )) );
                break;
            default:
                _DEBUG_ASSERT_INFO_( false, "Unsupported Unit Type - you have work to do here!!!");
                break;
        }
    }

    void SystemModel::BindLocalFunctions( Unit& unit )
    {
        unit.UnbindLocalFunctions();

        switch ( unit.Type() )
        {
        case AVX3Types::UnitType::SDU:
            BindSDULocalFunctions( *( Caster::Cast<StationDisplayUnit>( &unit ) ) );
            break;
        default:
            // Do nothing, not all Units have Local Functions
            break;
        }
    }

    const Node* SystemModel::MuxOwningNode( const ISystemFunction& function )
    {
        if ( const auto* punit = function.BoundUnit();
             punit != nullptr )
        {
            return punit->MuxOwningNode();
        }
        return nullptr;
    }

    void SystemModel::BindACU( AdvancedControlUnit& acu )
    {
        LogBindingStart( acu, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( acu, AdvancedControllers() );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindBIU( BackupInputUnit& biu )
    {
        LogBindingStart( biu, __FUNCTION__ );
        // Attempt to find pre-built BackupControlSet and bind to the BIU
        bool foundIt = false;
        for ( uint32_t i = 0; !foundIt && (i < Areas().Count()); i++ )
        {
            Area& area = Areas().Item( i );
            for ( uint32_t j = 0; !foundIt && (j < area.ControlStations().Count()); j++ )
            {
                ControlStation& controlStation = area.ControlStations().Item( j );
                foundIt = BindToDesignedSystemFunction( biu, controlStation.BackupControlSets() );
            }
        }
        LogBindingResult( foundIt );
    }

    void SystemModel::BindCCU( CombinedControlUnit& ccu )
    {
        LogBindingStart( ccu, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( ccu, RemoteControllers() );
        Trace::PrintIf( _Trace, "%s", foundIt ? " - BOUND to RemoteController!!!\n" : " - RemoteController Not found...\n" );
        foundIt = BindToDesignedSystemFunction( ccu, PropulsionLines() );
        Trace::PrintIf( _Trace, "%s", foundIt ? " - BOUND to PropulsionLine!!!\n" : " - PropulsionLine Not found...\n" );

        // Attempt to find pre-built Jet Steering (member of a PropulsionLine) and bind to the CCU
        PropulsionLine* ppropulsionLine = PropulsionLines().Find( MatchPropulsionLineJetSteeringByReference, ccu.DesignReference() );
        if ( ppropulsionLine != nullptr )
        {
            // Bind the Propulsion-Line's JetSteering's Sources to the CCU
            ccu.BindSourceOwner( *(ppropulsionLine->JetSteering()) );
            Trace::PrintIf( _Trace, " - BOUND to Steering!!!\n" );
        }
        else
        {
            Trace::PrintIf( _Trace, " - Steering Not found...\n" );
        }

        // Attempt to find pre-built Jet Reverse (member of a PropulsionLine) and bind to the CCU
        ppropulsionLine = PropulsionLines().Find( MatchPropulsionLineJetReverseByReference, ccu.DesignReference() );
        if ( ppropulsionLine != nullptr )
        {
            // Bind the Propulsion-Line's JetReverse's Sources to the CCU
            ccu.BindSourceOwner( *(ppropulsionLine->JetReverse()) );
            Trace::PrintIf( _Trace, " - BOUND to Reverse!!!\n" );
        }
        else
        {
            Trace::PrintIf( _Trace, " - Reverse Not found...\n" );
        }

        // PENDING:(WLF:) More TBI!!!
    }

    void SystemModel::BindFFCU( FireFightingControlUnit& ffcu )
    {
        LogBindingStart( ffcu, __FUNCTION__ );
        // Attempt to find pre-built FireFightingControlSet and bind to the FFCU
        bool foundIt = false;
        for ( uint32_t i = 0; !foundIt && ( i < Areas().Count() ); i++ )
        {
            Area& area = Areas().Item( i );
            for ( uint32_t j = 0; !foundIt && ( j < area.ControlStations().Count() ); j++ )
            {
                ControlStation& controlStation = area.ControlStations().Item( j );
                foundIt = BindToDesignedSystemFunction( ffcu, controlStation.FireFightingControlSets() );
            }
        }
        LogBindingResult( foundIt );
    }

    void SystemModel::BindDLU( DualLeverUnit& dlu )
    {
        LogBindingStart( dlu, __FUNCTION__ );
        // Attempt to find pre-built Throttle/ReverseInput and bind to the DLU
        bool foundIt = false;
        for ( uint_fast8_t areaIndex = 0; areaIndex < Areas().Count() && !foundIt; areaIndex++ )
        {
            Area& area = Areas().Item( areaIndex );
            for ( uint_fast8_t csIndex = 0; csIndex < area.ControlStations().Count() && !foundIt; csIndex++ )
            {
                ControlStation& station = area.ControlStations().Item( csIndex );
                for ( uint_fast8_t opIndex = 0; opIndex < station.OperatingPositions().Count() && !foundIt; opIndex++ )
                {
                    OperatingPosition& position = station.OperatingPositions().Item( opIndex );
                    for ( uint_fast8_t setIndex = 0; setIndex < position.StandardControlSetCount() && !foundIt; setIndex++ )
                    {
                        StandardControlSet& controlSet = static_cast<StandardControlSet&>( position.RemoteControlSets().Item( setIndex ) );

                        for ( DualInput::UnitConfiguration unitConfig : _AllUnitConfigurations )
                        {
                           DualInput* pdualInput = controlSet.GetDualInput( unitConfig, dlu.DesignReference() );
                           if ( pdualInput != nullptr )
                           {
                               dlu.BindSourceOwner( *pdualInput );
                               foundIt = true;
                               break;
                           }
                        }
                    }
                }
            }
        }
        LogBindingResult( foundIt );
    }

    void SystemModel::BindDPIU( DirectPropulsionInterfaceUnit& unit )
    {
        LogBindingStart( unit, __FUNCTION__ );
        // Attempt to find pre-built DirectPropulsionController (member of a PropulsionLine) and bind to the DPIU
        auto* ppropulsionLine = PropulsionLines().Find( MatchPropulsionLineByDirectControllerReference, unit.DesignReference() );
        if ( ppropulsionLine != nullptr )
        {
            // Bind the Propulsion-Line's DirectPropulsionController's Sources to the DPIU
            if ( auto* pfunction = ppropulsionLine->DirectPropulsionController( unit.DesignReference() );
                 pfunction!= nullptr )
            {
                unit.BindSourceOwner( *pfunction );
                Trace::PrintIf( _Trace, " - BOUND!!!\n" );
            }
            else
            {
                // Shouldn't ever happen - we matched to the P-Line by this!
                Trace::PrintIf( _Trace, " - Not found...\n" );
            }
        }
        else
        {
            Trace::PrintIf( _Trace, " - Not found...\n" );
        }
    }

    void SystemModel::BindHJU( HelmJoystickUnit& hju )
    {
        LogBindingStart( hju, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( hju, StandardControlSets() );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindHRIU( HandheldRemoteInterfaceUnit& hriu )
    {
        LogBindingStart( hriu, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( hriu, ThreeAxisControlSets() );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindHTU( HelmTillerUnit& htu )
    {
        LogBindingStart( htu, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( htu, StandardControlSets() );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindHWU( HelmWheelUnit& hwu )
    {
        LogBindingStart( hwu, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( hwu, StandardControlSets() );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindESIU( ElectricalSystemInterfaceUnit& esiu )
    {
        Trace::PrintIf( _Trace, "%s( GUID=%d : Ref=%d  )", __FUNCTION__, esiu.UnitGUID(), (int)esiu.DesignReference() );
        // Attempt to find pre-built Electrical System Interface and bind to the ESIU
        {
            ElectricalSystemInterface* pelectricalSystem = ElectricalSystemInterfaces().Find( MatchByReference, esiu.DesignReference() );
            if ( pelectricalSystem != nullptr )
            {
                // Bind the Propulsion-Line's Sources to the PCU
                esiu.BindSourceOwner( *pelectricalSystem );
                Trace::PrintIf( _Trace, " - BOUND!!!\n" );
            }
            else
            {
                Trace::PrintIf( _Trace, " - Not found...\n" );
            }
        }
        // ALSO - Attempt to find pre-built ElectricMachineInterfaces and bind to this ESIU
        for ( const auto& plineIterator : PropulsionLines() )
        {
            ElectricMachineInterface* pemInterface = plineIterator.Item().ElectricMachineInterfaces().Find( MatchByReference, esiu.DesignReference() );
            if ( pemInterface != nullptr )
            {
                // Bind the Electric Machine Interface Source Owner to the ESIU
                esiu.BindSourceOwner( *pemInterface, pemInterface->Parent()->BoundLocation() );
                Trace::WriteLineIf( _Trace, "   - BOUND to ElectricMachineInterface too!!!" );
            }
        }
    }


    void SystemModel::BindJCU( JetControlUnit& jcu )
    {
        LogBindingStart( jcu, __FUNCTION__ );
        // Attempt to find pre-built Jet Steering (member of a PropulsionLine) and bind to the JCU
        PropulsionLine* ppropulsionLine = PropulsionLines().Find( MatchPropulsionLineJetSteeringByReference, jcu.DesignReference() );
        if ( ppropulsionLine != nullptr )
        {
            // Bind the Propulsion-Line's JetSteering's Sources to the JCU
            if ( ppropulsionLine->JetSteering() != nullptr )
            {
                jcu.BindSourceOwner( *(ppropulsionLine->JetSteering()) );
                Trace::PrintIf( _Trace, " - BOUND to Steering!!!\n" );
            }
            else
            {
                Trace::PrintIf( _Trace, " - Steering Not Required\n" );
            }
        }
        else
        {
            Trace::PrintIf( _Trace, " - Steering Not found...\n" );
        }

        // Attempt to find pre-built Jet Reverse (member of a PropulsionLine) and bind to the JCU
        ppropulsionLine = PropulsionLines().Find( MatchPropulsionLineJetReverseByReference, jcu.DesignReference() );
        if ( ppropulsionLine != nullptr )
        {
            // Bind the Propulsion-Line's JetReverse's Sources to the JCU
            if ( ppropulsionLine->JetReverse() != nullptr )
            {
                jcu.BindSourceOwner( *(ppropulsionLine->JetReverse()) );
                Trace::PrintIf( _Trace, " - BOUND to Reverse!!!\n" );
            }
            else
            {
                Trace::PrintIf( _Trace, " - Reverse Not Required\n" );
            }
        }
        else
        {
            Trace::PrintIf( _Trace, " - Reverse Not found...\n" );
        }
    }

    void SystemModel::BindLCU( LocalControlUnit& lcu )
    {
        LogBindingStart( lcu, __FUNCTION__ );
        // Attempt to find pre-built LocalDemandController (member of a PropulsionLine) and bind to the LCU
        PropulsionLine* ppropulsionLine = PropulsionLines().Find( MatchPropulsionLineLocalDemandControllerByReference, lcu.DesignReference() );
        if ( ppropulsionLine != nullptr )
        {
            // Bind the Propulsion-Line's LocalDemandController's Sources to the LCU
            if ( ppropulsionLine->LocalDemandController() != nullptr )
            {
                lcu.BindSourceOwner( *(ppropulsionLine->LocalDemandController()) );
                Trace::PrintIf( _Trace, " - BOUND!!!\n" );
            }
            else
            {
                Trace::PrintIf( _Trace, " - Not Required\n" );
            }
        }
        else
        {
            Trace::PrintIf( _Trace, " - Not found...\n" );
        }
    }

    void SystemModel::BindMBU( MouseBoatUnit& mbu )
    {
        LogBindingStart( mbu, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( mbu, ThreeAxisControlSets() );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindMJU( ManoeuvringJoystickUnit& mju )
    {
        LogBindingStart( mju, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( mju, ThreeAxisControlSets() );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindNTU( NetworkTeeUnit& ntu )
    {
        LogBindingStart( ntu, __FUNCTION__ );
        // Attempt to find pre-built Remote Network Extender and bind to the NTU
        bool foundIt = BindToDesignedSystemFunction( ntu, LocalRemoteNetworkExtenders() );
        if ( !foundIt )
        {
            foundIt = BindToDesignedSystemFunction( ntu, PeerRemoteNetworkExtenders() );
        }

        LogBindingResult( foundIt );
    }

    void SystemModel::BindPCU( PropulsionControlUnit& pcu )
    {
        LogBindingStart( pcu, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( pcu, PropulsionLines() );
        LogBindingResult( foundIt );

        // ALSO - Attempt to find pre-built SharedGearboxInputs and bind to this PCU
        // NOTE there may be several per Area (but only ONE in each Control Station)...
        for ( const auto& areaIterator : Areas() )
        {
            for ( const auto& controlStationIterator : areaIterator.Item().ControlStations() )
            {
                // Look for a SharedGearboxInput for this GUID
                ControlStation& station = controlStationIterator.Item();
                if ( BindToDesignedSystemFunction( pcu, station.SharedGearboxInputs() ) )
                {
                    Trace::WriteLineIf( _Trace, "   - BOUND to SharedGearboxInput too!!!" );
                }
            }
        }
    }

    void SystemModel::BindPCXU( PropulsionControlExpansionUnit& pcxu )
    {
        LogBindingStart( pcxu, __FUNCTION__ );
        // Attempt to find pre-built I/O Expander (member of a PropulsionLine) and bind to the PCXU
        PropulsionLine* ppropulsionLine = PropulsionLines().Find( MatchPropulsionLineIOExpanderByReference, pcxu.DesignReference() );
        if ( ppropulsionLine != nullptr )
        {
            // Bind the Propulsion-Line's IOExpander's Sources to the PCXU
            if ( ppropulsionLine->IOExpander() != nullptr )
            {
                pcxu.BindSourceOwner( *( ppropulsionLine->IOExpander() ) );
                Trace::PrintIf( _Trace, " - BOUND!!!\n" );
            }
            else
            {
                Trace::PrintIf( _Trace, " - Not Required\n" );
            }
        }
        else
        {
            Trace::PrintIf( _Trace, " - Not found...\n" );
        }
    }

    void SystemModel::BindSDU( StationDisplayUnit& sdu )
    {
        LogBindingStart( sdu, __FUNCTION__ );
        // An SDU may either provide an Operator HMI or an Engineer HMI
        bool foundIt = BindToDesignedSystemFunction( sdu, OperatorHMIs() );
        if ( !foundIt )
        {
            foundIt = BindToDesignedSystemFunction( sdu, EngineerHMIs() );
        }
        LogBindingResult( foundIt );

        // ALSO - Attempt to find pre-built SupportInterface and bind to the SDU
        foundIt = false;
        for ( uint_fast8_t areaIndex = 0; areaIndex < Areas().Count() && !foundIt; areaIndex++ )
        {
            Area& area = Areas().Item( areaIndex );
            for ( uint_fast8_t csIndex = 0; csIndex < area.ControlStations().Count() && !foundIt; csIndex++ )
            {
                ControlStation& station = area.ControlStations().Item( csIndex );
                foundIt = BindToDesignedSystemFunction( sdu, station.SupportInterfaces() );
                if ( foundIt )
                {
                    Trace::WriteLineIf( _Trace, "   - BOUND to Control Station SupportInterface too!!!" );
                }
            }
            if ( !foundIt )
            {
                for ( uint_fast8_t esIndex = 0; esIndex < area.EngineeringStations().Count() && !foundIt; esIndex++ )
                {
                    EngineeringStation& station = area.EngineeringStations().Item( esIndex );
                    if ( station.SupportInterface() != nullptr &&
                         station.SupportInterface()->ProviderReference() == sdu.DesignReference() )
                    {
                        sdu.BindSourceOwner( *station.SupportInterface() );
                        Trace::WriteLineIf( _Trace, "   - BOUND to Engineering Station SupportInterface too!!!" );
                        foundIt = true;
                    }
                }
            }
        }
        // ALSO - Attempt to find pre-built Autopilot and bind to the SDU
        if ( BindToDesignedSystemFunction( sdu, Autopilots() ) )
        {
            Trace::WriteLineIf( _Trace, "   - BOUND to Autopilot too!!!" );
        }
        // ALSO - Attempt to find pre-built Vessel IO Expander and bind to the SDU
        if ( BindToDesignedSystemFunction( sdu, VesselIOExpanders() ) )
        {
            Trace::WriteLineIf( _Trace, "   - BOUND to Vessel IO Expander too!!!" );
        }
        // ALSO - Attempt to find pre-built NotificationIndicators and bind to the SDU
        if ( BindToDesignedSystemFunction( sdu, NotificationIndicators() ) )
        {
            Trace::WriteLineIf( _Trace, "   - BOUND to NotificationIndicator too!!!" );
        }
        // ALSO - Attempt to bind to a pre-built local NotificationIndicator and bind to the SDU
        if ( ( LocalNotificationIndicator() != nullptr ) &&
             ( LocalNotificationIndicator()->ProviderReference() == sdu.DesignReference() ) )
        {
            // Bind the NotificationIndicator's Sources to the SDU
            sdu.BindSourceOwner( *LocalNotificationIndicator() );
            Trace::WriteLineIf( _Trace, "   - BOUND to NotificationIndicator too!!!" );
        }
    }

    void SystemModel::BindSJU( SteeringJoystickUnit& sju )
    {
        LogBindingStart( sju, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( sju, StandardControlSets() );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindSTU( SupportToolUnit& stu )
    {
        // STUs currently supply no Sources, and therefore have no Source Owners in the
        // System Model.
        // This function is a placeholder for the day that they DO get their first Source...
        LogNotImplemented( stu, __FUNCTION__ );
    }

    void SystemModel::BindVCU( VesselControlUnit& vcu )
    {
        LogBindingStart( vcu, __FUNCTION__ );
        bool foundIt = BindToDesignedSystemFunction( vcu, RemoteControllers()  );
        LogBindingResult( foundIt );
    }

    void SystemModel::BindVDRIU( VoyageDataRecorderInterfaceUnit& vdriu )
    {
        // VDRIUs currently supply no Sources, and therefore have no Source Owners in the
        // System Model.
        // This function is a placeholder for the day that they DO get their first Source...
        // PENDING:(WLF:) ALSO... Remove SystemModelManager::VoyageDataRecorderInterfaceReference() once we can use the System Model to provide this.
        LogNotImplemented( vdriu, __FUNCTION__ );
    }

    void SystemModel::BindXCIU( ExternalControlInterfaceUnit& xciu )
    {
        LogBindingStart( xciu, __FUNCTION__ );

        // Bind to External Operator HMIs
        auto* psystemFunction = OperatorHMIs().Find( MatchByReferenceAndRole, xciu.DesignReference(), AVX3Types::OperatorHMIRole::External );
        bool foundExternalOperatorHMI = ( psystemFunction != nullptr );

        if ( foundExternalOperatorHMI )
        {
            LogBindingResult( true );
            // Bind the System Function's Sources to the Unit
            xciu.BindSourceOwner( *psystemFunction );
            Trace::WriteLineIf( _Trace, "   - ... bound to an External Operator HMI!!!" );

            // ALSO - Attempt to find pre-built Control Sets and bind to the XCIU
            if ( BindToDesignedSystemFunction( xciu, StandardControlSets() ) )
            {
                Trace::WriteLineIf( _Trace, "   - BOUND to StandardControlSet too!!!" );
                // Attempt to find pre-built Throttle/ReverseInput and bind to the XCIU also too as well
                auto* pcontrolSet = xciu.StandardControlSet();
                if ( auto* preverseInput = pcontrolSet->GetDualInput( DualInput::UnitConfiguration::Reverse, xciu.DesignReference() );
                     preverseInput != nullptr )
                {
                    xciu.BindReverseSourceOwner( *preverseInput );
                }
                else
                {
                    Trace::WriteLineIf( _Trace, "   - ... BUT MISSED the expected Reverse DualInput!!!" );
                }
                if ( auto* pthrottleInput = pcontrolSet->GetDualInput( DualInput::UnitConfiguration::Throttle, xciu.DesignReference() );
                     pthrottleInput != nullptr )
                {
                    xciu.BindThrottleSourceOwner( *pthrottleInput );
                }
                else
                {
                    Trace::WriteLineIf( _Trace, "   - ... BUT MISSED the expected Throttle DualInput!!!" );
                }
            }
            if ( BindToDesignedSystemFunction( xciu, ThreeAxisControlSets() ) )
            {
                Trace::WriteLineIf( _Trace, "   - BOUND to ThreeAxisControlSet too!!!" );
            }
            if ( BindToDesignedSystemFunction( xciu, TargetedControlSets() ) )
            {
                Trace::WriteLineIf( _Trace, "   - BOUND to TargetedControlSet too!!!" );
            }
            if ( BindToDesignedSystemFunction( xciu, NavigationControlSets() ) )
            {
                Trace::WriteLineIf( _Trace, "   - BOUND to NavigationControlSet too!!!" );
            }
            if ( BindToDesignedSystemFunction( xciu, OperatorHMIs() ) )
            {
                Trace::WriteLineIf( _Trace, "   - BOUND to OperatorHMI too!!!" );
            }

            // ALSO - Attempt to find pre-built ExternalHybridControlInterface and bind to this XCIU
            for ( const auto& plineIterator : PropulsionLines() )
            {
                auto* pinterface = plineIterator.Item().ExternalHybridControlInterface();
                if ( pinterface != nullptr && pinterface->ProviderReference() == xciu.DesignReference() )
                {
                    // Bind the External Hybrid Control Interface Source Owner to the XCIU
                    xciu.BindSourceOwner( *pinterface, pinterface->Parent()->BoundLocation() );
                    Trace::WriteLineIf( _Trace, "   - BOUND to ExternalHybridControlInterface too!!!" );
                }
            }
        }

        // ALSO - Attempt to find Associated OperatorHMIs and bind to this XCIU
        bool foundAssociatedOperatorHMI = false;
        for ( const auto& operatorHMIIterator : OperatorHMIs() )
        {
            auto& operatorHMI = operatorHMIIterator.Item();
            if ( ( operatorHMI.Role == AVX3Types::OperatorHMIRole::ExternalAssociated ) &&
                 ( operatorHMI.ProviderReference() == xciu.DesignReference() ) )
            {
                // Just log the first time we find one
                LogBindingResult( !foundAssociatedOperatorHMI );
                foundAssociatedOperatorHMI = true;
                xciu.BindAssociatedHMI( operatorHMI );
                Trace::WriteLineIf( _Trace, "   - ... bound to an Associated Operator HMI!!!" );

            }
        }

        bool foundAssociatedAlarmAckOrSilenceHMI = false;
        if ( ( AssociatedAlarmAckOrSilenceHMI() != nullptr ) &&
             ( AssociatedAlarmAckOrSilenceHMI()->ProviderReference() == xciu.DesignReference() ) )
        {
            LogBindingResult( !foundAssociatedAlarmAckOrSilenceHMI );
            foundAssociatedAlarmAckOrSilenceHMI = true;
            xciu.BindSourceOwner( *(AssociatedAlarmAckOrSilenceHMI()) );
            Trace::WriteLineIf( _Trace, "   - ... bound to an Associated Alarm Ack Or Silence Controller!!!" );
        }

        if ( !foundExternalOperatorHMI && !foundAssociatedOperatorHMI && !foundAssociatedAlarmAckOrSilenceHMI )
        {
            LogBindingResult( false );
        }
    }

    void SystemModel::BindXIU( ExternalInterfaceUnit& xiu )
    {
        // XIUs currently supply no Sources, and therefore have no Source Owners in the
        // System Model.
        // This function is a placeholder for the day that they DO get their first Source...
        LogNotImplemented( xiu, __FUNCTION__ );
    }

    void SystemModel::BindSDULocalFunctions( StationDisplayUnit & sdu )
    {
        // Attempt to find pre-built LOCAL DisplayController and bind to the SDU
        // Note this is done by UnitGUID, not Design Reference, as this is a LocalFunction.
        if ( ( LocalDisplayController() != nullptr ) &&
             ( LocalDisplayController()->ProviderReference() == sdu.UnitGUID() ) )
        {
            // Bind the DisplayController's Sources to the SDU
            sdu.BindSourceOwner( *LocalDisplayController() );
            Trace::WriteLineIf( _Trace, "   - BOUND to LocalDisplayController too!!!" );
        }
    }

    template<typename UnitT, typename ArrayT>
    bool SystemModel::BindToDesignedSystemFunction( UnitT& unit, ArrayT& systemFunctionArray )
    {
        auto* psystemFunction = systemFunctionArray.Find( MatchByReference, unit.DesignReference() );
        bool foundIt = ( psystemFunction != nullptr );
        if ( foundIt )
        {
            // Bind the System Function's Sources to the Unit
            unit.BindSourceOwner( *psystemFunction );
        }
        return foundIt;
    }

    void SystemModel::LogBindingStart( Unit& unit, const char* pfunctionContext )
    {
        Trace::PrintIf( _Trace, "%s( GUID=%u : Ref=%u  )", pfunctionContext, unit.UnitGUID().BaseValue(), unit.DesignReference().BaseValue() );
    }

    void SystemModel::LogBindingResult( bool success )
    {
        if ( success )
        {
            Trace::PrintIf( _Trace, " - BOUND!!!\n" );
        }
        else
        {
            Trace::PrintIf( _Trace, " - Not found...\n" );
        }
    }

    void SystemModel::LogNotImplemented( Unit& unit, const char* pfunctionContext )
    {
        Trace::PrintIf( _Trace, "%s( GUID=%u : Ref=%u  )", pfunctionContext, unit.UnitGUID().BaseValue(), (int)unit.DesignReference().BaseValue() );
        Trace::PrintIf( _Trace, "   NOT IMPLEMENTED!!!\n" );
    }


}
