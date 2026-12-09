/// A Fault Cache represents the overall state of the system with respect to
/// many different error conditions. Iterating through the Node Table
/// repeatedly is very slow, however mostly we only care about whether a Fault
/// is present anywhere in the System. In some cases it is Control Station or
/// PropulsionLine specific, however it never requires resolution down to the
/// Node level. Therefore it represents a significant time optimisation to
/// collate all Faults (and some other special conditions) to the
/// least-specific granularity as possible, by iterating over a View of Nodes
/// only once, and then re-using the cached information. This does have a space
/// trade-off, however as long as the cache can fit on the stack for the short
/// duration it is required each time, there is no permanent space impact.
///
#pragma once

#include "HamRTime/Collections/Flags.h"
#include "AVX3SystemTracking/RemoteFaultCache.h"
#include "ElectricalSystemSubCode.h"


namespace AVX3
{

using ESIUControlInterfaceFaultFlags = HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::ESIUControlInterfaceFaultFlagID>;
using ESIUBusGuardianFaultFlags = HamJet::RTE::Collections::Flags<HamJet::Types::AVX3Types::ESIUBusGuardianFaultFlagID>;

class ElectricalSystemFaultCache : protected HamJet::SystemAccess::AVX3::FaultCache
{
public:
    // Default construction is empty:
    ElectricalSystemFaultCache() = default;

    // Note: localLocation is ignored in this Fault Cache
    explicit ElectricalSystemFaultCache( NodeVectorView nodes );

    bool IsPresent( ESIUControlInterfaceFaultFlags faults ) const
    {
        return _esiuControlInterfaceFaults.ContainsAny( faults );
    }

    bool IsPresent( ESIUBusGuardianFaultFlags faults ) const
    {
        return _esiuBusGuardianFaults.ContainsAny( faults );
    }

    // SubCode to use for local errors (i.e. those relating to the Electrical System Interface itself)
    // Scope based with Instance set to the ESI identifier instance.
    ElectricalSystemSubCode LocalSubCode() const { return _localSubCode; }

private:
    const ElectricalSystemSubCode DetermineLocalSubCode();

    ESIUControlInterfaceFaultFlags _esiuControlInterfaceFaults;
    ESIUBusGuardianFaultFlags _esiuBusGuardianFaults;

    ElectricalSystemSubCode _localSubCode;
};

}
