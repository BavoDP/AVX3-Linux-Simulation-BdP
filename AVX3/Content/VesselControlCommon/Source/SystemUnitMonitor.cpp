/// A class that holds the rules for Monitoring the Units of a System.
/// Reports the System-wide set of Missing and Unexpected Units.
///

#include "Utilities.h"
#include "SystemUnitMonitor.h"
#include "SystemModelManager.h"
#include "HamRTime/Diagnostics/Trace.h"
#include "AVX3SystemModel/Layout/CombinedUnitMonitor.h"
#include "AVX3SystemModel/Layout/RemoteUnitMonitor.h"
#include "AVX3SystemModel/Layout/CrossBusUnitMonitor.h"
#include "AVX3SystemModel/Layout/PropulsionLine/BackupUnitMonitor.h"
#include "AVX3SystemModel/Layout/PropulsionLine/PropulsionLineUnitMonitor.h"
#include "AVX3NodeDataStore/NodeDataManager.h"

using namespace AVX3;
using namespace HamJet::Types::AVX3Types;
using namespace HamJet::Models::SystemModels::AVX3;
using HamJet::Repositories::System::AVX3Node::NodeDataManager;

template<typename UnitMonitorT>
bool HasNotOKUnits( UnitMonitorT* punitMonitor )
{
    return ( ( punitMonitor != nullptr ) &&
             !punitMonitor->UnitStatusList().Value().IsEmpty() );
}

SystemUnitMonitor::SystemUnitMonitor() :
    _missingUnitCount( 0 ),
    _unexpectedUnitCount( 0 )
{}

void SystemUnitMonitor::Clear()
{
    _missingUnitCount = 0;
    _unexpectedUnitCount = 0;
}

uint32_t SystemUnitMonitor::MissingUnitCount() const
{
    return _missingUnitCount;
}

MissingUnit& SystemUnitMonitor::MissingUnit( uint32_t index )
{
    _TRACE_ASSERT_( index < _missingUnitCount );
    return _missingUnits[index];
}

uint32_t SystemUnitMonitor::UnexpectedUnitCount() const
{
    return _unexpectedUnitCount;
}

UnexpectedUnit& SystemUnitMonitor::UnexpectedUnit( uint32_t index )
{
    _TRACE_ASSERT_( index < _unexpectedUnitCount );
    return _unexpectedUnits[index];
}

void SystemUnitMonitor::CheckCombinedRemoteControllers( RemoteController* plocalRemoteController,
                                                        RemoteController* ppeerRemoteController )
{
    bool singleRemoteController = ( ppeerRemoteController == nullptr );

    auto* plocalMonitor = ( plocalRemoteController != nullptr ) ? plocalRemoteController->CombinedUnitMonitor()
                                                                : nullptr;
    auto* ppeerMonitor = ( ppeerRemoteController != nullptr ) ? ppeerRemoteController->CombinedUnitMonitor()
                                                              : nullptr;

    if ( HasNotOKUnits( plocalMonitor ) )
    {
        auto& localNotOKUnits = plocalMonitor->UnitStatusList().Value();

        if ( singleRemoteController )
        {
            // We are on our own! Add all units from the local list.
            ForEachItemAddIf( localNotOKUnits, nullptr );
        }
        else if ( HasNotOKUnits( ppeerMonitor ) )
        {
            auto& peerNotOKUnits = ppeerMonitor->UnitStatusList().Value();

            // All other Network Contexts we need to check whether our Peer agrees.
            ForEachItemAddIf( localNotOKUnits, peerNotOKUnits, UnitHasTheSameStatusInTheOtherList );
        }
        else
        {
            // The other Remote Controller isn't reporting any Not As Commissioned Units, so we can't get agreement on any Ring Bus Units.
            // It may also be that the other Remote Controller is missing.
            // Note that this means with simultaneous Remote Controller Unit and Ring Bus Unit replacement that the Remote Controller Unit must
            // have its replacement confirmed first, before we can report the Ring Bus status.
            ForEachItemAddIf( localNotOKUnits, [] ( const UnitStatusListItem& unit ) -> bool
                {
                    return ( unit.UnitType == UnitType::CCU );
                } );
        }
    }

    // No need to check any other units as they should have been caught (or dropped) above.
}

void SystemUnitMonitor::CheckRemoteControllers( RemoteController* plocalRemoteController,
                                                RemoteController* ppeerRemoteController )
{
    // Ring and Extension Buses:
    auto* plocalMonitor = ( plocalRemoteController != nullptr ) ? plocalRemoteController->RemoteUnitMonitor()
                                                                : nullptr;
    auto* ppeerMonitor = ( ppeerRemoteController != nullptr ) ? ppeerRemoteController->RemoteUnitMonitor()
                                                              : nullptr;

    if ( HasNotOKUnits( plocalMonitor ) )
    {
        auto& localNotOKUnits = plocalMonitor->UnitStatusList().Value();

        if ( HasNotOKUnits( ppeerMonitor ) )
        {
            auto& peerNotOKUnits = ppeerMonitor->UnitStatusList().Value();

            // We only expect to see our own local Extension Bus represented in our local Unit List, not the Peer.
            // All other Network Contexts we need to check whether our Peer agrees.
            ForEachItemAddIf( localNotOKUnits, peerNotOKUnits,
                              []( const UnitStatusListItem& unit, const UnitStatusList& otherUnitList ) -> bool
            {
                return ( ( unit.NetworkContext == NetworkContext::Extension ) ||
                         UnitHasTheSameStatusInTheOtherList( unit, otherUnitList ) );
            } );
        }
        else
        {
            // The other Remote Controller isn't reporting any Not As Commissioned Units, so we can't get agreement on any Ring Bus Units.
            // It may also be that the other Remote Controller is missing.
            // Note that this means with simultaneous Remote Controller Unit and Ring Bus Unit replacement that the Remote Controller Unit must
            // have its replacement confirmed first, before we can report the Ring Bus status.
            ForEachItemAddIf( localNotOKUnits, []( const UnitStatusListItem& unit ) -> bool
            {
                return ( ( unit.UnitType == UnitType::VCU ) ||
                         ( unit.NetworkContext == NetworkContext::Extension ) );
            } );
        }
    }

    // Do a pass of the Peer to pick up its Extension Bus units.
    // No need to check any other units as they should have been caught (or dropped) above.
    // This needs to be done even if the local Unit Monitor has no Not As Commissioned Units to report.
    if ( HasNotOKUnits( ppeerMonitor ) )
    {
        auto& peerNotOKUnits = ppeerMonitor->UnitStatusList().Value();

        ForEachItemAddIf( peerNotOKUnits, []( const UnitStatusListItem& unit ) -> bool
        {
            return ( unit.NetworkContext == NetworkContext::Extension );
        } );
    }
}

void SystemUnitMonitor::CheckRemoteNetworkExtenderPair( RemoteNetworkExtender& localNetwork,
                                                        RemoteNetworkExtender& peerNetwork )
{
    CrossBusUnitMonitor* plocalMonitor = localNetwork.CrossBusUnitMonitor();
    CrossBusUnitMonitor* ppeerMonitor = peerNetwork.CrossBusUnitMonitor();

    if ( HasNotOKUnits( plocalMonitor ) &&
         HasNotOKUnits( ppeerMonitor ) )
    {
        auto& localNotOKUnits = plocalMonitor->UnitStatusList().Value();
        auto& peerNotOKUnits = ppeerMonitor->UnitStatusList().Value();

        ForEachItemAddIf( localNotOKUnits, peerNotOKUnits, &UnitHasTheSameStatusInTheOtherList );
    }
}

void SystemUnitMonitor::CheckPropulsionLine( PropulsionLine& propulsionLine )
{
    // Backup Bus:
    {
        BackupUnitMonitor* punitMonitor = propulsionLine.BackupUnitMonitor();
        if ( HasNotOKUnits( punitMonitor ) )
        {
            auto& notOKUnits = punitMonitor->UnitStatusList().Value();
            // As there's only one reporter for the Backup Bus, add all not as commissioned units (nullptr defaults to a true predicate)
            ForEachItemAddIf( notOKUnits, nullptr );
        }
    }

    // Propulsion-Line and Local Bus:
    {
        PropulsionLineUnitMonitor* punitMonitorA = propulsionLine.PropulsionLineUnitMonitor( 0 );
        PropulsionLineUnitMonitor* punitMonitorB = propulsionLine.PropulsionLineUnitMonitor( 1 );
        if ( HasNotOKUnits( punitMonitorA ) &&
             HasNotOKUnits( punitMonitorB ) )
        {
            auto& notOKUnitsA = punitMonitorA->UnitStatusList().Value();
            auto& notOKUnitsB = punitMonitorB->UnitStatusList().Value();
            // Both Propulsion-Line Unit Monitors need to agree:
            ForEachItemAddIf( notOKUnitsA, notOKUnitsB, &UnitHasTheSameStatusInTheOtherList );
        }
    }
}

void SystemUnitMonitor::ForEachItemAddIf( const UnitStatusList& unitStatusList,
                                          UnitStatusPredicate* ppredicate )
{
    uint32_t count = unitStatusList.Count();
    for ( uint32_t i = 0; i < count; i++ )
    {
        auto* punit = unitStatusList.Item( i );
        // nullptr defaults to a true predicate:
        if ( ( ppredicate == nullptr ) ||
             ( ( *ppredicate )( *punit ) ) )
        {
            AddUnit( *punit );
        }
    }
}

void SystemUnitMonitor::ForEachItemAddIf( const UnitStatusList& unitStatusListA,
                                          const UnitStatusList& unitStatusListB,
                                          UnitStatusAndListPredicate* ppredicate )
{
    uint32_t count = unitStatusListA.Count();
    for ( uint32_t i = 0; i < count; i++ )
    {
        auto* punit = unitStatusListA.Item( i );
        // nullptr defaults to a true predicate:
        if ( ( ppredicate == nullptr ) ||
             ( ( *ppredicate )( *punit, unitStatusListB ) ) )
        {
            AddUnit( *punit );
        }
    }
}

bool SystemUnitMonitor::UnitHasTheSameStatusInTheOtherList( const UnitStatusListItem& unit,
                                                            const UnitStatusList &otherUnitList )
{
    uint32_t count = otherUnitList.Count();
    for ( uint32_t i = 0; i < count; i++ )
    {
        const auto* punit = otherUnitList.Item( i );
        if ( unit.UnitGUID == punit->UnitGUID )
        {
            return ( unit.Status == punit->Status );
        }
    }

    // No matching Unit found
    return false;
}

void SystemUnitMonitor::AddUnit( const UnitStatusListItem& unit )
{
    UnitStatus status = unit.Status;
    if ( status == UnitStatus::Missing )
    {
        if ( _missingUnitCount < _MaximumMissingUnits )
        {
            // Work out the Unit Function.
            // Currently we ONLY do this here and ONLY for DLUs as the VCUControl/CCUControl is the only thing that can.
            // If we ever need to do something other than DLUs that the VCUControl/CCUControl can't handle (such as JCU Steering/Reverse), then we should
            // add the Unit Function into the Unit Status message and List Item and have them populated or defaulted at source.
            // The VCUControl/CCUControl should then just override the default here for DLUs...
            UnitFunction unitFunction = UnitFunction::None;
            if ( unit.UnitType == UnitType::DLU )
            {
                // Work out if it's a Combined or Throttle or Reverse Lever...
                DesignReference ref = NodeDataManager::MapToDesignReference( unit.UnitGUID );
                if ( HamJet::Types::IsInRange( ref ) )
                {
                    auto* pdualInput = SystemModelManager::Instance().SystemModel().FindDualInput( ref );
                    if ( pdualInput != nullptr )
                    {
                        switch ( pdualInput->Configuration() )
                        {
                        case DualInput::UnitConfiguration::Reverse:
                            unitFunction = UnitFunction::Reverse;
                            break;
                        case DualInput::UnitConfiguration::Throttle:
                            unitFunction = UnitFunction::Throttle;
                            break;
                        case DualInput::UnitConfiguration::Combined:
                            unitFunction = UnitFunction::Combined;
                            break;
                        case DualInput::UnitConfiguration::Mixed:
                            unitFunction = UnitFunction::Mixed;
                            break;
                        default:
                            break;
                        }
                    }
                }
            }
            _missingUnits[_missingUnitCount++] =
            {
                unit.UnitGUID,
                unit.UnitType,
                unitFunction,
                unit.NetworkContext,
                unit.SystemContext
            };
        }
    }
    else if ( status == UnitStatus::Unexpected )
    {
        bool isDuplicateESIU = false;
        if ( unit.UnitType == UnitType::ESIU )
        {
            // We can get duplicate reports of unexpected ESIUs on the Propulsion-Line Bus
            // from the PropulsionLine and the VesselController. There isn't any way of avoiding this
            // (because ESIUs CAN legitimately live on either a Propulsion-Line or Cross-Segment bus)
            // so we filter out any duplicates here to avoid confusing the user.
            for ( uint_fast8_t i = 0; ( i < _unexpectedUnitCount ) && !isDuplicateESIU; i++ )
            {
                if ( _unexpectedUnits[i].UnitGUID == unit.UnitGUID )
                {
                    isDuplicateESIU = true;
                    // Propulsion-Line context ESIUs may also be detected as Ring context,
                    // but not the other way round.
                    // In the first case, we want to ensure the entry in _unexpectedUnits has the Propulsion-Line context
                    bool existingEntryIsPropulsionLineBased = Utilities::IsPropulsionLineBased( _unexpectedUnits[i].NetworkContext );
                    bool newEntryIsPropulsionLineBased = Utilities::IsPropulsionLineBased( unit.NetworkContext );
                    if ( !existingEntryIsPropulsionLineBased && newEntryIsPropulsionLineBased )
                    {
                        _unexpectedUnits[i].NetworkContext = unit.NetworkContext;
                    }
                }
            }
        }
        if ( ( _unexpectedUnitCount < _MaximumUnexpectedUnits ) && !isDuplicateESIU )
        {
            _unexpectedUnits[_unexpectedUnitCount++] =
            {
                unit.UnitGUID,
                unit.UnitType,
                unit.NetworkContext
            };
        }
    }
    else
    {
        // Nothing we can report about this one
    }
}