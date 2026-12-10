/// The Propulsion Line fault Cache collates faults in the Propulsion Line System by iterating over a View of Nodes.
/// Nodes that are not relevant to the Propulsion Line System are ignored, and querying is implemented largely by an overload set of
/// bool IsPresent(Flags<T>) const functions.
/// It is designed to be constructed from scratch, once at the start of each polling cycle, and passed by const reference for re-use.
///
/// Note that the interface does not provide PropulsionLineLocation specifiers. This is because a PropulsionLineFaultCache is only
/// ever constructed internally to a single Propulsion-Line. It relies on the Reported Location of the Nodes matching the location given
/// on construction (where applicable).
///

#include "AVX3SystemTracking/PropulsionLineFaultCache.h"
#include "AVX3SystemTracking/GroupMemberNodeTracker.h"
#include "AVX3SystemModel/Caster.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;
using namespace HamJet::RTE::Collections;


PropulsionLineFaultCache::PropulsionLineFaultCache( NodeVectorView nodes,
                                                    HamJet::Types::HJTypes::GUID28 localUnitGUID,
                                                    HamJet::Types::HJTypes::PropulsionLineLocation localLocation ) :
    _solenoidControlRedundancyIsPresent( true ),
    _jetControllerIsPresent( false ),
    _localControllerIsPresent( false ),
    _backupControllerIsPresent( false ),
    _remoteControllerIsPresent( false ),
    _electricMachineInterfaceIsPresent( false )
{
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
            case AppType::ESIUControlInterfaceNode:
                // ESIUs don't report their Location, but even if they did what we actually care about is whether this ESIU
                // is providing an Electric Machine interface for us, even if it's not on our local bus.
                if ( const auto* pesiu = Caster::Cast<ElectricalSystemInterfaceUnit>( &node.BaseUnit() );
                     ( pesiu != nullptr ) &&
                     ( pesiu->ElectricMachineInterface( localLocation ) != nullptr ) )
                {
                    _esiuFaults.Add( node.Faults().Cast<ESIUControlInterfaceFaultFlagID>() );
                    if ( node.IsOperational() )
                    {
                        _electricMachineInterfaceIsPresent = true;
                    }
                }
                break;
            case AppType::JCUControlNode:
                if ( GroupMemberNodeTracker::IsExpectedLocalPropulsionLineBusUnit( node.BaseUnit().DesignReference() ) )
                {
                    _jcuFaults.Add( node.Faults().Cast<JCUControlFaultFlagID>() );
                    if ( node.IsOperational() )
                    {
                        _jetControllerIsPresent = true;
                    }
                    constexpr Flags solenoidControlFault( JCUControlFaultFlagID::CurrentController );
                    if ( node.FaultIsPresent( solenoidControlFault ) )
                    {
                        const auto& otherNode = *node.BaseUnit().NodeByNumber( ( node.NodeNumber() == 0 ) ? 1 : 0 );
                        if ( !otherNode.FaultIsPresent( solenoidControlFault ) )
                        {
                            _solenoidControlRedundancyIsPresent = false;
                        }
                    }
                }
                break;
            case AppType::LCULocalControlNode:
                if ( GroupMemberNodeTracker::IsExpectedLocalPropulsionLineBusUnit( node.BaseUnit().DesignReference() ) )
                {
                    _lcuFaults.Add( node.Faults().Cast<LCULocalControlFaultFlagID>() );
                    if ( node.IsOperational() )
                    {
                        _localControllerIsPresent = true;
                    }
                }
                break;
            case AppType::PCUBackupControlNode:
                // Don't track the faults, just the presence is enough:
                if ( node.IsOperational() && ( node.BaseUnit().UnitGUID() == localUnitGUID ) )
                {
                    _backupControllerIsPresent = true;
                }
                break;
            case AppType::PCUPropulsionLineNode:
                if ( node.BaseUnit().UnitGUID() == localUnitGUID )
                {
                    _pcuPropulsionLineFaults.Add( node.Faults().Cast<PCUPropulsionLineFaultFlagID>() );
                }
                break;
            case AppType::PCXUInputOutputNode:
                if ( GroupMemberNodeTracker::IsExpectedLocalPropulsionLineBusUnit( node.BaseUnit().DesignReference() ) )
                {
                    _pcxuFaults.Add( node.Faults().Cast<PCXUInputOutputFaultFlagID>() );
                }
                break;
            case AppType::VCUControlNode:
                // Note that the VCU is NEVER at our Local Location!
                // Don't track the faults, just the presence is enough:
                if ( ( node.IsOperational() ) &&
                     ( node.LeadershipState() == LeadershipState::Active ) )
                {
                    _remoteControllerIsPresent = true;
                }
                break;
            default:
                // Skip, this Node Type is not handled here
                break;
            }
        }
    }
}