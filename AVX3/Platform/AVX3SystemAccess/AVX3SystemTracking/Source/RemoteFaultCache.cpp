/// A Fault Cache represents the overall state of the system with respect to many different error conditions.
/// Iterating through the Node Table repeatedly is very slow, however mostly we only care about whether a Fault is present anywhere in the System.
/// In some cases it is Control Station or PropulsionLine specific, however it never requires resolution down to the Node level.
/// Therefore it represents a significant time optimisation to collate all Faults (and some other special conditions)
/// to the least-specific granularity as possible, by iterating over a View of Nodes only once, and then re-using the cached information.
/// This does have a space trade-off, however as long as the cache can fit on the stack for the short duration it is required each time,
/// there is no permanent space impact.
///
/// The Remote fault Cache collates faults in the Remote System by iterating over a View of Nodes.
/// Nodes that are not relevant to the Remote System are ignored, and querying is implemented largely by an overload set of
/// bool IsPresent(Flags<T>) const functions.
/// It is designed to be constructed from scratch, once at the start of each polling cycle, and passed by const reference for re-use.
///

#include "AVX3SystemTracking/RemoteFaultCache.h"
#include "AVX3SystemModel/Physical/Units/ControlInputUnit.h"
#include "AVX3SystemModel/Physical/Units/FireFightingControlUnit.h"
#include "AVX3SystemModel/Physical/Units/PropulsionControlUnit.h"
#include "AVX3SystemModel/Physical/Units/HandheldRemoteInterfaceUnit.h"
#include "AVX3SystemModel/Physical/Units/StationDisplayUnit.h"
#include "AVX3SystemModel/Physical/Units/JoystickUnit.h"
#include "AVX3SystemModel/Caster.h"
#include "AVX3SystemModel/ElectricalSystemLookup.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;

RemoteFaultCache::RemoteFaultCache( NodeVectorView nodes ) :
    _propulsionControllerIsPresent( false ),
    _voyageDataRecorderInterfaceIsPresent( false )
{

    // Initialise the Electrical Systems Map with the fitted Electrical Systems:
    for ( const auto scope : ElectricalSystemLookup::ElectricalSystemScopes() )
    {
        // The Lookup shows us what's in the System Model, which is 1 ElectricalSystem per Interface.
        // Our Cache for each ElectricalSystem is 1 per Scope, each containing the aggregate over the (possible) multiple interfaces.
        const auto expectedInterfaceCount = ElectricalSystemLookup::ElectricalSystems( scope ).Count();
        _electricalSystemCaches.Insert( { scope, ElectricalSystemCache{ expectedInterfaceCount } } );
    }
    // WARNING: This is the only non-type safe part of the operation.
    // It assigns a type to the generic uint64_t Fault Flags from the Node, depending on its AppType.
    // After this point the interface makes it very difficult to mess up.
    //
    // Take special care to ensure that the correct node AppType is being corresponded to the correct Fault Flag instance,
    // and that there are no accidental fall-through's here!
    //
    // Everything depends on the below code being 100% correct!
    for ( const auto& iterator : nodes )
    {
        const auto& node = iterator.Item();
        if ( ( node.HasTrust() ) &&
             ( node.FirstPresentNetworkInfo() != nullptr ) )
        {
            switch ( node.Type() )
            {
            case AppType::ACUControlNode:
                _acuControlFaults.Add( node.Faults().Cast<ACUControlFaultFlagID>() );
                break;
            case AppType::ACUBusGuardianNode:
                _acuBusGuardianFaults.Add( node.Faults().Cast<ACUBusGuardianFaultFlagID>() );
                break;
            case AppType::CIUConsoleNode:
            {
                const auto& ciu = *( Caster::Cast<ControlInputUnit>( &node.BaseUnit() ) );
                if ( ciu.ControlStation() != nullptr )
                {
                    auto index = ciu.ControlStation()->GlobalIndex();
                    _ciuFaultsAtStation.Add( index, node.Faults().Cast<CIUConsoleFaultFlagID>() );
                }
                break;
            }
            case AppType::FFCUConsoleNode:
            {
                const auto& unit = *( Caster::Cast<FireFightingControlUnit>( &node.BaseUnit() ) );
                if ( unit.ControlStation() != nullptr )
                {
                    auto index = unit.ControlStation()->GlobalIndex();
                    _ffcuFaultsAtStation.Add( index, node.Faults().Cast<FFCUConsoleFaultFlagID>() );
                }
                break;
            }
            case AppType::CCUControlNode:
            {
                _ccuFaults.Add( node.Faults().Cast<CCUControlFaultFlagID>() );
                const auto* ppropulsionLine = node.BaseUnit().PropulsionLine();
                // For the CCU, the Leader of the Propulsion Group will be either Active / Stand-Down (i.e. the Leader of the Unit AND the Remote System),
                // or Standby / Stand-Down Reserve (i.e. the Leader of the Unit but NOT the Remote System).
                // Nodes that are not the Leader of their Unit will be in Reserve.
                // This applies for 1-4 Jet Systems in the current design, but 3-4 jet (multiple Standby) has not yet been implemented.
                if ( ( node.IsOperational() ) &&
                     ( node.LeadershipState() != LeadershipState::Reserve ) &&
                     ( ppropulsionLine != nullptr ) )
                {
                    _propulsionControllerIsPresent[ppropulsionLine->BoundLocation()] = true;
                }
                break;
            }
            case AppType::ESIUControlInterfaceNode:
                if ( const auto* pesiu = Caster::Cast<ElectricalSystemInterfaceUnit>( &node.BaseUnit() );
                     ( pesiu != nullptr ) &&
                     ( pesiu->ElectricalSystemInterface() != nullptr ) )
                {
                    for ( const auto& electricalSystem : pesiu->ElectricalSystemInterface()->ElectricalSystems() )
                    {
                        if ( auto* psystem = _electricalSystemCaches.At( electricalSystem.Item().Scope() );
                             psystem != nullptr )
                        {
                            const auto faults = node.Faults().Cast<ESIUControlInterfaceFaultFlagID>();
                            psystem->FaultsOnAnyInterfaces.Add( faults );

                            if ( node.IsOperational() )
                            {
                                psystem->PresentInterfaceCount++;

                                // Only count "Present" interfaces as having these Comms Faults.
                                // If an interface isn't present then that has its own Error associated with it.
                                static constexpr auto ecsCommsFaults = Flags(
                                {
                                    ESIUControlInterfaceFaultFlagID::ECSDataConnection,
                                    ESIUControlInterfaceFaultFlagID::ECSModbusConnection,
                                    ESIUControlInterfaceFaultFlagID::ECSModbusConnectionIntermittent,
                                    ESIUControlInterfaceFaultFlagID::ECSEthernetCommunication,
                                    ESIUControlInterfaceFaultFlagID::ECSModbusCommunication,
                                    ESIUControlInterfaceFaultFlagID::ECSTimeout,
                                } );
                                if ( faults.ContainsAny( ecsCommsFaults ) )
                                {
                                    psystem->InterfacesWithAnyECSCommsFault++;
                                }

                                static constexpr auto bscCommsFaults = Flags(
                                {
                                    ESIUControlInterfaceFaultFlagID::BSCDataConnection,
                                    ESIUControlInterfaceFaultFlagID::BSCModbusConnection,
                                    ESIUControlInterfaceFaultFlagID::BSCModbusConnectionIntermittent,
                                    ESIUControlInterfaceFaultFlagID::BSCEthernetCommunication,
                                    ESIUControlInterfaceFaultFlagID::BSCModbusCommunication,
                                    ESIUControlInterfaceFaultFlagID::BSCTimeout,
                                } );
                                if ( faults.ContainsAny( bscCommsFaults ) )
                                {
                                    psystem->InterfacesWithAnyBSCCommsFault++;
                                }
                            }
                        }
                        else
                        {
                            // Should be impossible: The Lookup should always match the SystemModel
                            _DEBUG_ASSERT_( false );
                        }
                    }
                }
                break;
            case AppType::MBUConsoleNode:
            {
                const auto& mbu = *( Caster::Cast<MouseBoatUnit>( &node.BaseUnit() ) );
                if ( mbu.ControlStation() != nullptr )
                {
                    _mbuFaultsAtStation.Add( mbu.ControlStation()->GlobalIndex(), node.Faults().Cast<MBUConsoleFaultFlagID>() );
                }
                break;
            }
            case AppType::NTUMonitorNode:
                _ntuFaults.Add( node.Faults().Cast<NTUMonitorFaultFlagID>() );
                break;
            case AppType::HRIURemoteInterfaceNode:
            {
                const auto& hriu = *( Caster::Cast<HandheldRemoteInterfaceUnit>( &node.BaseUnit() ) );
                if ( hriu.ControlStation() != nullptr )
                {
                    _hriuFaultsAtStation.Add( hriu.ControlStation()->GlobalIndex(), node.Faults().Cast<HRIURemoteInterfaceFaultFlagID>() );
                }
                break;
            }
            case AppType::HRJUConsoleNode:
                _hrjuFaults.Add( node.Faults().Cast<xJUConsoleFaultFlagID>() );
                break;
            case AppType::PCUPropulsionLineNode:
            {
                _pcuFaults.Add( node.Faults().Cast<PCUPropulsionLineFaultFlagID>() );
                const auto* ppropulsionLine = node.BaseUnit().PropulsionLine();
                if ( ( node.IsOperational() ) &&
                    // NOTE that a Node in 'Stand-Down' is still considered to be 'Leading'
                     ( (node.LeadershipState() == LeadershipState::Active) || (node.LeadershipState() == LeadershipState::StandDown) ) &&
                     ( ppropulsionLine != nullptr ) )
                {
                    _propulsionControllerIsPresent[ppropulsionLine->BoundLocation()] = true;
                }
                break;
            }
            case AppType::SDUAPINode:
            {
                const auto& sdu = *( Caster::Cast<StationDisplayUnit>( &node.BaseUnit() ) );
                if ( sdu.ControlStation() != nullptr )
                {
                    _sduAPIFaultsAtStation.Add( sdu.ControlStation()->GlobalIndex(), node.Faults().Cast<SDUAPIFaultFlagID>() );
                }
                break;
            }
            case AppType::SDUConsoleNode:
            {
                const auto& sdu = *( Caster::Cast<StationDisplayUnit>( &node.BaseUnit() ) );
                if ( sdu.ControlStation() != nullptr )
                {
                    _sduConsoleFaultsAtStation.Add( sdu.ControlStation()->GlobalIndex(), node.Faults().Cast<SDUConsoleFaultFlagID>() );
                }
                break;
            }
            case AppType::SDUDisplayNode:
            {
                const auto& sdu = *( Caster::Cast<StationDisplayUnit>( &node.BaseUnit() ) );
                if ( sdu.ControlStation() != nullptr )
                {
                    _sduDisplayFaultsAtStation.Add( sdu.ControlStation()->GlobalIndex(), node.Faults().Cast<SDUDisplayFaultFlagID>() );
                }
                break;
            }
            case AppType::VCUControlNode:
                _vcuControlFaults.Add( node.Faults().Cast<VCUControlFaultFlagID>() );
                break;
            case AppType::VCUGateKeeperNode:
                _vcuGateKeeperFaults.Add( node.Faults().Cast<VCUGateKeeperFaultFlagID>() );
                break;
            case AppType::XCIUControlInterfaceNode:
                _xciuControlInterfaceFaults.Add( node.Faults().Cast<XCIUControlInterfaceFaultFlagID>() );
                break;
            case AppType::XCIUBusGuardianNode:
                _xciuBusGuardianFaults.Add( node.Faults().Cast<XCIUBusGuardianFaultFlagID>() );
                break;
            case AppType::XIUExternalInterfaceNode:
                _xiuExternalInterfaceFaults.Add( node.Faults().Cast<XIUExternalInterfaceFaultFlagID>() );
                break;
            case AppType::XIUBusGuardianNode:
                _xiuBusGuardianFaults.Add( node.Faults().Cast<XIUBusGuardianFaultFlagID>() );
                break;
            case AppType::xJUConsoleNode:
            {
                ControlStation* pcontrolStation = nullptr;
                if ( const auto* pxju = ( Caster::Cast<JoystickUnit>( &node.BaseUnit() ) );
                     pxju != nullptr )
                {
                    pcontrolStation = pxju->ControlStation();
                }
                if ( pcontrolStation != nullptr )
                {
                    auto index = pcontrolStation->GlobalIndex();
                    _xjuFaultsAtStation.Add( index, node.Faults().Cast<xJUConsoleFaultFlagID>() );
                }
                break;
            }
            case AppType::VDRIUExternalInterfaceNode:
                _vdriuExternalInterfaceFaults.Add( node.Faults().Cast<VDRIUExternalInterfaceFaultFlagID>() );
                if ( node.IsOperational() )
                {
                    _voyageDataRecorderInterfaceIsPresent = true;
                }
                break;
            case AppType::VDRIUBusGuardianNode:
                _vdriuBusGuardianFaults.Add( node.Faults().Cast<VDRIUBusGuardianFaultFlagID>() );
                break;
            default:
                // Skip, this Node Type is not handled here
                break;
            }
        }
    }
}
