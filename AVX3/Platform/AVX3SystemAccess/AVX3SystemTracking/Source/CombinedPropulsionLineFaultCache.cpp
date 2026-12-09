/// A Fault Cache represents the overall state of the system with respect to many different error conditions.
/// Iterating through the Node Table repeatedly is very slow, however mostly we only care about whether a Fault is present anywhere in the System.
/// In some cases it is Control Station or Propulsion Line specific, however it never requires resolution down to the Node level.
/// Therefore it represents a significant time optimisation to collate all Faults (and some other special conditions)
/// to the least-specific granularity as possible, by iterating over a View of Nodes only once, and then re-using the cached information.
/// This does have a space trade-off, however as long as the cache can fit on the stack for the short duration it is required each time,
/// there is no permanent space impact.
///
/// The Combined Propulsion Line fault Cache collates faults in the Combined Propulsion Line System by iterating over a View of Nodes.
/// Nodes that are not relevant to the Combined Propulsion Line System are ignored, and querying is implemented largely by an overload set of
/// bool IsPresent(Flags<T>) const functions.
/// It is designed to be constructed from scratch, once at the start of each polling cycle, and passed by const reference for re-use.
///
/// Note that the interface does not provide PropulsionLineLocation specifiers. This is because a PropulsionLineFaultCache is only
/// ever constructed internally to a single Propulsion-Line. It relies on the Reported Location of the Nodes matching the location given
/// on construction (where applicable).
///

#include "AVX3SystemTracking/CombinedPropulsionLineFaultCache.h"

using namespace HamJet::Types::AVX3Types;
using namespace HamJet::SystemAccess::AVX3;
using namespace HamJet::Models::SystemModels::AVX3;

CombinedPropulsionLineFaultCache::CombinedPropulsionLineFaultCache( NodeVectorView nodes,
                                                                    HamJet::Types::HJTypes::GUID28 localUnitGUID ) :
    _solenoidControlRedundancyIsPresent( true ),
    _jetControllerIsPresent( false ),
    _remoteControllerIsPresent( false )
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
            case AppType::CCUControlNode:
                if ( node.BaseUnit().UnitGUID() == localUnitGUID )
                {
                    _ccuFaults.Add( node.Faults().Cast<CCUControlFaultFlagID>() );
                    if ( node.IsOperational() )
                    {
                        _jetControllerIsPresent = true;
                    }
                    constexpr HamJet::RTE::Collections::Flags solenoidControlFault( CCUControlFaultFlagID::CurrentController );
                    if ( node.FaultIsPresent( solenoidControlFault ) )
                    {
                        const auto& otherNode = *node.BaseUnit().NodeByNumber( ( node.NodeNumber() == 0 ) ? 1 : 0 );
                        if ( !otherNode.FaultIsPresent( solenoidControlFault ) )
                        {
                            _solenoidControlRedundancyIsPresent = false;
                        }
                    }
                }

                // The Remote Controller CCU may or may not be at our Local Location
                if ( node.IsOperational() &&
                     node.LeadershipState() == LeadershipState::Active )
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