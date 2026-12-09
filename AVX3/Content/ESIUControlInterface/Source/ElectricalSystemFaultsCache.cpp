#include "ElectricalSystemFaultCache.h"
#include "ESIUControlInterface.h"

#include "HJIdentity/NodeIdentity.h"

using namespace AVX3;
using namespace HamJet::RTE::Collections;
using namespace HamJet::Types;

using AVX3Types::ESIUControlInterfaceFaultFlagID;
using AVX3Types::ESIUBusGuardianFaultFlagID;
using HJTypes::PropulsionLineLocation;

ElectricalSystemFaultCache::ElectricalSystemFaultCache( NodeVectorView nodes )
    : _localSubCode( DetermineLocalSubCode() )
{
   // WARNING: This part is the only non-type safe part of the operation, apart
   // from checking the Electrical System flags which are currently uint16_t in
   // the model.
    //
   // It assigns a type to the generic uint64_t Fault Flags from the Node,
   // depending on its AppType. After this point the interface makes it very
   // difficult to mess up.
   //
   // Take special care to ensure that the correct node AppType is being
   // corresponded to the correct Fault Flag instance, and that there are no
   // accidental fallthroughs here!
   //
   // Everything depends on the below code being 100% correct!
    for ( const auto& iterator : nodes )
    {
        const auto& node = iterator.Item();
        const bool isLocalUnit = ( node.BaseUnit().UnitGUID() == HamJet::Characteristics::Identity::NodeIdentity::UnitGUID() );
        // The ESIU only reports errors for node faults from its local unit (plus faults from the Electrical System)
        if ( isLocalUnit &&
             ( node.HasTrust() ) &&
             ( node.FirstPresentNetworkInfo() != nullptr ) )
        {
            switch ( node.Type() )
            {
            case AVX3Types::AppType::ESIUControlInterfaceNode:
                _esiuControlInterfaceFaults.Add( node.Faults().Cast<ESIUControlInterfaceFaultFlagID>() );
                break;
            case AVX3Types::AppType::ESIUBusGuardianNode:
                _esiuBusGuardianFaults.Add( node.Faults().Cast<ESIUBusGuardianFaultFlagID>() );
                break;
            default:
                // Skip, this Node Type is not handled here
                break;
            }
        }
    }
}

const ElectricalSystemSubCode ElectricalSystemFaultCache::DetermineLocalSubCode()
{
    return ESIUControlInterface::NodeRecordExists() ?
        ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance>(
            ESIUControlInterface::Context().Local.ElectricalSystemInterfaceIdentifier.Position,
            ESIUControlInterface::Context().Local.ElectricalSystemInterfaceIdentifier.Instance,
            HamJet::Types::HJTypes::SubSystemInstance::Values::None ) :
        ElectricalSystemSubCode::CreateSubCode<ElectricalSystemSubCode::SubCodeVariant::ScopeAndSystemAndInstance>(
            HamJet::Types::HJTypes::ElectricalSystemScope::Unknown,
            HamJet::Types::HJTypes::SystemInstance::None,
            HamJet::Types::HJTypes::SubSystemInstance::Values::None );
}
