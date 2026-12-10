/// A Fault Cache represents the overall state of the system with respect to many different error conditions.
/// Iterating through the Node Table repeatedly is very slow, however mostly we only care about whether a Fault is present anywhere in the System.
/// In some cases it is Control Station or PropulsionLine specific, however it never requires resolution down to the Node level.
/// Therefore it represents a significant time optimisation to collate all Faults (and some other special conditions)
/// to the least-specific granularity as possible, by iterating over a View of Nodes only once, and then re-using the cached information.
/// This does have a space trade-off, however as long as the cache can fit on the stack for the short duration it is required each time,
/// there is no permanent space impact.
///
/// The Backup fault Cache collates faults in the Backup System by iterating over a View of Nodes.
/// Nodes that are not relevant to the Backup System are ignored, and querying is implemented largely by an overload set of
/// bool IsPresent(Flags<T>) const functions.
/// It is designed to be constructed from scratch, once at the start of each polling cycle, and passed by const reference for re-use.
///

#include "AVX3SystemTracking/BackupFaultCache.h"
#include "AVX3SystemModel/Physical/Units/BackupInputUnit.h"
#include "AVX3SystemModel/Caster.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;

BackupFaultCache::BackupFaultCache( NodeVectorView nodes, HamJet::Types::HJTypes::GUID28 localUnitGUID )
{
    // WARNING: This is the only non-type safe part of the operation.
    // It assigns a type to the generic uint64_t Fault Flags from the Node, depending on its AppType.
    // After this point the interface makes it very difficult to mess up.
    //
    // Take special care to ensure that the correct node AppType is being corresponded to the correct Fault Flag instance,
    // and that there are no accidental fallthroughs here!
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
            case AppType::BIUConsoleNode:
            {
                // All visible BIUs are the local BIUs due to the network architecture. So no need to check.
                const auto& biu = *( Caster::Cast<BackupInputUnit>( &node.BaseUnit() ) );
                if ( biu.ControlStation() != nullptr )
                {
                    _biuFaultsAtStation.Add( biu.ControlStation()->GlobalIndex(), node.Faults().Cast<BIUConsoleFaultFlagID>() );
                    if ( node.IsOperational() )
                    {
                        _backupControlSetAtStation.SetIsPresent( biu.ControlStation()->GlobalIndex() );
                    }
                }
                break;
            }
            case AppType::PCUBackupControlNode:
                if ( node.BaseUnit().UnitGUID() == localUnitGUID )
                {
                    _pcuBackupFaults.Add( node.Faults().Cast<PCUBackupControlFaultFlagID>() );
                }
                break;
            default:
                // Skip, this Node Type is not handled here
                break;
            }
        }
    }
}